#include "core/application_services.h"
#include "core/fontmanager.h"
#include "core/process_memory_snapshot.h"
#include "data/database/workspace_store.h"
#include "features/my_info/data/signature_image_processor.h"
#include "features/my_info/data/typed_signature_renderer.h"
#include "features/my_info/ui/my_workspace_page.h"
#include "next/application/personal_details_save_use_case.h"
#include "next/platform/workspace_store_personal_details_port.h"
#include "next/resources/resource_catalog.h"
#include "next/resources/resource_loader.h"
#include "next/ui/my_workspace_page.h"
#include "next/ui/page_host.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFontDatabase>
#include <QFontInfo>
#include <QFontMetrics>
#include <QImage>
#include <QLabel>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLineEdit>
#include <QLocale>
#include <QPushButton>
#include <QProcess>
#include <QSaveFile>
#include <QTabBar>
#include <QTemporaryDir>
#include <QTranslator>

#include <algorithm>
#include <array>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <utility>

using namespace ClassMngr;

namespace
{

constexpr QSize Viewport{1024, 768};

class EmptyPreferencesReadPort final
    : public Next::Application::PreferencesStateReadPort
{
public:
    [[nodiscard]] Next::Application::PreferencesStateReadResult read() const override
    {
        return Next::Application::PreferencesStateReadResult::success({});
    }
};

class EmptyPreferencesPersistPort final
    : public Next::Application::PreferencesSnapshotPersistPort
{
public:
    [[nodiscard]] Next::Application::PreferencesPersistResult persist(
        const Next::Application::UserPreferencesSnapshot&) const override
    {
        return Next::Application::PreferencesPersistResult::success();
    }
};

struct CaptureMemory final
{
    ProcessMemorySnapshot before;
    ProcessMemorySnapshot rendered;
    ProcessMemorySnapshot cleaned;
    bool previewHasVisibleSignature = false;
    bool footerHiddenWhileClean = false;
    bool footerHiddenWhileDirty = false;
    bool manualSaveButtonAbsent = false;
};

QString fromStdString(const std::string& value)
{
    return QString::fromUtf8(value.data(), static_cast<qsizetype>(value.size()));
}

std::string toStdString(const QString& value)
{
    const QByteArray bytes = value.toUtf8();
    return std::string(bytes.constData(), static_cast<std::size_t>(bytes.size()));
}

QString readText(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return {};
    }
    return QString::fromUtf8(file.readAll());
}

QJsonObject memoryJson(const ProcessMemorySnapshot& snapshot)
{
    return {
        {QStringLiteral("available"), snapshot.isAvailable},
        {QStringLiteral("platform"), snapshot.platform},
        {QStringLiteral("workingSetBytes"),
         static_cast<double>(snapshot.workingSetBytes)},
        {QStringLiteral("peakWorkingSetBytes"),
         static_cast<double>(snapshot.peakWorkingSetBytes)},
        {QStringLiteral("privateUsageBytes"),
         static_cast<double>(snapshot.privateUsageBytes)},
        {QStringLiteral("privateWorkingSetBytes"),
         static_cast<double>(snapshot.privateWorkingSetBytes)},
        {QStringLiteral("handleCount"), static_cast<double>(snapshot.handleCount)},
        {QStringLiteral("threadCount"), static_cast<double>(snapshot.threadCount)},
        {QStringLiteral("capturedAt"),
         snapshot.capturedAt.toString(Qt::ISODateWithMs)}
    };
}

QString resolvedRegisteredFontFamily(const QFont& font)
{
    const QString family = QFontInfo(font).family().trimmed();
    return !family.isEmpty()
            && QFontDatabase::families().contains(family, Qt::CaseInsensitive)
        ? family : QString();
}

bool hasVisibleContent(const QImage& image)
{
    if (image.isNull())
    {
        return false;
    }
    const QRgb background = image.pixel(0, 0);
    qsizetype contrastingPixels = 0;
    for (int y = 0; y < image.height(); ++y)
    {
        for (int x = 0; x < image.width(); ++x)
        {
            const QRgb pixel = image.pixel(x, y);
            const int difference = std::abs(qRed(pixel) - qRed(background))
                + std::abs(qGreen(pixel) - qGreen(background))
                + std::abs(qBlue(pixel) - qBlue(background));
            if (difference >= 48)
            {
                ++contrastingPixels;
            }
        }
    }
    return contrastingPixels >= 128;
}

bool hasVisibleSignaturePreview(QLabel* preview)
{
    if (!preview || preview->pixmap().isNull())
    {
        return false;
    }
    const QImage rendered = preview->pixmap().toImage()
        .convertToFormat(QImage::Format_ARGB32);
    qsizetype signaturePixels = 0;
    for (int y = 0; y < rendered.height(); ++y)
    {
        for (int x = 0; x < rendered.width(); ++x)
        {
            const QRgb pixel = rendered.pixel(x, y);
            if (qAlpha(pixel) > 32 && qGray(pixel) < 240)
            {
                ++signaturePixels;
            }
        }
    }
    return signaturePixels >= 128;
}

Next::Application::PersonalDetailsSaveRequest captureDetails()
{
    using namespace Next::Application;
    const QByteArray signature = TypedSignature::renderForEmbedding(
        QStringLiteral("Alex Morgan"),
        TypedSignatureFont::DancingScript
        );
    return {
        .name = "Alex Morgan",
        .campus = CurrentCampusPreferenceValue("Bundang"),
        .zoomLoginId = "alex.morgan.zoom",
        .zoomPassword = "capture-secret",
        .zoomNotAvailable = false,
        .signatureImage = Next::Domain::PersonalSignatureImageSaveBytes(
            std::string(signature.constData(),
                        static_cast<std::size_t>(signature.size()))),
        .signatureMode = PersonalSignatureMode::Image,
        .typedSignatureText = "Alex Morgan",
        .typedSignatureFont = PersonalSignatureFontChoice::DancingScript
    };
}

bool seedWorkspace(const QString& path, QString* error)
{
    WorkspaceStore store;
    const auto opened = store.open(path);
    if (!opened)
    {
        if (error)
        {
            *error = opened.error().diagnostic;
        }
        return false;
    }
    Next::Platform::WorkspaceStorePersonalDetailsPort port(store);
    const auto saved = port.save(captureDetails());
    if (!saved)
    {
        if (error)
        {
            *error = QString::fromUtf8(saved.error().message.data(),
                                       static_cast<qsizetype>(saved.error().message.size()));
        }
        return false;
    }
    store.close();
    return true;
}

bool captureLegacy(
    const QString& databasePath,
    const QString& mode,
    const QString& output,
    PlatformProcessMemorySnapshotProvider& memoryProvider,
    CaptureMemory* memory,
    QString* error
    )
{
    if (!memory)
    {
        return false;
    }
    memory->before = memoryProvider.snapshot();
    bool captured = false;
    {
        ApplicationServices services;
        const RepositoryStatus opened = services.openExistingDatabase(databasePath);
        if (!opened)
        {
            if (error)
            {
                *error = opened.error().diagnostic;
            }
            return false;
        }

        MyWorkspacePage page(&services);
        page.setDatabaseOpen(true);
        page.setSaveMode(SaveMode::Manual);
        page.openTab(WorkspaceTab::Details);
        if (mode == QStringLiteral("type"))
        {
            auto* const typeMode = page.findChild<QPushButton*>(
                QStringLiteral("signatureTypeModeButton"));
            if (!typeMode)
            {
                if (error)
                {
                    *error = QStringLiteral("Legacy typed signature control is missing.");
                }
                return false;
            }
            typeMode->click();
        }

        page.resize(Viewport);
        page.show();
        QApplication::processEvents();
        if (QWidget* const focused = QApplication::focusWidget())
        {
            focused->clearFocus();
        }
        QApplication::processEvents();
        memory->previewHasVisibleSignature = hasVisibleSignaturePreview(
            page.findChild<QLabel*>(QStringLiteral("signatureImagePreview")));
        if (!memory->previewHasVisibleSignature)
        {
            if (error)
            {
                *error = QStringLiteral(
                    "The legacy signature preview is blank in the requested mode.");
            }
            return false;
        }
        memory->rendered = memoryProvider.snapshot();
        const QImage image = page.grab().toImage();
        captured = image.size() == Viewport && hasVisibleContent(image)
            && image.save(output, "PNG");
    }
    QApplication::processEvents();
    memory->cleaned = memoryProvider.snapshot();
    if (!captured && error)
    {
        *error = QStringLiteral("Could not save the legacy My Details capture.");
    }
    return captured;
}

bool captureNext(
    Next::Resources::ResourceLoader& loader,
    Next::Application::PreferencesModel& preferences,
    const QString& databasePath,
    const QString& mode,
    const QString& output,
    PlatformProcessMemorySnapshotProvider& memoryProvider,
    CaptureMemory* memory,
    QString* error
    )
{
    if (!memory)
    {
        return false;
    }
    memory->before = memoryProvider.snapshot();
    WorkspaceStore store;
    if (const auto opened = store.openExisting(databasePath); !opened)
    {
        if (error)
        {
            *error = opened.error().diagnostic;
        }
        return false;
    }
    Next::Platform::WorkspaceStorePersonalDetailsPort port(store);
    const Next::Application::PersonalDetailsReadQuery read(port);
    const Next::Application::WorkspacePersonalDetailsSaveUseCase save(port);
    bool captured = false;
    {
        Next::Ui::PageHost host(loader, preferences);
        auto registration = host.registerPage({
            .id = *Next::Ui::PageId::fromString(QStringLiteral("my_workspace")),
            .label = QStringLiteral("My Workspace"),
            .factory = [&read, &save, &loader, &store](
                const Next::Ui::PageContext& context
                ) -> Next::Ui::PageOperationResult<std::unique_ptr<Next::Ui::Page>> {
                Next::Ui::MyWorkspacePageActions actions;
                actions.saveMode = Next::Application::SaveMode::Manual;
                actions.readDetails = [&read] { return read.execute(); };
                actions.saveDetails = [&save](
                    const Next::Application::PersonalDetailsSaveRequest& request
                    ) { return save.execute(request); };
                actions.workspaceIdentity = [&store] {
                    return store.isOpen() ? QStringLiteral("capture-profile") : QString{};
                };
                actions.loadCampuses = [&loader](const Next::Ui::PageContext& pageContext) {
                    std::vector<Next::Application::MyInfoCampusMetadata> campuses;
                    for (const auto& descriptor : loader.catalog().records())
                    {
                        const QString path = descriptor.packageRelativePath();
                        if (descriptor.expectedType() != Next::Resources::ResourceType::Json
                            || !path.startsWith(QStringLiteral("assets/campuses/"))
                            || path.endsWith(QLatin1Char('/'))
                            || path.indexOf(QLatin1Char('/'),
                                             QStringLiteral("assets/campuses/").size()) >= 0)
                        {
                            continue;
                        }
                        auto request = Next::Resources::ResourceRequest::create(
                            descriptor.id(), pageContext.pageScope());
                        if (!request)
                        {
                            continue;
                        }
                        auto json = loader.loadJson(*request);
                        if (!json)
                        {
                            continue;
                        }
                        const QJsonObject object = json->get().object();
                        const QString id = object.value(QStringLiteral("id")).toString();
                        const QString display = object.value(QStringLiteral("campus_name"))
                            .toString().trimmed();
                        const auto typedId = Next::Domain::CampusId::fromString(
                            id.toUtf8().toStdString());
                        if (typedId && !display.isEmpty())
                        {
                            campuses.push_back({*typedId, display.toUtf8().toStdString()});
                        }
                    }
                    std::stable_sort(campuses.begin(), campuses.end(), [](const auto& left,
                                                                           const auto& right) {
                        return QString::compare(
                            fromStdString(left.displayName),
                            fromStdString(right.displayName),
                            Qt::CaseInsensitive) < 0;
                    });
                    return campuses;
                };
                return std::unique_ptr<Next::Ui::Page>(
                    std::make_unique<Next::Ui::MyWorkspacePage>(
                        context, std::move(actions)));
            }
        });
        if (!registration
            || !host.activatePage(QStringLiteral("my_workspace")))
        {
            if (error)
            {
                *error = QStringLiteral("Next My Workspace page did not activate.");
            }
            return false;
        }
        auto* const page = dynamic_cast<Next::Ui::MyWorkspacePage*>(
            host.pageInstance(QStringLiteral("my_workspace")));
        if (!page)
        {
            return false;
        }
        host.resize(Viewport);
        host.show();
        QApplication::processEvents();
        auto* const workspaceTabBar = page->findChild<QTabBar*>(
            QStringLiteral("nextMyWorkspaceTabBar"));
        if (!workspaceTabBar)
        {
            if (error)
            {
                *error = QStringLiteral("The Next My Details tab is missing.");
            }
            return false;
        }
        workspaceTabBar->setCurrentIndex(0);
        QApplication::processEvents();
        auto* const footer = page->findChild<QWidget*>(
            QStringLiteral("nextMyWorkspaceStatusFooter"));
        auto* const name = page->findChild<QLineEdit*>(
            QStringLiteral("nextMyWorkspaceName"));
        const auto* const saveButton = page->findChild<QPushButton*>(
            QStringLiteral("nextMyWorkspaceSaveDetails"));
        if (!footer || !name || saveButton)
        {
            if (error)
            {
                *error = QStringLiteral(
                    "The Next My Details page has a persistent save footer or button.");
            }
            return false;
        }
        memory->manualSaveButtonAbsent = true;
        memory->footerHiddenWhileClean = !footer->isVisible();
        if (!memory->footerHiddenWhileClean)
        {
            if (error)
            {
                *error = QStringLiteral(
                    "The Next My Details footer is visible in the clean state.");
            }
            return false;
        }

        const QString originalName = name->text();
        name->setText(originalName + QStringLiteral(" draft"));
        name->setText(originalName);
        if (mode == QStringLiteral("type"))
        {
            auto* const typeMode = page->findChild<QPushButton*>(
                QStringLiteral("nextMyWorkspaceSignatureTypeMode"));
            if (!typeMode)
            {
                return false;
            }
            typeMode->click();
        }
        QApplication::processEvents();
        memory->footerHiddenWhileDirty = page->hasUnsavedChanges()
            && !footer->isVisible();
        if (!memory->footerHiddenWhileDirty)
        {
            if (error)
            {
                *error = QStringLiteral(
                    "The Next My Details footer is visible in the dirty state.");
            }
            return false;
        }
        if (QWidget* const focused = QApplication::focusWidget())
        {
            focused->clearFocus();
        }
        QApplication::processEvents();
        memory->previewHasVisibleSignature = hasVisibleSignaturePreview(
            page->findChild<QLabel*>(
                QStringLiteral("nextMyWorkspaceSignaturePreview")));
        if (!memory->previewHasVisibleSignature)
        {
            if (error)
            {
                *error = QStringLiteral(
                    "The Next signature preview is blank in the requested mode.");
            }
            return false;
        }
        memory->rendered = memoryProvider.snapshot();
        const QImage image = page->grab().toImage();
        captured = image.size() == Viewport && hasVisibleContent(image)
            && image.save(output, "PNG");
    }
    store.close();
    QApplication::processEvents();
    memory->cleaned = memoryProvider.snapshot();
    if (!captured && error)
    {
        *error = QStringLiteral("Could not save the Next My Details capture.");
    }
    return captured;
}

} // namespace

namespace
{
struct LocaleThemePair final
{
    QString locale;
    QString theme;
};

const std::array<LocaleThemePair, 4>& localeThemePairs()
{
    static const std::array<LocaleThemePair, 4> pairs{{
        {QStringLiteral("en_US"), QStringLiteral("light")},
        {QStringLiteral("en_US"), QStringLiteral("dark")},
        {QStringLiteral("ko_KR"), QStringLiteral("light")},
        {QStringLiteral("ko_KR"), QStringLiteral("dark")}
    }};
    return pairs;
}

QString pairName(const LocaleThemePair& pair)
{
    return pair.locale + QLatin1Char('-') + pair.theme;
}

QString captureFileName(
    const QString& variant,
    const LocaleThemePair& pair,
    const QString& mode
    )
{
    return QStringLiteral("%1_%2-%3_%4.png")
        .arg(variant, pair.locale, pair.theme, mode);
}

QStringList expectedPairFileNames(const LocaleThemePair& pair)
{
    QStringList names;
    for (const QString& mode : {QStringLiteral("image"), QStringLiteral("type")})
    {
        for (const QString& variant : {
                 QStringLiteral("legacy"), QStringLiteral("next")})
        {
            names.append(captureFileName(variant, pair, mode));
        }
    }
    return names;
}

bool isSupportedPair(const LocaleThemePair& pair)
{
    return std::any_of(localeThemePairs().cbegin(), localeThemePairs().cend(),
                       [&pair](const LocaleThemePair& supported) {
                           return supported.locale == pair.locale
                               && supported.theme == pair.theme;
                       });
}

bool writeJsonAtomically(const QString& path, const QJsonObject& object)
{
    QSaveFile file(path);
    const QByteArray bytes = QJsonDocument(object).toJson(QJsonDocument::Indented);
    return file.open(QIODevice::WriteOnly)
        && file.write(bytes) == bytes.size()
        && file.commit();
}

bool readJsonObject(const QString& path, QJsonObject* object, QString* error)
{
    QFile file(path);
    if (!object || !file.open(QIODevice::ReadOnly))
    {
        if (error)
        {
            *error = QStringLiteral("Could not read pair manifest: %1").arg(path);
        }
        return false;
    }
    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject())
    {
        if (error)
        {
            *error = QStringLiteral("Invalid pair manifest %1: %2")
                .arg(path, parseError.errorString());
        }
        return false;
    }
    *object = document.object();
    return true;
}

bool registerSignaturePreviewFonts(
    const QString& resourceRoot,
    QJsonArray* fonts,
    QString* error
    )
{
    if (!fonts)
    {
        return false;
    }
    for (const QString& font : {
             QStringLiteral("DancingScript-wght.ttf"),
             QStringLiteral("GreatVibes-Regular.ttf"),
             QStringLiteral("Caveat-wght.ttf"),
             QStringLiteral("JustAnotherHand-Regular.ttf")
         })
    {
        const QString path = QDir(resourceRoot).filePath(
            QStringLiteral("assets/fonts/") + font);
        if (!QFile::exists(path))
        {
            if (error)
            {
                *error = QStringLiteral("Missing signature preview font: %1").arg(path);
            }
            return false;
        }
        const int fontId = QFontDatabase::addApplicationFont(path);
        if (fontId < 0)
        {
            if (error)
            {
                *error = QStringLiteral("Could not register signature preview font: %1")
                    .arg(path);
            }
            return false;
        }
        const QStringList families = QFontDatabase::applicationFontFamilies(fontId);
        if (families.isEmpty())
        {
            if (error)
            {
                *error = QStringLiteral("Registered signature font has no family: %1")
                    .arg(path);
            }
            return false;
        }
        fonts->append(QJsonObject{
            {QStringLiteral("file"), font},
            {QStringLiteral("family"), families.first()}
        });
    }
    return true;
}

int runPairWorker(
    int argc,
    char* argv[],
    const QString& locale,
    const QString& theme,
    const QString& requestedOutputDirectory
    )
{
    const LocaleThemePair pair{locale, theme};
    if (!isSupportedPair(pair))
    {
        qCritical("Invalid internal locale/theme pair");
        return 2;
    }

    QApplication application(argc, argv);
    QApplication::setStyle(QStringLiteral("Fusion"));
    QDir::setCurrent(QStringLiteral(CLASSMNGR_SOURCE_DIR));
    const QString outputDirectory = QFileInfo(requestedOutputDirectory).absoluteFilePath();
    if (!QDir().mkpath(outputDirectory))
    {
        qCritical().noquote() << "Could not create pair staging directory:" << outputDirectory;
        return 2;
    }

    const QString resourceRoot = QString::fromUtf8(CLASSMNGR_NEXT_TEST_RESOURCE_ROOT);
    auto catalog = Next::Resources::ResourceCatalog::load(
        QString::fromUtf8(CLASSMNGR_NEXT_TEST_RESOURCE_CATALOG), resourceRoot);
    if (!catalog)
    {
        qCritical().noquote() << catalog.error().message;
        return 1;
    }
    Next::Resources::ResourceLoader loader(std::move(*catalog));
    EmptyPreferencesReadPort preferencesRead;
    EmptyPreferencesPersistPort preferencesPersist;
    Next::Application::PreferencesModel preferences(
        preferencesRead, preferencesPersist);

    QJsonArray signatureFonts;
    QString error;
    if (!registerSignaturePreviewFonts(resourceRoot, &signatureFonts, &error))
    {
        qCritical().noquote() << error;
        return 1;
    }

    QTemporaryDir temporaryDirectory;
    if (!temporaryDirectory.isValid())
    {
        qCritical("Could not create temporary profile directory");
        return 1;
    }
    const QString databasePath = temporaryDirectory.filePath(
        QStringLiteral("my-details-signature.tps"));
    if (!seedWorkspace(databasePath, &error))
    {
        qCritical().noquote() << error;
        return 1;
    }

    QLocale::setDefault(locale == QStringLiteral("ko_KR")
        ? QLocale(QLocale::Korean, QLocale::SouthKorea)
        : QLocale(QLocale::English, QLocale::UnitedStates));
    FontManager::applyGlobalFont(application, locale);
    const QString expectedFontFamily = locale == QStringLiteral("ko_KR")
        ? QStringLiteral("Pretendard") : QStringLiteral("Inter");
    const QString resolvedApplicationFontFamily =
        resolvedRegisteredFontFamily(application.font());
    if (resolvedApplicationFontFamily.isEmpty()
        || !resolvedApplicationFontFamily.contains(
            expectedFontFamily, Qt::CaseInsensitive))
    {
        qCritical().noquote() << "Capture font did not resolve to"
                              << expectedFontFamily << ":"
                              << resolvedApplicationFontFamily;
        return 1;
    }
    const bool supportsHangul =
        QFontMetrics(application.font()).inFont(QChar(0xD55C));
    if (locale == QStringLiteral("ko_KR") && !supportsHangul)
    {
        qCritical("Korean capture font does not support the Hangul sample glyph.");
        return 1;
    }
    const QJsonObject captureFontFamily{
        {QStringLiteral("locale"), locale},
        {QStringLiteral("configuredFamily"), application.font().family()},
        {QStringLiteral("resolvedFamily"), resolvedApplicationFontFamily},
        {QStringLiteral("supportsHangul"), supportsHangul}
    };

    const QString stylesheet = readText(QDir(resourceRoot).filePath(
        QStringLiteral("assets/styles/%1.qss").arg(theme)));
    if (stylesheet.isEmpty())
    {
        qCritical().noquote() << "Missing theme stylesheet for" << theme;
        return 1;
    }
    application.setStyleSheet(stylesheet);
    QTranslator translator;
    bool installed = false;
    if (locale == QStringLiteral("ko_KR"))
    {
        const QString translationDirectory = QFileInfo(
            QString::fromUtf8(CLASSMNGR_NEXT_TEST_RESOURCE_CATALOG)
            ).absolutePath() + QStringLiteral("/assets/translations");
        if (!translator.load(QDir(translationDirectory).filePath(
                QStringLiteral("ClassMngr_ko_KR.qm")))
            || !application.installTranslator(&translator))
        {
            qCritical("Could not install Korean translation");
            return 1;
        }
        installed = true;
    }

    PlatformProcessMemorySnapshotProvider memoryProvider;
    QJsonArray captures;
    for (const QString& mode : {QStringLiteral("image"), QStringLiteral("type")})
    {
        for (const QString& variant : {
                 QStringLiteral("legacy"), QStringLiteral("next")})
        {
            const QString fileName = captureFileName(variant, pair, mode);
            const QString path = QDir(outputDirectory).filePath(fileName);
            CaptureMemory memory;
            const bool saved = variant == QStringLiteral("legacy")
                ? captureLegacy(databasePath, mode, path, memoryProvider,
                                &memory, &error)
                : captureNext(loader, preferences, databasePath, mode, path,
                              memoryProvider, &memory, &error);
            if (!saved)
            {
                qCritical().noquote() << error << "(" << path << ")";
                return 1;
            }
            captures.append(QJsonObject{
                {QStringLiteral("variant"), variant},
                {QStringLiteral("locale"), locale},
                {QStringLiteral("theme"), theme},
                {QStringLiteral("signatureMode"), mode},
                {QStringLiteral("file"), fileName},
                {QStringLiteral("width"), Viewport.width()},
                {QStringLiteral("height"), Viewport.height()},
                {QStringLiteral("applicationFontFamily"),
                 application.font().family()},
                {QStringLiteral("resolvedApplicationFontFamily"),
                 resolvedApplicationFontFamily},
                {QStringLiteral("supportsHangul"), supportsHangul},
                {QStringLiteral("previewHasVisibleSignature"),
                 memory.previewHasVisibleSignature},
                {QStringLiteral("footerHiddenWhileClean"),
                 memory.footerHiddenWhileClean},
                {QStringLiteral("footerHiddenWhileDirty"),
                 memory.footerHiddenWhileDirty},
                {QStringLiteral("manualSaveButtonAbsent"),
                 memory.manualSaveButtonAbsent},
                {QStringLiteral("memory"), QJsonObject{
                     {QStringLiteral("before"), memoryJson(memory.before)},
                     {QStringLiteral("rendered"), memoryJson(memory.rendered)},
                     {QStringLiteral("afterCleanup"), memoryJson(memory.cleaned)}}}
            });
        }
    }
    if (installed)
    {
        application.removeTranslator(&translator);
    }

    const QJsonObject pairManifest{
        {QStringLiteral("locale"), locale},
        {QStringLiteral("theme"), theme},
        {QStringLiteral("applicationFontFamily"), captureFontFamily},
        {QStringLiteral("signaturePreviewFonts"), signatureFonts},
        {QStringLiteral("captures"), captures}
    };
    if (!writeJsonAtomically(
            QDir(outputDirectory).filePath(QStringLiteral("pair-manifest.json")),
            pairManifest))
    {
        qCritical("Could not write pair capture manifest");
        return 1;
    }
    qInfo().noquote() << "Captured pair" << pairName(pair) << "in" << outputDirectory;
    return 0;
}

bool jsonArrayMatches(const QJsonArray& left, const QJsonArray& right)
{
    return QJsonDocument(left).toJson(QJsonDocument::Compact)
        == QJsonDocument(right).toJson(QJsonDocument::Compact);
}

bool validatePairArtifact(
    const LocaleThemePair& pair,
    const QString& pairDirectory,
    QJsonArray* signatureFonts,
    QJsonArray* captures,
    QJsonObject* captureFontFamily,
    QString* error
    )
{
    const QString pairManifestPath = QDir(pairDirectory).filePath(
        QStringLiteral("pair-manifest.json"));
    QJsonObject result;
    if (!readJsonObject(pairManifestPath, &result, error))
    {
        return false;
    }
    if (result.value(QStringLiteral("locale")).toString() != pair.locale
        || result.value(QStringLiteral("theme")).toString() != pair.theme)
    {
        if (error)
        {
            *error = QStringLiteral("Worker manifest pair does not match %1")
                .arg(pairName(pair));
        }
        return false;
    }

    const QJsonObject fontFamily = result.value(
        QStringLiteral("applicationFontFamily")).toObject();
    const QString expectedFamily = pair.locale == QStringLiteral("ko_KR")
        ? QStringLiteral("Pretendard") : QStringLiteral("Inter");
    const QString configuredFamily = fontFamily.value(
        QStringLiteral("configuredFamily")).toString();
    const QString resolvedFamily = fontFamily.value(
        QStringLiteral("resolvedFamily")).toString();
    if (fontFamily.value(QStringLiteral("locale")).toString() != pair.locale
        || configuredFamily.isEmpty()
        || resolvedFamily.isEmpty()
        || !resolvedFamily.contains(expectedFamily, Qt::CaseInsensitive)
        || !fontFamily.value(QStringLiteral("supportsHangul")).isBool()
        || (pair.locale == QStringLiteral("ko_KR")
            && !fontFamily.value(QStringLiteral("supportsHangul")).toBool()))
    {
        if (error)
        {
            *error = QStringLiteral("Invalid font metadata for %1")
                .arg(pairName(pair));
        }
        return false;
    }

    const QJsonArray fonts = result.value(
        QStringLiteral("signaturePreviewFonts")).toArray();
    if (fonts.size() != 4)
    {
        if (error)
        {
            *error = QStringLiteral("Invalid signature font metadata for %1")
                .arg(pairName(pair));
        }
        return false;
    }
    for (const QJsonValue& fontValue : fonts)
    {
        const QJsonObject font = fontValue.toObject();
        if (font.value(QStringLiteral("file")).toString().isEmpty()
            || font.value(QStringLiteral("family")).toString().isEmpty())
        {
            if (error)
            {
                *error = QStringLiteral("Incomplete signature font metadata for %1")
                    .arg(pairName(pair));
            }
            return false;
        }
    }
    if (!signatureFonts)
    {
        return false;
    }
    if (signatureFonts->isEmpty())
    {
        *signatureFonts = fonts;
    }
    else if (!jsonArrayMatches(*signatureFonts, fonts))
    {
        if (error)
        {
            *error = QStringLiteral("Signature font metadata differs for %1")
                .arg(pairName(pair));
        }
        return false;
    }

    const QJsonArray pairCaptures = result.value(QStringLiteral("captures")).toArray();
    const QStringList expectedFiles = expectedPairFileNames(pair);
    if (pairCaptures.size() != expectedFiles.size())
    {
        if (error)
        {
            *error = QStringLiteral("Expected four captures for %1")
                .arg(pairName(pair));
        }
        return false;
    }
    for (qsizetype index = 0; index < pairCaptures.size(); ++index)
    {
        const QJsonObject capture = pairCaptures.at(index).toObject();
        const QString fileName = capture.value(QStringLiteral("file")).toString();
        const QString expectedFile = expectedFiles.at(index);
        const QString expectedVariant = index % 2 == 0
            ? QStringLiteral("legacy") : QStringLiteral("next");
        const QString expectedMode = index < 2
            ? QStringLiteral("image") : QStringLiteral("type");
        const bool isNext = expectedVariant == QStringLiteral("next");
        const QJsonValue previewVisible = capture.value(
            QStringLiteral("previewHasVisibleSignature"));
        if (fileName != expectedFile
            || capture.value(QStringLiteral("variant")).toString() != expectedVariant
            || capture.value(QStringLiteral("signatureMode")).toString() != expectedMode
            || capture.value(QStringLiteral("locale")).toString() != pair.locale
            || capture.value(QStringLiteral("theme")).toString() != pair.theme
            || capture.value(QStringLiteral("width")).toInt() != Viewport.width()
            || capture.value(QStringLiteral("height")).toInt() != Viewport.height()
            || capture.value(QStringLiteral("applicationFontFamily")).toString()
                != configuredFamily
            || capture.value(QStringLiteral("resolvedApplicationFontFamily")).toString()
                != resolvedFamily
            || capture.value(QStringLiteral("supportsHangul")).toBool()
                != fontFamily.value(QStringLiteral("supportsHangul")).toBool()
            || !previewVisible.isBool() || !previewVisible.toBool()
            || capture.value(QStringLiteral("footerHiddenWhileClean")).toBool() != isNext
            || capture.value(QStringLiteral("footerHiddenWhileDirty")).toBool() != isNext
            || capture.value(QStringLiteral("manualSaveButtonAbsent")).toBool() != isNext)
        {
            if (error)
            {
                *error = QStringLiteral("Invalid capture metadata for %1")
                    .arg(fileName.isEmpty() ? expectedFile : fileName);
            }
            return false;
        }

        const QJsonObject memory = capture.value(QStringLiteral("memory")).toObject();
        const QStringList metricKeys{
            QStringLiteral("available"), QStringLiteral("platform"),
            QStringLiteral("workingSetBytes"), QStringLiteral("peakWorkingSetBytes"),
            QStringLiteral("privateUsageBytes"), QStringLiteral("privateWorkingSetBytes"),
            QStringLiteral("handleCount"), QStringLiteral("threadCount"),
            QStringLiteral("capturedAt")
        };
        for (const QString& stage : {QStringLiteral("before"),
                                     QStringLiteral("rendered"),
                                     QStringLiteral("afterCleanup")})
        {
            const QJsonObject metrics = memory.value(stage).toObject();
            if (metrics.isEmpty())
            {
                if (error)
                {
                    *error = QStringLiteral("Missing %1 memory metrics for %2")
                        .arg(stage, expectedFile);
                }
                return false;
            }
            for (const QString& key : metricKeys)
            {
                if (!metrics.contains(key))
                {
                    if (error)
                    {
                        *error = QStringLiteral("Missing %1.%2 metric for %3")
                            .arg(stage, key, expectedFile);
                    }
                    return false;
                }
            }
        }
        const QImage image(QDir(pairDirectory).filePath(fileName));
        if (image.isNull() || image.size() != Viewport || !hasVisibleContent(image))
        {
            if (error)
            {
                *error = QStringLiteral("Invalid staged capture image: %1")
                    .arg(expectedFile);
            }
            return false;
        }
    }

    if (captures)
    {
        *captures = pairCaptures;
    }
    if (captureFontFamily)
    {
        *captureFontFamily = fontFamily;
    }
    return true;
}

bool copyFileAtomically(const QString& sourcePath, const QString& destinationPath)
{
    QFile source(sourcePath);
    if (!source.open(QIODevice::ReadOnly))
    {
        return false;
    }
    const QByteArray bytes = source.readAll();
    QSaveFile destination(destinationPath);
    return destination.open(QIODevice::WriteOnly)
        && destination.write(bytes) == bytes.size()
        && destination.commit();
}

bool writePairLog(
    const QString& path,
    const QString& pairLabel,
    const QByteArray& output,
    const QString& status
    )
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
    {
        return false;
    }
    const QByteArray header = QStringLiteral("Pair: %1\nStatus: %2\n\n")
        .arg(pairLabel, status).toUtf8();
    return file.write(header) == header.size()
        && file.write(output) == output.size();
}

int runCoordinator(const QString& requestedOutputDirectory)
{
    QDir::setCurrent(QStringLiteral(CLASSMNGR_SOURCE_DIR));
    const QString outputDirectory = QFileInfo(requestedOutputDirectory).absoluteFilePath();
    if (!QDir().mkpath(outputDirectory))
    {
        qCritical().noquote() << "Could not create capture output directory:" << outputDirectory;
        return 2;
    }

    QTemporaryDir stagingRoot(QDir(outputDirectory).filePath(
        QStringLiteral(".my-details-signature-capture-XXXXXX")));
    if (!stagingRoot.isValid())
    {
        qCritical("Could not create capture staging directory");
        return 1;
    }
    stagingRoot.setAutoRemove(false);
    const QString stagingPath = stagingRoot.path();

    QJsonArray captures;
    QJsonArray captureFontFamilies;
    QJsonArray signatureFonts;
    QStringList allExpectedFiles;
    for (const LocaleThemePair& pair : localeThemePairs())
    {
        const QString pairDirectory = QDir(stagingPath).filePath(pairName(pair));
        if (!QDir().mkpath(pairDirectory))
        {
            qCritical().noquote() << "Could not create pair staging directory:"
                                  << pairDirectory;
            return 1;
        }

        QProcess process;
        process.setProcessChannelMode(QProcess::MergedChannels);
        process.setProgram(QCoreApplication::applicationFilePath());
        process.setArguments({QStringLiteral("--capture-pair"), pair.locale,
                              pair.theme, pairDirectory});
        process.start();
        QString status;
        QByteArray workerOutput;
        bool processSucceeded = false;
        if (!process.waitForStarted())
        {
            status = QStringLiteral("could not start: %1").arg(process.errorString());
        }
        else if (!process.waitForFinished(-1))
        {
            status = QStringLiteral("did not finish: %1").arg(process.errorString());
            process.kill();
            process.waitForFinished();
            workerOutput = process.readAllStandardOutput();
        }
        else
        {
            workerOutput = process.readAllStandardOutput();
            processSucceeded = process.exitStatus() == QProcess::NormalExit
                && process.exitCode() == 0;
            status = process.exitStatus() == QProcess::NormalExit
                ? QStringLiteral("exit code %1").arg(process.exitCode())
                : QStringLiteral("terminated abnormally");
        }

        const QString logPath = QDir(pairDirectory).filePath(QStringLiteral("worker.log"));
        const bool logWritten = writePairLog(logPath, pairName(pair), workerOutput, status);
        const bool pairManifestExists = QFile::exists(QDir(pairDirectory).filePath(
            QStringLiteral("pair-manifest.json")));
        if (!processSucceeded || !logWritten || !pairManifestExists)
        {
            qCritical().noquote() << "Capture worker failed for" << pairName(pair)
                                  << "(" << status << "); staging and logs retained at"
                                  << stagingPath;
            return process.exitCode() > 0 ? process.exitCode() : 1;
        }

        QJsonArray pairCaptures;
        QJsonObject fontFamily;
        QString error;
        if (!validatePairArtifact(pair, pairDirectory, &signatureFonts,
                                  &pairCaptures, &fontFamily, &error))
        {
            qCritical().noquote() << "Capture worker output failed validation for"
                                  << pairName(pair) << ":" << error
                                  << "; staging and logs retained at" << stagingPath;
            return 1;
        }
        captureFontFamilies.append(fontFamily);
        for (const QJsonValue& capture : pairCaptures)
        {
            captures.append(capture);
        }
        allExpectedFiles += expectedPairFileNames(pair);
    }

    std::set<QString> uniqueExpectedFiles;
    for (const QString& fileName : allExpectedFiles)
    {
        uniqueExpectedFiles.insert(fileName);
    }
    if (allExpectedFiles.size() != 16 || uniqueExpectedFiles.size() != 16
        || captures.size() != 16 || captureFontFamilies.size() != 4)
    {
        qCritical().noquote() << "Capture matrix did not produce 16 unique validated images;"
                              << "staging retained at" << stagingPath;
        return 1;
    }

    for (const LocaleThemePair& pair : localeThemePairs())
    {
        const QString pairDirectory = QDir(stagingPath).filePath(pairName(pair));
        for (const QString& fileName : expectedPairFileNames(pair))
        {
            if (!copyFileAtomically(QDir(pairDirectory).filePath(fileName),
                                    QDir(outputDirectory).filePath(fileName)))
            {
                qCritical().noquote() << "Could not publish capture image" << fileName
                                      << "; staging retained at" << stagingPath;
                return 1;
            }
        }
    }

    for (const QString& fileName : allExpectedFiles)
    {
        const QImage image(QDir(outputDirectory).filePath(fileName));
        if (image.isNull() || image.size() != Viewport || !hasVisibleContent(image))
        {
            qCritical().noquote() << "Published capture image failed validation:" << fileName
                                  << "; staging retained at" << stagingPath;
            return 1;
        }
    }

    const QJsonObject manifest{
        {QStringLiteral("purpose"), QStringLiteral(
             "Matched legacy and Next My Details and Signature captures")},
        {QStringLiteral("viewport"), QJsonObject{
             {QStringLiteral("width"), Viewport.width()},
             {QStringLiteral("height"), Viewport.height()}}},
        {QStringLiteral("qtPlatform"), QStringLiteral("offscreen")},
        {QStringLiteral("style"), QStringLiteral("Fusion")},
        {QStringLiteral("applicationFontFamilies"), captureFontFamilies},
        {QStringLiteral("signaturePreviewFonts"), signatureFonts},
        {QStringLiteral("localeThemePairs"), QJsonArray{
             QJsonObject{{QStringLiteral("locale"), QStringLiteral("en_US")},
                         {QStringLiteral("theme"), QStringLiteral("light")}},
             QJsonObject{{QStringLiteral("locale"), QStringLiteral("en_US")},
                         {QStringLiteral("theme"), QStringLiteral("dark")}},
             QJsonObject{{QStringLiteral("locale"), QStringLiteral("ko_KR")},
                         {QStringLiteral("theme"), QStringLiteral("light")}},
             QJsonObject{{QStringLiteral("locale"), QStringLiteral("ko_KR")},
                         {QStringLiteral("theme"), QStringLiteral("dark")}}
         }},
        {QStringLiteral("workspace"), QJsonObject{
             {QStringLiteral("name"), QStringLiteral("Alex Morgan")},
             {QStringLiteral("campus"), QStringLiteral("Bundang")},
             {QStringLiteral("signatureModes"), QJsonArray{
                  QStringLiteral("image"), QStringLiteral("type")}}}},
        {QStringLiteral("memoryMetricLimit"), QStringLiteral(
             "Platform process snapshots measure the whole process and include Qt, legacy runtime, and loaded resources; they are comparative lifecycle observations, not a page-specific allocation budget.")},
        {QStringLiteral("captures"), captures}
    };
    if (!writeJsonAtomically(
            QDir(outputDirectory).filePath(QStringLiteral("manifest.json")), manifest))
    {
        qCritical().noquote() << "Could not publish complete capture manifest; staging retained at"
                              << stagingPath;
        return 1;
    }
    qInfo().noquote() << "Captured My Details and Signature surfaces in"
                      << outputDirectory;
    QDir(stagingPath).removeRecursively();
    return 0;
}
} // namespace

int main(int argc, char* argv[])
{
    if (argc >= 2 && QString::fromLocal8Bit(argv[1]) == QStringLiteral("--capture-pair"))
    {
        if (argc != 5)
        {
            qCritical("Invalid internal capture worker arguments");
            return 2;
        }
        const QString locale = QString::fromLocal8Bit(argv[2]);
        const QString theme = QString::fromLocal8Bit(argv[3]);
        const QString outputDirectory = QString::fromLocal8Bit(argv[4]);
        return runPairWorker(argc, argv, locale, theme, outputDirectory);
    }
    if (argc != 2)
    {
        qCritical("Usage: ClassMngrMyDetailsSignatureVisualCapture OUTPUT_DIR");
        return 2;
    }
    const QString outputDirectory = QString::fromLocal8Bit(argv[1]);
    QCoreApplication application(argc, argv);
    return runCoordinator(outputDirectory);
}
