#include "app/services/feature_services.h"
#include "core/application_services.h"
#include "core/process_memory_snapshot.h"
#include "data/database/workspace_store.h"
#include "features/my_info/ui/my_workspace_page.h"
#include "features/calendar/ui/calendar_page.h"
#include "features/schedule/ui/schedule_page.h"
#include "next/platform/workspace_store_my_workspace_schedule_read_port.h"
#include "next/platform/workspace_store_calendar_actions.h"
#include "next/platform/workspace_store_personal_details_port.h"
#include "next/resources/resource_catalog.h"
#include "next/resources/resource_loader.h"
#include "next/ui/font_size_presenter.h"
#include "next/ui/my_workspace_page.h"
#include "next/ui/page_host.h"
#include "font_family_availability_test_support.h"
#include "preferences_test_ports.h"
#include "ui/shared/pages/page_header.h"
#include "ui/shared/widgets/navigation_tab_widget.h"

#include <QApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFrame>
#include <QFont>
#include <QFontMetrics>
#include <QFontInfo>
#include <QImage>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLayout>
#include <QLocale>
#include <QListWidget>
#include <QListWidgetItem>
#include <QPushButton>
#include <QPalette>
#include <QQuickWidget>
#include <QScrollArea>
#include <QScrollBar>
#include <QSizePolicy>
#include <QStyle>
#include <QSqlQuery>
#include <QSqlError>
#include <QStackedWidget>
#include <QStyleOptionHeader>
#include <QTabBar>
#include <QTableView>
#include <QTemporaryDir>
#include <QTranslator>
#include <QVBoxLayout>

#include <memory>
#include <array>
#include <optional>
#include <string>
#include <utility>
#include <functional>
#include <vector>

using namespace ClassMngr;
using namespace ClassMngr::Next;

namespace
{

constexpr QSize Viewport{1024, 768};
constexpr QSize C77ScheduleViewport{1024, 720};
constexpr int C77LeftShellMarginWidth = 8;
constexpr int C77SidebarWidth = 254;
constexpr int C77SplitterGutterWidth = 7;
constexpr int C77TopShellStripHeight = 32;
constexpr QSize C77PageHostViewport{
    C77ScheduleViewport.width() - C77LeftShellMarginWidth - C77SidebarWidth
        - C77SplitterGutterWidth,
    C77ScheduleViewport.height() - C77TopShellStripHeight};

int widgetCount(const QWidget* root)
{
    return root ? root->findChildren<QWidget*>().size() + 1 : 0;
}

QJsonObject geometryJson(const QWidget* widget, const QWidget* origin)
{
    if (!widget || !origin)
    {
        return {};
    }
    const QPoint topLeft = widget->mapTo(origin, QPoint{});
    return {
        {QStringLiteral("x"), topLeft.x()},
        {QStringLiteral("y"), topLeft.y()},
        {QStringLiteral("width"), widget->width()},
        {QStringLiteral("height"), widget->height()}
    };
}

QJsonObject sizeJson(const QSize& size)
{
    return {
        {QStringLiteral("width"), size.width()},
        {QStringLiteral("height"), size.height()}
    };
}

QJsonObject marginsJson(const QMargins& margins)
{
    return {
        {QStringLiteral("left"), margins.left()},
        {QStringLiteral("top"), margins.top()},
        {QStringLiteral("right"), margins.right()},
        {QStringLiteral("bottom"), margins.bottom()}
    };
}

void configureC77ShellViewport(
    QWidget& outerViewport,
    QWidget& pageHost,
    const QString& theme
    )
{
    outerViewport.setObjectName(QStringLiteral("c77ConstrainedShellViewport"));
    auto* const outerLayout = new QVBoxLayout(&outerViewport);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->setSpacing(0);

    const bool dark = theme == QStringLiteral("dark");
    const QColor shellColor(dark
        ? QStringLiteral("#202326") : QStringLiteral("#f5f4f1"));
    const QColor gutterColor(dark
        ? QStringLiteral("#4b5056") : QStringLiteral("#cbc9c2"));
    const auto fill = [](QWidget* widget, const QColor& color)
    {
        QPalette palette = widget->palette();
        palette.setColor(QPalette::Window, color);
        widget->setPalette(palette);
        widget->setAutoFillBackground(true);
    };
    fill(&outerViewport, shellColor);

    auto* const topShellStrip = new QFrame(&outerViewport);
    topShellStrip->setObjectName(QStringLiteral("c77TopShellStrip"));
    topShellStrip->setFixedHeight(C77TopShellStripHeight);
    fill(topShellStrip, shellColor);
    outerLayout->addWidget(topShellStrip);

    auto* const body = new QWidget(&outerViewport);
    fill(body, shellColor);
    auto* const bodyLayout = new QHBoxLayout(body);
    bodyLayout->setContentsMargins(0, 0, 0, 0);
    bodyLayout->setSpacing(0);

    auto* const leftShellMargin = new QFrame(body);
    leftShellMargin->setObjectName(QStringLiteral("c77LeftShellMargin"));
    leftShellMargin->setFixedWidth(C77LeftShellMarginWidth);
    fill(leftShellMargin, shellColor);
    bodyLayout->addWidget(leftShellMargin);

    auto* const sidebarReservation = new QFrame(body);
    sidebarReservation->setObjectName(QStringLiteral("c77SidebarReservation"));
    sidebarReservation->setFixedWidth(C77SidebarWidth);
    fill(sidebarReservation, shellColor);
    bodyLayout->addWidget(sidebarReservation);

    auto* const splitterGutter = new QFrame(body);
    splitterGutter->setObjectName(QStringLiteral("c77SplitterGutter"));
    splitterGutter->setFixedWidth(C77SplitterGutterWidth);
    fill(splitterGutter, gutterColor);
    bodyLayout->addWidget(splitterGutter);

    pageHost.setParent(body);
    bodyLayout->addWidget(&pageHost);
    outerLayout->addWidget(body, 1);
    outerViewport.resize(C77ScheduleViewport);
}

QJsonObject c77ShellGeometry(
    const QWidget& outerViewport,
    const QWidget& pageHost,
    const QWidget* scheduleCard,
    const QWidget* scheduleTable
    )
{
    const auto* const leftShellMargin = outerViewport.findChild<QFrame*>(
        QStringLiteral("c77LeftShellMargin"));
    const auto* const sidebarReservation = outerViewport.findChild<QFrame*>(
        QStringLiteral("c77SidebarReservation"));
    const auto* const splitterGutter = outerViewport.findChild<QFrame*>(
        QStringLiteral("c77SplitterGutter"));
    return {
        {QStringLiteral("outerViewport"), sizeJson(C77ScheduleViewport)},
        {QStringLiteral("leftShellMarginWidth"), C77LeftShellMarginWidth},
        {QStringLiteral("sidebarReservationWidth"), C77SidebarWidth},
        {QStringLiteral("splitterGutterWidth"), C77SplitterGutterWidth},
        {QStringLiteral("topShellStripHeight"), C77TopShellStripHeight},
        {QStringLiteral("pageHostSize"), sizeJson(C77PageHostViewport)},
        {QStringLiteral("leftShellMarginBounds"),
            geometryJson(leftShellMargin, &outerViewport)},
        {QStringLiteral("sidebarReservationBounds"),
            geometryJson(sidebarReservation, &outerViewport)},
        {QStringLiteral("splitterGutterBounds"),
            geometryJson(splitterGutter, &outerViewport)},
        {QStringLiteral("pageHostBounds"), geometryJson(&pageHost, &outerViewport)},
        {QStringLiteral("scheduleCardBounds"),
            geometryJson(scheduleCard, &outerViewport)},
        {QStringLiteral("scheduleTableBounds"),
            geometryJson(scheduleTable, &outerViewport)},
        {QStringLiteral("layoutBasis"), QStringLiteral(
            "C56 en_US/ko_KR light/dark 1024x720 screenshots: the 8 px left shell margin is followed by a 254 px sidebar at x=8..261, a 7 px splitter/gutter at x=262..268, and the page at x=269. The capture reserves these widths and a 32 px top strip; it does not render the production navigation controls.")}
    };
}

QString sizePolicyName(const QSizePolicy::Policy policy)
{
    switch (policy)
    {
    case QSizePolicy::Fixed: return QStringLiteral("Fixed");
    case QSizePolicy::Minimum: return QStringLiteral("Minimum");
    case QSizePolicy::Maximum: return QStringLiteral("Maximum");
    case QSizePolicy::Preferred: return QStringLiteral("Preferred");
    case QSizePolicy::Expanding: return QStringLiteral("Expanding");
    case QSizePolicy::MinimumExpanding:
        return QStringLiteral("MinimumExpanding");
    case QSizePolicy::Ignored: return QStringLiteral("Ignored");
    }
    return QStringLiteral("Unknown");
}

QJsonObject widgetLayoutDiagnostic(
    const QWidget* widget,
    const QWidget* origin
    )
{
    if (!widget)
    {
        return {};
    }

    const QLayout* const layout = widget->layout();
    const QSizePolicy policy = widget->sizePolicy();
    QJsonObject result{
        {QStringLiteral("class"), QString::fromLatin1(widget->metaObject()->className())},
        {QStringLiteral("objectName"), widget->objectName()},
        {QStringLiteral("rect"), geometryJson(widget, origin)},
        {QStringLiteral("sizeHint"), sizeJson(widget->sizeHint())},
        {QStringLiteral("minimumWidth"), widget->minimumWidth()},
        {QStringLiteral("maximumWidth"), widget->maximumWidth()},
        {QStringLiteral("contentsMargins"), marginsJson(widget->contentsMargins())},
        {QStringLiteral("horizontalSizePolicy"),
            sizePolicyName(policy.horizontalPolicy())}
    };
    if (const auto* const frame = qobject_cast<const QFrame*>(widget))
    {
        result.insert(QStringLiteral("frameWidth"), frame->frameWidth());
    }
    if (layout)
    {
        result.insert(QStringLiteral("layout"), QJsonObject{
            {QStringLiteral("class"),
                QString::fromLatin1(layout->metaObject()->className())},
            {QStringLiteral("contentsMargins"),
                marginsJson(layout->contentsMargins())},
            {QStringLiteral("spacing"), layout->spacing()},
            {QStringLiteral("sizeConstraint"),
                static_cast<int>(layout->sizeConstraint())}
        });
    }
    return result;
}

QJsonArray widgetParentChainDiagnostic(
    const QWidget* leaf,
    const QWidget* origin
    )
{
    QJsonArray chain;
    for (const QWidget* current = leaf; current; current = current->parentWidget())
    {
        chain.append(widgetLayoutDiagnostic(current, origin));
        if (current == origin)
        {
            break;
        }
    }
    return chain;
}

QJsonObject scrollAreaDiagnostic(
    const QScrollArea* scrollArea,
    const QWidget* origin
    )
{
    if (!scrollArea)
    {
        return {};
    }
    return {
        {QStringLiteral("scrollArea"),
            widgetLayoutDiagnostic(scrollArea, origin)},
        {QStringLiteral("internalViewport"),
            widgetLayoutDiagnostic(scrollArea->viewport(), origin)},
        {QStringLiteral("scrollWidget"),
            widgetLayoutDiagnostic(scrollArea->widget(), origin)}
    };
}

void writeDiagnosticJson(
    const QString& referenceImagePath,
    const QString& filename,
    const QJsonObject& diagnostic
    )
{
    QFile file(QDir(QFileInfo(referenceImagePath).absolutePath()).filePath(filename));
    if (file.open(QIODevice::WriteOnly | QIODevice::Truncate))
    {
        file.write(QJsonDocument(diagnostic).toJson(QJsonDocument::Indented));
    }
}

QJsonObject packageResourceEvidence(
    const Resources::ResourceLoader& loader,
    const QString& resourceId,
    QString* error
    )
{
    const auto id = Resources::ResourceId::fromString(resourceId);
    if (!id)
    {
        *error = QStringLiteral("Invalid packaged resource ID: %1")
            .arg(resourceId);
        return {};
    }
    const Resources::ResourceDescriptor* const descriptor =
        loader.catalog().find(*id);
    if (!descriptor)
    {
        *error = QStringLiteral("Packaged resource is absent from catalog: %1")
            .arg(resourceId);
        return {};
    }
    if (descriptor->location() != Resources::ResourceLocation::PackageFile)
    {
        *error = QStringLiteral("Expected package-file resource: %1")
            .arg(resourceId);
        return {};
    }
    const QString packagePath = QDir(loader.catalog().resourceRoot()).filePath(
        descriptor->packageRelativePath());
    QFile file(packagePath);
    if (!file.open(QIODevice::ReadOnly))
    {
        *error = QStringLiteral("Could not read packaged resource: %1")
            .arg(packagePath);
        return {};
    }
    const QByteArray contents = file.readAll();
    if (contents.isEmpty())
    {
        *error = QStringLiteral("Packaged resource is empty: %1")
            .arg(packagePath);
        return {};
    }
    const QByteArray actualSha256 = QCryptographicHash::hash(
        contents, QCryptographicHash::Sha256).toHex();
    if ((descriptor->expectedBytes()
            && contents.size() != *descriptor->expectedBytes())
        || (descriptor->expectedSha256()
            && actualSha256 != descriptor->expectedSha256()->toHex()))
    {
        *error = QStringLiteral("Packaged resource differs from catalog: %1")
            .arg(resourceId);
        return {};
    }
    return {
        {QStringLiteral("resourceId"), resourceId},
        {QStringLiteral("packageRelativePath"),
            descriptor->packageRelativePath()},
        {QStringLiteral("packageFile"), QFileInfo(packagePath).canonicalFilePath()},
        {QStringLiteral("bytes"), contents.size()},
        {QStringLiteral("sha256"), QString::fromLatin1(actualSha256)},
        {QStringLiteral("catalogExpectedBytes"),
            descriptor->expectedBytes().has_value()
                ? QJsonValue(*descriptor->expectedBytes()) : QJsonValue{}},
        {QStringLiteral("catalogExpectedSha256"),
            descriptor->expectedSha256().has_value()
                ? QJsonValue(QString::fromLatin1(
                    descriptor->expectedSha256()->toHex())) : QJsonValue{}}
    };
}

bool applyCaptureStylesheet(
    QApplication& application,
    Resources::ResourceLoader& loader,
    const Resources::ResourceScope& startupScope,
    const QString& theme,
    std::optional<Resources::ScopedResource<QString>>* activeStylesheet,
    QJsonObject* evidence,
    QString* error
    )
{
    const QString resourceIdText = QStringLiteral(
        "resource:assets/styles/%1.qss").arg(theme);
    const auto resourceId = Resources::ResourceId::fromString(resourceIdText);
    if (!resourceId)
    {
        *error = QStringLiteral("Invalid stylesheet resource ID: %1")
            .arg(resourceIdText);
        return false;
    }
    const auto request = Resources::ResourceRequest::create(
        *resourceId, startupScope);
    if (!request)
    {
        *error = request.error().message;
        return false;
    }
    auto stylesheet = loader.loadStylesheet(*request);
    if (!stylesheet)
    {
        *error = stylesheet.error().message;
        return false;
    }
    if (stylesheet->get().trimmed().isEmpty())
    {
        *error = QStringLiteral("Loaded stylesheet is empty: %1")
            .arg(resourceIdText);
        return false;
    }
    QJsonObject resourceEvidence = packageResourceEvidence(
        loader, resourceIdText, error);
    if (resourceEvidence.isEmpty())
    {
        return false;
    }

    const QString previousStylesheet = application.styleSheet();
    application.setStyleSheet(stylesheet->get());
    if (application.styleSheet() != stylesheet->get())
    {
        application.setStyleSheet(previousStylesheet);
        *error = QStringLiteral(
            "QApplication did not retain the ResourceLoader stylesheet.");
        return false;
    }
    // Keep the loaded resource alive while Qt is using the installed QSS.
    activeStylesheet->emplace(std::move(*stylesheet));
    resourceEvidence.insert(QStringLiteral("loadResult"),
        QStringLiteral("success"));
    resourceEvidence.insert(QStringLiteral("loadedThrough"),
        QStringLiteral("ResourceLoader::loadStylesheet"));
    resourceEvidence.insert(QStringLiteral("appliedScope"),
        QStringLiteral("QApplication::styleSheet"));
    resourceEvidence.insert(QStringLiteral("applicationStyleSheetMatches"), true);
    resourceEvidence.insert(QStringLiteral("loadedTextSha256"),
        QString::fromLatin1(QCryptographicHash::hash(
            activeStylesheet->value().get().toUtf8(),
            QCryptographicHash::Sha256).toHex()));
    *evidence = std::move(resourceEvidence);
    return true;
}

struct CaptureFontResources final
{
    std::vector<Resources::ScopedResource<Resources::RegisteredFont>> interFonts;
    std::optional<Resources::ScopedResource<Resources::RegisteredFont>>
        pretendardFont;
    QString interFamily;
    QString pretendardFamily;
    QJsonArray evidence;
};

bool loadCaptureFonts(
    Resources::ResourceLoader& loader,
    const Resources::ResourceScope& startupScope,
    CaptureFontResources* fonts,
    QString* error
    )
{
    const std::array<QString, 6> interResources{
        QStringLiteral("resource:assets/fonts/Inter-Regular.ttf"),
        QStringLiteral("resource:assets/fonts/Inter-Medium.ttf"),
        QStringLiteral("resource:assets/fonts/Inter-SemiBold.ttf"),
        QStringLiteral("resource:assets/fonts/Inter-Bold.ttf"),
        QStringLiteral("resource:assets/fonts/Inter-BoldItalic.ttf"),
        QStringLiteral("resource:assets/fonts/Inter-Black.ttf")
    };
    for (const QString& resourceId : interResources)
    {
        const auto id = Resources::ResourceId::fromString(resourceId);
        if (!id)
        {
            *error = QStringLiteral("Invalid Inter font resource ID: %1")
                .arg(resourceId);
            return false;
        }
        const auto request = Resources::ResourceRequest::create(*id, startupScope);
        if (!request)
        {
            *error = request.error().message;
            return false;
        }
        auto registration = loader.loadFileBackedFont(*request);
        if (!registration)
        {
            *error = QStringLiteral("Could not register %1: %2")
                .arg(resourceId, registration.error().message);
            return false;
        }
        const QStringList families = registration->get().familyNames();
        if (families.isEmpty())
        {
            *error = QStringLiteral("Registered font has no family: %1")
                .arg(resourceId);
            return false;
        }
        QJsonObject evidence = packageResourceEvidence(loader, resourceId, error);
        if (evidence.isEmpty())
        {
            return false;
        }
        QJsonArray familyNames;
        for (const QString& family : families)
        {
            familyNames.append(family);
        }
        evidence.insert(QStringLiteral("loadResult"), QStringLiteral("success"));
        evidence.insert(QStringLiteral("loadMethod"),
            QStringLiteral("ResourceLoader::loadFileBackedFont"));
        evidence.insert(QStringLiteral("registeredFamilies"), familyNames);
        evidence.insert(QStringLiteral("registeredSourceFile"),
            registration->get().sourceFilePath());
        fonts->evidence.append(evidence);
        if (fonts->interFamily.isEmpty())
        {
            fonts->interFamily = families.front();
        }
        fonts->interFonts.emplace_back(std::move(*registration));
    }

    const QString pretendardIdText = QStringLiteral(
        "resource:assets/fonts/PretendardVariable.ttf");
    const auto pretendardId = Resources::ResourceId::fromString(pretendardIdText);
    if (!pretendardId)
    {
        *error = QStringLiteral("Invalid Pretendard font resource ID.");
        return false;
    }
    const auto pretendardRequest = Resources::ResourceRequest::create(
        *pretendardId, startupScope);
    if (!pretendardRequest)
    {
        *error = pretendardRequest.error().message;
        return false;
    }
    auto pretendard = loader.loadFont(*pretendardRequest);
    if (!pretendard)
    {
        *error = QStringLiteral("Could not register %1: %2")
            .arg(pretendardIdText, pretendard.error().message);
        return false;
    }
    const QStringList pretendardFamilies = pretendard->get().familyNames();
    if (pretendardFamilies.isEmpty())
    {
        *error = QStringLiteral("Registered Pretendard has no family name.");
        return false;
    }
    QJsonObject pretendardEvidence = packageResourceEvidence(
        loader, pretendardIdText, error);
    if (pretendardEvidence.isEmpty())
    {
        return false;
    }
    QJsonArray pretendardFamilyNames;
    for (const QString& family : pretendardFamilies)
    {
        pretendardFamilyNames.append(family);
    }
    pretendardEvidence.insert(QStringLiteral("loadResult"),
        QStringLiteral("success"));
    pretendardEvidence.insert(QStringLiteral("loadMethod"),
        QStringLiteral("ResourceLoader::loadFont"));
    pretendardEvidence.insert(QStringLiteral("registeredFamilies"),
        pretendardFamilyNames);
    fonts->pretendardFamily = pretendardFamilies.front();
    fonts->evidence.append(pretendardEvidence);
    fonts->pretendardFont.emplace(std::move(*pretendard));
    return true;
}

QRect widgetRectIn(const QWidget* widget, const QWidget* origin)
{
    if (!widget || !origin)
    {
        return {};
    }
    return QRect(widget->mapTo(origin, QPoint{}), widget->size());
}

QJsonObject rectJson(const QRect& rect)
{
    return {
        {QStringLiteral("x"), rect.x()},
        {QStringLiteral("y"), rect.y()},
        {QStringLiteral("width"), rect.width()},
        {QStringLiteral("height"), rect.height()}
    };
}

void writeCaptureFailureJson(
    const QString& outputImagePath,
    const QString& failureName,
    const QJsonObject& details
    )
{
    QFile file(QDir(QFileInfo(outputImagePath).absolutePath()).filePath(failureName));
    if (file.open(QIODevice::WriteOnly | QIODevice::Truncate))
    {
        file.write(QJsonDocument(details).toJson(QJsonDocument::Indented));
    }
}

QJsonArray legacyTabLabels(const NavigationTabWidget* tabs)
{
    QJsonArray result;
    if (tabs)
    {
        for (int index = 0; index < tabs->count(); ++index)
        {
            result.append(tabs->tabText(index));
        }
    }
    return result;
}

QJsonArray nextTabLabels(const QTabBar* tabs)
{
    QJsonArray result;
    if (tabs)
    {
        for (int index = 0; index < tabs->count(); ++index)
        {
            result.append(tabs->tabText(index));
        }
    }
    return result;
}

QJsonObject legacyWorkspaceShellLabels(const MyWorkspacePage& page)
{
    PageHeader* header = nullptr;
    for (PageHeader* candidate : page.findChildren<PageHeader*>())
    {
        if (candidate->parentWidget()
            && candidate->parentWidget()->parentWidget() == &page)
        {
            header = candidate;
            break;
        }
    }
    const auto* tabs = page.findChild<NavigationTabWidget*>(
        QStringLiteral("myWorkspaceTabs"));
    return {
        {QStringLiteral("title"), header ? header->title() : QString{}},
        {QStringLiteral("subtitle"), header ? header->subtitle() : QString{}},
        {QStringLiteral("tabs"), legacyTabLabels(tabs)}
    };
}

QJsonObject nextWorkspaceShellLabels(const Ui::MyWorkspacePage& page)
{
    const auto* title = page.findChild<QLabel*>(
        QStringLiteral("pageTitle"), Qt::FindDirectChildrenOnly);
    const auto* subtitle = page.findChild<QLabel*>(
        QStringLiteral("pageSubtitle"), Qt::FindDirectChildrenOnly);
    const auto* tabs = page.findChild<QTabBar*>(
        QStringLiteral("nextMyWorkspaceTabBar"));
    return {
        {QStringLiteral("title"), title ? title->text() : QString{}},
        {QStringLiteral("subtitle"), subtitle ? subtitle->text() : QString{}},
        {QStringLiteral("tabs"), nextTabLabels(tabs)}
    };
}

struct LowerUpcomingEventEvidence final
{
    QRect bounds;
    QString text;
};

QJsonObject scrollAreaJson(const QScrollArea* scrollArea, const QWidget* origin)
{
    if (!scrollArea || !scrollArea->verticalScrollBar())
    {
        return {};
    }
    const QScrollBar* bar = scrollArea->verticalScrollBar();
    return {
        {QStringLiteral("minimum"), bar->minimum()},
        {QStringLiteral("maximum"), bar->maximum()},
        {QStringLiteral("value"), bar->value()},
        {QStringLiteral("pageStep"), bar->pageStep()},
        {QStringLiteral("viewportBounds"), geometryJson(scrollArea->viewport(), origin)},
        {QStringLiteral("contentSize"), QJsonArray{
             scrollArea->widget() ? scrollArea->widget()->width() : 0,
             scrollArea->widget() ? scrollArea->widget()->height() : 0}}
    };
}

bool saveCapture(
    QWidget& page,
    const QString& path,
    QJsonObject* state,
    QString* error,
    const QSize& viewport = Viewport);
bool saveCurrentCapture(
    QWidget& page,
    const QString& path,
    QJsonObject* state,
    QString* error,
    const QSize& viewport = Viewport);

bool captureLowerUpcoming(
    QWidget& captureRoot,
    QScrollArea* scrollArea,
    QWidget* upcomingHeading,
    const std::function<LowerUpcomingEventEvidence()>& readRepresentativeEvent,
    const QString& outputPath,
    QJsonObject* state,
    QString* error
    )
{
    if (!scrollArea || !scrollArea->verticalScrollBar() || !upcomingHeading)
    {
        *error = QStringLiteral("The embedded Calendar Upcoming scroll surface is unavailable.");
        writeCaptureFailureJson(outputPath,
            QStringLiteral("lower-upcoming-failure.json"), QJsonObject{
                {QStringLiteral("error"), *error},
                {QStringLiteral("scrollAreaFound"), scrollArea != nullptr},
                {QStringLiteral("headingFound"), upcomingHeading != nullptr}
            });
        return false;
    }

    QScrollBar* const bar = scrollArea->verticalScrollBar();
    for (int attempt = 0; attempt < 6; ++attempt)
    {
        const int requestedMaximum = bar->maximum();
        bar->setValue(requestedMaximum);
        QApplication::processEvents();
        QApplication::processEvents();
        if (bar->maximum() == requestedMaximum
            && bar->value() == bar->maximum())
        {
            break;
        }
    }

    // The lower section heading can be partly clipped at the exact bottom of
    // the content. Align it back into the viewport by only the amount it is
    // clipped, keeping this a near-bottom capture while making the full heading
    // readable.
    int headingScrollAdjustment = 0;
    for (int attempt = 0; attempt < 3; ++attempt)
    {
        const QRect viewportBounds = widgetRectIn(scrollArea->viewport(), &captureRoot);
        const QRect headingBounds = widgetRectIn(upcomingHeading, &captureRoot);
        if (viewportBounds.contains(headingBounds))
        {
            break;
        }
        if (headingBounds.top() < viewportBounds.top())
        {
            const int adjustment = headingBounds.top() - viewportBounds.top();
            headingScrollAdjustment += adjustment;
            bar->setValue(bar->value() + adjustment);
        }
        else if (headingBounds.bottom() > viewportBounds.bottom())
        {
            const int adjustment = headingBounds.bottom() - viewportBounds.bottom();
            headingScrollAdjustment += adjustment;
            bar->setValue(bar->value() + adjustment);
        }
        QApplication::processEvents();
        QApplication::processEvents();
    }

    const QRect viewportBounds = widgetRectIn(scrollArea->viewport(), &captureRoot);
    const QRect headingBounds = widgetRectIn(upcomingHeading, &captureRoot);
    const LowerUpcomingEventEvidence event = readRepresentativeEvent
        ? readRepresentativeEvent()
        : LowerUpcomingEventEvidence{};
    const QRect currentEventBounds = event.bounds;
    const bool headingInFrame = viewportBounds.contains(headingBounds)
        && upcomingHeading->isVisibleTo(&captureRoot);
    const bool eventInFrame = !currentEventBounds.isEmpty()
        && !event.text.trimmed().isEmpty()
        && viewportBounds.intersects(currentEventBounds);
    if (bar->maximum() <= bar->minimum()
        || !headingInFrame || !eventInFrame)
    {
        *error = QStringLiteral(
            "The lower Upcoming capture is not in the embedded Calendar viewport. "
            "scroll=%1 heading=%2 event=%3")
            .arg(QString::fromUtf8(QJsonDocument(scrollAreaJson(scrollArea, &captureRoot))
                .toJson(QJsonDocument::Compact)))
            .arg(QString::fromUtf8(QJsonDocument(geometryJson(upcomingHeading, &captureRoot))
                .toJson(QJsonDocument::Compact)))
            .arg(QString::fromUtf8(QJsonDocument(rectJson(currentEventBounds))
                .toJson(QJsonDocument::Compact)));
        writeCaptureFailureJson(outputPath,
            QStringLiteral("lower-upcoming-failure.json"), QJsonObject{
                {QStringLiteral("error"), *error},
                {QStringLiteral("scroll"), scrollAreaJson(scrollArea, &captureRoot)},
                {QStringLiteral("viewportBounds"), rectJson(viewportBounds)},
                {QStringLiteral("headingBounds"), rectJson(headingBounds)},
                {QStringLiteral("headingText"), qobject_cast<QLabel*>(upcomingHeading)
                    ? qobject_cast<QLabel*>(upcomingHeading)->text() : QString{}},
                {QStringLiteral("headingVisibleToRoot"),
                    upcomingHeading->isVisibleTo(&captureRoot)},
                {QStringLiteral("eventBounds"), rectJson(currentEventBounds)},
                {QStringLiteral("eventText"), event.text},
                {QStringLiteral("headingInFrame"), headingInFrame},
                  {QStringLiteral("headingScrollAdjustment"), headingScrollAdjustment},
                {QStringLiteral("eventInFrame"), eventInFrame}
            });
        return false;
    }

    QJsonObject lowerCapture;
    if (!saveCurrentCapture(captureRoot, outputPath, &lowerCapture, error))
    {
        return false;
    }
    state->insert(QStringLiteral("lowerUpcomingCapture"), lowerCapture);
    state->insert(QStringLiteral("lowerUpcomingScroll"),
        scrollAreaJson(scrollArea, &captureRoot));
    state->insert(QStringLiteral("lowerUpcomingHeadingText"),
        qobject_cast<QLabel*>(upcomingHeading)
            ? qobject_cast<QLabel*>(upcomingHeading)->text()
            : QString{});
    state->insert(QStringLiteral("lowerUpcomingHeadingBounds"),
        geometryJson(upcomingHeading, &captureRoot));
    state->insert(QStringLiteral("lowerUpcomingRepresentativeEventBounds"),
        rectJson(currentEventBounds));
    state->insert(QStringLiteral("lowerUpcomingRepresentativeEventText"),
        event.text);
    state->insert(QStringLiteral("lowerUpcomingHeadingInFrame"), headingInFrame);
    state->insert(QStringLiteral("lowerUpcomingRepresentativeEventInFrame"), eventInFrame);
    state->insert(QStringLiteral("lowerUpcomingHeadingScrollAdjustment"),
        headingScrollAdjustment);
    return true;
}

bool geometryMatches(
    const QJsonObject& geometry,
    const int x,
    const int y,
    const int width,
    const int height
    )
{
    return geometry.value(QStringLiteral("x")).toInt(-1) == x
        && geometry.value(QStringLiteral("y")).toInt(-1) == y
        && geometry.value(QStringLiteral("width")).toInt(-1) == width
        && geometry.value(QStringLiteral("height")).toInt(-1) == height;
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
        {QStringLiteral("capturedAt"),
         snapshot.capturedAt.toString(Qt::ISODateWithMs)}
    };
}

bool executeSql(WorkspaceStore& store, const QString& sql)
{
    QSqlQuery query(store.database());
    return query.exec(sql);
}

bool createWorkspaceFixture(
    const QString& path,
    QString* error,
    const int classCount = 6
    )
{
    WorkspaceStore store;
    const RepositoryStatus opened = store.open(path);
    if (!opened)
    {
        *error = QStringLiteral("Could not create the visual-capture workspace.");
        return false;
    }
    QFile personalFixture(QStringLiteral(CLASSMNGR_SOURCE_DIR)
        + QStringLiteral("/tests/fixtures/workspaces/initial_setup_personal_details.sql"));
    if (!personalFixture.open(QIODevice::ReadOnly)
        || !executeSql(store, QString::fromUtf8(personalFixture.readAll())))
    {
        *error = QStringLiteral("Could not seed personal details for capture.");
        return false;
    }

    const QStringList days{
        QStringLiteral("Monday"), QStringLiteral("Tuesday"),
        QStringLiteral("Wednesday"), QStringLiteral("Thursday"),
        QStringLiteral("Friday"), QStringLiteral("Saturday")
    };
    for (int index = 0; index < classCount; ++index)
    {
        QSqlQuery teacher(store.database());
        teacher.prepare(QStringLiteral(R"(
            INSERT INTO teachers (
                id, teacher_kr, teacher_en, preferred_name, room_number
            ) VALUES (?, ?, ?, ?, ?)
        )"));
        const int id = index + 1;
        teacher.addBindValue(id);
        teacher.addBindValue(QStringLiteral("선생님 %1").arg(id));
        teacher.addBindValue(QStringLiteral("Teacher %1").arg(id));
        teacher.addBindValue(QStringLiteral("Teacher %1").arg(id));
        teacher.addBindValue(QStringLiteral("Room %1").arg(100 + id));
        if (!teacher.exec())
        {
            *error = teacher.lastError().text();
            return false;
        }

        QSqlQuery classroom(store.database());
        classroom.prepare(QStringLiteral("INSERT INTO classes (id, name) VALUES (?, ?)"));
        classroom.addBindValue(101 + index);
        classroom.addBindValue(QStringLiteral("Level %1").arg(index + 1));
        if (!classroom.exec())
        {
            *error = classroom.lastError().text();
            return false;
        }

        QSqlQuery information(store.database());
        information.prepare(QStringLiteral(R"(
            INSERT INTO class_info (
                class_id, teacher_id, class_grade, class_level
            ) VALUES (?, ?, 'Grade 4', ?)
        )"));
        information.addBindValue(101 + index);
        information.addBindValue(id);
        information.addBindValue(QStringLiteral("Level %1").arg(index + 1));
        if (!information.exec())
        {
            *error = information.lastError().text();
            return false;
        }

        QSqlQuery time(store.database());
        time.prepare(QStringLiteral(R"(
            INSERT INTO class_times (class_id, day, start_time, end_time)
            VALUES (?, ?, ?, ?)
        )"));
        time.addBindValue(101 + index);
        time.addBindValue(days.at(index % days.size()));
        const int startHour = 9 + (index % 8);
        time.addBindValue(QStringLiteral("%1:00").arg(startHour, 2, 10, QLatin1Char('0')));
        time.addBindValue(QStringLiteral("%1:00").arg(startHour + 1, 2, 10, QLatin1Char('0')));
        if (!time.exec())
        {
            *error = time.lastError().text();
            return false;
        }
    }

    const QDate today = QDate::currentDate();
    for (int index = 0; index < 12; ++index)
    {
        const QString date = today.addDays(index).toString(Qt::ISODate);
        QSqlQuery event(store.database());
        event.prepare(QStringLiteral(R"(
            INSERT INTO calendar_events (
                title, event_type, time_status, all_day, start_date, start_time,
                end_date, end_time
            ) VALUES (?, 'Meeting', 'Timed', 0, ?, '09:00', ?, '10:00')
        )"));
        event.addBindValue(QStringLiteral("Workspace Event %1").arg(index + 1));
        event.addBindValue(date);
        event.addBindValue(date);
        if (!event.exec())
        {
            *error = event.lastError().text();
            return false;
        }
    }
    return true;
}

bool saveCapture(
    QWidget& page,
    const QString& path,
    QJsonObject* state,
    QString* error,
    const QSize& viewport)
{
    page.resize(viewport);
    page.show();
    QApplication::processEvents();
    if (QWidget* const focused = QApplication::focusWidget())
    {
        focused->clearFocus();
    }
    QApplication::processEvents();
    return saveCurrentCapture(page, path, state, error, viewport);
}

bool saveCurrentCapture(
    QWidget& page,
    const QString& path,
    QJsonObject* state,
    QString* error,
    const QSize& viewport)
{
    const QImage image = page.grab().toImage();
    const bool saved = image.size() == viewport && image.save(path, "PNG");
    if (!saved)
    {
        *error = QStringLiteral(
            "Could not save a %1x%2 workspace capture at %3 (grabbed %4x%5, null=%6).")
            .arg(viewport.width())
            .arg(viewport.height())
            .arg(path)
            .arg(image.width())
            .arg(image.height())
            .arg(image.isNull());
        return false;
    }
    QFile captureFile(path);
    if (!captureFile.open(QIODevice::ReadOnly))
    {
        *error = QStringLiteral("Could not read the saved workspace capture.");
        return false;
    }
    const QByteArray sha256 = QCryptographicHash::hash(
        captureFile.readAll(), QCryptographicHash::Sha256).toHex();
    *state = {
        {QStringLiteral("image"), QFileInfo(path).fileName()},
        {QStringLiteral("sha256"), QString::fromLatin1(sha256)},
        {QStringLiteral("width"), image.width()},
        {QStringLiteral("height"), image.height()},
        {QStringLiteral("viewport"),
            QStringLiteral("%1x%2").arg(viewport.width()).arg(viewport.height())},
        {QStringLiteral("widgetCount"), widgetCount(&page)}
    };
    return true;
}

QJsonObject scheduleHeaderFitEvidence(const QTableView* const table, bool* fits)
{
    if (!table || !table->model() || !table->horizontalHeader())
    {
        *fits = false;
        return {{QStringLiteral("error"),
            QStringLiteral("Schedule table or horizontal header is unavailable.")}};
    }

    const QHeaderView* const header = table->horizontalHeader();
    const QFontMetrics metrics(header->font());
    QJsonArray targets;
    bool allFit = table->horizontalScrollBar()->maximum() == 0;
    for (const int section : {2, 4})
    {
        const QString label = table->model()->headerData(
            section, Qt::Horizontal, Qt::DisplayRole).toString();
        const int x = header->sectionViewportPosition(section);
        const int sectionWidth = header->sectionSize(section);
        const int textWidth = metrics.horizontalAdvance(label);
        QStyleOptionHeader option;
        option.initFrom(header);
        option.orientation = Qt::Horizontal;
        option.section = section;
        option.text = label;
        option.textAlignment = header->defaultAlignment();
        option.rect = QRect(x, 0, sectionWidth, header->height());
        const QRect labelRect = header->style()->subElementRect(
            QStyle::SE_HeaderLabel, &option, header);
        const bool inViewport = x >= 0
            && x + sectionWidth <= header->viewport()->width();
        const bool textFits = labelRect.width() >= textWidth;
        const bool sectionFits = textFits && inViewport;
        allFit = allFit && sectionFits;
        targets.append(QJsonObject{
            {QStringLiteral("section"), section},
            {QStringLiteral("label"), label},
            {QStringLiteral("x"), x},
            {QStringLiteral("sectionWidth"), sectionWidth},
            {QStringLiteral("textWidth"), textWidth},
            {QStringLiteral("labelAreaBounds"), rectJson(labelRect)},
            {QStringLiteral("labelAreaWidth"), labelRect.width()},
            {QStringLiteral("withinHeaderViewport"), inViewport},
            {QStringLiteral("textFitsStyleLabelArea"), textFits},
            {QStringLiteral("fits"), sectionFits}
        });
    }
    *fits = allFit;
    return QJsonObject{
        {QStringLiteral("fitAssertion"), QStringLiteral(
            "For sections 2 and 4, font-metric text width must fit inside the active style's header-label rectangle, both sections must remain within the header viewport, and the table must have no horizontal scroll range.")},
        {QStringLiteral("horizontalScrollMaximum"),
            table->horizontalScrollBar()->maximum()},
        {QStringLiteral("headerViewportWidth"), header->viewport()->width()},
        {QStringLiteral("targets"), targets},
        {QStringLiteral("allFit"), allFit}
    };
}

bool captureLegacySchedule(
    const QString& databasePath,
    const QString& outputPath,
    QJsonObject* state,
    QString* error,
    const QSize& viewport = Viewport,
    const QString& theme = QStringLiteral("light"),
    const bool constrainToC56Shell = false
    )
{
    PlatformProcessMemorySnapshotProvider memoryProvider;
    const ProcessMemorySnapshot before = memoryProvider.snapshot();
    ApplicationServices services;
    const RepositoryStatus opened = services.openDatabase(databasePath);
    if (!opened)
    {
        *error = opened.error().diagnostic;
        return false;
    }
    QWidget c77ShellRoot;
    MyWorkspacePage page(&services);
    page.setDatabaseOpen(true);
    page.openTab(WorkspaceTab::Schedule);
    QWidget& captureRoot = constrainToC56Shell
        ? c77ShellRoot : page;
    if (constrainToC56Shell)
    {
        configureC77ShellViewport(c77ShellRoot, page, theme);
    }
    if (!saveCapture(captureRoot, outputPath, state, error, viewport))
    {
        return false;
    }
    if (constrainToC56Shell)
    {
        (*state).insert(QStringLiteral("c77ShellGeometry"),
            c77ShellGeometry(c77ShellRoot, page, nullptr, nullptr));
    }
    const ProcessMemorySnapshot active = memoryProvider.snapshot();
    const ScheduleWidgetRuntimeMetrics metrics = page.schedulePage()->runtimeMetrics();
    page.deactivate();
    QApplication::processEvents();
    const ProcessMemorySnapshot suspended = memoryProvider.snapshot();
    (*state).insert(QStringLiteral("route"), QStringLiteral("legacy_schedule"));
    (*state).insert(QStringLiteral("scheduleModelRowCount"), metrics.modelRowCount);
    (*state).insert(QStringLiteral("scheduleTableRowCount"), metrics.tableRowCount);
    (*state).insert(QStringLiteral("scheduleTableCellWidgetCount"),
        metrics.tableCellWidgetCount);
    (*state).insert(QStringLiteral("memoryProcessWide"), QJsonObject{
        {QStringLiteral("before"), memoryJson(before)},
        {QStringLiteral("active"), memoryJson(active)},
        {QStringLiteral("suspended"), memoryJson(suspended)}
    });
    return true;
}

bool captureLegacyCalendar(
    const QString& databasePath,
    const QString& outputPath,
    const QString& lowerOutputPath,
    QJsonObject* state,
    QString* error
    )
{
    PlatformProcessMemorySnapshotProvider memoryProvider;
    const ProcessMemorySnapshot before = memoryProvider.snapshot();
    ApplicationServices services;
    const RepositoryStatus opened = services.openDatabase(databasePath);
    if (!opened)
    {
        *error = opened.error().diagnostic;
        return false;
    }
    MyWorkspacePage page(&services);
    page.setDatabaseOpen(true);
    page.openTab(WorkspaceTab::Calendar);
    QApplication::processEvents();
    ::CalendarPage* const calendar = page.calendarPage();
    if (!calendar)
    {
        *error = QStringLiteral(
            "The Legacy My Workspace Calendar tab did not construct its page.");
        return false;
    }
    const ::CalendarPageRuntimeMetrics metrics = calendar->runtimeMetrics();
    if (metrics.calendarViewObjectCount < 1)
    {
        *error = QStringLiteral(
            "The Legacy embedded Calendar month grid was not constructed.");
        return false;
    }
    if (!saveCapture(page, outputPath, state, error))
    {
        return false;
    }
    const QJsonObject shellLabels = legacyWorkspaceShellLabels(page);
    if (shellLabels.value(QStringLiteral("title")).toString().isEmpty()
        || shellLabels.value(QStringLiteral("subtitle")).toString().isEmpty()
        || shellLabels.value(QStringLiteral("tabs")).toArray().size() != 3)
    {
        *error = QStringLiteral("The Legacy My Workspace shell labels were not found.");
        return false;
    }
    state->insert(QStringLiteral("workspaceShellLabels"), shellLabels);
    auto* const calendarViewport = calendar->findChild<QScrollArea*>();
    const auto* const calendarGrid = calendar->findChild<QQuickWidget*>();
    const auto* const calendarCard = calendarGrid
        ? calendarGrid->parentWidget()
        : nullptr;
    const QJsonObject parentDiagnostic{
        {QStringLiteral("route"), QStringLiteral("legacy_qml")},
        {QStringLiteral("outerWorkspacePage"),
            widgetLayoutDiagnostic(&page, &page)},
        {QStringLiteral("calendarPage"),
            widgetLayoutDiagnostic(calendar, &page)},
        {QStringLiteral("calendarScrollArea"),
            scrollAreaDiagnostic(calendarViewport, &page)},
        {QStringLiteral("calendarCard"),
            widgetLayoutDiagnostic(calendarCard, &page)},
        {QStringLiteral("calendarView"),
            widgetLayoutDiagnostic(calendarGrid, &page)},
        {QStringLiteral("calendarViewToWorkspaceParentChain"),
            widgetParentChainDiagnostic(calendarGrid, &page)}
    };
    (*state).insert(QStringLiteral("calendarViewportRect"),
        geometryJson(calendarViewport, &page));
    (*state).insert(QStringLiteral("calendarGridRect"),
        geometryJson(calendarGrid, &page));
    (*state).insert(QStringLiteral("calendarCardRect"),
        geometryJson(calendarCard, &page));
    const QJsonObject viewportRect = state->value(
        QStringLiteral("calendarViewportRect")).toObject();
    const QJsonObject gridRect = state->value(
        QStringLiteral("calendarGridRect")).toObject();
    const int viewportY = viewportRect.value(QStringLiteral("y")).toInt(-1);
    const int viewportHeight = viewportRect.value(
        QStringLiteral("height")).toInt(-1);
    const bool legacyGeometryIsStable =
        viewportRect.value(QStringLiteral("x")).toInt(-1) == 44
        && viewportRect.value(QStringLiteral("width")).toInt(-1) == 936
        && viewportY >= 0
        && viewportHeight > 0
        && viewportY + viewportHeight <= 768
        && gridRect.value(QStringLiteral("x")).toInt(-1) == 90
        && gridRect.value(QStringLiteral("width")).toInt(-1) == 834
        && gridRect.value(QStringLiteral("height")).toInt(-1) == 840
        && gridRect.value(QStringLiteral("y")).toInt(-1) == viewportY + 54;
    if (!legacyGeometryIsStable)
    {
        *error = QStringLiteral(
            "The Legacy embedded Calendar capture geometry changed: viewport=%1 grid=%2.")
            .arg(QString::fromUtf8(QJsonDocument(
                state->value(QStringLiteral("calendarViewportRect")).toObject())
                .toJson(QJsonDocument::Compact)))
            .arg(QString::fromUtf8(QJsonDocument(
                state->value(QStringLiteral("calendarGridRect")).toObject())
                .toJson(QJsonDocument::Compact)));
        writeCaptureFailureJson(outputPath,
            QStringLiteral("legacy-calendar-geometry-failure.json"), QJsonObject{
                {QStringLiteral("error"), *error},
                {QStringLiteral("viewportRect"), viewportRect},
                {QStringLiteral("gridRect"), gridRect},
                {QStringLiteral("parentChain"), parentDiagnostic},
                {QStringLiteral("expectedStableInsets"), QJsonObject{
                     {QStringLiteral("viewportX"), 44},
                     {QStringLiteral("viewportWidth"), 936},
                     {QStringLiteral("gridX"), 90},
                     {QStringLiteral("gridWidth"), 834},
                     {QStringLiteral("gridHeight"), 840}}}
            });
        return false;
    }

    auto* const upcomingHeading = calendar->findChild<QLabel*>(
        QStringLiteral("sectionTitle"));
    const auto eventRows = calendar->findChildren<QWidget*>(
        QStringLiteral("upcomingCalendarEventRow"));
    QWidget* const representativeEvent = eventRows.isEmpty()
        ? nullptr : eventRows.front();
    if (!captureLowerUpcoming(
            page,
            calendarViewport,
            upcomingHeading,
            [&page, representativeEvent]
            {
                QStringList labels;
                if (representativeEvent)
                {
                    for (const QLabel* label :
                         representativeEvent->findChildren<QLabel*>())
                    {
                        if (!label->text().trimmed().isEmpty())
                        {
                            labels.append(label->text());
                        }
                    }
                }
                return LowerUpcomingEventEvidence{
                    .bounds = widgetRectIn(representativeEvent, &page),
                    .text = labels.join(QStringLiteral(" | "))
                };
            },
            lowerOutputPath,
            state,
            error))
    {
        return false;
    }
    const ProcessMemorySnapshot active = memoryProvider.snapshot();
    page.deactivate();
    QApplication::processEvents();
    const ProcessMemorySnapshot suspended = memoryProvider.snapshot();
    (*state).insert(QStringLiteral("route"),
        QStringLiteral("legacy_my_workspace_calendar"));
    (*state).insert(QStringLiteral("calendarCacheEventCount"),
        metrics.cacheEventCount);
    (*state).insert(QStringLiteral("calendarViewObjectCount"),
        metrics.calendarViewObjectCount);
    (*state).insert(QStringLiteral("calendarCacheLoading"),
        metrics.cacheLoading);
    (*state).insert(QStringLiteral("memoryProcessWide"), QJsonObject{
        {QStringLiteral("before"), memoryJson(before)},
        {QStringLiteral("active"), memoryJson(active)},
        {QStringLiteral("suspended"), memoryJson(suspended)}
    });
    return true;
}

bool captureNextSurface(
    const QString& databasePath,
    Resources::ResourceLoader& loader,
    Application::PreferencesModel& preferences,
    const QString& locale,
    const int tabIndex,
    const QString& outputPath,
    const QString& lowerOutputPath,
    QJsonObject* state,
    QString* error,
    const QSize& viewport = Viewport,
    const bool requireScheduleHeaderFit = false,
    const bool constrainToC56Shell = false,
    const QString& theme = QStringLiteral("light")
    )
{
    WorkspaceStore store;
    const RepositoryStatus opened = store.openExisting(databasePath);
    if (!opened)
    {
        *error = opened.error().diagnostic;
        return false;
    }

    PlatformProcessMemorySnapshotProvider memoryProvider;
    const ProcessMemorySnapshot before = memoryProvider.snapshot();
    QWidget c77ShellRoot;
    Ui::PageHost host(loader, preferences);
    Ui::MyWorkspacePage* nextPage = nullptr;
    int detailsReadCount = 0;
    Ui::PageDescriptor workspace{
        .id = *Ui::PageId::fromString(QStringLiteral("my_workspace")),
        .label = QStringLiteral("My Workspace"),
        .iconResourceId = std::nullopt,
        .requiredPermissions = {},
        .factory = [
            &store,
            &nextPage,
            &detailsReadCount,
            databasePath](
            const Ui::PageContext& context)
            -> Ui::PageOperationResult<std::unique_ptr<Ui::Page>> {
            Ui::MyWorkspacePageActions actions;
            actions.workspaceIdentity = [] { return QStringLiteral("capture-workspace"); };
            actions.readDetails = [&store, &detailsReadCount] {
                ++detailsReadCount;
                return Platform::WorkspaceStorePersonalDetailsPort(store).read();
            };
            actions.readSchedule = [&store] {
                const Platform::WorkspaceStoreMyWorkspaceScheduleReadPort port(store);
                return Application::MyWorkspaceScheduleReadUseCase::execute(port);
            };
            actions.createCalendarActions = [databasePath](
                const Ui::PageContext&) {
                Ui::CalendarPageActions calendar;
                calendar.calendarViewFactory = Ui::createWidgetCalendarView;
                calendar.activeWorkspacePath = [databasePath] {
                    return databasePath;
                };
                calendar.readDisplayPreferences = [](const QString& path) {
                    return Platform::readCalendarEventDisplayPreferencesAtPath(path);
                };
                calendar.readCurrentCampus = [](const QString& path) {
                    return Platform::readCurrentCampusAtPath(path);
                };
                calendar.readCampusDirectory = [] {
                    return std::vector<Application::CalendarPageCampusMetadata>{};
                };
                return calendar;
            };
            auto page = std::make_unique<Ui::MyWorkspacePage>(context, std::move(actions));
            nextPage = page.get();
            return std::unique_ptr<Ui::Page>(std::move(page));
        }
    };
    Ui::PageDescriptor other{
        .id = *Ui::PageId::fromString(QStringLiteral("other")),
        .label = QStringLiteral("Other"),
        .factory = [](const Ui::PageContext& context)
            -> Ui::PageOperationResult<std::unique_ptr<Ui::Page>> {
            return std::unique_ptr<Ui::Page>(std::make_unique<Ui::Page>(context));
        }
    };
    if (!host.registerPage(std::move(workspace))
        || !host.registerPage(std::move(other))
        || !host.activatePage(QStringLiteral("my_workspace"))
        || !nextPage)
    {
        *error = QStringLiteral("The Next My Workspace page could not activate.");
        return false;
    }

    QWidget& captureRoot = constrainToC56Shell
        ? c77ShellRoot : host;
    if (constrainToC56Shell)
    {
        configureC77ShellViewport(c77ShellRoot, host, theme);
        c77ShellRoot.show();
    }
    else
    {
        host.resize(viewport);
        host.show();
    }
    QApplication::processEvents();
    auto* const tabs = nextPage->findChild<QTabBar*>(
        QStringLiteral("nextMyWorkspaceTabBar"));
    if (!tabs)
    {
        *error = QStringLiteral("The Next workspace tab selector was not found.");
        return false;
    }
    tabs->setCurrentIndex(tabIndex);
    QApplication::processEvents();
    if (!saveCapture(captureRoot, outputPath, state, error, viewport))
    {
        return false;
    }
    const QJsonObject shellLabels = nextWorkspaceShellLabels(*nextPage);
    if (shellLabels.value(QStringLiteral("title")).toString().isEmpty()
        || shellLabels.value(QStringLiteral("subtitle")).toString().isEmpty()
        || shellLabels.value(QStringLiteral("tabs")).toArray().size() != 3)
    {
        *error = QStringLiteral("The Next My Workspace shell labels were not found.");
        return false;
    }
    state->insert(QStringLiteral("workspaceShellLabels"), shellLabels);

    const ProcessMemorySnapshot active = memoryProvider.snapshot();
    const auto* const scheduleTable = nextPage->findChild<QTableView*>(
        QStringLiteral("nextMyWorkspaceScheduleTable"));
    if (requireScheduleHeaderFit
        && (tabIndex != 1 || !scheduleTable || !scheduleTable->model()))
    {
        *error = QStringLiteral(
            "The Next schedule table or model was unavailable for the C77 header-fit assertion.");
        return false;
    }
    const auto* const embeddedCalendar = nextPage->findChild<Ui::CalendarPage*>(
        QStringLiteral("nextMyWorkspaceEmbeddedCalendar"));
    if (constrainToC56Shell && tabIndex == 1)
    {
        const QWidget* const scheduleCard = nextPage->findChild<QFrame*>(
            QStringLiteral("nextMyWorkspaceScheduleCard"));
        state->insert(QStringLiteral("c77ShellGeometry"),
            c77ShellGeometry(c77ShellRoot, host, scheduleCard, scheduleTable));
    }
    Ui::CalendarPageRuntimeMetrics activeCalendarMetrics;
    const QWidget* const embeddedCalendarGrid = embeddedCalendar
        ? embeddedCalendar->calendarViewWidget()
        : nullptr;
    QJsonObject calendarViewportRect;
    QJsonObject calendarCardRect;
    QJsonObject calendarGridRect;
    QJsonObject workspaceTabPagesRect;
    QJsonObject workspaceTabBarRect;
    QJsonObject calendarParentDiagnostic;
    QScrollArea* workspaceCalendarScrollArea = nullptr;
    if (embeddedCalendar)
    {
        activeCalendarMetrics = embeddedCalendar->runtimeMetrics();
        if (tabIndex == 2)
        {
            workspaceCalendarScrollArea = nextPage->findChild<QScrollArea*>(
                QStringLiteral("nextMyWorkspaceCalendarScrollArea"));
            const QWidget* const calendarPageLazyContent =
                embeddedCalendar->findChild<QWidget*>(
                    QStringLiteral("calendarPageLazyContent"));
            const auto* const calendarCard = embeddedCalendarGrid
                ? embeddedCalendarGrid->parentWidget()
                : nullptr;
            calendarViewportRect = geometryJson(
                workspaceCalendarScrollArea, nextPage);
            calendarGridRect = geometryJson(embeddedCalendarGrid, nextPage);
            calendarCardRect = geometryJson(calendarCard, nextPage);
            workspaceTabPagesRect = geometryJson(
                nextPage->findChild<QStackedWidget*>(
                    QStringLiteral("nextMyWorkspaceTabPages")),
                nextPage);
            workspaceTabBarRect = geometryJson(
                nextPage->findChild<QTabBar*>(
                    QStringLiteral("nextMyWorkspaceTabBar")),
                nextPage);
            calendarParentDiagnostic = QJsonObject{
                {QStringLiteral("route"), QStringLiteral("next_widget_production")},
                {QStringLiteral("viewFactory"),
                    QStringLiteral("Ui::createWidgetCalendarView")},
                {QStringLiteral("outerWorkspacePage"),
                    widgetLayoutDiagnostic(nextPage, nextPage)},
                {QStringLiteral("workspaceCalendarScrollArea"),
                    scrollAreaDiagnostic(workspaceCalendarScrollArea, nextPage)},
                {QStringLiteral("embeddedCalendarPage"),
                    widgetLayoutDiagnostic(embeddedCalendar, nextPage)},
                {QStringLiteral("calendarPageLazyContent"),
                    widgetLayoutDiagnostic(calendarPageLazyContent, nextPage)},
                {QStringLiteral("calendarCard"),
                    widgetLayoutDiagnostic(calendarCard, nextPage)},
                {QStringLiteral("calendarView"),
                    widgetLayoutDiagnostic(embeddedCalendarGrid, nextPage)},
                {QStringLiteral("calendarViewToWorkspaceParentChain"),
                    widgetParentChainDiagnostic(embeddedCalendarGrid, nextPage)}
            };
        }
    }
    if (tabIndex == 1 && scheduleTable && scheduleTable->model())
    {
        bool headersFit = false;
        const QJsonObject headerFit = scheduleHeaderFitEvidence(
            scheduleTable, &headersFit);
        state->insert(QStringLiteral("scheduleHeaderFit"), headerFit);
        if (requireScheduleHeaderFit && !headersFit)
        {
            *error = QStringLiteral(
                "The Next schedule headers do not fit inside their visible sections at %1x%2: %3")
                .arg(viewport.width())
                .arg(viewport.height())
                .arg(QString::fromUtf8(QJsonDocument(headerFit)
                    .toJson(QJsonDocument::Compact)));
            writeDiagnosticJson(outputPath,
                QStringLiteral("schedule-header-fit-failure.json"),
                QJsonObject{
                    {QStringLiteral("error"), *error},
                    {QStringLiteral("viewport"),
                        QStringLiteral("%1x%2")
                            .arg(viewport.width()).arg(viewport.height())},
                    {QStringLiteral("scheduleHeaderFit"), headerFit}
                });
            return false;
        }
        const QString firstScheduleDay = scheduleTable->model()->data(
            scheduleTable->model()->index(0, 0)).toString();
        const QString expectedDay = locale == QStringLiteral("ko_KR")
            ? QStringLiteral("월요일") : QStringLiteral("Monday");
        if (firstScheduleDay != expectedDay)
        {
            *error = QStringLiteral("Schedule weekday translation mismatch: %1")
                .arg(firstScheduleDay);
            return false;
        }
        (*state).insert(QStringLiteral("firstScheduleDayLabel"), firstScheduleDay);
    }
    const int rows = tabIndex == 1 && scheduleTable && scheduleTable->model()
        ? scheduleTable->model()->rowCount()
        : (embeddedCalendar
            ? activeCalendarMetrics.upcomingResultCount
            : 0);
    if (tabIndex == 2
        && (!embeddedCalendar || !embeddedCalendarGrid
            || activeCalendarMetrics.calendarRootObjectCount == 0))
    {
        *error = QStringLiteral(
            "The embedded Next My Workspace Calendar content did not activate.");
        return false;
    }
    if (tabIndex == 2)
    {
        auto* const calendarScrollArea = nextPage->findChild<QScrollArea*>(
            QStringLiteral("nextMyWorkspaceCalendarScrollArea"));
        auto* const upcomingHeading = embeddedCalendar
            ? embeddedCalendar->findChild<QLabel*>(
                QStringLiteral("calendarUpcomingTitle"))
            : nullptr;
        auto* const upcomingList = embeddedCalendar
            ? embeddedCalendar->findChild<QListWidget*>(
                QStringLiteral("calendarUpcomingEvents"))
            : nullptr;
        if (!captureLowerUpcoming(
                host,
                calendarScrollArea,
                upcomingHeading,
                [&host, upcomingList]
                {
                    if (!upcomingList || upcomingList->count() == 0)
                    {
                        return LowerUpcomingEventEvidence{};
                    }
                    const QRect itemBounds = upcomingList->visualItemRect(
                        upcomingList->item(0));
                    return LowerUpcomingEventEvidence{
                        .bounds = QRect(
                            upcomingList->viewport()->mapTo(
                                &host, itemBounds.topLeft()),
                            itemBounds.size()),
                        .text = upcomingList->item(0)->text()
                    };
                },
                lowerOutputPath,
                state,
                error))
        {
            return false;
        }
    }
    const int modelCount = static_cast<int>(nextPage->findChildren<QTableView*>().size());
    static_cast<void>(host.activatePage(QStringLiteral("other")));
    QApplication::processEvents();
    const ProcessMemorySnapshot suspended = memoryProvider.snapshot();
    (*state).insert(QStringLiteral("route"), tabIndex == 1
        ? QStringLiteral("next_schedule")
        : QStringLiteral("next_my_workspace_calendar"));
    (*state).insert(QStringLiteral("activeTabIndex"), tabIndex);
    (*state).insert(QStringLiteral("activeSurfaceRowCount"), rows);
    (*state).insert(QStringLiteral("ownedTableModelViewCount"), modelCount);
    if (tabIndex == 2 && embeddedCalendar)
    {
        if (!geometryMatches(calendarViewportRect, 44, 185, 936, 495)
            || !geometryMatches(calendarGridRect, 90, 239, 834, 840))
        {
            *error = QStringLiteral(
                "The Next embedded Calendar viewport or grid geometry changed: viewport=%1 grid=%2 card=%3.")
                .arg(QString::fromUtf8(QJsonDocument(calendarViewportRect)
                    .toJson(QJsonDocument::Compact)))
                .arg(QString::fromUtf8(QJsonDocument(calendarGridRect)
                    .toJson(QJsonDocument::Compact)))
                .arg(QString::fromUtf8(QJsonDocument(calendarCardRect)
                    .toJson(QJsonDocument::Compact)));
            writeDiagnosticJson(outputPath,
                QStringLiteral("next-calendar-geometry-failure.json"),
                QJsonObject{
                    {QStringLiteral("error"), *error},
                    {QStringLiteral("parentChain"), calendarParentDiagnostic},
                    {QStringLiteral("strictViewport"), QJsonObject{
                        {QStringLiteral("x"), 44},
                        {QStringLiteral("y"), 185},
                        {QStringLiteral("width"), 936},
                        {QStringLiteral("height"), 495}}},
                    {QStringLiteral("strictGrid"), QJsonObject{
                        {QStringLiteral("x"), 90},
                        {QStringLiteral("y"), 239},
                        {QStringLiteral("width"), 834},
                        {QStringLiteral("height"), 840}}}
                });
            return false;
        }
        (*state).insert(QStringLiteral("workspaceTabPagesRect"),
            workspaceTabPagesRect);
        (*state).insert(QStringLiteral("workspaceTabBarRect"),
            workspaceTabBarRect);
        (*state).insert(QStringLiteral("calendarViewportRect"),
            calendarViewportRect);
        (*state).insert(QStringLiteral("calendarGridRect"), calendarGridRect);
        (*state).insert(QStringLiteral("calendarCardRect"), calendarCardRect);
        (*state).insert(QStringLiteral("calendarViewCount"),
            activeCalendarMetrics.calendarViewCount);
        (*state).insert(QStringLiteral("calendarRootObjectCount"),
            activeCalendarMetrics.calendarRootObjectCount);
        (*state).insert(QStringLiteral("calendarCacheEventCount"),
            activeCalendarMetrics.cacheEventCount);
        (*state).insert(QStringLiteral("calendarUpcomingRangeDayCount"),
            activeCalendarMetrics.upcomingRangeDayCount);
        (*state).insert(QStringLiteral("liveHeavyCalendarSessionCount"),
            activeCalendarMetrics.liveHeavySessionCount);
    }
    (*state).insert(QStringLiteral("personalDetailsReadCount"), detailsReadCount);
    (*state).insert(QStringLiteral("scheduleRowsAfterSuspension"),
        scheduleTable && scheduleTable->model() ? scheduleTable->model()->rowCount() : 0);
    (*state).insert(QStringLiteral("calendarViewCountAfterSuspension"),
        embeddedCalendar
            ? embeddedCalendar->runtimeMetrics().calendarViewCount
            : 0);
    (*state).insert(QStringLiteral("memoryProcessWide"), QJsonObject{
        {QStringLiteral("before"), memoryJson(before)},
        {QStringLiteral("active"), memoryJson(active)},
        {QStringLiteral("suspended"), memoryJson(suspended)}
    });
    return true;
}

} // namespace

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);
    QApplication::setStyle(QStringLiteral("Fusion"));
    if (argc != 2)
    {
        qCritical("Usage: ClassMngrNextMyWorkspaceVisualCapture OUTPUT_DIR");
        return 2;
    }
    const QString outputDirectory = QString::fromLocal8Bit(argv[1]);
    if (!QDir().mkpath(outputDirectory))
    {
        qCritical("Could not create capture output directory");
        return 2;
    }
    QTemporaryDir temporaryDirectory;
    QString error;
    const QString sourceDatabase = temporaryDirectory.filePath(QStringLiteral("workspace.tps"));
    if (!temporaryDirectory.isValid()
        || !createWorkspaceFixture(sourceDatabase, &error))
    {
        qCritical().noquote() << error;
        return 1;
    }

    const QString resourceRoot = QStringLiteral(CLASSMNGR_NEXT_TEST_RESOURCE_ROOT);
    const auto loadedCatalog = Resources::ResourceCatalog::load(
        QStringLiteral(CLASSMNGR_NEXT_TEST_RESOURCE_CATALOG), resourceRoot);
    if (!loadedCatalog)
    {
        qCritical().noquote() << "Could not load Next resource catalog:"
                              << loadedCatalog.error().message;
        return 1;
    }
    Resources::ResourceLoader loader(std::move(*loadedCatalog));
    Test::MemoryPreferences preferences;
    const auto startupScopeResult = Resources::ResourceScope::create(
        Resources::ResourceScopeKind::Startup,
        QStringLiteral("application-bootstrap"));
    if (!startupScopeResult)
    {
        const QString message = startupScopeResult.error().message;
        writeDiagnosticJson(
            QDir(outputDirectory).filePath(QStringLiteral("resource-failure.json")),
            QStringLiteral("resource-failure.json"),
            QJsonObject{
                {QStringLiteral("phase"), QStringLiteral("startup scope")},
                {QStringLiteral("error"), message}
            });
        qCritical().noquote() << message;
        return 1;
    }
    const Resources::ResourceScope startupScope = *startupScopeResult;
    CaptureFontResources captureFonts;
    if (!loadCaptureFonts(loader, startupScope, &captureFonts, &error))
    {
        writeDiagnosticJson(
            QDir(outputDirectory).filePath(QStringLiteral("resource-failure.json")),
            QStringLiteral("resource-failure.json"),
            QJsonObject{
                {QStringLiteral("phase"), QStringLiteral("packaged fonts")},
                {QStringLiteral("error"), error},
                {QStringLiteral("successfullyLoadedFonts"), captureFonts.evidence}
            });
        qCritical().noquote() << error;
        return 1;
    }
    Test::FixedFontFamilyAvailabilityPort fontAvailability(
        {}, {}, 14, 14, 15);
    Ui::FontSizePresenter fontSizePresenter(application, fontAvailability);
    const QString translations = QStringLiteral(
        CLASSMNGR_NEXT_TEST_TRANSLATION_DIRECTORY);
    const QStringList locales{QStringLiteral("en_US"), QStringLiteral("ko_KR")};
    const QStringList themes{QStringLiteral("light"), QStringLiteral("dark")};
    QJsonArray captures;
    QJsonArray fontPresentationEvidence;
    QJsonObject stylesheetEvidence;
    std::optional<Resources::ScopedResource<QString>> activeCaptureStylesheet;
    const auto fontPreferenceEvidence = [&preferences, &captureFonts, &application](
        const QString& locale)
    {
        return QJsonObject{
            {QStringLiteral("locale"), locale},
            {QStringLiteral("preference"),
                static_cast<int>(preferences.model.snapshot().fontSize())},
            {QStringLiteral("interFamily"), captureFonts.interFamily},
            {QStringLiteral("pretendardFamily"), captureFonts.pretendardFamily},
            {QStringLiteral("applicationFamily"), application.font().family()},
            {QStringLiteral("resolvedFamily"), QFontInfo(application.font()).family()},
            {QStringLiteral("pointSize"), application.font().pointSize()}
        };
    };

    for (const QString& locale : locales)
    {
        QLocale::setDefault(QLocale(locale));
        fontSizePresenter.applyStartupPreference(
            preferences.model.snapshot().fontSize(),
            locale,
            captureFonts.interFamily,
            captureFonts.pretendardFamily);
        fontPresentationEvidence.append(fontPreferenceEvidence(locale));
        for (const QString& theme : themes)
        {
            std::unique_ptr<QTranslator> translator;
            if (locale == QStringLiteral("ko_KR"))
            {
                translator = std::make_unique<QTranslator>();
                if (!translator->load(QDir(translations).filePath(
                        QStringLiteral("ClassMngr_ko_KR.qm")))
                    || !application.installTranslator(translator.get()))
                {
                    qCritical("Could not install Korean translation");
                    return 1;
                }
            }

            auto themeState = preferences.model.state();
            const auto themePreference = theme == QStringLiteral("dark")
                ? Application::ThemePreference::Dark
                : Application::ThemePreference::Light;
            const auto themeValidated = themeState.setThemePreference(
                themePreference);
            const auto themeStateApplied = themeValidated
                ? preferences.model.apply(std::move(themeState))
                : Domain::Result<bool>::failure(themeValidated.error());
            if (!themeValidated || !themeStateApplied)
            {
                error = !themeValidated
                    ? QString::fromStdString(themeValidated.error().message)
                    : QString::fromStdString(themeStateApplied.error().message);
                writeDiagnosticJson(
                    QDir(outputDirectory).filePath(
                        QStringLiteral("resource-failure.json")),
                    QStringLiteral("resource-failure.json"),
                    QJsonObject{
                        {QStringLiteral("phase"), QStringLiteral("theme preference")},
                        {QStringLiteral("locale"), locale},
                        {QStringLiteral("theme"), theme},
                        {QStringLiteral("error"), error}
                    });
                qCritical().noquote() << error;
                return 1;
            }

            QJsonObject stylesheetInfo;
            if (!applyCaptureStylesheet(
                    application,
                    loader,
                    startupScope,
                    theme,
                    &activeCaptureStylesheet,
                    &stylesheetInfo,
                    &error))
            {
                writeDiagnosticJson(
                    QDir(outputDirectory).filePath(
                        QStringLiteral("resource-failure.json")),
                    QStringLiteral("resource-failure.json"),
                    QJsonObject{
                        {QStringLiteral("phase"), QStringLiteral("ResourceLoader stylesheet")},
                        {QStringLiteral("locale"), locale},
                        {QStringLiteral("theme"), theme},
                        {QStringLiteral("error"), error}
                    });
                qCritical().noquote() << error;
                return 1;
            }
            stylesheetEvidence.insert(theme, stylesheetInfo);
            const QJsonObject runtimeEvidence{
                {QStringLiteral("fixtureDate"),
                    QDate::currentDate().toString(Qt::ISODate)},
                {QStringLiteral("locale"), locale},
                {QStringLiteral("theme"), theme},
                {QStringLiteral("stylesheet"), stylesheetInfo},
                {QStringLiteral("fonts"), captureFonts.evidence},
                {QStringLiteral("fontPresentation"),
                    fontPreferenceEvidence(locale)}
            };
            writeDiagnosticJson(
                QDir(outputDirectory).filePath(
                    QStringLiteral("capture-resource-evidence.json")),
                QStringLiteral("capture-resource-evidence_%1_%2.json")
                    .arg(locale, theme),
                runtimeEvidence);

            for (int tabIndex : {1, 2})
            {
                const QString suffix = locale + QLatin1Char('_') + theme;
                if (tabIndex == 1)
                {
                    const QString c77NextName = QStringLiteral(
                        "c77_next_schedule_1024x720_") + suffix
                        + QStringLiteral(".png");
                    const QString c77LegacyName = QStringLiteral(
                        "c77_legacy_schedule_1024x720_") + suffix
                        + QStringLiteral(".png");
                    const QString c77LegacyDatabase = temporaryDirectory.filePath(
                        QStringLiteral("c77-legacy-") + suffix
                            + QStringLiteral(".tps"));
                    QFile::remove(c77LegacyDatabase);
                    if (!QFile::copy(sourceDatabase, c77LegacyDatabase))
                    {
                        qCritical("Could not copy the C77 legacy schedule capture database");
                        return 1;
                    }

                    QJsonObject c77NextState;
                    if (!captureNextSurface(
                            sourceDatabase,
                            loader,
                            preferences.model,
                            locale,
                            tabIndex,
                            QDir(outputDirectory).filePath(c77NextName),
                            QString{},
                            &c77NextState,
                            &error,
                            C77ScheduleViewport,
                            true,
                            true,
                            theme))
                    {
                        qCritical().noquote() << error;
                        return 1;
                    }
                    c77NextState.insert(QStringLiteral("locale"), locale);
                    c77NextState.insert(QStringLiteral("theme"), theme);
                    c77NextState.insert(QStringLiteral("comparisonPair"), suffix);
                    c77NextState.insert(QStringLiteral("stylesheet"), stylesheetInfo);
                    c77NextState.insert(QStringLiteral("fontPresentation"),
                        fontPreferenceEvidence(locale));
                    captures.append(c77NextState);

                    QJsonObject c77LegacyState;
                    if (!captureLegacySchedule(
                            c77LegacyDatabase,
                            QDir(outputDirectory).filePath(c77LegacyName),
                            &c77LegacyState,
                            &error,
                            C77ScheduleViewport,
                            theme,
                            true))
                    {
                        qCritical().noquote() << error;
                        return 1;
                    }
                    c77LegacyState.insert(QStringLiteral("locale"), locale);
                    c77LegacyState.insert(QStringLiteral("theme"), theme);
                    c77LegacyState.insert(QStringLiteral("comparisonPair"), suffix);
                    c77LegacyState.insert(QStringLiteral("stylesheet"), stylesheetInfo);
                    c77LegacyState.insert(QStringLiteral("fontPresentation"),
                        fontPreferenceEvidence(locale));
                    captures.append(c77LegacyState);

                    QJsonObject scheduleState;
                    if (!captureNextSurface(
                            sourceDatabase,
                            loader,
                            preferences.model,
                            locale,
                            tabIndex,
                            QDir(outputDirectory).filePath(
                                QStringLiteral("next_schedule_") + suffix
                                    + QStringLiteral(".png")),
                            QString{},
                            &scheduleState,
                            &error))
                    {
                        qCritical().noquote() << error;
                        return 1;
                    }
                    scheduleState.insert(QStringLiteral("locale"), locale);
                    scheduleState.insert(QStringLiteral("theme"), theme);
                    captures.append(scheduleState);
                }
                else
                {
                    bool nextCaptureSucceeded = false;
                    QString nextCaptureError;
                    QJsonObject nextState;
                    const QString nextName = QStringLiteral(
                        "next_my_workspace_calendar_") + suffix
                        + QStringLiteral(".png");
                    const QString nextLowerName = QStringLiteral(
                        "next_my_workspace_calendar_upcoming_") + suffix
                        + QStringLiteral(".png");
                    nextCaptureSucceeded = captureNextSurface(
                        sourceDatabase,
                        loader,
                        preferences.model,
                        locale,
                        tabIndex,
                        QDir(outputDirectory).filePath(nextName),
                        QDir(outputDirectory).filePath(nextLowerName),
                        &nextState,
                        &nextCaptureError);

                    const QString legacyName = QStringLiteral("legacy_my_workspace_calendar_")
                        + suffix + QStringLiteral(".png");
                    const QString legacyLowerUpcomingName =
                        QStringLiteral("legacy_my_workspace_calendar_upcoming_")
                        + suffix + QStringLiteral(".png");
                    const QString legacyDatabase = temporaryDirectory.filePath(
                        QStringLiteral("legacy-") + suffix + QStringLiteral(".tps"));
                    QFile::remove(legacyDatabase);
                    if (!QFile::copy(sourceDatabase, legacyDatabase))
                    {
                        qCritical("Could not copy the legacy capture database");
                        return 1;
                    }
                    QJsonObject legacyState;
                    const bool legacyCaptureSucceeded = captureLegacyCalendar(
                            legacyDatabase,
                            QDir(outputDirectory).filePath(legacyName),
                            QDir(outputDirectory).filePath(legacyLowerUpcomingName),
                            &legacyState,
                            &error);
                    const QString legacyCaptureError = legacyCaptureSucceeded
                        ? QString{} : error;
                    if (nextCaptureSucceeded)
                    {
                        nextState.insert(QStringLiteral("locale"), locale);
                        nextState.insert(QStringLiteral("theme"), theme);
                        captures.append(nextState);
                    }
                    if (legacyCaptureSucceeded)
                    {
                        legacyState.insert(QStringLiteral("locale"), locale);
                        legacyState.insert(QStringLiteral("theme"), theme);
                        captures.append(legacyState);
                    }
                    if (!nextCaptureSucceeded || !legacyCaptureSucceeded)
                    {
                        const QJsonObject runtimeFailure{
                            {QStringLiteral("fixtureDate"),
                                QDate::currentDate().toString(Qt::ISODate)},
                            {QStringLiteral("locale"), locale},
                            {QStringLiteral("theme"), theme},
                            {QStringLiteral("executionOrder"), QJsonArray{
                                QStringLiteral("Next production Widget"),
                                QStringLiteral("Legacy QML")}},
                            {QStringLiteral("nextRouteFactory"),
                                QStringLiteral("Ui::createWidgetCalendarView")},
                            {QStringLiteral("nextCaptureSucceeded"),
                                nextCaptureSucceeded},
                            {QStringLiteral("nextCaptureError"), nextCaptureError},
                            {QStringLiteral("legacyCaptureSucceeded"),
                                legacyCaptureSucceeded},
                            {QStringLiteral("legacyCaptureError"),
                                legacyCaptureError},
                            {QStringLiteral("stylesheet"),
                                stylesheetEvidence.value(theme)},
                            {QStringLiteral("fonts"), captureFonts.evidence},
                            {QStringLiteral("fontPresentation"),
                                fontPreferenceEvidence(locale)}
                        };
                        writeDiagnosticJson(
                            QDir(outputDirectory).filePath(
                                QStringLiteral("calendar-capture-failure.json")),
                            QStringLiteral("calendar-capture-failure.json"),
                            runtimeFailure);
                        if (!nextCaptureSucceeded)
                        {
                            qCritical().noquote() << nextCaptureError;
                        }
                        if (!legacyCaptureSucceeded)
                        {
                            qCritical().noquote() << legacyCaptureError;
                        }
                        return 1;
                    }
                }
            }
            if (translator)
            {
                application.removeTranslator(translator.get());
            }
        }
    }

    QLocale::setDefault(QLocale(QStringLiteral("en_US")));
    fontSizePresenter.applyStartupPreference(
        preferences.model.snapshot().fontSize(),
        QStringLiteral("en_US"),
        captureFonts.interFamily,
        captureFonts.pretendardFamily);
    auto lightThemeState = preferences.model.state();
    const auto lightThemeValidated = lightThemeState.setThemePreference(
        Application::ThemePreference::Light);
    const auto lightThemeStateApplied = lightThemeValidated
        ? preferences.model.apply(std::move(lightThemeState))
        : Domain::Result<bool>::failure(lightThemeValidated.error());
    if (!lightThemeValidated || !lightThemeStateApplied)
    {
        qCritical("Could not apply the light theme preference for the bounded schedule capture.");
        return 1;
    }
    QJsonObject largeScheduleStylesheetEvidence;
    if (!applyCaptureStylesheet(
            application,
            loader,
            startupScope,
            QStringLiteral("light"),
            &activeCaptureStylesheet,
            &largeScheduleStylesheetEvidence,
            &error))
    {
        qCritical().noquote() << error;
        return 1;
    }
    stylesheetEvidence.insert(QStringLiteral("large-schedule-light"),
        largeScheduleStylesheetEvidence);
    const QString largeDatabase = temporaryDirectory.filePath(
        QStringLiteral("workspace-96-classes.tps"));
    if (!createWorkspaceFixture(largeDatabase, &error, 96))
    {
        qCritical().noquote() << error;
        return 1;
    }
    QJsonObject largeState;
    if (!captureNextSurface(
            largeDatabase,
            loader,
            preferences.model,
            QStringLiteral("en_US"),
            1,
            QDir(outputDirectory).filePath(
                QStringLiteral("next_schedule_96_classes_en_US_light.png")),
            QString{},
            &largeState,
            &error))
    {
        qCritical().noquote() << error;
        return 1;
    }
    if (largeState.value(QStringLiteral("activeSurfaceRowCount")).toInt() != 96
        || largeState.value(QStringLiteral("ownedTableModelViewCount")).toInt() != 1)
    {
        qCritical("The 96-class schedule capture did not retain its bounded model shape");
        return 1;
    }
    largeState.insert(QStringLiteral("locale"), QStringLiteral("en_US"));
    largeState.insert(QStringLiteral("theme"), QStringLiteral("light"));
    largeState.insert(QStringLiteral("scaleScenario"), QStringLiteral("96 classes"));
    captures.append(largeState);

    QJsonObject manifest{
        {QStringLiteral("viewport"), QStringLiteral("1024x768")},
        {QStringLiteral("additionalC77ScheduleViewport"),
            QStringLiteral("1024x720")},
        {QStringLiteral("style"), QStringLiteral("Fusion")},
        {QStringLiteral("checksumAlgorithm"), QStringLiteral("SHA-256")},
        {QStringLiteral("scenarioCount"), captures.size()},
        {QStringLiteral("c77ScheduleHeaderFit"), QJsonObject{
            {QStringLiteral("viewport"), QStringLiteral("1024x720")},
            {QStringLiteral("contentWidthContext"), QJsonObject{
                {QStringLiteral("outerViewport"), QStringLiteral("1024x720")},
                {QStringLiteral("leftShellMarginWidth"), C77LeftShellMarginWidth},
                {QStringLiteral("sidebarReservationWidth"), C77SidebarWidth},
                {QStringLiteral("splitterGutterWidth"), C77SplitterGutterWidth},
                {QStringLiteral("topShellStripHeight"), C77TopShellStripHeight},
                {QStringLiteral("pageHostSize"), sizeJson(C77PageHostViewport)},
                {QStringLiteral("pageHostOriginX"),
                    C77LeftShellMarginWidth + C77SidebarWidth
                        + C77SplitterGutterWidth},
                {QStringLiteral("C56Reference"), QStringLiteral(
                    "captures/next-c56-co-teachers-sidebar-windows-x64-20261128: the 1024x720 screenshots show an 8 px left shell margin, a 254 px sidebar, a 7 px gutter, and the page beginning around x=269; the Next schedule card is approximately 626 px wide.")},
                {QStringLiteral("shellShimLimit"), QStringLiteral(
                    "The C77 capture reserves the measured sidebar/gutter and top strip, but does not render the production navigation controls or menu bar.")}
            }},
            {QStringLiteral("contexts"), QJsonArray{
                QStringLiteral("en_US/light"),
                QStringLiteral("en_US/dark"),
                QStringLiteral("ko_KR/light"),
                QStringLiteral("ko_KR/dark")}},
            {QStringLiteral("pairedRoutes"), QJsonArray{
                QStringLiteral("Legacy QML Schedule"),
                QStringLiteral("Next Widget Schedule")}},
            {QStringLiteral("comparisonLimit"), QStringLiteral(
                "Each context has separate Legacy and Next captures at a matched viewport. The screenshots document route behavior and are not asserted to be pixel-identical.")},
            {QStringLiteral("nextHeaderFitAssertion"), QStringLiteral(
                "Schedule sections 2 and 4 must fit their font-metric text width inside Qt's active-style header-label rectangle, remain within the header viewport, and have no horizontal scroll range.")},
            {QStringLiteral("captureNames"), QJsonArray{
                QStringLiteral("c77_next_schedule_1024x720_<locale>_<theme>.png"),
                QStringLiteral("c77_legacy_schedule_1024x720_<locale>_<theme>.png")}}
        }},
        {QStringLiteral("memoryScope"), QStringLiteral(
            "Process-wide snapshots; differences include the full Qt application, "
            "workspace stores, repositories, translations, widgets, and allocator behavior.")},
        {QStringLiteral("calendarCapture"), QStringLiteral(
            "Paired Legacy and Next captures show the actual Calendar tab inside each "
            "My Workspace page at a 1024x768 embedded viewport. Each Calendar tab "
            "has an initial capture and a second capture after its scroll range settles "
            "at the bottom; a minimal scroll offset then brings the full Upcoming heading "
            "into view while keeping a representative event row visible. Each lower capture "
            "records the resulting scroll value and range, heading adjustment, and event "
            "bounds. "
            "Next uses fixed upper-view rectangles 44,185 936x495 and 90,239 834x840; "
            "Legacy is checked for the same stable insets while allowing native Qt "
            "height metrics.")},
        {QStringLiteral("shellLabelEvidence"), QStringLiteral(
            "Each route records the title, subtitle, and tab labels read from the live "
            "Legacy or Next workspace widgets; no fixed localization divergence is asserted.")},
        {QStringLiteral("runtimeResources"), QJsonObject{
            {QStringLiteral("stylesheetScope"),
                QStringLiteral("QApplication::styleSheet via ResourceLoader; matching Bootstrap ThemePresenter resource and scope behavior")},
            {QStringLiteral("stylesheets"), stylesheetEvidence},
            {QStringLiteral("fontRegistration"), captureFonts.evidence},
            {QStringLiteral("fontSizePresenter"),
                QStringLiteral("FontSizePresenter::applyStartupPreference")},
            {QStringLiteral("fontPresentationPort"),
                QStringLiteral("FixedFontFamilyAvailabilityPort with production Windows font metrics: app base 14 pt, Korean profile 15 pt")},
            {QStringLiteral("fontPresentationByLocale"),
                fontPresentationEvidence},
            {QStringLiteral("nextCalendarViewFactory"),
                QStringLiteral("Ui::createWidgetCalendarView")}
        }},
        {QStringLiteral("captures"), captures}
    };
    QFile manifestFile(QDir(outputDirectory).filePath(QStringLiteral("manifest.json")));
    if (!manifestFile.open(QIODevice::WriteOnly | QIODevice::Truncate)
        || manifestFile.write(QJsonDocument(manifest).toJson(QJsonDocument::Indented)) < 0)
    {
        qCritical("Could not write the workspace capture manifest");
        return 1;
    }
    return 0;
}
