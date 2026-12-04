#include "features/speaking_eval/services/speaking_eval_batch_report_service.h"
#include "features/speaking_eval/services/speaking_eval_report_output.h"
#include "core/qt_pdf_generation_adapter.h"
#include "core/fontmanager.h"
#include "shared/speaking_evaluation/qt_powerpoint_automation_adapter.h"
#include "shared/speaking_evaluation/qt_powerpoint_automation_scripts.h"
#include "shared/speaking_evaluation/qt_powerpoint_automation_workspace.h"
#include "features/speaking_eval/services/speaking_eval_ai_batch_response_parser.h"
#include "features/speaking_eval/services/speaking_eval_report_data_assembler.h"
#include "features/speaking_eval/ui/speaking_eval_ai_batch_dialog.h"
#include "features/speaking_eval/ui/speaking_eval_batch_export_dialog.h"
#include "features/speaking_eval/ui/speaking_eval_delegate.h"
#include "features/speaking_eval/ui/speaking_eval_model.h"
#include "features/speaking_eval/ui/speaking_eval_notes_dialog.h"
#include "features/speaking_eval/ui/speaking_eval_report_assets_p.h"
#include "features/speaking_eval/ui/speaking_eval_report_dialog.h"
#include "features/speaking_eval/ui/speaking_eval_table_view.h"
#include "domain/models/speaking_evaluation.h"
#include "domain/models/class_info.h"
#include "core/settingsmanager.h"
#include "core/zip_archive_writer.h"
#include "core/zip_archive_write_adapter.h"
#include "fakes/fake_user_prompt_service.h"
#include "next/platform/settings_manager_ai_comment_custom_website_port.h"
#include "next/platform/settings_manager_ai_comment_provider_preferences_port.h"
#include "next/output/speaking_evaluation_report_output.h"
#include "next/resources/resource_catalog.h"
#include "next/resources/resource_loader.h"
#include "ui/shared/constants/options.h"
#include "ui/shared/state/option_state_keys.h"
#include "windows_output_reference_capture.h"

#include <QtTest>

#include <QBuffer>
#include <QClipboard>
#include <QComboBox>
#include <QDate>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QHBoxLayout>
#include <QLabel>
#include <QList>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPdfDocument>
#include <QPageSize>
#include <QPainter>
#include <QPdfSelection>
#include <QPointer>
#include <QProcess>
#include <QPlainTextEdit>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSettings>
#include <QPushButton>
#include <QRegularExpression>
#include <QScrollArea>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTimer>
#include <QTableWidget>
#include <QUndoStack>
#include <QUrl>

#include <functional>
#include <memory>
#include <utility>
#include <string>

class CallbackArchiveWritePort final : public ArchiveWritePort
{
public:
    std::function<bool(const QString&, const QList<Entry>&, QString*)> write;
    bool writeArchive(const QString& path, const QList<Entry>& entries,
        QString* error) override { return write(path, entries, error); }
};

class SpeakingEvalPromptPreviewCapturedUrlHandler final : public QObject
{
    Q_OBJECT

public:
    QList<QUrl> urls;

public slots:
    void capture(const QUrl& url)
    {
        urls.append(url);
    }
};

class SpeakingEvalPromptPreviewHttpsUrlHandlerRegistration final
{
public:
    explicit SpeakingEvalPromptPreviewHttpsUrlHandlerRegistration(
        SpeakingEvalPromptPreviewCapturedUrlHandler* receiver
        )
    {
        QDesktopServices::setUrlHandler(
            QStringLiteral("https"),
            receiver,
            "capture"
            );
    }

    ~SpeakingEvalPromptPreviewHttpsUrlHandlerRegistration()
    {
        QDesktopServices::unsetUrlHandler(QStringLiteral("https"));
    }

    SpeakingEvalPromptPreviewHttpsUrlHandlerRegistration(
        const SpeakingEvalPromptPreviewHttpsUrlHandlerRegistration&
        ) = delete;
    SpeakingEvalPromptPreviewHttpsUrlHandlerRegistration& operator=(
        const SpeakingEvalPromptPreviewHttpsUrlHandlerRegistration&
        ) = delete;
};

class SpeakingEvalCustomWebsiteUrlRestorer final
{
public:
    explicit SpeakingEvalCustomWebsiteUrlRestorer(
        const std::string& originalUrl
        )
        : m_originalUrl(originalUrl)
    {
    }

    ~SpeakingEvalCustomWebsiteUrlRestorer()
    {
        const auto restoreResult = ClassMngr::Next::Platform::
            SettingsManagerAiCommentCustomWebsitePort().save(m_originalUrl);
        Q_UNUSED(restoreResult);
        SettingsManager::instance().sync();
    }

    SpeakingEvalCustomWebsiteUrlRestorer(
        const SpeakingEvalCustomWebsiteUrlRestorer&
        ) = delete;
    SpeakingEvalCustomWebsiteUrlRestorer& operator=(
        const SpeakingEvalCustomWebsiteUrlRestorer&
        ) = delete;

private:
    std::string m_originalUrl;
};

namespace
{
quint16 readLe16(
    const QByteArray& data,
    qsizetype offset
    )
{
    return static_cast<quint16>(
        static_cast<quint8>(data.at(offset))
        | (static_cast<quint16>(
               static_cast<quint8>(data.at(offset + 1))
               ) << 8)
        );
}

quint32 readLe32(
    const QByteArray& data,
    qsizetype offset
    )
{
    return static_cast<quint32>(readLe16(data, offset))
        | (static_cast<quint32>(readLe16(data, offset + 2)) << 16);
}

QByteArray fileContent(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
    {
        return {};
    }
    return file.readAll();
}

QHash<QString, QByteArray> storedZipEntries(
    const QString& archivePath
    )
{
    QFile archive(archivePath);
    if (!archive.open(QIODevice::ReadOnly))
    {
        return {};
    }

    const QByteArray data = archive.readAll();
    QHash<QString, QByteArray> entries;
    qsizetype offset = 0;
    while (offset + 30 <= data.size()
           && readLe32(data, offset) == 0x04034b50)
    {
        const quint16 compressionMethod =
            readLe16(data, offset + 8);
        const quint32 compressedSize =
            readLe32(data, offset + 18);
        const quint16 fileNameLength =
            readLe16(data, offset + 26);
        const quint16 extraLength =
            readLe16(data, offset + 28);
        const qsizetype dataOffset =
            offset + 30 + fileNameLength + extraLength;
        if (compressionMethod != 0
            || dataOffset < offset
            || dataOffset + compressedSize > data.size())
        {
            return {};
        }

        const QString fileName =
            QString::fromUtf8(
                data.mid(offset + 30, fileNameLength)
                );
        entries.insert(
            fileName,
            data.mid(dataOffset, compressedSize)
            );
        offset = dataOffset + compressedSize;
    }

    if (entries.isEmpty()
        || offset + 4 > data.size()
        || readLe32(data, offset) != 0x02014b50)
    {
        return {};
    }
    return entries;
}

SpeakingEvalReportData goldenReportData(
    SpeakingEvalReportTemplate reportTemplate
    )
{
    SpeakingEvalReportData data;
    data.reportTemplate = reportTemplate;
    data.koreanName = QStringLiteral("홍길동");
    if (reportTemplate == SpeakingEvalReportTemplate::Advanced)
    {
        data.englishName = QStringLiteral("Athena Student");
        data.classLabel = QStringLiteral("E5 Athena");
        data.nativeTeacher = QStringLiteral("Teacher");
        data.koreanTeacher = QStringLiteral("선생님");
        data.date = QStringLiteral("Jul. 2026");
        data.comments = QStringLiteral("Advanced speaking evaluation.");
        data.scores = {
            QStringLiteral("A+"),
            QStringLiteral("A"),
            QStringLiteral("B+"),
            QStringLiteral("B"),
            QStringLiteral("A"),
            QStringLiteral("A+")
        };
        return data;
    }

    data.englishName = QStringLiteral("Gildong");
    data.classLabel = QStringLiteral("E6 Gaia");
    data.nativeTeacher = QStringLiteral("Aristotle");
    data.koreanTeacher = QStringLiteral("송오현");
    data.date = QStringLiteral("June 2025");
    data.comments = QStringLiteral("Comment text");
    data.scores = {
        QStringLiteral("A+"),
        QStringLiteral("A"),
        QStringLiteral("B+"),
        QStringLiteral("B"),
        QStringLiteral("C"),
        QStringLiteral("A+")
    };
    return data;
}

QPair<qreal, qreal> imageError(
    const QImage& actualImage,
    const QImage& expectedImage
    )
{
    const QImage actual =
        actualImage.convertToFormat(QImage::Format_ARGB32);
    const QImage expected =
        expectedImage.convertToFormat(QImage::Format_ARGB32);
    qsizetype changedPixels = 0;
    quint64 absoluteError = 0;

    for (int y = 0; y < actual.height(); ++y)
    {
        const QRgb* actualLine =
            reinterpret_cast<const QRgb*>(actual.constScanLine(y));
        const QRgb* expectedLine =
            reinterpret_cast<const QRgb*>(expected.constScanLine(y));
        for (int x = 0; x < actual.width(); ++x)
        {
            const int red =
                qAbs(qRed(actualLine[x]) - qRed(expectedLine[x]));
            const int green =
                qAbs(qGreen(actualLine[x]) - qGreen(expectedLine[x]));
            const int blue =
                qAbs(qBlue(actualLine[x]) - qBlue(expectedLine[x]));
            absoluteError += red + green + blue;
            if (red > 16 || green > 16 || blue > 16)
            {
                ++changedPixels;
            }
        }
    }

    const qreal pixels =
        actual.width() * actual.height();
    return {
        changedPixels / pixels,
        absoluteError / (pixels * 3.0)
    };
}

QByteArray powerPointTestSignature()
{
    QImage signature(
        QSize(80, 20),
        QImage::Format_ARGB32_Premultiplied
        );
    signature.fill(QColor(255, 0, 255));

    QByteArray data;
    QBuffer buffer(&data);
    if (!buffer.open(QIODevice::WriteOnly)
        || !signature.save(&buffer, "PNG"))
    {
        return {};
    }
    return data;
}

QString windowsOfficeVersionForManifest(
    QString* versionSource,
    QString* errorMessage
    )
{
#ifdef Q_OS_WIN
    QSettings clickToRunRegistry(
        QStringLiteral(
            "HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Office\\ClickToRun\\Configuration"
            ),
        QSettings::NativeFormat
        );
    const QString clickToRunVersion =
        clickToRunRegistry.value(QStringLiteral("VersionToReport"))
            .toString()
            .trimmed();
    if (!clickToRunVersion.isEmpty())
    {
        if (versionSource)
        {
            *versionSource =
                QStringLiteral("Office Click-to-Run VersionToReport registry value");
        }
        return clickToRunVersion;
    }

    QString powerShellPath;
    for (const QString& candidate : {
             QStringLiteral("powershell.exe"),
             QStringLiteral("powershell"),
             QStringLiteral("pwsh.exe"),
             QStringLiteral("pwsh")
         })
    {
        powerShellPath = QStandardPaths::findExecutable(candidate);
        if (!powerShellPath.isEmpty())
        {
            break;
        }
    }
    if (powerShellPath.isEmpty())
    {
        if (errorMessage)
        {
            *errorMessage =
                QStringLiteral("PowerShell is required to query the registered Office version.");
        }
        return {};
    }

    QProcess process;
    process.start(
        powerShellPath,
        {
            QStringLiteral("-NoProfile"),
            QStringLiteral("-NonInteractive"),
            QStringLiteral("-Command"),
            QStringLiteral(
                "$ErrorActionPreference = 'Stop'; "
                "$app = New-Object -ComObject PowerPoint.Application; "
                "try { [Console]::WriteLine([string]$app.Version) } "
                "finally { $app.Quit(); "
                "[void][Runtime.InteropServices.Marshal]::FinalReleaseComObject($app) }"
                )
        }
        );
    if (!process.waitForStarted())
    {
        if (errorMessage)
        {
            *errorMessage =
                QStringLiteral("Unable to start PowerShell to query Office version: %1")
                    .arg(process.errorString());
        }
        return {};
    }
    if (!process.waitForFinished(30000))
    {
        process.kill();
        process.waitForFinished(5000);
        if (errorMessage)
        {
            *errorMessage =
                QStringLiteral("The Office version query timed out.");
        }
        return {};
    }

    const QString standardOutput =
        QString::fromLocal8Bit(process.readAllStandardOutput()).trimmed();
    const QString standardError =
        QString::fromLocal8Bit(process.readAllStandardError()).trimmed();
    if (process.exitStatus() != QProcess::NormalExit
        || process.exitCode() != 0
        || standardOutput.isEmpty())
    {
        if (errorMessage)
        {
            *errorMessage =
                QStringLiteral("Unable to query Office version: %1")
                    .arg(standardError.isEmpty()
                             ? standardOutput
                             : standardError);
        }
        return {};
    }
    if (versionSource)
    {
        *versionSource =
            QStringLiteral("PowerPoint.Application.Version (COM)");
    }
    return standardOutput;
#else
    Q_UNUSED(versionSource);
    if (errorMessage)
    {
        *errorMessage =
            QStringLiteral("Office version evidence is available only on Windows.");
    }
    return {};
#endif
}

int matchingPixelCount(
    const QImage& image,
    const QRect& bounds,
    const std::function<bool(QRgb)>& matches
    )
{
    int count = 0;
    const QRect clipped =
        bounds.intersected(image.rect());
    for (int y = clipped.top(); y <= clipped.bottom(); ++y)
    {
        const QRgb* line =
            reinterpret_cast<const QRgb*>(image.constScanLine(y));
        for (int x = clipped.left(); x <= clipped.right(); ++x)
        {
            if (matches(line[x]))
            {
                ++count;
            }
        }
    }
    return count;
}

class CallbackPowerPointPort final : public SpeakingEvalPowerPointAutomationPort
{
public:
    SpeakingEvalPowerPointAvailability state{true, QStringLiteral("Fixture PowerPoint unavailable.")};
    std::function<DocumentOutputResult(const SpeakingEvalPowerPointBatchRequest&)> render;
    SpeakingEvalPowerPointAvailability availability() const override { return state; }
    DocumentOutputResult renderBatch(const SpeakingEvalPowerPointBatchRequest& request) override
    {
        return render ? render(request) : DocumentOutputResult{
            DocumentOutputStatus::Failed, QStringLiteral("Missing fixture renderer.")};
    }
};

std::shared_ptr<SpeakingEvalPowerPointAutomationPort> observedPowerPointPort(QStringList* paths)
{
    QtSpeakingEvalPowerPoint::Actions actions;
    actions.workspaceCreated = [paths](const QString& automation, const QString& presentation) {
        paths->append(automation);
        paths->append(presentation);
    };
    return makeQtSpeakingEvalPowerPointAutomationPort(std::move(actions));
}


class AiCommentProviderPreferenceRestorer final
{
public:
    explicit AiCommentProviderPreferenceRestorer(
        const ClassMngr::Next::Application::AiCommentProvider provider
        )
        : m_provider(provider)
    {
    }

    ~AiCommentProviderPreferenceRestorer()
    {
        const auto restored = ClassMngr::Next::Platform::
            SettingsManagerAiCommentProviderPreferencesPort().write(
                m_provider
                );
        if (!restored.hasValue())
        {
            qWarning().noquote()
                << QString::fromStdString(restored.error().message);
        }
        SettingsManager::instance().sync();
    }

    AiCommentProviderPreferenceRestorer(
        const AiCommentProviderPreferenceRestorer&
        ) = delete;
    AiCommentProviderPreferenceRestorer& operator=(
        const AiCommentProviderPreferenceRestorer&
        ) = delete;

private:
    ClassMngr::Next::Application::AiCommentProvider m_provider;
};
}

class SpeakingEvalBatchReportServiceTests : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void speakingEvalModelDuplicateValidationPreservesRowsAndIncompleteNames();
    void safeFileNameUsesStudentNamesAndRemovesReservedCharacters();
    void defaultOutputDirectoryIncludesClassScheduleAndEvaluation();
    void defaultOutputDirectoryProjectsMixedStartTimes();
    void defaultOutputDirectoryNormalizesClassScheduleTime_data();
    void defaultOutputDirectoryNormalizesClassScheduleTime();
    void batchArchivePathUsesOutputFolderName();
    void zipWriterRejectsMissingAndDuplicateEntries();
    void nextArchiveOutputUsesInjectedWriter_data();
    void nextArchiveOutputUsesInjectedWriter();
    void reportDateUsesShortMonthsForStandardTemplate();
    void internalRendererCreatesReadablePdf();
    void batchCanKeepIndividualPdfFiles();
    void postCommitPrintOutcomesRetainCommittedOutput_data();
    void postCommitPrintOutcomesRetainCommittedOutput();
    void preCommitCancellationHasNoSavedOutput();
    void operationStagingDirectoryIsRemovedAfterSuccessFailureAndCancel();
    void deterministicPowerPointAdapterStagesAndCommitsBatchFiles();
    void powerPointPortRejectsUnavailableAndIncompleteOutput_data();
    void powerPointPortRejectsUnavailableAndIncompleteOutput();
    void qtPowerPointAdapterReleasesWorkspace_data();
    void qtPowerPointAdapterReleasesWorkspace();
    void powerPointProcessRunnerHandlesFailuresAndCancellation_data();
    void powerPointProcessRunnerHandlesFailuresAndCancellation();

    void batchExportPresentationSurfacesCommittedOutput();
    void existingBatchArchiveRequiresOverwritePermission();
    void duplicateBatchFileNamesAreRejected();
    void caseOnlyBatchFileNamesAreRejected_data();
    void caseOnlyBatchFileNamesAreRejected();
    void internalPdfMatchesWidgetRendering_data();
    void internalPdfMatchesWidgetRendering();
    void legacyAndNextOutputPathsMatchForStandardAndAdvanced();
    void singleReportCanBeSavedToAnExactFilePath();
    void overwriteExistingReportWhenAllowed();
    void failedBackupRestorationDuringPreparationPreservesBackup();
    void failedBackupRestorationDuringCopyPreservesBackup();
    void failedBackupRestorationDuringFinalizationPreservesBackup();
    void existingBackupIsNeverOverwritten();
    void previewDialogOffersActionsForTheSelectedReport();
    void selectedSourceRowMapsToItsFilteredReport();
    void reportContentProjectionUsesUnsavedRowsAndKeepsDtoContext();
    void previewDialogOnlyScrollsTheReport();
    void privateNotesAreSplitAndSaved();
    void privateNotesAutomaticallyContinueBullets();
    void aiBatchResponseParserHandlesPartialAndMalformedBlocks();
    void aiBatchResponseParserHandlesThreeDigitCandidateIds();
    void aiBatchDialogDisplaysEligibilityReasonsAndCheckState();
    void aiBatchDialogUsesKoreanNameWhenEnglishNameIsBlank();
    void aiBatchDialogAssessesCommentQualityAndPreservesStatuses();
    void aiBatchDialogSelectsEligibleStudentsAndReviewsValidComments();
    void aiBatchDialogReviewsFullClassMaximumInOrder();
    void aiBatchDialogRedactsUncheckedClassmateNames();
    void aiBatchDialogRedactsOverlappingUncheckedClassmateName();
    void aiBatchDialogAppliesOnlyRecheckedReadyComment();
    void aiBatchDialogCopyOpenCopiesPromptAndOpensGemini();
    void aiBatchDialogCopyPromptCopiesWithoutOpeningUrl();
    void aiBatchDialogSelectionChangesClearGeneratedReviewState();
    void aiBatchDialogDisablesPromptWhenNoReportsAreIncluded();
    void aiBatchDialogResponseEditsClearStaleReviewState();
    void aiBatchDialogClearingResponseClearsStaleReviewState();
    void aiBatchDialogParsesDuplicateMalformedAndUnknownBlocks();
    void aiBatchDialogAppliesValidCommentWhenOtherBlockIsMissing();
    void aiBatchDialogKeepsOriginalIdsAcrossIneligibleReport();
    void aiBatchDialogProjectsPreferredCommentLengthBoundary();
    void aiBatchDialogConfirmsAcceptedCommentOverwrites();
    void aiBatchDialogCancelDiscardsReadyComment();
    void aiBatchDialogRepairsMalformedReviewComment();
    void aiPromptButtonsRequireCompleteInput();
    void aiPromptPreviewCopiesAnAnonymousPrompt();
    void aiPromptPreviewCopyOpenLabelTracksSelectedProvider();
    void aiPromptPreviewCopyOpenCopiesPromptAndOpensProvider();
    void aiPromptPreviewCopyOpenUsesCustomWebsiteUrl();
    void aiPromptPreviewCopyOpenUsesGeminiUrl();
    void aiPromptPreviewCopyOpenUsesClaudeUrl();
    void aiPromptPreviewCopyOpenUsesCopilotUrl();
    void pastedAiCommentsReplaceStudentPlaceholder();
    void notesDialogShowsNotesBesideEachOtherAndCommentBelow();
    void notesDialogPreservesUntouchedValuesAndFocusesClickedSection();
    void notesDialogEnforcesCommentLimitAndUpdatesCounter();
    void notesDialogClearsOnlyCommentAfterConfirmation();
    void commentsAndNotesCellsUseTheCombinedDialog();
    void powerPointAvailabilityMessageIsAvailable();
    void mixedPowerPointTemplatesAreRejected();
    void generatedAssetsMatchSvgSourcesWhenEnabled();
    void powerPointOwnershipPolicyRejectsPreExistingProcessIds();
    void windowsPowerPointScriptUsesMsoTriStateValues();
    void powerPointRendererCreatesReadablePdfWhenAvailable_data();
    void powerPointRendererCreatesReadablePdfWhenAvailable();
    void powerPointBatchCancellationLeavesNoFilesWhenAvailable();

private:
    enum class PrintOutputKind
    {
        PrintOnly,
        IndividualPdf,
        ArchiveOnly,
        ArchiveAndIndividualPdfs
    };

    QTemporaryDir m_settingsRoot;
};

void SpeakingEvalBatchReportServiceTests::initTestCase()
{
    FontManager::applyGlobalFont(*qApp, QStringLiteral("en_US"));
    QVERIFY(m_settingsRoot.isValid());
    qputenv(
        "CLASSMNGR_SETTINGS_ROOT",
        m_settingsRoot.path().toUtf8()
        );
    SettingsManager::instance().clear();
}

void SpeakingEvalBatchReportServiceTests::
speakingEvalModelDuplicateValidationPreservesRowsAndIncompleteNames()
{
    const int englishColumn = SpeakingEval::toInt(
        SpeakingEvalColumn::EnglishName
        );
    const int koreanColumn = SpeakingEval::toInt(
        SpeakingEvalColumn::KoreanName
        );
    const QString koreanName =
        QString::fromUtf8("\xEA\xB9\x80\xEB\xAF\xBC\xEC\x88\x98");
    SpeakingEvalRows rows = SpeakingEval::emptyRows();
    rows[0][englishColumn] = QStringLiteral("Amy");
    rows[0][koreanColumn] = koreanName;
    rows[1][englishColumn] = QStringLiteral("Amy");
    rows[1][koreanColumn] = koreanName;
    rows[2][englishColumn] = QStringLiteral("Amy");
    rows[2][koreanColumn] = koreanName + QStringLiteral("(A)");
    rows[3][englishColumn] = QStringLiteral("Amy");

    SpeakingEvalModel model;
    model.loadData(rows);

    const QString firstDuplicateMessage =
        QStringLiteral("Duplicate student name pair. Also used on row(s): 2.");
    const QString secondDuplicateMessage =
        QStringLiteral("Duplicate student name pair. Also used on row(s): 1.");
    QVERIFY(
        model.errorsForCell(0, englishColumn).contains(firstDuplicateMessage)
        );
    QVERIFY(
        model.errorsForCell(0, koreanColumn).contains(firstDuplicateMessage)
        );
    QVERIFY(
        model.errorsForCell(1, englishColumn).contains(secondDuplicateMessage)
        );
    QVERIFY(
        model.errorsForCell(1, koreanColumn).contains(secondDuplicateMessage)
        );
    QVERIFY(model.errorsForCell(2, englishColumn).isEmpty());
    QVERIFY(model.errorsForCell(2, koreanColumn).isEmpty());
}

void SpeakingEvalBatchReportServiceTests::safeFileNameUsesStudentNamesAndRemovesReservedCharacters()
{
    QCOMPARE(
        SpeakingEvalBatchReportService::safeFileName(
            QStringLiteral("Jane: Doe"),
            QStringLiteral("김/철수")
            ),
        QStringLiteral("Jane- Doe (김-철수).pdf")
        );
}

void SpeakingEvalBatchReportServiceTests::defaultOutputDirectoryIncludesClassScheduleAndEvaluation()
{
    ClassInfo classInfo;
    classInfo.classGrade = QStringLiteral("E5");
    classInfo.classLevel = QStringLiteral("Zeus");
    classInfo.classTimes = {
        { QStringLiteral("Monday"), QStringLiteral("4:00 PM"), QStringLiteral("4:50 PM") },
        { QStringLiteral("Wednesday"), QStringLiteral("4:00 PM"), QStringLiteral("4:50 PM") }
    };

    QCOMPARE(
        SpeakingEvalBatchReportService::defaultOutputDirectory(
            classInfo,
            QStringLiteral("Winter"),
            QStringLiteral("C:/Documents")
            ),
        QDir::cleanPath(
            QStringLiteral("C:/Documents/DYB/SpeakingEvals/E5 Zeus (MW - 4pm)/Winter")
            )
        );
}

void SpeakingEvalBatchReportServiceTests::
defaultOutputDirectoryProjectsMixedStartTimes()
{
    ClassInfo classInfo;
    classInfo.classGrade = QStringLiteral("E5");
    classInfo.classLevel = QStringLiteral("Zeus");
    classInfo.classTimes = {
        { QStringLiteral("Monday"), QStringLiteral("4:07 PM"), QStringLiteral("4:50 PM") },
        { QStringLiteral("Wednesday"), QStringLiteral("5:07 PM"), QStringLiteral("5:50 PM") }
    };

    QCOMPARE(
        SpeakingEvalBatchReportService::defaultOutputDirectory(
            classInfo,
            QStringLiteral("Winter"),
            QStringLiteral("C:/Documents")
            ),
        QDir::cleanPath(
            QStringLiteral(
                "C:/Documents/DYB/SpeakingEvals/E5 Zeus (M - 4-07pm, W - 5-07pm)/Winter"
                )
            )
        );
}

void SpeakingEvalBatchReportServiceTests::
    defaultOutputDirectoryNormalizesClassScheduleTime_data()
{
    QTest::addColumn<QString>("startTime");
    QTest::addColumn<QString>("expectedTime");

    QTest::newRow("hour minute am pm spaced")
        << QStringLiteral("4:07 PM") << QStringLiteral("4-07pm");
    QTest::newRow("hour minute am pm compact")
        << QStringLiteral("4:07PM") << QStringLiteral("4-07pm");
    QTest::newRow("padded hour minute am pm spaced")
        << QStringLiteral("04:07 PM") << QStringLiteral("4-07pm");
    QTest::newRow("padded hour minute am pm compact")
        << QStringLiteral("04:07PM") << QStringLiteral("4-07pm");
    QTest::newRow("24 hour")
        << QStringLiteral("9:07") << QStringLiteral("9-07am");
    QTest::newRow("padded 24 hour")
        << QStringLiteral("09:07") << QStringLiteral("9-07am");
    QTest::newRow("surrounding whitespace")
        << QStringLiteral("  4:07 PM  ") << QStringLiteral("4-07pm");
    QTest::newRow("malformed fallback")
        << QStringLiteral(" No Time ") << QStringLiteral("notime");
}

void SpeakingEvalBatchReportServiceTests::
    defaultOutputDirectoryNormalizesClassScheduleTime()
{
    QFETCH(QString, startTime);
    QFETCH(QString, expectedTime);

    ClassInfo classInfo;
    classInfo.classGrade = QStringLiteral("E5");
    classInfo.classLevel = QStringLiteral("Zeus");
    classInfo.classTimes = {
        { QStringLiteral("Monday"), startTime, QStringLiteral("4:50 PM") }
    };

    QCOMPARE(
        SpeakingEvalBatchReportService::defaultOutputDirectory(
            classInfo,
            QStringLiteral("Winter"),
            QStringLiteral("C:/Documents")
            ),
        QDir::cleanPath(
            QStringLiteral(
                "C:/Documents/DYB/SpeakingEvals/E5 Zeus (M - %1)/Winter"
                ).arg(expectedTime)
            )
        );
}

void SpeakingEvalBatchReportServiceTests::batchArchivePathUsesOutputFolderName()
{
    QCOMPARE(
        SpeakingEvalBatchReportService::batchArchivePath(
            QStringLiteral("C:/Documents/Speaking Evals/Winter")
            ),
        QDir::cleanPath(
            QStringLiteral(
                "C:/Documents/Speaking Evals/Winter/Winter.zip"
                )
            )
        );
}

void SpeakingEvalBatchReportServiceTests::
    zipWriterRejectsMissingAndDuplicateEntries()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());

    const QString archivePath =
        QDir(directory.path()).filePath(
            QStringLiteral("Reports.zip")
            );
    QString errorMessage;
    QVERIFY(
        !ZipArchiveWriter::writeArchive(
            archivePath,
            {
                {
                    QDir(directory.path()).filePath(
                        QStringLiteral("missing.pdf")
                        ),
                    QStringLiteral("Missing.pdf")
                }
            },
            &errorMessage
            )
        );
    QVERIFY(!errorMessage.isEmpty());
    QVERIFY(!QFileInfo::exists(archivePath));

    const QString sourcePath =
        QDir(directory.path()).filePath(
            QStringLiteral("report.pdf")
            );
    QFile source(sourcePath);
    QVERIFY(source.open(QIODevice::WriteOnly));
    QVERIFY(source.write("%PDF-test") > 0);
    source.close();

    errorMessage.clear();
    QVERIFY(
        !ZipArchiveWriter::writeArchive(
            archivePath,
            {
                { sourcePath, QStringLiteral("Same.pdf") },
                { sourcePath, QStringLiteral("Same.pdf") }
            },
            &errorMessage
            )
        );
    QVERIFY(!errorMessage.isEmpty());
    QVERIFY(!QFileInfo::exists(archivePath));
}

void SpeakingEvalBatchReportServiceTests::nextArchiveOutputUsesInjectedWriter_data()
{
    QTest::addColumn<QString>("mode");
    QTest::addColumn<bool>("keepIndividual");
    for (const char* mode : {"completed", "failed", "missing", "canceled"})
        for (const bool keep : {false, true})
            QTest::newRow(qPrintable(QString::fromLatin1(mode)
                + (keep ? QStringLiteral("-individual") : QStringLiteral("-archive-only"))))
                << QString::fromLatin1(mode) << keep;
}

void SpeakingEvalBatchReportServiceTests::nextArchiveOutputUsesInjectedWriter()
{
    QFETCH(QString, mode);
    QFETCH(bool, keepIndividual);
    namespace Service = SpeakingEvalBatchReportService;
    using ClassMngr::Next::Application::ReportJobPhase;
    QTemporaryDir output;
    QVERIFY(output.isValid());
    Service::Request request;
    SpeakingEvalReportData first;
    first.englishName = QStringLiteral("Zulu / First");
    first.koreanName = QStringLiteral("첫학생");
    SpeakingEvalReportData second;
    second.englishName = QStringLiteral("Alpha Second");
    request.reports = {{first.englishName, first}, {second.englishName, second}};
    request.savePdf = true;
    request.keepIndividualPdfFiles = keepIndividual;
    request.overwriteExisting = true;
    request.outputDirectory = output.path();
    request.printReports = mode != QStringLiteral("completed");
    QString staging;
    request.stagingDirectoryCreated = [&](const QString& path) { staging = path; };
    QStringList renderedPaths;
    QList<QByteArray> renderedBytes;
    request.internalRenderer = [&](const SpeakingEvalReportData& report,
        const QString& path, QString*) {
        const QByteArray bytes = QByteArrayLiteral("%PDF-fixture-") + report.englishName.toUtf8();
        QFile pdf(path);
        if (!pdf.open(QIODevice::WriteOnly) || pdf.write(bytes) != bytes.size()) return false;
        renderedPaths.append(path);
        renderedBytes.append(bytes);
        return true;
    };
    request.progressCallback = [&](int completed, int total, const QString&) {
        return mode != QStringLiteral("canceled") || completed != total;
    };
    const QString targetArchive = Service::batchArchivePath(output.path());
    const QByteArray originalArchive = QByteArrayLiteral("Existing archive remains until commit.");
    QFile existing(targetArchive);
    QVERIFY(existing.open(QIODevice::WriteOnly));
    QCOMPARE(existing.write(originalArchive), originalArchive.size());
    existing.close();

    int writerCalls = 0;
    QString receivedArchivePath;
    QList<ArchiveWritePort::Entry> receivedEntries;
    QList<QByteArray> receivedBytes;
    const auto writer = std::make_shared<CallbackArchiveWritePort>();
    const auto zipWriter = makeZipArchiveWritePort();
    const QString archiveError = QStringLiteral("Synthetic ZIP write failure.");
    bool partialArchiveWritten = false;
    writer->write = [&](const QString& path, const QList<ArchiveWritePort::Entry>& entries,
        QString* error) {
        ++writerCalls;
        receivedArchivePath = path;
        receivedEntries = entries;
        for (const auto& entry : entries)
        {
            QFile source(entry.sourcePath);
            receivedBytes.append(source.open(QIODevice::ReadOnly) ? source.readAll() : QByteArray{});
        }
        if (mode == QStringLiteral("failed"))
        {
            // Partial adapter output must never reach the final destination.
            QFile partial(path);
            partialArchiveWritten = partial.open(QIODevice::WriteOnly)
                && partial.write("partial ZIP") == 11;
            if (error) *error = archiveError;
            return false;
        }
        return zipWriter->writeArchive(path, entries, error);
    };
    ClassMngr::Next::Output::SpeakingEvaluationReportRunActions actions;
    if (mode != QStringLiteral("missing")) actions.archiveWriter = writer;
    int printCalls = 0;
    actions.printOperationFactory = [&]() -> std::unique_ptr<ClassMngr::Next::Platform::PdfPrintOperation> {
        ++printCalls;
        return {};
    };
    const auto result = ClassMngr::Next::Output::runSpeakingEvaluationReports(request, actions);
    QCOMPARE(result.attempts, 1);
    QCOMPARE(printCalls, 0);
    if (mode == QStringLiteral("failed")) QVERIFY(partialArchiveWritten);
    QCOMPARE(renderedPaths.size(), 2);
    QCOMPARE(writerCalls, mode == QStringLiteral("completed") || mode == QStringLiteral("failed") ? 1 : 0);
    if (writerCalls)
    {
        QCOMPARE(receivedArchivePath, QDir(staging).filePath(QStringLiteral("reports.zip")));
        QCOMPARE(receivedEntries.size(), 2);
        QCOMPARE(receivedBytes, renderedBytes);
        for (int index = 0; index < receivedEntries.size(); ++index)
        {
            QCOMPARE(receivedEntries.at(index).sourcePath, renderedPaths.at(index));
            QCOMPARE(receivedEntries.at(index).archiveName, Service::safeFileName(
                request.reports.at(index).report.englishName, request.reports.at(index).report.koreanName));
        }
    }
    QVERIFY(!staging.isEmpty());
    QVERIFY(!QFileInfo::exists(staging));
    QVERIFY(existing.open(QIODevice::ReadOnly));
    if (mode == QStringLiteral("completed"))
    {
        QCOMPARE(result.output.status, DocumentOutputStatus::Completed);
        QCOMPARE(result.job.phase(), ReportJobPhase::Completed);
        QCOMPARE(result.output.savedArchivePath, targetArchive);
        QCOMPARE(result.output.savedPdfPaths.size(), keepIndividual ? 2 : 0);
        const auto entries = storedZipEntries(targetArchive);
        QCOMPARE(entries.size(), 2);
        for (int index = 0; index < receivedEntries.size(); ++index)
            QCOMPARE(entries.value(receivedEntries.at(index).archiveName), renderedBytes.at(index));
        for (int index = 0; index < result.output.savedPdfPaths.size(); ++index)
        {
            QFile pdf(result.output.savedPdfPaths.at(index));
            QVERIFY(pdf.open(QIODevice::ReadOnly));
            QCOMPARE(pdf.readAll(), renderedBytes.at(index));
        }
    }
    else
    {
        const bool canceled = mode == QStringLiteral("canceled");
        QCOMPARE(result.output.status, canceled ? DocumentOutputStatus::Canceled : DocumentOutputStatus::Failed);
        QCOMPARE(result.job.phase(), canceled ? ReportJobPhase::Canceled : ReportJobPhase::Failed);
        QCOMPARE(result.output.message, canceled ? QStringLiteral("Report export was canceled.")
            : mode == QStringLiteral("missing") ? QStringLiteral("The ZIP archive operation is unavailable.") : archiveError);
        if (!canceled)
        {
            QVERIFY(result.job.error().has_value());
            QCOMPARE(QString::fromStdString(result.job.error()->message), result.output.message);
        }
        QVERIFY(result.output.savedArchivePath.isEmpty());
        QVERIFY(result.output.savedPdfPaths.isEmpty());
        QCOMPARE(existing.readAll(), originalArchive);
    }
    QCOMPARE(QDir(output.path()).entryList(QDir::Files).size(),
        mode == QStringLiteral("completed") && keepIndividual ? 3 : 1);
}

void SpeakingEvalBatchReportServiceTests::
    reportDateUsesShortMonthsForStandardTemplate()
{
    const QStringList expected{
        QStringLiteral("Jan. 2026"),
        QStringLiteral("Feb. 2026"),
        QStringLiteral("Mar. 2026"),
        QStringLiteral("Apr. 2026"),
        QStringLiteral("May 2026"),
        QStringLiteral("June 2026"),
        QStringLiteral("July 2026"),
        QStringLiteral("Aug. 2026"),
        QStringLiteral("Sep. 2026"),
        QStringLiteral("Oct. 2026"),
        QStringLiteral("Nov. 2026"),
        QStringLiteral("Dec. 2026")
    };

    for (int month = 1; month <= 12; ++month)
    {
        QCOMPARE(
            speakingEvalReportDate(
                QDate(2026, month, 1),
                SpeakingEvalReportTemplate::Standard
                ),
            expected.at(month - 1)
            );
    }

    QCOMPARE(
        speakingEvalReportDate(
            QDate(2026, 7, 1),
            SpeakingEvalReportTemplate::Advanced
            ),
        QStringLiteral("Jul. 2026")
        );
}

void SpeakingEvalBatchReportServiceTests::internalRendererCreatesReadablePdf()
{
    QTemporaryDir outputDirectory;
    QVERIFY(outputDirectory.isValid());

    SpeakingEvalReportData data;
    data.englishName = QStringLiteral("Gildong");
    data.koreanName = QStringLiteral("\uD64D\uAE38\uB3D9");
    data.classLabel = QStringLiteral("E6 Gaia");
    data.nativeTeacher = QStringLiteral("Aristotle");
    data.koreanTeacher = QStringLiteral("\uC1A1\uC624\uD604");
    data.date = QStringLiteral("July 2026");
    data.comments = QStringLiteral("Prepared and confident.");
    data.scores = {
        QStringLiteral("A+"),
        QStringLiteral("A"),
        QStringLiteral("B+"),
        QStringLiteral("B"),
        QStringLiteral("C"),
        QStringLiteral("A+")
    };

    SpeakingEvalBatchReportService::Request request;
    SpeakingEvalReportData advancedData = data;
    advancedData.englishName = QStringLiteral("Athena Student");
    advancedData.classLabel = QStringLiteral("E5 Athena");
    advancedData.date = QStringLiteral("Jul. 2026");
    advancedData.reportTemplate =
        SpeakingEvalReportTemplate::Advanced;
    request.reports = {
        { QStringLiteral("Gildong (\uD64D\uAE38\uB3D9)"), data },
        { QStringLiteral("Athena Student"), advancedData }
    };
    request.savePdf = true;
    request.outputDirectory = outputDirectory.path();

    const SpeakingEvalBatchReportService::Result result =
        SpeakingEvalBatchReportService::exportReports(request);

    QVERIFY2(
        result.status == SpeakingEvalBatchReportService::Status::Completed,
        qPrintable(result.message)
        );
    QVERIFY(result.savedPdfPaths.isEmpty());
    QCOMPARE(
        result.savedArchivePath,
        SpeakingEvalBatchReportService::batchArchivePath(
            outputDirectory.path()
            )
        );
    QVERIFY(QFileInfo::exists(result.savedArchivePath));
    QCOMPARE(
        QDir(outputDirectory.path()).entryList(
            QDir::Files | QDir::NoDotAndDotDot
            ),
        QStringList{
            QFileInfo(result.savedArchivePath).fileName()
        }
        );

    const QHash<QString, QByteArray> entries =
        storedZipEntries(result.savedArchivePath);
    QCOMPARE(entries.size(), 2);
    const QStringList expectedNames{
        SpeakingEvalBatchReportService::safeFileName(
            data.englishName,
            data.koreanName
            ),
        SpeakingEvalBatchReportService::safeFileName(
            advancedData.englishName,
            advancedData.koreanName
            )
    };
    for (const QString& fileName : expectedNames)
    {
        QVERIFY(entries.contains(fileName));
        QVERIFY(entries.value(fileName).startsWith("%PDF"));

        QBuffer pdfBuffer;
        pdfBuffer.setData(entries.value(fileName));
        QVERIFY(pdfBuffer.open(QIODevice::ReadOnly));
        QPdfDocument document;
        document.load(&pdfBuffer);
        QCOMPARE(document.error(), QPdfDocument::Error::None);
        QCOMPARE(document.status(), QPdfDocument::Status::Ready);
        QCOMPARE(document.pageCount(), 1);
    }
}

void SpeakingEvalBatchReportServiceTests::batchCanKeepIndividualPdfFiles()
{
    QTemporaryDir outputDirectory;
    QVERIFY(outputDirectory.isValid());

    SpeakingEvalReportData first =
        goldenReportData(SpeakingEvalReportTemplate::Standard);
    first.englishName = QStringLiteral("First Student");
    first.koreanName = QStringLiteral("첫학생");
    SpeakingEvalReportData second = first;
    second.englishName = QStringLiteral("Second Student");
    second.koreanName = QStringLiteral("둘째학생");

    SpeakingEvalBatchReportService::Request request;
    request.reports = {
        { first.englishName, first },
        { second.englishName, second }
    };
    request.savePdf = true;
    request.keepIndividualPdfFiles = true;
    request.outputDirectory = outputDirectory.path();

    const SpeakingEvalBatchReportService::Result result =
        SpeakingEvalBatchReportService::exportReports(request);
    QVERIFY2(
        result.status == SpeakingEvalBatchReportService::Status::Completed,
        qPrintable(result.message)
        );
    QCOMPARE(result.savedPdfPaths.size(), 2);
    QVERIFY(QFileInfo::exists(result.savedArchivePath));

    const QHash<QString, QByteArray> entries =
        storedZipEntries(result.savedArchivePath);
    QCOMPARE(entries.size(), 2);
    for (const QString& pdfPath : result.savedPdfPaths)
    {
        QFile pdf(pdfPath);
        QVERIFY(pdf.open(QIODevice::ReadOnly));
        QCOMPARE(
            entries.value(QFileInfo(pdfPath).fileName()),
            pdf.readAll()
            );
    }
}

void SpeakingEvalBatchReportServiceTests::
    postCommitPrintOutcomesRetainCommittedOutput_data()
{
    QTest::addColumn<int>("printStatus");
    QTest::addColumn<int>("outputKind");

    const int canceled =
        static_cast<int>(DocumentOutputStatus::Canceled);
    const int failed =
        static_cast<int>(DocumentOutputStatus::Failed);
    using OutputKind = PrintOutputKind;
    QTest::newRow("canceled-print-only")
        << canceled << static_cast<int>(OutputKind::PrintOnly);
    QTest::newRow("failed-print-only")
        << failed << static_cast<int>(OutputKind::PrintOnly);
    QTest::newRow("canceled-individual-pdf")
        << canceled << static_cast<int>(OutputKind::IndividualPdf);
    QTest::newRow("failed-individual-pdf")
        << failed << static_cast<int>(OutputKind::IndividualPdf);
    QTest::newRow("canceled-archive-only")
        << canceled << static_cast<int>(OutputKind::ArchiveOnly);
    QTest::newRow("failed-archive-only")
        << failed << static_cast<int>(OutputKind::ArchiveOnly);
    QTest::newRow("canceled-archive-and-individual")
        << canceled << static_cast<int>(OutputKind::ArchiveAndIndividualPdfs);
    QTest::newRow("failed-archive-and-individual")
        << failed << static_cast<int>(OutputKind::ArchiveAndIndividualPdfs);
}

void SpeakingEvalBatchReportServiceTests::
    postCommitPrintOutcomesRetainCommittedOutput()
{
    QFETCH(int, printStatus);
    QFETCH(int, outputKind);

    QTemporaryDir outputDirectory;
    QVERIFY(outputDirectory.isValid());

    const PrintOutputKind kind =
        static_cast<PrintOutputKind>(outputKind);
    const int reportCount =
        kind == PrintOutputKind::IndividualPdf ? 1 : 2;

    QList<SpeakingEvalBatchReportService::StudentReport> reports;
    for (int index = 0; index < reportCount; ++index)
    {
        SpeakingEvalReportData report =
            goldenReportData(SpeakingEvalReportTemplate::Standard);
        report.englishName =
            index == 0
                ? QStringLiteral("First Print Outcome Student")
                : QStringLiteral("Second Print Outcome Student");
        reports.append({ report.englishName, report });
    }

    SpeakingEvalBatchReportService::Request request;
    request.reports = reports;
    request.printReports = true;
    request.savePdf = kind != PrintOutputKind::PrintOnly;
    request.keepIndividualPdfFiles =
        kind == PrintOutputKind::IndividualPdf
        || kind == PrintOutputKind::ArchiveAndIndividualPdfs;
    request.outputDirectory = outputDirectory.path();

    int printerCallCount = 0;
    QStringList stagedPathsSeenByPrinter;
    QString printTitleSeenByPrinter;
    bool stagedPathsWereAvailable = false;
    const QString printError = QStringLiteral("The printer rejected the job.");
    request.printCallback = [printStatus, printError, &printerCallCount,
        &stagedPathsSeenByPrinter, &printTitleSeenByPrinter,
        &stagedPathsWereAvailable](QWidget*, const QStringList& stagedPaths,
        const QString& printTitle)
    {
        ++printerCallCount;
        stagedPathsSeenByPrinter = stagedPaths;
        printTitleSeenByPrinter = printTitle;
        stagedPathsWereAvailable = !stagedPaths.isEmpty();
        for (const QString& path : stagedPaths)
        {
            stagedPathsWereAvailable = stagedPathsWereAvailable
                && QFileInfo(path).isFile() && QFileInfo(path).size() > 0;
        }
        return DocumentOutputResult{
            static_cast<DocumentOutputStatus>(printStatus),
            printError,
            {},
            {}
        };
    };

    const SpeakingEvalBatchReportService::Result result =
        SpeakingEvalBatchReportService::exportReports(request);
    const DocumentOutputStatus expectedStatus =
        static_cast<DocumentOutputStatus>(printStatus);
    QCOMPARE(result.status, expectedStatus);
    QVERIFY(!result.succeeded());
    QCOMPARE(printerCallCount, 1);
    QVERIFY(stagedPathsWereAvailable);
    QCOMPARE(stagedPathsSeenByPrinter.size(), reportCount);
    QCOMPARE(printTitleSeenByPrinter, reportCount == 1
        ? QStringLiteral("Print Speaking Evaluation Report")
        : QStringLiteral("Print Speaking Evaluation Reports"));
    for (int index = 0; index < stagedPathsSeenByPrinter.size(); ++index)
    {
        QCOMPARE(QFileInfo(stagedPathsSeenByPrinter.at(index)).fileName(),
            SpeakingEvalBatchReportService::safeFileName(
                reports.at(index).report.englishName,
                reports.at(index).report.koreanName));
        QVERIFY(!QFileInfo::exists(stagedPathsSeenByPrinter.at(index)));
    }
    if (expectedStatus == DocumentOutputStatus::Failed)
    {
        QCOMPARE(result.message, printError);
    }

    QStringList expectedPdfPaths;
    QString expectedArchivePath;
    if (kind == PrintOutputKind::IndividualPdf
        || kind == PrintOutputKind::ArchiveAndIndividualPdfs)
    {
        for (const auto& student : reports)
        {
            expectedPdfPaths.append(
                QDir(outputDirectory.path()).filePath(
                    SpeakingEvalBatchReportService::safeFileName(
                        student.report.englishName,
                        student.report.koreanName
                        )
                    )
                );
        }
    }
    if (kind == PrintOutputKind::ArchiveOnly
        || kind == PrintOutputKind::ArchiveAndIndividualPdfs)
    {
        expectedArchivePath =
            SpeakingEvalBatchReportService::batchArchivePath(
                outputDirectory.path()
                );
    }
    if (expectedStatus == DocumentOutputStatus::Canceled
        && expectedPdfPaths.isEmpty()
        && expectedArchivePath.isEmpty())
    {
        QCOMPARE(result.message, QStringLiteral("Report export was canceled."));
    }
    else if (expectedStatus == DocumentOutputStatus::Canceled)
    {
        QCOMPARE(
            result.message,
            QStringLiteral(
                "Printing was canceled after the reports were saved."
                )
            );
    }
    QCOMPARE(result.savedPdfPaths, expectedPdfPaths);
    QCOMPARE(result.savedArchivePath, expectedArchivePath);

    for (const QString& savedPath : result.savedPdfPaths)
    {
        QVERIFY2(QFileInfo::exists(savedPath), qPrintable(savedPath));
        QVERIFY(
            !savedPath.contains(
                QStringLiteral("ClassMngr-speaking-evaluations-")
                )
            );
    }
    if (!result.savedArchivePath.isEmpty())
    {
        QVERIFY(QFileInfo::exists(result.savedArchivePath));
        QVERIFY(
            !result.savedArchivePath.contains(
                QStringLiteral("ClassMngr-speaking-evaluations-")
                )
            );
    }
}

void SpeakingEvalBatchReportServiceTests::preCommitCancellationHasNoSavedOutput()
{
    QTemporaryDir outputDirectory;
    QVERIFY(outputDirectory.isValid());

    SpeakingEvalReportData report =
        goldenReportData(SpeakingEvalReportTemplate::Standard);
    report.englishName = QStringLiteral("Canceled Before Commit");

    SpeakingEvalBatchReportService::Request request;
    request.reports = { { report.englishName, report } };
    request.savePdf = true;
    request.printReports = true;
    request.outputDirectory = outputDirectory.path();
    request.progressCallback = [](int, int, const QString&)
    {
        return false;
    };
    int printerCallCount = 0;
    request.printCallback = [&printerCallCount](
        QWidget*, const QStringList&, const QString&)
    {
        ++printerCallCount;
        return DocumentOutputResult{
            DocumentOutputStatus::Canceled,
            QStringLiteral("Print callback should not run."),
            {},
            {}
        };
    };

    const SpeakingEvalBatchReportService::Result result =
        SpeakingEvalBatchReportService::exportReports(request);

    QCOMPARE(result.status, DocumentOutputStatus::Canceled);
    QVERIFY(!result.succeeded());
    QVERIFY(result.savedPdfPaths.isEmpty());
    QVERIFY(result.savedArchivePath.isEmpty());
    QCOMPARE(result.message, QStringLiteral("Report export was canceled."));
    QCOMPARE(printerCallCount, 0);
    QVERIFY(
        QDir(outputDirectory.path()).entryList(
            QDir::Files | QDir::NoDotAndDotDot
            ).isEmpty()
        );
}

void SpeakingEvalBatchReportServiceTests::
operationStagingDirectoryIsRemovedAfterSuccessFailureAndCancel()
{
    const auto requestFor = [](const QString& outputDirectory)
    {
        SpeakingEvalBatchReportService::Request request;
        const SpeakingEvalReportData report =
            goldenReportData(SpeakingEvalReportTemplate::Standard);
        request.reports = {{report.englishName, report}};
        request.savePdf = true;
        request.outputDirectory = outputDirectory;
        return request;
    };
    const auto writePdf = [](const SpeakingEvalReportData&,
        const QString& path, QString* error)
    {
        QFile file(path);
        if (!file.open(QIODevice::WriteOnly)
            || file.write("%PDF-test") != 9)
        {
            if (error) *error = QStringLiteral("test renderer write failed");
            return false;
        }
        return true;
    };

    {
        QTemporaryDir outputDirectory;
        QVERIFY(outputDirectory.isValid());
        QString stagingPath;
        auto request = requestFor(outputDirectory.path());
        request.internalRenderer = writePdf;
        request.stagingDirectoryCreated = [&stagingPath](const QString& path) {
            stagingPath = path;
        };
        const auto result =
            SpeakingEvalBatchReportService::exportResolvedReports(request);
        QCOMPARE(result.status, SpeakingEvalBatchReportService::Status::Completed);
        QVERIFY(!stagingPath.isEmpty());
        QVERIFY(!QFileInfo::exists(stagingPath));
        QCOMPARE(result.savedPdfPaths.size(), 1);
        QVERIFY(QFileInfo::exists(result.savedPdfPaths.constFirst()));
    }

    {
        QTemporaryDir outputDirectory;
        QVERIFY(outputDirectory.isValid());
        QString stagingPath;
        auto request = requestFor(outputDirectory.path());
        request.internalRenderer = [](const SpeakingEvalReportData&,
            const QString&, QString* error)
        {
            if (error) *error = QStringLiteral("simulated renderer failure");
            return false;
        };
        request.stagingDirectoryCreated = [&stagingPath](const QString& path) {
            stagingPath = path;
        };
        const auto result =
            SpeakingEvalBatchReportService::exportResolvedReports(request);
        QCOMPARE(result.status,
            SpeakingEvalBatchReportService::Status::InternalRendererFailed);
        QVERIFY(!stagingPath.isEmpty());
        QVERIFY(!QFileInfo::exists(stagingPath));
        QVERIFY(QDir(outputDirectory.path()).entryList(
            QDir::Files | QDir::NoDotAndDotDot).isEmpty());
    }

    {
        QTemporaryDir outputDirectory;
        QVERIFY(outputDirectory.isValid());
        QString stagingPath;
        int rendererCalls = 0;
        auto request = requestFor(outputDirectory.path());
        request.internalRenderer = [&rendererCalls, writePdf](
            const SpeakingEvalReportData& report, const QString& path,
            QString* error)
        {
            ++rendererCalls;
            return writePdf(report, path, error);
        };
        request.progressCallback = [](int, int, const QString&) {
            return false;
        };
        request.stagingDirectoryCreated = [&stagingPath](const QString& path) {
            stagingPath = path;
        };
        const auto result =
            SpeakingEvalBatchReportService::exportResolvedReports(request);
        QCOMPARE(result.status, SpeakingEvalBatchReportService::Status::Canceled);
        QVERIFY(!stagingPath.isEmpty());
        QVERIFY(!QFileInfo::exists(stagingPath));
        QCOMPARE(rendererCalls, 0);
        QVERIFY(QDir(outputDirectory.path()).entryList(
            QDir::Files | QDir::NoDotAndDotDot).isEmpty());
    }
}

void SpeakingEvalBatchReportServiceTests::
deterministicPowerPointAdapterStagesAndCommitsBatchFiles()
{
    QTemporaryDir outputDirectory;
    QVERIFY(outputDirectory.isValid());
    QList<SpeakingEvalBatchReportService::StudentReport> reports;
    for (const QString& name : {QStringLiteral("One"), QStringLiteral("Two")})
    {
        auto report = goldenReportData(SpeakingEvalReportTemplate::Standard);
        report.englishName = name;
        reports.append({name, report});
    }

    QString stagingPath;
    QStringList stagedPaths;
    QList<int> progress;
    auto request = SpeakingEvalBatchReportService::Request{};
    request.reports = reports;
    request.renderer = SpeakingEvalBatchReportService::Renderer::PowerPoint;
    request.savePdf = true;
    request.keepIndividualPdfFiles = true;
    request.outputDirectory = outputDirectory.path();
    request.stagingDirectoryCreated = [&stagingPath](const QString& path) {
        stagingPath = path;
    };
    auto automation = std::make_shared<CallbackPowerPointPort>();
    request.powerPointAutomation = automation;
    request.progressCallback = [&](int completed, int, const QString&) { progress.append(completed); return true; };
    automation->render = [&stagedPaths](const SpeakingEvalPowerPointBatchRequest& batch)
    {
        stagedPaths = batch.outputPaths;
        for (int index = 0; index < batch.outputPaths.size(); ++index)
        {
            if (batch.progressCallback) batch.progressCallback(index, batch.outputPaths.size(), batch.reports.at(index).displayName);
            QFile file(batch.outputPaths.at(index));
            if (!file.open(QIODevice::WriteOnly)
                || file.write("%PDF-test") != 9)
            {
                return SpeakingEvalBatchReportService::Result{
                    SpeakingEvalBatchReportService::Status::Failed,
                    QStringLiteral("simulated PowerPoint write failure")};
            }
        }
        if (batch.progressCallback) batch.progressCallback(batch.outputPaths.size(), batch.outputPaths.size(), {});
        return SpeakingEvalBatchReportService::Result{
            SpeakingEvalBatchReportService::Status::Completed,
            QStringLiteral("PowerPoint adapter completed")};
    };

    const auto result =
        SpeakingEvalBatchReportService::exportResolvedReports(request);
    QCOMPARE(result.status, SpeakingEvalBatchReportService::Status::Completed);
    QVERIFY(!stagingPath.isEmpty());
    QVERIFY(!QFileInfo::exists(stagingPath));
    QCOMPARE(stagedPaths.size(), 2);
    QCOMPARE(progress, QList<int>({0, 1, 2}));
    QCOMPARE(result.savedPdfPaths.size(), 2);
    for (const QString& path : result.savedPdfPaths)
        QVERIFY(QFileInfo::exists(path));
    QVERIFY(QFileInfo::exists(result.savedArchivePath));
    QCOMPARE(storedZipEntries(result.savedArchivePath).size(), 2);
}

void SpeakingEvalBatchReportServiceTests::
    powerPointPortRejectsUnavailableAndIncompleteOutput_data()
{
    QTest::addColumn<QString>("mode");
    for (const char* mode : {"missing-port", "unavailable", "canceled", "failed", "missing-pdf", "empty-pdf"})
        QTest::newRow(mode) << QString::fromLatin1(mode);
}

void SpeakingEvalBatchReportServiceTests::
    powerPointPortRejectsUnavailableAndIncompleteOutput()
{
    QFETCH(QString, mode);
    QTemporaryDir output;
    QVERIFY(output.isValid());
    SpeakingEvalBatchReportService::Request request;
    request.reports = {{QStringLiteral("Fixture Student"), SpeakingEvalReportData{}}};
    request.renderer = SpeakingEvalBatchReportService::Renderer::PowerPoint;
    request.savePdf = true;
    request.outputDirectory = output.path();
    QString staging;
    request.stagingDirectoryCreated = [&](const QString& path) { staging = path; };
    int calls = 0;
    auto automation = std::make_shared<CallbackPowerPointPort>();
    automation->state.available = mode != QStringLiteral("unavailable");
    automation->render = [&](const SpeakingEvalPowerPointBatchRequest& batch) {
        ++calls;
        if (mode == QStringLiteral("canceled"))
            return DocumentOutputResult{DocumentOutputStatus::Canceled, QStringLiteral("Fixture canceled.")};
        if (mode == QStringLiteral("failed"))
            return DocumentOutputResult{DocumentOutputStatus::Failed, QStringLiteral("Fixture failed.")};
        if (mode == QStringLiteral("empty-pdf"))
        {
            QFile empty(batch.outputPaths.constFirst());
            if (!empty.open(QIODevice::WriteOnly))
                return DocumentOutputResult{DocumentOutputStatus::Failed, empty.errorString()};
        }
        return DocumentOutputResult{DocumentOutputStatus::Completed, {}};
    };
    if (mode != QStringLiteral("missing-port")) request.powerPointAutomation = automation;
    const auto result = SpeakingEvalBatchReportService::exportResolvedReports(request);
    QCOMPARE(result.status, mode == QStringLiteral("canceled")
        ? DocumentOutputStatus::Canceled : DocumentOutputStatus::Failed);
    if (mode == QStringLiteral("unavailable") || mode == QStringLiteral("missing-port"))
    {
        QCOMPARE(calls, 0);
        QVERIFY(staging.isEmpty());
    }
    else
    {
        QCOMPARE(calls, 1);
        QVERIFY(!staging.isEmpty());
        QVERIFY(!QFileInfo::exists(staging));
    }
    if (mode == QStringLiteral("unavailable"))
        QCOMPARE(result.message, automation->state.message);
    if (mode == QStringLiteral("failed"))
        QCOMPARE(result.message, QStringLiteral("Fixture failed."));
    if (mode.endsWith(QStringLiteral("pdf")))
        QVERIFY(result.message.contains(QStringLiteral("every report PDF")));
    QVERIFY(QDir(output.path()).entryList(QDir::Files | QDir::NoDotAndDotDot).isEmpty());
}

void SpeakingEvalBatchReportServiceTests::qtPowerPointAdapterReleasesWorkspace_data()
{
    QTest::addColumn<int>("host");
    QTest::addColumn<QString>("mode");
    for (const auto host : {QtSpeakingEvalPowerPoint::Host::Windows, QtSpeakingEvalPowerPoint::Host::MacOS})
        for (const char* mode : {"completed", "canceled", "failed", "missing-pdf", "empty-pdf", "cleanup-failed"})
            QTest::newRow(qPrintable(QString::number(static_cast<int>(host)) + QLatin1Char('-') + QString::fromLatin1(mode)))
                << static_cast<int>(host) << QString::fromLatin1(mode);
}

void SpeakingEvalBatchReportServiceTests::qtPowerPointAdapterReleasesWorkspace()
{
    QFETCH(int, host);
    QFETCH(QString, mode);
    QTemporaryDir root;
    QVERIFY(root.isValid());
    const QString documents = QDir(root.path()).filePath(QStringLiteral("documents"));
    const auto& layout = speakingEvalReportTemplateLayout(SpeakingEvalReportTemplate::Standard);
    const QString templatePath = QDir(documents).filePath(layout.powerPointResourcePath);
    QVERIFY(QDir().mkpath(QFileInfo(templatePath).absolutePath()));
    QFile templateFile(templatePath);
    QVERIFY(templateFile.open(QIODevice::WriteOnly));
    QCOMPARE(templateFile.write("fixture-template"), qint64(16));
    templateFile.close();
    const QString staging = QDir(root.path()).filePath(QStringLiteral("staging"));
    QVERIFY(QDir().mkpath(staging));
    SpeakingEvalReportData firstReport;
    firstReport.englishName = QStringLiteral("Zoë North");
    firstReport.koreanName = QString::fromUtf8("길동");
    firstReport.classLabel = QString::fromUtf8("영어 5");
    firstReport.nativeTeacher = QStringLiteral("Mina O’Neil");
    firstReport.koreanTeacher = QString::fromUtf8("박서준");
    firstReport.date = QStringLiteral("May 14, 2026");
    firstReport.comments = QString::fromUtf8("Said \"hello\"; 잘했어.\nSecond line.");
    firstReport.scores = {
        QStringLiteral("A+"), QStringLiteral("A"), QStringLiteral("B+"),
        QStringLiteral("B"), QStringLiteral("C"), QStringLiteral("A+")
    };
    const QString firstDisplayName = QString::fromUtf8("길동 (Zoë)");
    const QString secondDisplayName = QStringLiteral("Second");
    QList<SpeakingEvalBatchReportService::StudentReport> reports{
        {firstDisplayName, firstReport},
        {secondDisplayName, SpeakingEvalReportData{}}
    };
    const QStringList targets{
        QDir(staging).filePath(QStringLiteral("first.pdf")),
        QDir(staging).filePath(QStringLiteral("second.pdf"))};
    QStringList workspacePaths;
    QList<int> progress;
    int runnerCalls = 0;
    QtSpeakingEvalPowerPoint::Actions actions;
    actions.host = static_cast<QtSpeakingEvalPowerPoint::Host>(host);
    actions.availability = [] { return SpeakingEvalPowerPointAvailability{true, {}}; };
    actions.executable = [] { return QStringLiteral("fixture-host-executable"); };
    actions.workspaceRoot = QDir(root.path()).filePath(QStringLiteral("host-workspaces"));
    if (mode == QStringLiteral("cleanup-failed"))
        actions.releaseWorkspace = [](SpeakingEvalPowerPointWorkspace&, QString* error) {
            *error = QStringLiteral("Fixture workspace cleanup failed.");
            return false;
        };
    actions.workspaceCreated = [&](const QString& automation, const QString& presentation) {
        workspacePaths = {automation, presentation};
    };
    bool requestPreserved = false;
    bool hostPayloadPreserved = false;
    QString hostPayloadError;
    const auto selectedHost = actions.host;
    actions.run = [&](const QtSpeakingEvalPowerPoint::ProcessRequest& request, QString* error) {
        ++runnerCalls;
        requestPreserved = request.reports.size() == 2
            && request.timeoutPerReportMs == 5 * 60 * 1000
            && QFileInfo(request.arguments.constFirst()).fileName()
                == (selectedHost == QtSpeakingEvalPowerPoint::Host::Windows
                    ? QStringLiteral("-NoProfile") : QStringLiteral("export-batch.applescript"));
        const QString scriptPath = selectedHost == QtSpeakingEvalPowerPoint::Host::Windows
            ? request.arguments.value(5) : request.arguments.value(0);
        requestPreserved = requestPreserved && QFileInfo(scriptPath).isFile()
            && request.executable == QStringLiteral("fixture-host-executable")
            && request.reports.value(0).displayName == QString::fromUtf8("길동 (Zoë)")
            && request.reports.value(1).displayName == secondDisplayName;

        const auto recordPayloadCheck = [&](const bool passed, const QString& message) {
            if (!passed && hostPayloadError.isEmpty()) hostPayloadError = message;
            hostPayloadPreserved = hostPayloadPreserved && passed;
        };
        hostPayloadPreserved = true;
        const auto readFile = [](const QString& path) {
            QFile file(path);
            return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray{};
        };
        const QString script = QString::fromUtf8(readFile(scriptPath));
        const QString expectedPptxPath =
            QDir(workspacePaths.value(1)).filePath(QStringLiteral("report-template.pptx"));
        if (selectedHost == QtSpeakingEvalPowerPoint::Host::Windows)
        {
            const bool scriptHasContract =
                script.contains(QStringLiteral("Get-Content -LiteralPath $args[0] -Raw | ConvertFrom-Json"))
                && script.contains(QStringLiteral("$ppt.Presentations.Open("))
                && script.contains(QStringLiteral("$presentation.SaveAs($pdfPath, [int]32)"));
            recordPayloadCheck(scriptHasContract, QStringLiteral("Windows PowerShell script contract was incomplete."));
            const bool argumentContract = request.arguments.size() == 7
                && request.arguments.value(0) == QStringLiteral("-NoProfile")
                && request.arguments.value(1) == QStringLiteral("-NonInteractive")
                && request.arguments.value(2) == QStringLiteral("-ExecutionPolicy")
                && request.arguments.value(3) == QStringLiteral("Bypass")
                && request.arguments.value(4) == QStringLiteral("-File")
                && request.arguments.value(5) == scriptPath;
            recordPayloadCheck(argumentContract, QStringLiteral("Windows PowerShell arguments changed."));
            const auto windowsPath = [](QString path) {
                path.replace(QLatin1Char('/'), QLatin1Char('\\'));
                return path;
            };
            const QByteArray jobBytes = readFile(request.arguments.value(6));
            const bool hasUtf8Bom = jobBytes.startsWith(QByteArray::fromHex("efbbbf"));
            recordPayloadCheck(hasUtf8Bom, QStringLiteral("Windows job JSON no longer has its UTF-8 BOM."));
            QJsonParseError parseError;
            const QJsonDocument jobDocument = hasUtf8Bom
                ? QJsonDocument::fromJson(jobBytes.mid(3), &parseError) : QJsonDocument{};
            const QJsonObject job = jobDocument.object();
            const QJsonArray students = job.value(QStringLiteral("students")).toArray();
            const bool rootFieldsMatch = jobDocument.isObject()
                && parseError.error == QJsonParseError::NoError
                && job.value(QStringLiteral("pptxPath")).toString() == windowsPath(expectedPptxPath)
                && job.value(QStringLiteral("cancelPath")).toString() == windowsPath(request.cancelPath)
                && job.value(QStringLiteral("signaturePath")).toString().isEmpty()
                && job.value(QStringLiteral("scoreTableOnMaster")).toBool()
                && job.value(QStringLiteral("scoreTableName")).toString() == QStringLiteral("Grades & Scores")
                && job.value(QStringLiteral("minimumTableRows")).toInt() == 12
                && job.value(QStringLiteral("minimumTableColumns")).toInt() == 6
                && job.value(QStringLiteral("firstGradeColumn")).toInt() == 2
                && job.value(QStringLiteral("neutralFill")).toInt() == 217 + (217 << 8) + (217 << 16)
                && job.value(QStringLiteral("signatureLeft")).toDouble() == 374.0
                && job.value(QStringLiteral("signatureTop")).toDouble() == 731.0
                && job.value(QStringLiteral("signatureWidth")).toDouble() == 131.0
                && job.value(QStringLiteral("signatureHeight")).toDouble() == 26.0
                && job.value(QStringLiteral("signatureAlignsBottomLeft")).toBool()
                && students.size() == 2;
            recordPayloadCheck(rootFieldsMatch, QStringLiteral("Windows job JSON profile fields were missing or incorrect."));
            if (students.size() == 2)
            {
                const QJsonObject student = students.at(0).toObject();
                const QJsonArray scores = student.value(QStringLiteral("scores")).toArray();
                const bool studentFieldsMatch =
                    student.value(QStringLiteral("displayName")).toString() == QString::fromUtf8("길동 (Zoë)")
                    && student.value(QStringLiteral("pdfPath")).toString() == windowsPath(request.reports.value(0).pdfPath)
                    && student.value(QStringLiteral("completionPath")).toString() == windowsPath(request.reports.value(0).completionPath)
                    && student.value(QStringLiteral("englishName")).toString() == firstReport.englishName
                    && student.value(QStringLiteral("koreanName")).toString() == QString::fromUtf8("길동")
                    && student.value(QStringLiteral("classLabel")).toString() == QString::fromUtf8("영어 5")
                    && student.value(QStringLiteral("nativeTeacher")).toString() == firstReport.nativeTeacher
                    && student.value(QStringLiteral("koreanTeacher")).toString() == QString::fromUtf8("박서준")
                    && student.value(QStringLiteral("date")).toString() == firstReport.date
                    && student.value(QStringLiteral("comments")).toString() == QString::fromUtf8("Said \"hello\"; 잘했어.\nSecond line.")
                    && student.value(QStringLiteral("commentsFontName")).toString() == QStringLiteral("Segoe UI Semibold")
                    && student.value(QStringLiteral("commentsFontSizePoints")).toDouble() > 0.0
                    && student.value(QStringLiteral("overallGrade")).toString()
                        == SpeakingEvalReportDataAssembler::overallGrade(firstReport.scores)
                    && scores.size() == 6;
                recordPayloadCheck(studentFieldsMatch, QStringLiteral("Windows report JSON fields were missing or incorrect."));
                if (scores.size() == 6)
                {
                    bool scoresMatch = true;
                    for (int scoreIndex = 0; scoreIndex < 6; ++scoreIndex)
                        scoresMatch = scoresMatch && scores.at(scoreIndex).toString() == firstReport.scores.at(static_cast<std::size_t>(scoreIndex));
                    recordPayloadCheck(scoresMatch, QStringLiteral("Windows JSON score ordering changed."));
                }
            }
        }
        else
        {
            const bool scriptHasContract =
                script.contains(QStringLiteral("on run argv"))
                && script.contains(QStringLiteral("on decodedText(encodedText)"))
                && script.contains(QStringLiteral("/usr/bin/base64 -D"))
                && script.contains(QStringLiteral("save reportPresentation in (POSIX file pdfPath) as save as PDF"));
            recordPayloadCheck(scriptHasContract, QStringLiteral("macOS AppleScript contract was incomplete."));
            const QStringList& args = request.arguments;
            const bool argumentContract = args.size() == 18 + 2 * 19
                && args.value(0) == scriptPath
                && args.value(1) == expectedPptxPath
                && args.value(2) == QStringLiteral("true")
                && args.value(3) == QStringLiteral("Grades & Scores")
                && args.value(4) == QStringLiteral("12")
                && args.value(5) == QStringLiteral("6")
                && args.value(6) == QStringLiteral("2")
                && args.value(7) == QStringLiteral("217")
                && args.value(8) == QStringLiteral("217")
                && args.value(9) == QStringLiteral("217")
                && args.value(10).isEmpty()
                && args.value(16) == request.cancelPath
                && args.value(17) == QStringLiteral("2")
                && args.value(1).contains(QLatin1Char('/'))
                && args.value(16).contains(QLatin1Char('/'))
                && args.value(19) == request.reports.value(0).pdfPath
                && args.value(20) == request.reports.value(0).completionPath
                && args.value(37) == QString::fromLatin1(secondDisplayName.toUtf8().toBase64());
            recordPayloadCheck(argumentContract, QStringLiteral("macOS AppleScript raw paths or profile arguments changed."));
            const auto encodedTextMatches = [&](const int index, const QString& expected) {
                const QString normalized = expected.normalized(QString::NormalizationForm_C);
                return args.value(index) == QString::fromLatin1(normalized.toUtf8().toBase64())
                    && QString::fromUtf8(QByteArray::fromBase64(args.value(index).toLatin1())) == normalized;
            };
            const bool textFieldsMatch = encodedTextMatches(18, firstDisplayName)
                && encodedTextMatches(21, firstReport.englishName)
                && encodedTextMatches(22, firstReport.koreanName)
                && encodedTextMatches(23, firstReport.classLabel)
                && encodedTextMatches(24, firstReport.nativeTeacher)
                && encodedTextMatches(25, firstReport.koreanTeacher)
                && encodedTextMatches(26, firstReport.date)
                && encodedTextMatches(27, firstReport.comments)
                && encodedTextMatches(28, QStringLiteral("Segoe UI Semibold"))
                && args.value(29).toDouble() > 0.0
                && encodedTextMatches(30, SpeakingEvalReportDataAssembler::overallGrade(firstReport.scores));
            recordPayloadCheck(textFieldsMatch, QStringLiteral("macOS report text did not survive NFC/Base64 serialization."));
            bool scoresMatch = true;
            for (int scoreIndex = 0; scoreIndex < 6; ++scoreIndex)
                scoresMatch = scoresMatch && args.value(31 + scoreIndex) == firstReport.scores.at(static_cast<std::size_t>(scoreIndex));
            recordPayloadCheck(scoresMatch, QStringLiteral("macOS raw score arguments changed."));
        }
        if (request.progressCallback) request.progressCallback(0, 2, QStringLiteral("First"));
        if (mode == QStringLiteral("canceled")) return QtSpeakingEvalPowerPoint::Status::Canceled;
        if (mode == QStringLiteral("failed"))
        {
            *error = QStringLiteral("Fixture host launch failed.");
            return QtSpeakingEvalPowerPoint::Status::Failed;
        }
        for (int index = 0; index < request.reports.size(); ++index)
        {
            if (mode == QStringLiteral("missing-pdf") && index == 1) continue;
            QFile pdf(request.reports.at(index).pdfPath);
            if (!pdf.open(QIODevice::WriteOnly))
                return QtSpeakingEvalPowerPoint::Status::Failed;
            if (mode != QStringLiteral("empty-pdf"))
                pdf.write(QByteArray("%PDF-fixture-") + QByteArray::number(index));
            pdf.close();
            if (request.progressCallback) request.progressCallback(index + 1, 2,
                index == 0 ? QStringLiteral("Second") : QString{});
        }
        return QtSpeakingEvalPowerPoint::Status::Completed;
    };
    auto port = makeQtSpeakingEvalPowerPointAutomationPort(std::move(actions));
    const auto result = port->renderBatch({reports, documents, targets, staging,
        [&](int completed, int, const QString&) { progress.append(completed); return true; }});
    QCOMPARE(runnerCalls, 1);
    QVERIFY(requestPreserved);
    QVERIFY2(hostPayloadPreserved, qPrintable(hostPayloadError));
    QCOMPARE(workspacePaths.size(), 2);
    for (const QString& path : workspacePaths) QVERIFY(!QFileInfo::exists(path));
    QCOMPARE(result.status, mode == QStringLiteral("completed") ? DocumentOutputStatus::Completed
        : mode == QStringLiteral("canceled") ? DocumentOutputStatus::Canceled : DocumentOutputStatus::Failed);
    QVERIFY(!progress.isEmpty());
    QCOMPARE(progress.constFirst(), 0);
    if (mode == QStringLiteral("completed"))
    {
        QCOMPARE(progress, QList<int>({0, 1, 2}));
        for (int index = 0; index < targets.size(); ++index)
        {
            QFile target(targets.at(index));
            QVERIFY(target.open(QIODevice::ReadOnly));
            QCOMPARE(target.readAll(), QByteArray("%PDF-fixture-") + QByteArray::number(index));
        }
    }
    if (mode == QStringLiteral("failed"))
        QCOMPARE(result.message, QStringLiteral("Fixture host launch failed."));
    if (mode == QStringLiteral("cleanup-failed"))
        QCOMPARE(result.message, QStringLiteral("Fixture workspace cleanup failed."));
}

void SpeakingEvalBatchReportServiceTests::powerPointProcessRunnerHandlesFailuresAndCancellation_data()
{
    QTest::addColumn<QString>("mode");
    for (const char* mode : {"completed", "launch-failure", "nonzero", "missing-pdf", "empty-pdf", "timeout", "canceled"})
        QTest::newRow(mode) << QString::fromLatin1(mode);
}

void SpeakingEvalBatchReportServiceTests::powerPointProcessRunnerHandlesFailuresAndCancellation()
{
    QFETCH(QString, mode);
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    QtSpeakingEvalPowerPoint::ProcessRequest request;
    request.executable = mode == QStringLiteral("launch-failure")
        ? directory.filePath(QStringLiteral("missing-executable"))
        : QStringLiteral(CLASSMNGR_POWERPOINT_PROCESS_FIXTURE);
    request.workingDirectory = directory.path();
    request.cancelPath = directory.filePath(QStringLiteral("cancel"));
    request.timeoutPerReportMs = mode == QStringLiteral("timeout") ? 10 : 3000;
    request.reports = {
        {QStringLiteral("First"), directory.filePath(QStringLiteral("first.pdf")), directory.filePath(QStringLiteral("first.done"))},
        {QStringLiteral("Second"), directory.filePath(QStringLiteral("second.pdf")), directory.filePath(QStringLiteral("second.done"))}
    };
    request.arguments = {QStringLiteral("--powerpoint-process-fixture"), mode,
        request.cancelPath, request.reports.at(0).pdfPath, request.reports.at(0).completionPath,
        request.reports.at(1).pdfPath, request.reports.at(1).completionPath};
    QList<int> progress;
    request.progressCallback = [&](int completed, int total, const QString&) {
        progress.append(completed);
        return total == 2 && (mode != QStringLiteral("canceled") || completed < 1);
    };
    QString error;
    const auto result = QtSpeakingEvalPowerPoint::run(request, &error);
    QCOMPARE(result, mode == QStringLiteral("completed") ? QtSpeakingEvalPowerPoint::Status::Completed
        : mode == QStringLiteral("canceled") ? QtSpeakingEvalPowerPoint::Status::Canceled
        : QtSpeakingEvalPowerPoint::Status::Failed);
    if (mode == QStringLiteral("completed")) QCOMPARE(progress, QList<int>({0, 1, 2}));
    if (mode == QStringLiteral("canceled"))
    {
        QCOMPARE(progress, QList<int>({0, 1}));
        QVERIFY(QFileInfo::exists(request.cancelPath));
    }
    if (mode == QStringLiteral("launch-failure")) QVERIFY(error.contains(QStringLiteral("could not be started")));
    if (mode == QStringLiteral("nonzero")) QVERIFY(error.contains(QStringLiteral("fixture process diagnostic")));
    if (mode == QStringLiteral("timeout"))
    {
        QVERIFY(error.contains(QStringLiteral("did not finish")));
        QVERIFY(QFileInfo::exists(request.cancelPath));
    }
    if (mode.endsWith(QStringLiteral("pdf"))) QVERIFY(error.contains(QStringLiteral("did not create a PDF")));
}

void SpeakingEvalBatchReportServiceTests::
    batchExportPresentationSurfacesCommittedOutput()
{
    const QString firstPdf = QStringLiteral("C:/Reports/First.pdf");
    const QString secondPdf = QStringLiteral("C:/Reports/Second.pdf");
    const QString archive = QStringLiteral("C:/Reports/Reports.zip");

    DocumentOutputResult canceledResult{
        DocumentOutputStatus::Canceled,
        QStringLiteral("Printing was canceled after the reports were saved."),
        { firstPdf, secondPdf },
        archive
    };
    const auto canceledNotice =
        SpeakingEvalBatchExportDialogPresentation::outcomeNotice(
            canceledResult
            );
    QCOMPARE(
        canceledNotice.kind,
        SpeakingEvalBatchExportDialogPresentation::NoticeKind::Information
        );
    QCOMPARE(
        canceledNotice.title,
        QStringLiteral("Reports Saved, Printing Canceled")
        );
    QVERIFY(canceledNotice.message.contains(firstPdf));
    QVERIFY(canceledNotice.message.contains(secondPdf));
    QVERIFY(canceledNotice.message.contains(archive));

    FakeUserPromptService promptService;
    struct ResetPromptService final
    {
        ~ResetPromptService()
        {
            DialogServices::setUserPromptServiceForTesting(nullptr);
        }
    };
    const ResetPromptService resetPromptService;
    DialogServices::setUserPromptServiceForTesting(&promptService);
    SpeakingEvalBatchExportDialogPresentation::showOutcomeNotice(
        nullptr,
        canceledResult
        );
    QCOMPARE(promptService.messages.size(), 1);
    QCOMPARE(
        promptService.messages.constFirst().severity,
        PromptSeverity::Information
        );
    QCOMPARE(
        promptService.messages.constFirst().title,
        QStringLiteral("Reports Saved, Printing Canceled")
        );
    QVERIFY(promptService.messages.constFirst().message.contains(firstPdf));
    QVERIFY(promptService.messages.constFirst().message.contains(archive));

    DocumentOutputResult failedResult{
        DocumentOutputStatus::Failed,
        QStringLiteral("The printer rejected the job."),
        { firstPdf, secondPdf },
        archive
    };
    const auto failedNotice =
        SpeakingEvalBatchExportDialogPresentation::outcomeNotice(
            failedResult
            );
    QCOMPARE(
        failedNotice.kind,
        SpeakingEvalBatchExportDialogPresentation::NoticeKind::Warning
        );
    QCOMPARE(failedNotice.title, QStringLiteral("Printing Failed"));
    QVERIFY(failedNotice.message.contains(failedResult.message));
    QVERIFY(failedNotice.message.contains(firstPdf));
    QVERIFY(failedNotice.message.contains(secondPdf));
    QVERIFY(failedNotice.message.contains(archive));
    SpeakingEvalBatchExportDialogPresentation::showOutcomeNotice(
        nullptr,
        failedResult
        );
    QCOMPARE(promptService.messages.size(), 2);
    QCOMPARE(
        promptService.messages.constLast().severity,
        PromptSeverity::Warning
        );
    QCOMPARE(
        promptService.messages.constLast().title,
        QStringLiteral("Printing Failed")
        );
    QVERIFY(
        promptService.messages.constLast().message.contains(
            failedResult.message
            )
        );
    QVERIFY(promptService.messages.constLast().message.contains(firstPdf));
    QVERIFY(promptService.messages.constLast().message.contains(archive));

    DocumentOutputResult plainCancellation{
        DocumentOutputStatus::Canceled,
        QStringLiteral("Report export was canceled."),
        {},
        {}
    };
    const auto quietNotice =
        SpeakingEvalBatchExportDialogPresentation::outcomeNotice(
            plainCancellation
            );
    QCOMPARE(
        quietNotice.kind,
        SpeakingEvalBatchExportDialogPresentation::NoticeKind::None
        );
    QVERIFY(quietNotice.message.isEmpty());
    SpeakingEvalBatchExportDialogPresentation::showOutcomeNotice(
        nullptr,
        plainCancellation
        );
    QCOMPARE(promptService.messages.size(), 2);
}

void SpeakingEvalBatchReportServiceTests::
    existingBatchArchiveRequiresOverwritePermission()
{
    QTemporaryDir outputDirectory;
    QVERIFY(outputDirectory.isValid());

    SpeakingEvalReportData first =
        goldenReportData(SpeakingEvalReportTemplate::Standard);
    first.englishName = QStringLiteral("First Student");
    SpeakingEvalReportData second = first;
    second.englishName = QStringLiteral("Second Student");

    const QString archivePath =
        SpeakingEvalBatchReportService::batchArchivePath(
            outputDirectory.path()
            );
    QFile existingArchive(archivePath);
    QVERIFY(existingArchive.open(QIODevice::WriteOnly));
    QCOMPARE(existingArchive.write("old"), 3);
    existingArchive.close();
    const QString existingPdfPath =
        QDir(outputDirectory.path()).filePath(
            SpeakingEvalBatchReportService::safeFileName(
                first.englishName,
                first.koreanName
                )
            );
    QFile existingPdf(existingPdfPath);
    QVERIFY(existingPdf.open(QIODevice::WriteOnly));
    QCOMPARE(existingPdf.write("old-pdf"), 7);
    existingPdf.close();

    SpeakingEvalBatchReportService::Request request;
    request.reports = {
        { first.englishName, first },
        { second.englishName, second }
    };
    request.savePdf = true;
    request.outputDirectory = outputDirectory.path();

    SpeakingEvalBatchReportService::Result result =
        SpeakingEvalBatchReportService::exportReports(request);
    QCOMPARE(
        result.status,
        SpeakingEvalBatchReportService::Status::Failed
        );
    existingArchive.setFileName(archivePath);
    QVERIFY(existingArchive.open(QIODevice::ReadOnly));
    QCOMPARE(existingArchive.readAll(), QByteArray("old"));
    existingArchive.close();

    request.overwriteExisting = true;
    result =
        SpeakingEvalBatchReportService::exportReports(request);
    QVERIFY2(
        result.status == SpeakingEvalBatchReportService::Status::Completed,
        qPrintable(result.message)
        );
    QCOMPARE(result.savedArchivePath, archivePath);
    QCOMPARE(storedZipEntries(archivePath).size(), 2);
    existingPdf.setFileName(existingPdfPath);
    QVERIFY(existingPdf.open(QIODevice::ReadOnly));
    QCOMPARE(existingPdf.readAll(), QByteArray("old-pdf"));
    QVERIFY(
        !QFileInfo::exists(
            archivePath + QStringLiteral(".classmngr-backup")
            )
        );
}

void SpeakingEvalBatchReportServiceTests::
    duplicateBatchFileNamesAreRejected()
{
    QTemporaryDir outputDirectory;
    QVERIFY(outputDirectory.isValid());

    SpeakingEvalReportData data =
        goldenReportData(SpeakingEvalReportTemplate::Standard);
    data.englishName = QStringLiteral("Same Student");

    SpeakingEvalBatchReportService::Request request;
    request.reports = {
        { QStringLiteral("First"), data },
        { QStringLiteral("Second"), data }
    };
    request.savePdf = true;
    request.outputDirectory = outputDirectory.path();

    const SpeakingEvalBatchReportService::Result result =
        SpeakingEvalBatchReportService::exportReports(request);
    QCOMPARE(
        result.status,
        SpeakingEvalBatchReportService::Status::Failed
        );
    QVERIFY(
        QDir(outputDirectory.path()).entryList(
            QDir::Files | QDir::NoDotAndDotDot
            ).isEmpty()
        );
}

void SpeakingEvalBatchReportServiceTests::
    caseOnlyBatchFileNamesAreRejected_data()
{
    QTest::addColumn<bool>("keepIndividualPdfFiles");
    QTest::newRow("archive-only") << false;
    QTest::newRow("archive-and-individual-pdfs") << true;
}

void SpeakingEvalBatchReportServiceTests::
    caseOnlyBatchFileNamesAreRejected()
{
    QFETCH(bool, keepIndividualPdfFiles);

    QTemporaryDir outputDirectory;
    QVERIFY(outputDirectory.isValid());

    SpeakingEvalReportData first =
        goldenReportData(SpeakingEvalReportTemplate::Standard);
    first.englishName = QStringLiteral("Amy");
    SpeakingEvalReportData second = first;
    second.englishName = QStringLiteral("AMY");

    const QString firstFileName = SpeakingEvalBatchReportService::safeFileName(
        first.englishName,
        first.koreanName
        );
    const QString secondFileName =
        SpeakingEvalBatchReportService::safeFileName(
            second.englishName,
            second.koreanName
            );
    QCOMPARE(firstFileName.toCaseFolded(), secondFileName.toCaseFolded());
    QVERIFY(firstFileName != secondFileName);

    SpeakingEvalBatchReportService::Request request;
    request.reports = {
        { first.englishName, first },
        { second.englishName, second }
    };
    request.savePdf = true;
    request.keepIndividualPdfFiles = keepIndividualPdfFiles;
    request.outputDirectory = outputDirectory.path();

    const SpeakingEvalBatchReportService::Result result =
        SpeakingEvalBatchReportService::exportReports(request);
    QCOMPARE(
        result.status,
        SpeakingEvalBatchReportService::Status::Failed
        );
    QVERIFY(
        QDir(outputDirectory.path()).entryList(
            QDir::Files | QDir::NoDotAndDotDot
            ).isEmpty()
        );
}

void SpeakingEvalBatchReportServiceTests::
    internalPdfMatchesWidgetRendering_data()
{
    QTest::addColumn<SpeakingEvalReportTemplate>("reportTemplate");
    QTest::newRow("standard")
        << SpeakingEvalReportTemplate::Standard;
    QTest::newRow("advanced")
        << SpeakingEvalReportTemplate::Advanced;
}

void SpeakingEvalBatchReportServiceTests::
    internalPdfMatchesWidgetRendering()
{
    QFETCH(SpeakingEvalReportTemplate, reportTemplate);

    const bool isAdvanced =
        reportTemplate == SpeakingEvalReportTemplate::Advanced;
    WindowsOutputReferenceCapture::OutputDirectory referenceDirectory;
    QVERIFY2(
        WindowsOutputReferenceCapture::prepareOutputDirectory(
            WindowsOutputReferenceCapture::OutputRootEnvironmentVariable,
            isAdvanced
                ? QStringLiteral("speaking-eval-advanced")
                : QStringLiteral("speaking-eval-standard"),
            &referenceDirectory
            ),
        qPrintable(referenceDirectory.error)
        );

    QTemporaryDir outputDirectory;
    QVERIFY(outputDirectory.isValid());
    const SpeakingEvalReportData data =
        goldenReportData(reportTemplate);

    SpeakingEvalBatchReportService::Request request;
    request.reports = {
        { data.englishName, data }
    };
    request.savePdf = true;
    request.outputDirectory = outputDirectory.path();

    const SpeakingEvalBatchReportService::Result result =
        SpeakingEvalBatchReportService::exportReports(request);
    QVERIFY2(
        result.status == SpeakingEvalBatchReportService::Status::Completed,
        qPrintable(result.message)
        );
    QCOMPARE(result.savedPdfPaths.size(), 1);

    QPdfDocument document;
    QCOMPARE(
        document.load(result.savedPdfPaths.constFirst()),
        QPdfDocument::Error::None
        );
    QCOMPARE(document.pageCount(), 1);

    const QSize pathComparisonSize(1620, 2340);
    const QImage pathPdfImage =
        document.render(0, pathComparisonSize);
    QVERIFY(!pathPdfImage.isNull());
    SpeakingEvalReportWidget widget;
    widget.setReportData(data);
    QImage widgetImage(
        pathComparisonSize,
        QImage::Format_ARGB32_Premultiplied
        );
    widgetImage.fill(Qt::white);
    QPainter painter(&widgetImage);
    widget.paintReport(
        &painter,
        QRectF(QPointF(), pathComparisonSize)
        );
    painter.end();
    const QString previewPrefix =
        isAdvanced
            ? QStringLiteral("CLASSMNGR_ADVANCED")
            : QStringLiteral("CLASSMNGR_STANDARD");
    const QString pdfPreviewPath =
        qEnvironmentVariable(
            (previewPrefix + QStringLiteral("_PDF_RASTER_PATH"))
                .toUtf8()
                .constData()
            );
    const QString widgetPreviewPath =
        qEnvironmentVariable(
            (previewPrefix + QStringLiteral("_WIDGET_RASTER_PATH"))
                .toUtf8()
                .constData()
            );
    if (!pdfPreviewPath.isEmpty())
    {
        QVERIFY(pathPdfImage.save(pdfPreviewPath));
    }
    if (!widgetPreviewPath.isEmpty())
    {
        QVERIFY(widgetImage.save(widgetPreviewPath));
    }
    const auto [pathRatio, pathMeanError] =
        imageError(pathPdfImage, widgetImage);
    const qreal maximumPathChangedRatio =
        isAdvanced
            ? 0.07
            : 0.05;
    QVERIFY2(
        pathRatio <= maximumPathChangedRatio,
        qPrintable(
            QStringLiteral(
                "PDF/widget changed-pixel ratio was %1%."
                )
                .arg(pathRatio * 100.0, 0, 'f', 3)
            )
        );
    const qreal maximumPathMeanError =
        isAdvanced
            ? 3.5
            : 3.0;
    QVERIFY2(
        pathMeanError <= maximumPathMeanError,
        qPrintable(
            QStringLiteral(
                "PDF/widget mean absolute RGB error was %1."
                )
                .arg(pathMeanError, 0, 'f', 3)
            )
        );

    if (referenceDirectory.enabled)
    {
        WindowsOutputReferenceCapture::PdfCapture pdfCapture;
        QString captureError;
        QVERIFY2(
            WindowsOutputReferenceCapture::capturePdf(
                result.savedPdfPaths.constFirst(),
                referenceDirectory.path,
                isAdvanced
                    ? QStringLiteral("speaking-eval-advanced-golden")
                    : QStringLiteral("speaking-eval-standard-golden"),
                document,
                &pdfCapture,
                &captureError
                ),
            qPrintable(captureError)
            );
        document.close();
        QCOMPARE(document.status(), QPdfDocument::Status::Null);

        const QJsonObject manifest{
            {QStringLiteral("schemaVersion"), 1},
            {QStringLiteral("kind"), QStringLiteral("speaking-evaluation-report-pdf")},
            {QStringLiteral("test"), QStringLiteral("internalPdfMatchesWidgetRendering")},
            {QStringLiteral("syntheticTestContent"), true},
            {QStringLiteral("reportTemplate"), isAdvanced
                 ? QStringLiteral("advanced")
                 : QStringLiteral("standard")},
            {QStringLiteral("goldenFixture"), isAdvanced
                 ? QStringLiteral("goldenReportData(Advanced)")
                 : QStringLiteral("goldenReportData(Standard)")},
            {QStringLiteral("reports"), QJsonArray{
                 WindowsOutputReferenceCapture::pdfManifestEntry(
                     pdfCapture,
                     QStringLiteral("Null")
                     )
             }}
        };
        QVERIFY2(
            WindowsOutputReferenceCapture::writeManifest(
                referenceDirectory.path,
                manifest,
                &captureError
                ),
            qPrintable(captureError)
            );
    }
}

void SpeakingEvalBatchReportServiceTests::
    legacyAndNextOutputPathsMatchForStandardAndAdvanced()
{
    const QByteArray outputValue = qgetenv(
        "CLASSMNGR_SPEAKING_EVALUATION_OUTPUT_PARITY_DIR");
    if (outputValue.isEmpty())
        QSKIP("Set CLASSMNGR_SPEAKING_EVALUATION_OUTPUT_PARITY_DIR to capture output evidence.");

    const QString outputRoot = QString::fromLocal8Bit(outputValue);
    QDir root(outputRoot);
    if (QFileInfo::exists(outputRoot))
    {
        QVERIFY2(root.entryList(QDir::AllEntries | QDir::NoDotAndDotDot).isEmpty(),
            "Speaking Evaluation parity output directory must be new or empty.");
    }
    else
    {
        QVERIFY(QDir().mkpath(outputRoot));
    }

    const auto catalog = ClassMngr::Next::Resources::ResourceCatalog::load(
        QStringLiteral(CLASSMNGR_NEXT_TEST_RESOURCE_CATALOG),
        QStringLiteral(CLASSMNGR_NEXT_TEST_RESOURCE_ROOT));
    QVERIFY(catalog.has_value());
    ClassMngr::Next::Resources::ResourceLoader loader(std::move(*catalog));

    QJsonArray templates;
    for (const SpeakingEvalReportTemplate reportTemplate : {
             SpeakingEvalReportTemplate::Standard,
             SpeakingEvalReportTemplate::Advanced})
    {
        const bool advanced = reportTemplate == SpeakingEvalReportTemplate::Advanced;
        const QString templateName = advanced
            ? QStringLiteral("advanced") : QStringLiteral("standard");
        const QString templateDirectory = QDir(outputRoot).filePath(templateName);
        QVERIFY(QDir().mkpath(templateDirectory));
        const auto resolvedAssets =
            ClassMngr::Next::Output::resolveSpeakingEvaluationReportAssets(
                loader, reportTemplate);
        QVERIFY2(resolvedAssets.has_value(),
            resolvedAssets.has_value() ? "" : qPrintable(resolvedAssets.error()));
        SpeakingEvalReportAssetEnvironment reportEnvironment = *resolvedAssets;
        reportEnvironment.latinFamily = FontManager::getUiFont().family();
        reportEnvironment.koreanFamily = FontManager::getKoreanFont().family();
        SpeakingEvalReportAssetSession assetSession(reportEnvironment);
        QVERIFY(assetSession.isValid());

        SpeakingEvalReportData report = goldenReportData(reportTemplate);
        report.englishName = advanced
            ? QStringLiteral("Parity Advanced Student")
            : QStringLiteral("Parity Standard Student");
        report.comments = advanced
            ? QStringLiteral("Synthetic advanced output parity comment.")
            : QStringLiteral("Synthetic standard output parity comment.");
        const QList<SpeakingEvalBatchReportService::StudentReport> reports{
            {report.englishName, report, 0}
        };

        const QString legacyDirectory =
            QDir(templateDirectory).filePath(QStringLiteral("legacy"));
        const QString nextDirectory =
            QDir(templateDirectory).filePath(QStringLiteral("next"));
        QVERIFY(QDir().mkpath(legacyDirectory));
        QVERIFY(QDir().mkpath(nextDirectory));

        SpeakingEvalBatchReportService::Request legacyRequest;
        legacyRequest.reports = reports;
        legacyRequest.renderer = SpeakingEvalBatchReportService::Renderer::Internal;
        legacyRequest.savePdf = true;
        legacyRequest.keepIndividualPdfFiles = true;
        legacyRequest.outputDirectory = legacyDirectory;
        const auto legacyResult =
            SpeakingEvalBatchReportService::exportReports(legacyRequest);
        QVERIFY2(legacyResult.status == DocumentOutputStatus::Completed,
            qPrintable(legacyResult.message));
        QCOMPARE(legacyResult.savedPdfPaths.size(), 1);

        SpeakingEvalBatchReportService::Request nextRequest = legacyRequest;
        nextRequest.outputDirectory = nextDirectory;
        ClassMngr::Next::Output::SpeakingEvaluationReportRunActions nextActions;
        nextActions.pdfGeneration = makeQtPdfGenerationPort();
        QJsonObject templateEvidence;
        {
            const auto nextResult =
                ClassMngr::Next::Output::runSpeakingEvaluationReports(
                    nextRequest, nextActions);
            QVERIFY2(nextResult.output.status == DocumentOutputStatus::Completed,
                qPrintable(nextResult.output.message));
            QCOMPARE(nextResult.output.savedPdfPaths.size(), 1);

            QPdfDocument legacyPdf;
            QCOMPARE(legacyPdf.load(legacyResult.savedPdfPaths.constFirst()),
                QPdfDocument::Error::None);
            QCOMPARE(legacyPdf.status(), QPdfDocument::Status::Ready);
            QPdfDocument nextPdf;
            QCOMPARE(nextPdf.load(nextResult.output.savedPdfPaths.constFirst()),
                QPdfDocument::Error::None);
            QCOMPARE(nextPdf.status(), QPdfDocument::Status::Ready);
            QCOMPARE(legacyPdf.pageCount(), 1);
            QCOMPARE(nextPdf.pageCount(), 1);

            const QSizeF expectedPagePoints(540.0, 780.0);
            const QSizeF legacyPoints = legacyPdf.pagePointSize(0);
            const QSizeF nextPoints = nextPdf.pagePointSize(0);
            QVERIFY(qAbs(legacyPoints.width() - expectedPagePoints.width()) < 0.01);
            QVERIFY(qAbs(legacyPoints.height() - expectedPagePoints.height()) < 0.01);
            QVERIFY(qAbs(nextPoints.width() - expectedPagePoints.width()) < 0.01);
            QVERIFY(qAbs(nextPoints.height() - expectedPagePoints.height()) < 0.01);

            const QString legacyText = legacyPdf.getAllText(0).text();
            const QString nextText = nextPdf.getAllText(0).text();
            QCOMPARE(legacyText, nextText);
            QStringList expectedText{
                report.englishName, report.koreanName, report.classLabel,
                report.nativeTeacher, report.koreanTeacher, report.date,
                report.comments
            };
            for (const QString& expected : expectedText)
            {
                QVERIFY2(nextText.contains(expected),
                    qPrintable(QStringLiteral("Missing expected PDF text: %1")
                        .arg(expected)));
            }

            constexpr int rasterDpi = 150;
            const QSize rasterSize(
                qRound(expectedPagePoints.width() * rasterDpi / 72.0),
                qRound(expectedPagePoints.height() * rasterDpi / 72.0));
            const QImage legacyPage = legacyPdf.render(0, rasterSize)
                .convertToFormat(QImage::Format_ARGB32);
            const QImage nextPage = nextPdf.render(0, rasterSize)
                .convertToFormat(QImage::Format_ARGB32);
            QVERIFY(!legacyPage.isNull());
            QVERIFY(!nextPage.isNull());
            QCOMPARE(legacyPage.size(), rasterSize);
            QCOMPARE(nextPage.size(), rasterSize);
            QVERIFY2(legacyPage == nextPage,
                "Legacy and Next adapter paths produced different same-host raster pixels.");
            QVERIFY(legacyPage.save(QDir(templateDirectory)
                .filePath(QStringLiteral("legacy-150dpi.png"))));
            QVERIFY(nextPage.save(QDir(templateDirectory)
                .filePath(QStringLiteral("next-150dpi.png"))));

            templateEvidence = QJsonObject{
                {QStringLiteral("template"), templateName},
                {QStringLiteral("legacyPdf"), QStringLiteral("%1/legacy/%2")
                    .arg(templateName, QFileInfo(legacyResult.savedPdfPaths.constFirst()).fileName())},
                {QStringLiteral("nextPdf"), QStringLiteral("%1/next/%2")
                    .arg(templateName, QFileInfo(nextResult.output.savedPdfPaths.constFirst()).fileName())},
                {QStringLiteral("legacyRaster"), templateName + QStringLiteral("/legacy-150dpi.png")},
                {QStringLiteral("nextRaster"), templateName + QStringLiteral("/next-150dpi.png")},
                {QStringLiteral("pageCount"), legacyPdf.pageCount()},
                {QStringLiteral("pagePointWidth"), legacyPoints.width()},
                {QStringLiteral("pagePointHeight"), legacyPoints.height()},
                {QStringLiteral("rasterDpi"), rasterDpi},
                {QStringLiteral("rasterWidth"), rasterSize.width()},
                {QStringLiteral("rasterHeight"), rasterSize.height()},
                {QStringLiteral("expectedTextPresent"), true},
                {QStringLiteral("legacyNextExtractedTextEqual"), true},
                {QStringLiteral("sameHostRasterPixelIdentical"), true},
                {QStringLiteral("changedPixelCount"), 0},
                {QStringLiteral("extractedText"), nextText}
            };
        }
        templates.append(templateEvidence);
    }

    const QJsonObject manifest{
        {QStringLiteral("schema"), QStringLiteral("classmngr-speaking-evaluation-output-parity-v1")},
        {QStringLiteral("claim"), QStringLiteral(
            "Matched synthetic-data output evidence for Legacy and Next adapter paths; both use the shared internal PDF renderer and painter.")},
        {QStringLiteral("syntheticTestContent"), true},
        {QStringLiteral("operatingSystem"), QSysInfo::productType()},
        {QStringLiteral("architecture"), QSysInfo::currentCpuArchitecture()},
        {QStringLiteral("qtVersion"), QString::fromLatin1(qVersion())},
        {QStringLiteral("templates"), templates}
    };
    QFile manifestFile(QDir(outputRoot).filePath(QStringLiteral("manifest.json")));
    QVERIFY(manifestFile.open(QIODevice::WriteOnly | QIODevice::NewOnly));
    const QByteArray manifestBytes = QJsonDocument(manifest).toJson(
        QJsonDocument::Indented);
    QCOMPARE(manifestFile.write(manifestBytes),
        static_cast<qint64>(manifestBytes.size()));
    QVERIFY(manifestFile.flush());
    QCOMPARE(manifestFile.error(), QFileDevice::NoError);
    manifestFile.close();
}

void SpeakingEvalBatchReportServiceTests::overwriteExistingReportWhenAllowed()
{
    QTemporaryDir outputDirectory;
    QVERIFY(outputDirectory.isValid());

    SpeakingEvalReportData data;
    data.englishName = QStringLiteral("Existing Student");
    data.classLabel = QStringLiteral("E5 Zeus");
    data.date = QStringLiteral("July 2026");
    data.scores.fill(QStringLiteral("A"));

    const QString targetPath = QDir(outputDirectory.path()).filePath(
        SpeakingEvalBatchReportService::safeFileName(
            data.englishName,
            data.koreanName
            )
        );
    QFile existingFile(targetPath);
    QVERIFY(existingFile.open(QIODevice::WriteOnly));
    QCOMPARE(existingFile.write("old"), 3);
    existingFile.close();

    SpeakingEvalBatchReportService::Request request;
    request.reports = { { QStringLiteral("Existing Student"), data } };
    request.savePdf = true;
    request.overwriteExisting = true;
    request.outputDirectory = outputDirectory.path();

    const SpeakingEvalBatchReportService::Result result =
        SpeakingEvalBatchReportService::exportReports(request);
    QCOMPARE(result.status, SpeakingEvalBatchReportService::Status::Completed);

    QPdfDocument document;
    QCOMPARE(document.load(targetPath), QPdfDocument::Error::None);
    QCOMPARE(document.pageCount(), 1);
    QVERIFY(!QFileInfo::exists(targetPath + QStringLiteral(".classmngr-backup")));
}

void SpeakingEvalBatchReportServiceTests::
failedBackupRestorationDuringPreparationPreservesBackup()
{
    QTemporaryDir temporaryRoot;
    QVERIFY(temporaryRoot.isValid());

    const QString stagedFirst =
        temporaryRoot.filePath(QStringLiteral("staged-first.pdf"));
    const QString stagedSecond =
        temporaryRoot.filePath(QStringLiteral("staged-second.pdf"));
    const QString targetFirst =
        temporaryRoot.filePath(QStringLiteral("target-first.pdf"));
    const QString targetSecond =
        temporaryRoot.filePath(QStringLiteral("target-second.pdf"));
    const QString backupFirst =
        targetFirst + QStringLiteral(".classmngr-backup");
    const QString backupSecond =
        targetSecond + QStringLiteral(".classmngr-backup");
    const QByteArray firstOriginal("first original bytes");
    const QByteArray secondOriginal("second original bytes");

    const auto writeFile = [](const QString& path, const QByteArray& bytes)
    {
        QFile file(path);
        return file.open(QIODevice::WriteOnly)
            && file.write(bytes) == bytes.size();
    };
    QVERIFY(writeFile(stagedFirst, QByteArray("first staged bytes")));
    QVERIFY(writeFile(stagedSecond, QByteArray("second staged bytes")));
    QVERIFY(writeFile(targetFirst, firstOriginal));
    QVERIFY(writeFile(targetSecond, secondOriginal));

    const auto injectedRename = [=](
        const QString& sourcePath,
        const QString& targetPath
        )
    {
        if ((sourcePath == targetSecond && targetPath == backupSecond)
            || (sourcePath == backupFirst && targetPath == targetFirst))
        {
            return false;
        }
        return QFile::rename(sourcePath, targetPath);
    };

    QString errorMessage;
    QVERIFY(!SpeakingEvalReportOutput::commitFiles(
        {stagedFirst, stagedSecond},
        {targetFirst, targetSecond},
        true,
        &errorMessage,
        injectedRename
        ));

    QVERIFY(errorMessage.contains(backupFirst));
    QVERIFY(QFileInfo::exists(backupFirst));
    QFile backupFile(backupFirst);
    QVERIFY(backupFile.open(QIODevice::ReadOnly));
    QCOMPARE(backupFile.readAll(), firstOriginal);
    QCOMPARE(fileContent(targetSecond), secondOriginal);
    QVERIFY(!QFileInfo::exists(targetFirst));
    QVERIFY(!QFileInfo::exists(backupSecond));
    QVERIFY(!QFileInfo::exists(targetFirst + QStringLiteral(".classmngr-part")));
    QVERIFY(!QFileInfo::exists(targetSecond + QStringLiteral(".classmngr-part")));
}

void SpeakingEvalBatchReportServiceTests::
failedBackupRestorationDuringCopyPreservesBackup()
{
    QTemporaryDir temporaryRoot;
    QVERIFY(temporaryRoot.isValid());

    const QString stagedFirst =
        temporaryRoot.filePath(QStringLiteral("staged-first.pdf"));
    const QString stagedSecond =
        temporaryRoot.filePath(QStringLiteral("staged-second.pdf"));
    const QString targetFirst =
        temporaryRoot.filePath(QStringLiteral("target-first.pdf"));
    const QString targetSecond =
        temporaryRoot.filePath(QStringLiteral("target-second.pdf"));
    const QString backupFirst =
        targetFirst + QStringLiteral(".classmngr-backup");
    const QString backupSecond =
        targetSecond + QStringLiteral(".classmngr-backup");
    const QByteArray firstOriginal("first original bytes");
    const QByteArray secondOriginal("second original bytes");

    const auto writeFile = [](const QString& path, const QByteArray& bytes)
    {
        QFile file(path);
        return file.open(QIODevice::WriteOnly)
            && file.write(bytes) == bytes.size();
    };
    QVERIFY(writeFile(stagedFirst, QByteArray("first staged bytes")));
    QVERIFY(writeFile(stagedSecond, QByteArray("second staged bytes")));
    QVERIFY(writeFile(targetFirst, firstOriginal));
    QVERIFY(writeFile(targetSecond, secondOriginal));

    bool laterStageFailed = false;
    bool partialCopyCreated = false;
    const auto injectedCopy = [&](
        const QString& sourcePath,
        const QString& targetPath
        )
    {
        if (sourcePath == stagedSecond)
        {
            laterStageFailed = true;
            partialCopyCreated = QFile::copy(sourcePath, targetPath);
            return false;
        }
        return QFile::copy(sourcePath, targetPath);
    };
    const auto injectedRename = [=](
        const QString& sourcePath,
        const QString& targetPath
        )
    {
        if (sourcePath == backupFirst && targetPath == targetFirst)
        {
            return false;
        }
        return QFile::rename(sourcePath, targetPath);
    };

    QString errorMessage;
    QVERIFY(!SpeakingEvalReportOutput::commitFiles(
        {stagedFirst, stagedSecond},
        {targetFirst, targetSecond},
        true,
        &errorMessage,
        injectedCopy,
        injectedRename
        ));

    QVERIFY(laterStageFailed);
    QVERIFY(partialCopyCreated);
    QVERIFY(errorMessage.contains(backupFirst));
    QVERIFY(QFileInfo::exists(backupFirst));
    QFile backupFile(backupFirst);
    QVERIFY(backupFile.open(QIODevice::ReadOnly));
    QCOMPARE(backupFile.readAll(), firstOriginal);
    QCOMPARE(fileContent(targetSecond), secondOriginal);
    QVERIFY(!QFileInfo::exists(targetFirst));
    QVERIFY(!QFileInfo::exists(backupSecond));
    QVERIFY(!QFileInfo::exists(
        targetFirst + QStringLiteral(".classmngr-part")));
    QVERIFY(!QFileInfo::exists(
        targetSecond + QStringLiteral(".classmngr-part")));
}

void SpeakingEvalBatchReportServiceTests::
failedBackupRestorationDuringFinalizationPreservesBackup()
{
    QTemporaryDir temporaryRoot;
    QVERIFY(temporaryRoot.isValid());

    const QString stagedFirst =
        temporaryRoot.filePath(QStringLiteral("staged-first.pdf"));
    const QString stagedSecond =
        temporaryRoot.filePath(QStringLiteral("staged-second.pdf"));
    const QString targetFirst =
        temporaryRoot.filePath(QStringLiteral("target-first.pdf"));
    const QString targetSecond =
        temporaryRoot.filePath(QStringLiteral("target-second.pdf"));
    const QString backupFirst =
        targetFirst + QStringLiteral(".classmngr-backup");
    const QString backupSecond =
        targetSecond + QStringLiteral(".classmngr-backup");
    const QByteArray firstOriginal("first original bytes");
    const QByteArray secondOriginal("second original bytes");

    const auto writeFile = [](const QString& path, const QByteArray& bytes)
    {
        QFile file(path);
        return file.open(QIODevice::WriteOnly)
            && file.write(bytes) == bytes.size();
    };
    QVERIFY(writeFile(stagedFirst, QByteArray("first staged bytes")));
    QVERIFY(writeFile(stagedSecond, QByteArray("second staged bytes")));
    QVERIFY(writeFile(targetFirst, firstOriginal));
    QVERIFY(writeFile(targetSecond, secondOriginal));

    const auto injectedRename = [=](
        const QString& sourcePath,
        const QString& targetPath
        )
    {
        if ((sourcePath == targetSecond + QStringLiteral(".classmngr-part")
             && targetPath == targetSecond)
            || (sourcePath == backupFirst && targetPath == targetFirst))
        {
            return false;
        }
        return QFile::rename(sourcePath, targetPath);
    };

    QString errorMessage;
    QVERIFY(!SpeakingEvalReportOutput::commitFiles(
        {stagedFirst, stagedSecond},
        {targetFirst, targetSecond},
        true,
        &errorMessage,
        injectedRename
        ));

    QVERIFY(errorMessage.contains(backupFirst));
    QVERIFY(QFileInfo::exists(backupFirst));
    QFile backupFile(backupFirst);
    QVERIFY(backupFile.open(QIODevice::ReadOnly));
    QCOMPARE(backupFile.readAll(), firstOriginal);
    QVERIFY(!QFileInfo::exists(targetFirst));
    QCOMPARE(fileContent(targetSecond), secondOriginal);
    QVERIFY(!QFileInfo::exists(backupSecond));
    QVERIFY(!QFileInfo::exists(targetFirst + QStringLiteral(".classmngr-part")));
    QVERIFY(!QFileInfo::exists(targetSecond + QStringLiteral(".classmngr-part")));
}

void SpeakingEvalBatchReportServiceTests::existingBackupIsNeverOverwritten()
{
    QTemporaryDir temporaryRoot;
    QVERIFY(temporaryRoot.isValid());

    const QString stagedPath =
        temporaryRoot.filePath(QStringLiteral("staged.pdf"));
    const QString targetPath =
        temporaryRoot.filePath(QStringLiteral("target.pdf"));
    const QString backupPath =
        targetPath + QStringLiteral(".classmngr-backup");
    const QByteArray originalBytes("current original bytes");
    const QByteArray recoveryBytes("prior recovery bytes");

    const auto writeFile = [](const QString& path, const QByteArray& bytes)
    {
        QFile file(path);
        return file.open(QIODevice::WriteOnly)
            && file.write(bytes) == bytes.size();
    };
    QVERIFY(writeFile(stagedPath, QByteArray("staged bytes")));
    QVERIFY(writeFile(targetPath, originalBytes));
    QVERIFY(writeFile(backupPath, recoveryBytes));

    bool renameCalled = false;
    const auto injectedRename = [&renameCalled](
        const QString& sourcePath,
        const QString& targetPath
        )
    {
        renameCalled = true;
        return QFile::rename(sourcePath, targetPath);
    };

    QString errorMessage;
    QVERIFY(!SpeakingEvalReportOutput::commitFiles(
        {stagedPath},
        {targetPath},
        true,
        &errorMessage,
        injectedRename
        ));

    QVERIFY(!renameCalled);
    QVERIFY(errorMessage.contains(backupPath));
    QCOMPARE(fileContent(targetPath), originalBytes);
    QCOMPARE(fileContent(backupPath), recoveryBytes);
    QVERIFY(!QFileInfo::exists(targetPath + QStringLiteral(".classmngr-part")));
}

void SpeakingEvalBatchReportServiceTests::singleReportCanBeSavedToAnExactFilePath()
{
    QTemporaryDir outputDirectory;
    QVERIFY(outputDirectory.isValid());

    SpeakingEvalReportData data;
    data.englishName = QStringLiteral("Selected Student");
    data.classLabel = QStringLiteral("E5 Zeus");
    data.date = QStringLiteral("July 2026");
    data.scores.fill(QStringLiteral("A"));

    const QString targetPath =
        QDir(outputDirectory.path()).filePath(
            QStringLiteral("Custom report name.pdf")
            );

    SpeakingEvalBatchReportService::Request request;
    request.reports = { { QStringLiteral("Selected Student"), data } };
    request.savePdf = true;
    request.outputFilePath = targetPath;

    const SpeakingEvalBatchReportService::Result result =
        SpeakingEvalBatchReportService::exportReports(request);

    QVERIFY2(
        result.status == SpeakingEvalBatchReportService::Status::Completed,
        qPrintable(result.message)
        );
    QCOMPARE(result.savedPdfPaths, QStringList{ targetPath });

    QPdfDocument document;
    QCOMPARE(document.load(targetPath), QPdfDocument::Error::None);
    QCOMPARE(document.pageCount(), 1);
}

void SpeakingEvalBatchReportServiceTests::
    previewDialogOffersActionsForTheSelectedReport()
{
    SpeakingEvalReportData firstReport;
    firstReport.englishName = QStringLiteral("First Student");
    SpeakingEvalReportData secondReport;
    secondReport.englishName = QStringLiteral("Second Student");

    SpeakingEvalReportDialog dialog(
        {
            { QStringLiteral("First Student"), firstReport },
            { QStringLiteral("Second Student"), secondReport }
        },
        1
        );

    auto* studentSelector = dialog.findChild<QComboBox*>(
        QStringLiteral("speakingEvalReportStudentSelector")
        );
    auto* printButton = dialog.findChild<QPushButton*>(
        QStringLiteral("speakingEvalReportPrintButton")
        );
    auto* saveAsPdfButton = dialog.findChild<QPushButton*>(
        QStringLiteral("speakingEvalReportSaveAsPdfButton")
        );

    QVERIFY(studentSelector);
    QCOMPARE(studentSelector->currentIndex(), 1);
    QCOMPARE(studentSelector->currentText(), QStringLiteral("Second Student"));
    QVERIFY(printButton);
    QCOMPARE(printButton->text(), QStringLiteral("Print"));
    QVERIFY(printButton->isEnabled());
    QVERIFY(saveAsPdfButton);
    QCOMPARE(saveAsPdfButton->text(), QStringLiteral("Save As PDF"));
    QVERIFY(saveAsPdfButton->isEnabled());
}

void SpeakingEvalBatchReportServiceTests::
    selectedSourceRowMapsToItsFilteredReport()
{
    SpeakingEvalRows rows(4);
    rows[0].resize(SpeakingEval::ColumnCount);
    rows[1].resize(SpeakingEval::ColumnCount);
    rows[2].resize(SpeakingEval::ColumnCount);
    rows[3].resize(SpeakingEval::ColumnCount);
    rows[0][SpeakingEval::toInt(SpeakingEvalColumn::EnglishName)] =
        QStringLiteral("First Student");
    rows[2][SpeakingEval::toInt(SpeakingEvalColumn::EnglishName)] =
        QStringLiteral("Selected Student");
    rows[3][SpeakingEval::toInt(SpeakingEvalColumn::KoreanName)] =
        QStringLiteral("마지막 학생");

    const auto reports =
        buildSpeakingEvalStudentReports(rows, {});

    QCOMPARE(reports.size(), 3);
    QCOMPARE(speakingEvalReportIndexForSourceRow(reports, 2), 1);
    QCOMPARE(speakingEvalReportIndexForSourceRow(reports, 1), -1);
}

void SpeakingEvalBatchReportServiceTests::
    reportContentProjectionUsesUnsavedRowsAndKeepsDtoContext()
{
    SpeakingEvalRows sourceRows = SpeakingEval::emptyRows();
    sourceRows[0][SpeakingEval::toInt(SpeakingEvalColumn::EnglishName)] =
        QStringLiteral("Saved Student");
    sourceRows[0][SpeakingEval::toInt(SpeakingEvalColumn::KoreanName)] =
        QString::fromUtf8("\xEA\xB9\x80\xEB\xAF\xBC\xEC\xA7\x80");
    sourceRows[0][SpeakingEval::toInt(SpeakingEvalColumn::Grammar)] =
        QStringLiteral("A+");
    sourceRows[0][SpeakingEval::toInt(SpeakingEvalColumn::Comments)] =
        QStringLiteral("Saved comment");
    sourceRows[0][SpeakingEval::toInt(SpeakingEvalColumn::Notes)] =
        QStringLiteral("Saved notes");

    SpeakingEvalModel model;
    model.loadData(sourceRows);
    QVERIFY(model.setData(
        model.index(0, SpeakingEval::toInt(SpeakingEvalColumn::EnglishName)),
        QStringLiteral("Unsaved Student"),
        Qt::EditRole
        ));
    QVERIFY(model.setData(
        model.index(0, SpeakingEval::toInt(SpeakingEvalColumn::Comments)),
        QStringLiteral("Unsaved comment"),
        Qt::EditRole
        ));
    QVERIFY(model.isDirty());

    ClassInfo classInfo;
    classInfo.classGrade = QStringLiteral(" E5 ");
    classInfo.classLevel = QStringLiteral(" athena ");
    classInfo.teacherEn = QStringLiteral("Native Teacher");
    classInfo.teacherKr = QStringLiteral("Korean Teacher");
    const QByteArray signatureImage("\0signature\x01", 11);

    const auto reports = buildSpeakingEvalStudentReports(
        model.rows(),
        classInfo,
        signatureImage
        );

    QCOMPARE(reports.size(), 1);
    QCOMPARE(reports.front().sourceRow, 0);
    QCOMPARE(
        reports.front().displayName,
        QObject::tr("%1 (%2)").arg(
            QStringLiteral("Unsaved Student"),
            QString::fromUtf8("\xEA\xB9\x80\xEB\xAF\xBC\xEC\xA7\x80")
            )
        );
    const SpeakingEvalReportData& report = reports.front().report;
    QCOMPARE(report.englishName, QStringLiteral("Unsaved Student"));
    QCOMPARE(
        report.koreanName,
        QString::fromUtf8("\xEA\xB9\x80\xEB\xAF\xBC\xEC\xA7\x80")
        );
    QCOMPARE(report.classLabel, QStringLiteral("E5 athena"));
    QCOMPARE(report.nativeTeacher, QStringLiteral("Native Teacher"));
    QCOMPARE(report.koreanTeacher, QStringLiteral("Korean Teacher"));
    QCOMPARE(report.comments, QStringLiteral("Unsaved comment"));
    QCOMPARE(report.notes, QStringLiteral("Saved notes"));
    QCOMPARE(report.grade, 5);
    QCOMPARE(report.reportTemplate, SpeakingEvalReportTemplate::Advanced);
    QCOMPARE(
        report.date,
        speakingEvalReportDate(
            QDate::currentDate(),
            SpeakingEvalReportTemplate::Advanced
            )
        );
    QCOMPARE(report.signatureImage, signatureImage);
    QCOMPARE(report.scores[0], QStringLiteral("A+"));

    classInfo.classGrade = QStringLiteral("M1");
    const auto unsupportedGradeReports = buildSpeakingEvalStudentReports(
        model.rows(),
        classInfo,
        signatureImage
        );
    QCOMPARE(unsupportedGradeReports.size(), 1);
    QCOMPARE(unsupportedGradeReports.front().report.grade, 0);
}

void SpeakingEvalBatchReportServiceTests::
    previewDialogOnlyScrollsTheReport()
{
    SpeakingEvalReportData reportData;
    reportData.englishName = QStringLiteral("Student");

    SpeakingEvalReportDialog dialog(
        { { QStringLiteral("Student"), reportData } },
        0,
        nullptr,
        true
        );

    auto* scrollArea = dialog.findChild<QScrollArea*>();
    auto* report = dialog.findChild<SpeakingEvalReportWidget*>();
    auto* studentSelector = dialog.findChild<QComboBox*>(
        QStringLiteral("speakingEvalReportStudentSelector")
        );

    QVERIFY(scrollArea);
    QVERIFY(report);
    QCOMPARE(scrollArea->widget(), report);
    QVERIFY(studentSelector);
    QVERIFY(!scrollArea->isAncestorOf(studentSelector));
    const auto notesEdits = dialog.findChildren<QPlainTextEdit*>(
        QRegularExpression(
            QStringLiteral("speakingEval(DidWell|NeedsImprovement)Notes")
            )
        );
    QCOMPARE(notesEdits.size(), 2);
    for (QPlainTextEdit* notesEdit : notesEdits)
    {
        QVERIFY(!scrollArea->isAncestorOf(notesEdit));
        QCOMPARE(notesEdit->height(), 144);
    }
}

void SpeakingEvalBatchReportServiceTests::
    privateNotesAreSplitAndSaved()
{
    SpeakingEvalReportData reportData;
    reportData.englishName = QStringLiteral("Student");
    reportData.notes =
        QStringLiteral(
            "[Did Well]\nClear pronunciation\n"
            "[Needs Improvement]\nUse longer answers"
            );

    SpeakingEvalReportDialog dialog(
        { { QStringLiteral("Student"), reportData, 4 } },
        0,
        nullptr,
        true
        );

    auto* notesFields = dialog.findChild<QWidget*>(
        QStringLiteral("speakingEvalPrivateNotesFields")
        );
    auto* didWellEdit = dialog.findChild<QPlainTextEdit*>(
        QStringLiteral("speakingEvalDidWellNotes")
        );
    auto* needsImprovementEdit = dialog.findChild<QPlainTextEdit*>(
        QStringLiteral("speakingEvalNeedsImprovementNotes")
        );

    QVERIFY(notesFields);
    QVERIFY(qobject_cast<QHBoxLayout*>(notesFields->layout()));
    QVERIFY(didWellEdit);
    QCOMPARE(
        didWellEdit->toPlainText(),
        QStringLiteral("• Clear pronunciation")
        );
    QVERIFY(needsImprovementEdit);
    QCOMPARE(
        needsImprovementEdit->toPlainText(),
        QStringLiteral("• Use longer answers")
        );

    int editedRow = -1;
    SpeakingEvalColumn editedColumn = SpeakingEvalColumn::Index;
    QString editedValue;
    connect(
        &dialog,
        &SpeakingEvalReportDialog::reportValueEdited,
        &dialog,
        [&](int row, SpeakingEvalColumn column, const QString& value)
        {
            editedRow = row;
            editedColumn = column;
            editedValue = value;
        }
        );

    needsImprovementEdit->setPlainText(
        QStringLiteral("Use complete sentences")
        );

    QCOMPARE(editedRow, 4);
    QCOMPARE(editedColumn, SpeakingEvalColumn::Notes);
    QCOMPARE(
        editedValue,
        QStringLiteral(
            "[Did Well]\n• Clear pronunciation\n"
            "[Needs Improvement]\n• Use complete sentences"
            )
        );
}

void SpeakingEvalBatchReportServiceTests::
    privateNotesAutomaticallyContinueBullets()
{
    SpeakingEvalReportData reportData;
    reportData.englishName = QStringLiteral("Student");

    SpeakingEvalReportDialog dialog(
        { { QStringLiteral("Student"), reportData } },
        0,
        nullptr,
        true
        );

    auto* didWellEdit = dialog.findChild<QPlainTextEdit*>(
        QStringLiteral("speakingEvalDidWellNotes")
        );
    auto* needsImprovementEdit = dialog.findChild<QPlainTextEdit*>(
        QStringLiteral("speakingEvalNeedsImprovementNotes")
        );
    QVERIFY(didWellEdit);
    QVERIFY(needsImprovementEdit);

    didWellEdit->setFocus();
    QTest::keyClicks(
        didWellEdit,
        QStringLiteral("Strong voice")
        );
    QTest::keyClick(didWellEdit, Qt::Key_Return);
    QTest::keyClicks(
        didWellEdit,
        QStringLiteral("Clear pronunciation")
        );

    QCOMPARE(
        didWellEdit->toPlainText(),
        QStringLiteral(
            "• Strong voice\n"
            "• Clear pronunciation"
            )
        );

    needsImprovementEdit->setFocus();
    QTest::keyClicks(
        needsImprovementEdit,
        QStringLiteral("Use longer answers")
        );
    QTest::keyClick(needsImprovementEdit, Qt::Key_Return);
    QTest::keyClicks(
        needsImprovementEdit,
        QStringLiteral("Add more detail")
        );

    QCOMPARE(
        needsImprovementEdit->toPlainText(),
        QStringLiteral(
            "• Use longer answers\n"
            "• Add more detail"
            )
        );
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchResponseParserHandlesPartialAndMalformedBlocks()
{
    const QString response =
        QStringLiteral(
            "The requested comments follow.\n"
            "```text\n"
            "<<<STUDENT_02>>>\n"
            "Great work, STD_NAME.\n"
            "<<<END_STUDENT_02>>>\n"
            "<<<STUDENT_01>>>\n"
            "First duplicate.\n"
            "<<<END_STUDENT_01>>>\n"
            "<<<STUDENT_99>>>\n"
            "Unknown student.\n"
            "<<<END_STUDENT_99>>>\n"
            "<<<STUDENT_01>>>\n"
            "Second duplicate.\n"
            "<<<END_STUDENT_01>>>\n"
            "<<<STUDENT_03>>>\n"
            "This block is truncated.\n"
            "```"
            );

    const SpeakingEvalAiBatchParseResult result =
        parseSpeakingEvalAiBatchResponse(
            response,
            {
                QStringLiteral("STUDENT_01"),
                QStringLiteral("STUDENT_02"),
                QStringLiteral("STUDENT_03"),
                QStringLiteral("STUDENT_04")
            }
            );

    QCOMPARE(result.comments.size(), 1);
    QCOMPARE(
        result.comments.first().id,
        QStringLiteral("STUDENT_02")
        );
    QCOMPARE(
        result.comments.first().comment,
        QStringLiteral("Great work, STD_NAME.")
        );
    QVERIFY(result.comments.first().hadNamePlaceholder);
    QCOMPARE(
        result.duplicateIds,
        QStringList{ QStringLiteral("STUDENT_01") }
        );
    QCOMPARE(
        result.malformedIds,
        QStringList{ QStringLiteral("STUDENT_03") }
        );
    QCOMPARE(
        result.unknownIds,
        QStringList{ QStringLiteral("STUDENT_99") }
        );
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchResponseParserHandlesThreeDigitCandidateIds()
{
    const SpeakingEvalAiBatchParseResult result =
        parseSpeakingEvalAiBatchResponse(
            QStringLiteral(
                "<<<STUDENT_100>>>\nA complete response.\n"
                "<<<END_STUDENT_100>>>"),
            {QStringLiteral("STUDENT_100")});

    QCOMPARE(result.comments.size(), 1);
    QCOMPARE(result.comments.first().id, QStringLiteral("STUDENT_100"));
    QCOMPARE(result.comments.first().comment, QStringLiteral("A complete response."));
    QVERIFY(!result.comments.first().hadNamePlaceholder);
    QVERIFY(result.duplicateIds.isEmpty());
    QVERIFY(result.malformedIds.isEmpty());
    QVERIFY(result.unknownIds.isEmpty());
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogDisplaysEligibilityReasonsAndCheckState()
{
    const auto makeReport = [](
        const QString& displayName,
        const QString& englishName,
        const QString& koreanName,
        const int grade,
        const QString& notes,
        const QString& comments,
        const int sourceRow
        )
    {
        SpeakingEvalReportData report;
        report.englishName = englishName;
        report.koreanName = koreanName;
        report.grade = grade;
        report.notes = notes;
        report.comments = comments;
        return SpeakingEvalBatchReportService::StudentReport{
            displayName,
            report,
            sourceRow
        };
    };

    const QString completeNotes =
        QStringLiteral(
            "[Did Well]\nClear pronunciation\n"
            "[Needs Improvement]\nAdd supporting details"
            );
    const QString missingDidWellNotes =
        QStringLiteral(
            "[Did Well]\n\n"
            "[Needs Improvement]\nAdd supporting details"
            );
    const QString missingNeedsImprovementNotes =
        QStringLiteral(
            "[Did Well]\nClear pronunciation\n"
            "[Needs Improvement]\n"
            );

    SpeakingEvalAiBatchDialog dialog(
        {
            makeReport(
                QStringLiteral("No name"),
                QStringLiteral(" \t "),
                QStringLiteral("\u3000"),
                0,
                QString(),
                QString(),
                0
                ),
            makeReport(
                QStringLiteral("Unsupported"),
                QStringLiteral("Alice"),
                QString(),
                7,
                QString(),
                QString(),
                1
                ),
            makeReport(
                QStringLiteral("Missing Did Well"),
                QStringLiteral("Bob"),
                QString(),
                5,
                missingDidWellNotes,
                QString(),
                2
                ),
            makeReport(
                QStringLiteral("Missing Needs Improvement"),
                QStringLiteral("Carol"),
                QString(),
                5,
                missingNeedsImprovementNotes,
                QString(),
                3
                ),
            makeReport(
                QStringLiteral("Ready"),
                QStringLiteral("David"),
                QString(),
                4,
                completeNotes,
                QString(),
                4
                ),
            makeReport(
                QStringLiteral("Korean only"),
                QStringLiteral(" \t "),
                QStringLiteral("\uAE40\uBBFC\uC9C0"),
                5,
                completeNotes,
                QString(),
                5
                ),
            makeReport(
                QStringLiteral("Existing comment"),
                QStringLiteral("Eun"),
                QString(),
                6,
                completeNotes,
                QStringLiteral("Already has a comment"),
                6
                )
        }
        );

    auto* selection =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchSelectionTable")
            );
    QVERIFY(selection);
    QCOMPARE(selection->rowCount(), 7);

    const QStringList expectedReasons{
        QStringLiteral("Student name is missing."),
        QStringLiteral("AI comments are available for grades E4 through E6."),
        QStringLiteral("Add at least one Did Well note."),
        QStringLiteral("Add at least one Needs Improvement note.")
    };
    for (int row = 0; row < expectedReasons.size(); ++row)
    {
        QVERIFY(!(selection->item(row, 0)->flags() & Qt::ItemIsEnabled));
        QCOMPARE(selection->item(row, 0)->checkState(), Qt::Unchecked);
        QCOMPARE(selection->item(row, 2)->text(), expectedReasons.at(row));
    }

    QVERIFY(selection->item(4, 0)->flags() & Qt::ItemIsEnabled);
    QCOMPARE(selection->item(4, 0)->checkState(), Qt::Checked);
    QCOMPARE(selection->item(4, 2)->text(), QStringLiteral("Ready"));

    QVERIFY(selection->item(5, 0)->flags() & Qt::ItemIsEnabled);
    QCOMPARE(selection->item(5, 0)->checkState(), Qt::Checked);
    QCOMPARE(selection->item(5, 2)->text(), QStringLiteral("Ready"));

    QVERIFY(selection->item(6, 0)->flags() & Qt::ItemIsEnabled);
    QCOMPARE(selection->item(6, 0)->checkState(), Qt::Unchecked);
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogUsesKoreanNameWhenEnglishNameIsBlank()
{
    const QString koreanName = QStringLiteral("\uAE40\uBBFC\uC9C0");
    SpeakingEvalReportData report;
    report.englishName = QStringLiteral(" \t ");
    report.koreanName = koreanName;
    report.grade = 5;
    report.notes =
        QStringLiteral(
            "[Did Well]\nClear pronunciation\n"
            "[Needs Improvement]\nAdd supporting details"
            );
    const int sourceRow = 37;
    SpeakingEvalAiBatchDialog dialog(
        { { QStringLiteral("Korean only"), report, sourceRow } }
        );

    auto* selection =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchSelectionTable")
            );
    auto* createPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCreatePrompt")
            );
    auto* promptEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchPrompt")
            );
    auto* responseEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchResponse")
            );
    auto* parseButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchParse")
            );
    auto* review =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchReviewTable")
            );
    auto* applyButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchApply")
            );
    QVERIFY(selection);
    QVERIFY(createPromptButton);
    QVERIFY(promptEdit);
    QVERIFY(responseEdit);
    QVERIFY(parseButton);
    QVERIFY(review);
    QVERIFY(applyButton);

    QCOMPARE(selection->rowCount(), 1);
    QCOMPARE(selection->item(0, 0)->checkState(), Qt::Checked);

    createPromptButton->click();
    const QString generatedPrompt = promptEdit->toPlainText();
    QVERIFY(
        generatedPrompt.contains(
            QStringLiteral("Student ID: STUDENT_01")
            )
        );
    QVERIFY(!generatedPrompt.contains(koreanName));

    const QString responseComment =
        QStringLiteral(
            "STD_NAME spoke clearly and used strong vocabulary. "
            "Keep adding supporting details and practice difficult sounds. "
            "Your eye contact and confident voice made the presentation "
            "engaging."
            );
    const QString expectedComment =
        QStringLiteral(
            "\uAE40\uBBFC\uC9C0 spoke clearly and used strong vocabulary. "
            "Keep adding supporting details and practice difficult sounds. "
            "Your eye contact and confident voice made the presentation "
            "engaging."
            );
    responseEdit->setPlainText(
        QStringLiteral(
            "<<<STUDENT_01>>>\n%1\n<<<END_STUDENT_01>>>"
            ).arg(responseComment)
        );
    QVERIFY(parseButton->isEnabled());
    parseButton->click();

    QCOMPARE(review->rowCount(), 1);
    QCOMPARE(review->item(0, 0)->checkState(), Qt::Checked);
    QCOMPARE(review->item(0, 2)->text(), QStringLiteral("Ready"));
    QCOMPARE(review->item(0, 4)->text(), expectedComment);
    QVERIFY(applyButton->isEnabled());

    applyButton->click();
    QCOMPARE(dialog.result(), static_cast<int>(QDialog::Accepted));
    const auto acceptedComments = dialog.acceptedComments();
    QCOMPARE(acceptedComments.size(), 1);
    QCOMPARE(acceptedComments.first().sourceRow, sourceRow);
    QVERIFY(acceptedComments.first().oldComment.isEmpty());
    QCOMPARE(acceptedComments.first().newComment, expectedComment);
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogAssessesCommentQualityAndPreservesStatuses()
{
    const QString notes =
        QStringLiteral(
            "[Did Well]\nClear pronunciation\n"
            "[Needs Improvement]\nAdd supporting details"
            );
    const auto makeReport = [&notes](
        const QString& name,
        const int sourceRow
        )
    {
        SpeakingEvalReportData report;
        report.englishName = name;
        report.grade = 5;
        report.notes = notes;
        return SpeakingEvalBatchReportService::StudentReport{
            name,
            report,
            sourceRow
        };
    };

    SpeakingEvalAiBatchDialog dialog(
        {
            makeReport(QStringLiteral("Empty"), 0),
            makeReport(QStringLiteral("Too long"), 1),
            makeReport(QStringLiteral("Short"), 2),
            makeReport(QStringLiteral("Boundary"), 3),
            makeReport(QStringLiteral("Missing"), 4)
        }
        );

    auto* createPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCreatePrompt")
            );
    auto* responseEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchResponse")
            );
    auto* parseButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchParse")
            );
    auto* review =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchReviewTable")
            );
    auto* applyButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchApply")
            );
    QVERIFY(createPromptButton);
    QVERIFY(responseEdit);
    QVERIFY(parseButton);
    QVERIFY(review);
    QVERIFY(applyButton);

    createPromptButton->click();

    const QString supplementaryCharacter =
        QString::fromUcs4(U"\U0001F600");
    const QString rawShortComment =
        QString(97, QLatin1Char('s'))
        + QStringLiteral("   ")
        + QStringLiteral("t");
    const QString shortComment =
        rawShortComment.simplified();
    const QString boundaryComment =
        QString(98, QLatin1Char('b'))
        + supplementaryCharacter;
    QCOMPARE(shortComment.size(), 99);
    QCOMPARE(boundaryComment.size(), 100);

    const auto responseBlock = [](
        const QString& studentId,
        const QString& comment
        )
    {
        return QStringLiteral("<<<%1>>>\n%2\n<<<END_%1>>>")
            .arg(studentId, comment);
    };
    responseEdit->setPlainText(
        QStringList{
            responseBlock(QStringLiteral("STUDENT_01"), QString()),
            responseBlock(
                QStringLiteral("STUDENT_02"),
                QString(451, QLatin1Char('l'))
                ),
            responseBlock(QStringLiteral("STUDENT_03"), rawShortComment),
            responseBlock(
                QStringLiteral("STUDENT_04"),
                boundaryComment
                )
        }.join(QLatin1Char('\n'))
        );
    QVERIFY(parseButton->isEnabled());
    parseButton->click();

    QCOMPARE(review->rowCount(), 5);
    QCOMPARE(review->item(0, 2)->text(), QStringLiteral("No comment"));
    QCOMPARE(review->item(0, 3)->text(), QStringLiteral("0"));
    QCOMPARE(review->item(0, 0)->checkState(), Qt::Unchecked);

    QCOMPARE(
        review->item(1, 2)->text(),
        QStringLiteral("Too long \u2014 maximum 450 characters")
        );
    QCOMPARE(review->item(1, 3)->text(), QStringLiteral("451"));
    QCOMPARE(review->item(1, 0)->checkState(), Qt::Unchecked);

    const QString combinedWarning =
        QStringLiteral(
            "Ready \u2014 outside preferred length, "
            "name placeholder was omitted"
            );
    QCOMPARE(review->item(2, 2)->text(), combinedWarning);
    QCOMPARE(review->item(2, 3)->text(), QStringLiteral("99"));
    QCOMPARE(review->item(2, 4)->text(), shortComment);
    QCOMPARE(review->item(2, 0)->checkState(), Qt::Checked);

    const QString placeholderWarning =
        QStringLiteral("Ready \u2014 name placeholder was omitted");
    QCOMPARE(review->item(3, 2)->text(), placeholderWarning);
    QCOMPARE(review->item(3, 3)->text(), QStringLiteral("100"));
    QCOMPARE(review->item(3, 4)->text(), boundaryComment);
    QCOMPARE(review->item(3, 0)->checkState(), Qt::Checked);
    QVERIFY(applyButton->isEnabled());

    QCOMPARE(
        review->item(4, 2)->text(),
        QStringLiteral("Missing response block")
        );
    QCOMPARE(review->item(4, 3)->text(), QStringLiteral("0"));
    QCOMPARE(review->item(4, 0)->checkState(), Qt::Unchecked);

    review->item(2, 4)->setText(QString());
    QCOMPARE(review->item(2, 2)->text(), combinedWarning);
    QCOMPARE(review->item(2, 3)->text(), QStringLiteral("0"));
    QCOMPARE(review->item(2, 0)->checkState(), Qt::Unchecked);
    QVERIFY(applyButton->isEnabled());

    review->item(3, 4)->setText(QString());
    QCOMPARE(review->item(3, 2)->text(), placeholderWarning);
    QCOMPARE(review->item(3, 3)->text(), QStringLiteral("0"));
    QCOMPARE(review->item(3, 0)->checkState(), Qt::Unchecked);
    QVERIFY(!applyButton->isEnabled());

    review->item(3, 4)->setText(boundaryComment);
    QCOMPARE(review->item(3, 2)->text(), placeholderWarning);
    QCOMPARE(review->item(3, 3)->text(), QStringLiteral("100"));
    QCOMPARE(review->item(3, 0)->checkState(), Qt::Checked);
    QVERIFY(applyButton->isEnabled());

    applyButton->click();
    QCOMPARE(dialog.result(), static_cast<int>(QDialog::Accepted));
    QCOMPARE(dialog.acceptedComments().size(), 1);
    QCOMPARE(dialog.acceptedComments().first().sourceRow, 3);
    QCOMPARE(
        dialog.acceptedComments().first().newComment,
        boundaryComment
        );
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogSelectsEligibleStudentsAndReviewsValidComments()
{
    SpeakingEvalReportData ready;
    ready.englishName = QStringLiteral("Alice");
    ready.grade = 5;
    ready.notes =
        QStringLiteral(
            "[Did Well]\nClear pronunciation\n"
            "[Needs Improvement]\nAdd supporting details"
            );

    SpeakingEvalReportData existing = ready;
    existing.englishName = QStringLiteral("Bob");
    existing.comments = QStringLiteral("Existing comment");

    SpeakingEvalReportData missingNotes = ready;
    missingNotes.englishName = QStringLiteral("Carol");
    missingNotes.notes =
        QStringLiteral("[Did Well]\n\n[Needs Improvement]\nPractice fluency");

    SpeakingEvalReportData unsupportedGrade = ready;
    unsupportedGrade.englishName = QStringLiteral("David");
    unsupportedGrade.grade = 0;

    SpeakingEvalAiBatchDialog dialog(
        {
            { QStringLiteral("Alice"), ready, 0 },
            { QStringLiteral("Bob"), existing, 1 },
            { QStringLiteral("Carol"), missingNotes, 2 },
            { QStringLiteral("David"), unsupportedGrade, 3 }
        }
        );

    auto* selection =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchSelectionTable")
            );
    auto* createPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCreatePrompt")
            );
    auto* promptEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchPrompt")
            );
    auto* responseEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchResponse")
            );
    auto* parseButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchParse")
            );
    auto* review =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchReviewTable")
            );
    auto* applyButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchApply")
            );

    QVERIFY(selection);
    QVERIFY(createPromptButton);
    QVERIFY(promptEdit);
    QVERIFY(responseEdit);
    QVERIFY(parseButton);
    QVERIFY(review);
    QVERIFY(applyButton);
    QCOMPARE(selection->rowCount(), 4);
    QCOMPARE(selection->item(0, 0)->checkState(), Qt::Checked);
    QCOMPARE(selection->item(1, 0)->checkState(), Qt::Unchecked);
    QVERIFY(selection->item(1, 0)->flags() & Qt::ItemIsEnabled);
    QVERIFY(!(selection->item(2, 0)->flags() & Qt::ItemIsEnabled));
    QVERIFY(!(selection->item(3, 0)->flags() & Qt::ItemIsEnabled));

    createPromptButton->click();
    QVERIFY(
        promptEdit->toPlainText().contains(
            QStringLiteral("Student ID: STUDENT_01")
            )
        );
    QVERIFY(
        !promptEdit->toPlainText().contains(
            QStringLiteral("Alice")
            )
        );

    responseEdit->setPlainText(
        QStringLiteral(
            "<<<STUDENT_01>>>\n"
            "STD_NAME spoke clearly and used strong vocabulary. "
            "Keep adding supporting details and practice difficult sounds. "
            "Your eye contact and confident voice made the presentation "
            "engaging.\n"
            "<<<END_STUDENT_01>>>"
            )
        );
    QVERIFY(parseButton->isEnabled());
    parseButton->click();

    QCOMPARE(review->rowCount(), 1);
    QCOMPARE(review->item(0, 0)->checkState(), Qt::Checked);
    QCOMPARE(
        review->item(0, 2)->text(),
        QStringLiteral("Ready")
        );
    QVERIFY(
        review->item(0, 4)->text().startsWith(
            QStringLiteral("Alice spoke clearly")
            )
        );
    QVERIFY(applyButton->isEnabled());

    applyButton->click();
    QCOMPARE(dialog.result(), static_cast<int>(QDialog::Accepted));
    QCOMPARE(dialog.acceptedComments().size(), 1);
    QCOMPARE(dialog.acceptedComments().first().sourceRow, 0);
    QVERIFY(
        dialog.acceptedComments().first().newComment.contains(
            QStringLiteral("Alice")
            )
        );
    QVERIFY(
        !dialog.acceptedComments().first().newComment.contains(
            QStringLiteral("STD_NAME")
            )
        );

    SpeakingEvalRows rows =
        SpeakingEval::emptyRows();
    rows[0][SpeakingEval::toInt(
        SpeakingEvalColumn::EnglishName
        )] = QStringLiteral("Alice");
    SpeakingEvalModel model;
    model.loadData(rows);
    SpeakingEvalTableView table;
    QUndoStack undoStack;
    table.setModel(&model);
    table.setUndoStack(&undoStack);
    QSignalSpy modifiedSpy(
        &model,
        &SpeakingEvalModel::dataModified
        );

    const SpeakingEvalAiBatchAcceptedComment accepted =
        dialog.acceptedComments().first();
    table.applyChanges(
        {
            {
                accepted.sourceRow,
                SpeakingEval::toInt(
                    SpeakingEvalColumn::Comments
                    ),
                accepted.oldComment,
                accepted.newComment
            }
        },
        QStringLiteral("Apply AI Comments")
        );
    QCOMPARE(undoStack.count(), 1);
    QCOMPARE(
        model.rows()
            .at(0)
            .at(
                SpeakingEval::toInt(
                    SpeakingEvalColumn::Comments
                    )
                ),
        accepted.newComment
        );
    QVERIFY(!modifiedSpy.isEmpty());

    undoStack.undo();
    QCOMPARE(
        model.rows()
            .at(0)
            .at(
                SpeakingEval::toInt(
                    SpeakingEvalColumn::Comments
                    )
                ),
        QString()
        );
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogReviewsFullClassMaximumInOrder()
{
    QCOMPARE(SpeakingEval::RowCount, 25);

    const QString notes =
        QStringLiteral(
            "[Did Well]\nClear pronunciation\n"
            "[Needs Improvement]\nAdd supporting details"
            );
    QList<SpeakingEvalBatchReportService::StudentReport> reports;
    QList<QString> englishNames;
    reports.reserve(SpeakingEval::RowCount);
    englishNames.reserve(SpeakingEval::RowCount);
    for (int row = 0; row < SpeakingEval::RowCount; ++row)
    {
        const QString number =
            QStringLiteral("%1")
                .arg(row + 1, 2, 10, QLatin1Char('0'));
        const QString name =
            QStringLiteral("English %1").arg(number);
        SpeakingEvalReportData report;
        report.englishName = name;
        report.koreanName = QStringLiteral("Korean %1").arg(number);
        report.grade = 5;
        report.notes = notes;
        reports.append({name, report, row});
        englishNames.append(name);
    }

    SpeakingEvalAiBatchDialog dialog(reports);
    auto* selection =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchSelectionTable")
            );
    auto* createPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCreatePrompt")
            );
    auto* promptEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchPrompt")
            );
    auto* responseEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchResponse")
            );
    auto* parseButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchParse")
            );
    auto* review =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchReviewTable")
            );
    auto* applyButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchApply")
            );

    QVERIFY(selection);
    QVERIFY(createPromptButton);
    QVERIFY(promptEdit);
    QVERIFY(responseEdit);
    QVERIFY(parseButton);
    QVERIFY(review);
    QVERIFY(applyButton);
    QCOMPARE(selection->rowCount(), SpeakingEval::RowCount);
    QCOMPARE(selection->columnCount(), 3);
    QCOMPARE(review->columnCount(), 5);

    for (int row = 0; row < SpeakingEval::RowCount; ++row)
    {
        for (int column = 0; column < selection->columnCount(); ++column)
        {
            QVERIFY(selection->item(row, column));
        }

        const QString id =
            QStringLiteral("STUDENT_%1")
                .arg(row + 1, 2, 10, QLatin1Char('0'));
        const QTableWidgetItem* includeItem = selection->item(row, 0);
        QVERIFY(includeItem->flags() & Qt::ItemIsEnabled);
        QVERIFY(includeItem->flags() & Qt::ItemIsUserCheckable);
        QCOMPARE(includeItem->checkState(), Qt::Checked);
        QCOMPARE(includeItem->data(Qt::UserRole).toInt(), row);
        QCOMPARE(
            includeItem->data(Qt::UserRole + 1).toString(),
            id
            );
        QCOMPARE(selection->item(row, 1)->text(), englishNames.at(row));
        QCOMPARE(selection->item(row, 2)->text(), QStringLiteral("Ready"));
    }

    createPromptButton->click();
    const QString prompt = promptEdit->toPlainText();
    QVERIFY(!prompt.isEmpty());
    QCOMPARE(
        prompt.count(
            QRegularExpression(
                QStringLiteral(R"(Student ID: STUDENT_[0-9]{2})")
                )
            ),
        SpeakingEval::RowCount
        );
    int previousIdPosition = -1;
    for (int row = 0; row < SpeakingEval::RowCount; ++row)
    {
        const QString id =
            QStringLiteral("STUDENT_%1")
                .arg(row + 1, 2, 10, QLatin1Char('0'));
        const int idPosition =
            prompt.indexOf(QStringLiteral("Student ID: %1").arg(id));
        QVERIFY(idPosition > previousIdPosition);
        QVERIFY(!prompt.contains(englishNames.at(row)));
        previousIdPosition = idPosition;
    }

    QStringList responseBlocks;
    QList<QString> expectedComments;
    expectedComments.reserve(SpeakingEval::RowCount);
    for (int row = 0; row < SpeakingEval::RowCount; ++row)
    {
        expectedComments.append(QString());
    }
    for (int row = SpeakingEval::RowCount - 1; row >= 0; --row)
    {
        const QString id =
            QStringLiteral("STUDENT_%1")
                .arg(row + 1, 2, 10, QLatin1Char('0'));
        const QString detail =
            QStringLiteral("milestone %1")
                .arg(row + 1, 2, 10, QLatin1Char('0'));
        const QString commentTail =
            QStringLiteral(
                " improved fluency and used a specific supporting detail %1. "
                ).arg(detail)
            + QString(105, QLatin1Char('a'));
        const QString rawComment = QStringLiteral("STD_NAME") + commentTail;
        expectedComments[row] = englishNames.at(row) + commentTail;
        responseBlocks.append(
            QStringLiteral("<<<%1>>>\n%2\n<<<END_%1>>>")
                .arg(id, rawComment)
            );
    }
    responseEdit->setPlainText(responseBlocks.join(QLatin1Char('\n')));
    QVERIFY(parseButton->isEnabled());
    parseButton->click();

    QCOMPARE(review->rowCount(), SpeakingEval::RowCount);
    for (int row = 0; row < SpeakingEval::RowCount; ++row)
    {
        for (int column = 0; column < review->columnCount(); ++column)
        {
            QVERIFY(review->item(row, column));
        }

        const QTableWidgetItem* applyItem = review->item(row, 0);
        QCOMPARE(applyItem->data(Qt::UserRole).toInt(), row);
        QCOMPARE(applyItem->checkState(), Qt::Checked);
        QCOMPARE(review->item(row, 1)->text(), englishNames.at(row));
        QCOMPARE(review->item(row, 2)->text(), QStringLiteral("Ready"));
        QCOMPARE(
            review->item(row, 3)->text(),
            QString::number(expectedComments.at(row).size())
            );
        QCOMPARE(review->item(row, 4)->text(), expectedComments.at(row));
    }
    QVERIFY(applyButton->isEnabled());

    applyButton->click();
    QCOMPARE(dialog.result(), static_cast<int>(QDialog::Accepted));
    const auto accepted = dialog.acceptedComments();
    QCOMPARE(accepted.size(), SpeakingEval::RowCount);
    for (int row = 0; row < SpeakingEval::RowCount; ++row)
    {
        QCOMPARE(accepted.at(row).sourceRow, row);
        QCOMPARE(accepted.at(row).oldComment, QString());
        QCOMPARE(accepted.at(row).newComment, expectedComments.at(row));
    }
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogRedactsUncheckedClassmateNames()
{
    SpeakingEvalReportData alice;
    alice.englishName = QStringLiteral("Alice");
    alice.koreanName = QStringLiteral("김민지");
    alice.grade = 4;
    alice.notes =
        QStringLiteral(
            "[Did Well]\n"
            "Alice (김민지) explained her thinking clearly after "
            "Bob (박서준) shared a useful example.\n"
            "[Needs Improvement]\n"
            "Alice should encourage Bob to add supporting details."
            );

    SpeakingEvalReportData bob;
    bob.englishName = QStringLiteral("Bob");
    bob.koreanName = QStringLiteral("박서준");
    bob.grade = 5;
    bob.notes =
        QStringLiteral(
            "[Did Well]\nOrganized the presentation clearly\n"
            "[Needs Improvement]\nAdd more supporting details"
            );

    SpeakingEvalAiBatchDialog dialog(
        {
            {
                QStringLiteral("Alice (김민지)"),
                alice,
                0
            },
            {
                QStringLiteral("Bob (박서준)"),
                bob,
                1
            }
        }
        );

    auto* selection =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchSelectionTable")
            );
    auto* createPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCreatePrompt")
            );
    auto* promptEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchPrompt")
            );
    QVERIFY(selection);
    QVERIFY(createPromptButton);
    QVERIFY(promptEdit);
    QCOMPARE(selection->rowCount(), 2);
    QVERIFY(selection->item(0, 0)->flags() & Qt::ItemIsEnabled);
    QVERIFY(selection->item(1, 0)->flags() & Qt::ItemIsEnabled);
    QCOMPARE(selection->item(0, 2)->text(), QStringLiteral("Ready"));
    QCOMPARE(selection->item(1, 2)->text(), QStringLiteral("Ready"));
    QCOMPARE(selection->item(0, 0)->checkState(), Qt::Checked);
    selection->item(1, 0)->setCheckState(Qt::Unchecked);
    QCOMPARE(selection->item(1, 0)->checkState(), Qt::Unchecked);

    createPromptButton->click();

    const QString generatedPrompt = promptEdit->toPlainText();
    QVERIFY(
        generatedPrompt.contains(
            QStringLiteral("Student ID: STUDENT_01")
            )
        );
    QCOMPARE(generatedPrompt.count(QStringLiteral("Student ID:")), 1);
    QVERIFY(!generatedPrompt.contains(QStringLiteral("STUDENT_02")));
    QVERIFY(
        generatedPrompt.contains(
            QStringLiteral(
                "STD_NAME (STD_NAME) explained her thinking clearly after "
                "CLASSMATE (CLASSMATE) shared a useful example."
                )
            )
        );
    QVERIFY(!generatedPrompt.contains(QStringLiteral("Alice")));
    QVERIFY(!generatedPrompt.contains(QStringLiteral("김민지")));
    QVERIFY(!generatedPrompt.contains(QStringLiteral("Bob")));
    QVERIFY(!generatedPrompt.contains(QStringLiteral("박서준")));
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogRedactsOverlappingUncheckedClassmateName()
{
    SpeakingEvalReportData alice;
    alice.englishName = QStringLiteral("Alice");
    alice.koreanName = QStringLiteral("김민지");
    alice.grade = 4;
    alice.notes =
        QStringLiteral(
            "[Did Well]\n"
            "Alice presented her idea clearly after Alice Jones "
            "shared a useful example.\n"
            "[Needs Improvement]\n"
            "김민지 should ask 박서준 for more supporting details."
            );

    SpeakingEvalReportData classmate;
    classmate.englishName = QStringLiteral("Alice Jones");
    classmate.koreanName = QStringLiteral("박서준");
    classmate.grade = 5;
    classmate.notes =
        QStringLiteral(
            "[Did Well]\nOrganized the presentation clearly\n"
            "[Needs Improvement]\nAdd more supporting details"
            );

    SpeakingEvalAiBatchDialog dialog(
        {
            {
                QStringLiteral("Alice (김민지)"),
                alice,
                0
            },
            {
                QStringLiteral("Alice Jones (박서준)"),
                classmate,
                1
            }
        }
        );

    auto* selection =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchSelectionTable")
            );
    auto* createPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCreatePrompt")
            );
    auto* promptEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchPrompt")
            );
    QVERIFY(selection);
    QVERIFY(createPromptButton);
    QVERIFY(promptEdit);
    QCOMPARE(selection->rowCount(), 2);
    QCOMPARE(selection->item(0, 0)->checkState(), Qt::Checked);
    selection->item(1, 0)->setCheckState(Qt::Unchecked);
    QCOMPARE(selection->item(1, 0)->checkState(), Qt::Unchecked);

    createPromptButton->click();

    const QString generatedPrompt = promptEdit->toPlainText();
    QVERIFY(
        generatedPrompt.contains(
            QStringLiteral("Student ID: STUDENT_01")
            )
        );
    QCOMPARE(generatedPrompt.count(QStringLiteral("Student ID:")), 1);
    QVERIFY(!generatedPrompt.contains(QStringLiteral("STUDENT_02")));
    QVERIFY(
        generatedPrompt.contains(
            QStringLiteral(
                "STD_NAME presented her idea clearly after CLASSMATE "
                "shared a useful example."
                )
            )
        );
    QVERIFY(
        generatedPrompt.contains(
            QStringLiteral(
                "STD_NAME should ask CLASSMATE for more supporting details."
                )
            )
        );
    QVERIFY(!generatedPrompt.contains(QStringLiteral("Alice")));
    QVERIFY(!generatedPrompt.contains(QStringLiteral("Alice Jones")));
    QVERIFY(!generatedPrompt.contains(QStringLiteral("Jones")));
    QVERIFY(!generatedPrompt.contains(QStringLiteral("김민지")));
    QVERIFY(!generatedPrompt.contains(QStringLiteral("박서준")));
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogAppliesOnlyRecheckedReadyComment()
{
    const auto makeReport = [](
        const QString& name,
        const int sourceRow
        )
    {
        SpeakingEvalReportData report;
        report.englishName = name;
        report.grade = 5;
        report.notes =
            QStringLiteral(
                "[Did Well]\nClear pronunciation\n"
                "[Needs Improvement]\nAdd supporting details"
                );
        return SpeakingEvalBatchReportService::StudentReport{
            name,
            report,
            sourceRow
        };
    };

    SpeakingEvalAiBatchDialog dialog(
        {
            makeReport(QStringLiteral("Alice"), 4),
            makeReport(QStringLiteral("Bob"), 9)
        }
        );

    auto* selection =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchSelectionTable")
            );
    auto* createPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCreatePrompt")
            );
    auto* promptEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchPrompt")
            );
    auto* responseEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchResponse")
            );
    auto* parseButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchParse")
            );
    auto* review =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchReviewTable")
            );
    auto* applyButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchApply")
            );
    QVERIFY(selection);
    QVERIFY(createPromptButton);
    QVERIFY(promptEdit);
    QVERIFY(responseEdit);
    QVERIFY(parseButton);
    QVERIFY(review);
    QVERIFY(applyButton);

    QCOMPARE(selection->rowCount(), 2);
    QCOMPARE(selection->item(0, 0)->checkState(), Qt::Checked);
    QCOMPARE(selection->item(1, 0)->checkState(), Qt::Checked);
    createPromptButton->click();
    QVERIFY(
        promptEdit->toPlainText().contains(
            QStringLiteral("Student ID: STUDENT_01")
            )
        );
    QVERIFY(
        promptEdit->toPlainText().contains(
            QStringLiteral("Student ID: STUDENT_02")
            )
        );

    const QString bobResponse =
        QStringLiteral(
            "STD_NAME organized ideas clearly and spoke with a confident "
            "voice. Keep adding examples to support each point and practice "
            "new vocabulary. Your clear pronunciation helped the audience "
            "understand the presentation."
            );
    responseEdit->setPlainText(
        QStringLiteral(
            "<<<STUDENT_01>>>\n"
            "STD_NAME spoke clearly and used strong vocabulary. "
            "Keep adding supporting details and practice difficult sounds. "
            "Your eye contact and confident voice made the presentation "
            "engaging.\n"
            "<<<END_STUDENT_01>>>\n"
            "<<<STUDENT_02>>>\n"
            "%1\n"
            "<<<END_STUDENT_02>>>"
            ).arg(bobResponse)
        );
    QVERIFY(parseButton->isEnabled());
    parseButton->click();

    QCOMPARE(review->rowCount(), 2);
    QCOMPARE(review->item(0, 2)->text(), QStringLiteral("Ready"));
    QCOMPARE(review->item(1, 2)->text(), QStringLiteral("Ready"));
    QCOMPARE(review->item(0, 0)->checkState(), Qt::Checked);
    QCOMPARE(review->item(1, 0)->checkState(), Qt::Checked);
    QVERIFY(applyButton->isEnabled());

    review->item(0, 0)->setCheckState(Qt::Unchecked);
    review->item(1, 0)->setCheckState(Qt::Unchecked);
    QCOMPARE(review->item(0, 2)->text(), QStringLiteral("Ready"));
    QCOMPARE(review->item(1, 2)->text(), QStringLiteral("Ready"));
    QVERIFY(!applyButton->isEnabled());

    review->item(1, 0)->setCheckState(Qt::Checked);
    QCOMPARE(review->item(0, 0)->checkState(), Qt::Unchecked);
    QCOMPARE(review->item(1, 0)->checkState(), Qt::Checked);
    QVERIFY(applyButton->isEnabled());

    applyButton->click();

    QCOMPARE(dialog.result(), static_cast<int>(QDialog::Accepted));
    const auto acceptedComments = dialog.acceptedComments();
    QCOMPARE(acceptedComments.size(), 1);
    QCOMPARE(acceptedComments.first().sourceRow, 9);
    QVERIFY(acceptedComments.first().oldComment.isEmpty());
    QCOMPARE(
        acceptedComments.first().newComment,
        QStringLiteral(
            "Bob organized ideas clearly and spoke with a confident voice. "
            "Keep adding examples to support each point and practice new "
            "vocabulary. Your clear pronunciation helped the audience "
            "understand the presentation."
            )
        );
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogCopyOpenCopiesPromptAndOpensGemini()
{
    using PersistedProvider =
        ClassMngr::Next::Application::AiCommentProvider;
    using ProviderPreferences =
        ClassMngr::Next::Platform::
            SettingsManagerAiCommentProviderPreferencesPort;

    const ProviderPreferences providerPreferences;
    AiCommentProviderPreferenceRestorer restoreProvider(
        providerPreferences.read()
        );
    QVERIFY(
        providerPreferences.write(PersistedProvider::Gemini).hasValue()
        );
    SettingsManager::instance().sync();

    SpeakingEvalPromptPreviewCapturedUrlHandler capturedUrlHandler;
    SpeakingEvalPromptPreviewHttpsUrlHandlerRegistration urlHandlerRegistration(
        &capturedUrlHandler
        );

    SpeakingEvalReportData report;
    report.englishName = QStringLiteral("Alice");
    report.koreanName = QStringLiteral("김민지");
    report.grade = 4;
    report.notes =
        QStringLiteral(
            "[Did Well]\nClear pronunciation\n"
            "[Needs Improvement]\nAdd supporting details"
            );
    SpeakingEvalAiBatchDialog dialog(
        {
            {
                QStringLiteral("Alice (김민지)"),
                report,
                0
            }
        }
        );

    auto* createPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCreatePrompt")
            );
    auto* promptEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchPrompt")
            );
    auto* copyOpenButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCopyOpen")
            );
    QVERIFY(createPromptButton);
    QVERIFY(promptEdit);
    QVERIFY(copyOpenButton);
    QVERIFY(createPromptButton->isEnabled());

    QApplication::clipboard()->clear();
    createPromptButton->click();
    const QString generatedPrompt = promptEdit->toPlainText();
    QVERIFY(!generatedPrompt.isEmpty());
    QVERIFY(copyOpenButton->isEnabled());
    QVERIFY(generatedPrompt.contains(QStringLiteral("STD_NAME")));
    QVERIFY(!generatedPrompt.contains(QStringLiteral("Alice")));
    QVERIFY(!generatedPrompt.contains(QStringLiteral("김민지")));

    copyOpenButton->click();

    QCOMPARE(QApplication::clipboard()->text(), generatedPrompt);
    QCOMPARE(capturedUrlHandler.urls.size(), 1);
    QCOMPARE(
        capturedUrlHandler.urls.constFirst(),
        QUrl(QStringLiteral("https://gemini.google.com/app"))
        );
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogCopyPromptCopiesWithoutOpeningUrl()
{
    SpeakingEvalPromptPreviewCapturedUrlHandler capturedUrlHandler;
    SpeakingEvalPromptPreviewHttpsUrlHandlerRegistration urlHandlerRegistration(
        &capturedUrlHandler
        );

    const QString englishName = QStringLiteral("Alice");
    const QString koreanName = QStringLiteral("김민지");
    SpeakingEvalReportData report;
    report.englishName = englishName;
    report.koreanName = koreanName;
    report.grade = 5;
    report.notes =
        QStringLiteral(
            "[Did Well]\nClear pronunciation\n"
            "[Needs Improvement]\nAdd supporting details"
            );
    SpeakingEvalAiBatchDialog dialog(
        {
            {
                QStringLiteral("Alice (김민지)"),
                report,
                9
            }
        }
        );

    auto* createPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCreatePrompt")
            );
    auto* promptEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchPrompt")
            );
    auto* copyPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCopyPrompt")
            );
    QVERIFY(createPromptButton);
    QVERIFY(promptEdit);
    QVERIFY(copyPromptButton);
    QVERIFY(createPromptButton->isEnabled());

    QApplication::clipboard()->clear();
    createPromptButton->click();
    const QString generatedPrompt = promptEdit->toPlainText();
    QVERIFY(!generatedPrompt.isEmpty());
    QVERIFY(copyPromptButton->isEnabled());
    QVERIFY(generatedPrompt.contains(QStringLiteral("STD_NAME")));
    QVERIFY(!generatedPrompt.contains(englishName));
    QVERIFY(!generatedPrompt.contains(koreanName));

    copyPromptButton->click();

    QCOMPARE(QApplication::clipboard()->text(), generatedPrompt);
    QVERIFY(capturedUrlHandler.urls.isEmpty());
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogSelectionChangesClearGeneratedReviewState()
{
    SpeakingEvalReportData alice;
    alice.englishName = QStringLiteral("Alice");
    alice.koreanName = QStringLiteral("김민지");
    alice.grade = 4;
    alice.notes =
        QStringLiteral(
            "[Did Well]\nClear pronunciation\n"
            "[Needs Improvement]\nAdd supporting details"
            );

    SpeakingEvalReportData bob;
    bob.englishName = QStringLiteral("Bob");
    bob.koreanName = QStringLiteral("박서준");
    bob.grade = 5;
    bob.notes =
        QStringLiteral(
            "[Did Well]\nConfident voice\n"
            "[Needs Improvement]\nPractice transitions"
            );

    SpeakingEvalAiBatchDialog dialog(
        {
            { QStringLiteral("Alice (김민지)"), alice, 0 },
            { QStringLiteral("Bob (박서준)"), bob, 1 }
        }
        );

    auto* selection =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchSelectionTable")
            );
    auto* createPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCreatePrompt")
            );
    auto* promptEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchPrompt")
            );
    auto* responseEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchResponse")
            );
    auto* copyPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCopyPrompt")
            );
    auto* copyOpenButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCopyOpen")
            );
    auto* parseButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchParse")
            );
    auto* parseSummary =
        dialog.findChild<QLabel*>(
            QStringLiteral("speakingEvalAiBatchParseSummary")
            );
    auto* review =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchReviewTable")
            );
    auto* applyButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchApply")
            );
    QVERIFY(selection);
    QVERIFY(createPromptButton);
    QVERIFY(promptEdit);
    QVERIFY(responseEdit);
    QVERIFY(copyPromptButton);
    QVERIFY(copyOpenButton);
    QVERIFY(parseButton);
    QVERIFY(parseSummary);
    QVERIFY(review);
    QVERIFY(applyButton);
    QCOMPARE(selection->rowCount(), 2);
    QCOMPARE(selection->item(0, 0)->checkState(), Qt::Checked);
    QCOMPARE(selection->item(1, 0)->checkState(), Qt::Checked);

    createPromptButton->click();
    QVERIFY(promptEdit->toPlainText().contains(
        QStringLiteral("Student ID: STUDENT_01")
        ));
    QVERIFY(promptEdit->toPlainText().contains(
        QStringLiteral("Student ID: STUDENT_02")
        ));

    responseEdit->setPlainText(
        QStringLiteral(
            "<<<STUDENT_01>>>\n"
            "Great work, STD_NAME spoke clearly and shared ideas with confidence. "
            "Keep practicing difficult sounds and add supporting details to "
            "make your next presentation stronger. Your steady pacing and "
            "clear pronunciation helped listeners follow each point.\n"
            "<<<END_STUDENT_01>>>\n"
            "<<<STUDENT_02>>>\n"
            "STD_NAME organized the presentation well and used a confident voice. "
            "Continue adding examples and practicing transitions between ideas. "
            "Your clear explanations and steady pacing made the main points "
            "easy to understand.\n"
            "<<<END_STUDENT_02>>>"
            )
        );
    QVERIFY(parseButton->isEnabled());
    parseButton->click();

    QCOMPARE(review->rowCount(), 2);
    QCOMPARE(review->item(0, 2)->text(), QStringLiteral("Ready"));
    QCOMPARE(review->item(1, 2)->text(), QStringLiteral("Ready"));
    QVERIFY(!parseSummary->text().isEmpty());

    selection->item(1, 0)->setCheckState(Qt::Unchecked);

    QCOMPARE(selection->item(0, 0)->checkState(), Qt::Checked);
    QCOMPARE(selection->item(1, 0)->checkState(), Qt::Unchecked);
    QVERIFY(promptEdit->toPlainText().isEmpty());
    QVERIFY(responseEdit->toPlainText().isEmpty());
    QVERIFY(parseSummary->text().isEmpty());
    QCOMPARE(review->rowCount(), 0);
    QVERIFY(!copyPromptButton->isEnabled());
    QVERIFY(!copyOpenButton->isEnabled());
    QVERIFY(!parseButton->isEnabled());
    QVERIFY(!applyButton->isEnabled());
    QVERIFY(createPromptButton->isEnabled());

    createPromptButton->click();
    const QString regeneratedPrompt = promptEdit->toPlainText();
    QVERIFY(!regeneratedPrompt.isEmpty());
    QVERIFY(regeneratedPrompt.contains(
        QStringLiteral("Student ID: STUDENT_01")
        ));
    QVERIFY(!regeneratedPrompt.contains(
        QStringLiteral("Student ID: STUDENT_02")
        ));
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogDisablesPromptWhenNoReportsAreIncluded()
{
    const QString notes =
        QStringLiteral(
            "[Did Well]\nClear pronunciation\n"
            "[Needs Improvement]\nAdd supporting details"
            );
    const auto makeReport = [&notes](
        const QString& englishName,
        const int grade,
        const int sourceRow
        )
    {
        SpeakingEvalReportData report;
        report.englishName = englishName;
        report.grade = grade;
        report.notes = notes;
        return SpeakingEvalBatchReportService::StudentReport{
            englishName,
            report,
            sourceRow
        };
    };
    SpeakingEvalAiBatchDialog dialog(
        {
            makeReport(QStringLiteral("Alice"), 4, 0),
            makeReport(QStringLiteral("Bob"), 5, 1)
        }
        );

    auto* selection =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchSelectionTable")
            );
    auto* createPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCreatePrompt")
            );
    auto* promptEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchPrompt")
            );
    QVERIFY(selection);
    QVERIFY(createPromptButton);
    QVERIFY(promptEdit);
    QCOMPARE(selection->rowCount(), 2);
    QCOMPARE(selection->item(0, 0)->checkState(), Qt::Checked);
    QCOMPARE(selection->item(1, 0)->checkState(), Qt::Checked);
    QVERIFY(createPromptButton->isEnabled());

    selection->item(0, 0)->setCheckState(Qt::Unchecked);
    selection->item(1, 0)->setCheckState(Qt::Unchecked);
    QCOMPARE(selection->item(0, 0)->checkState(), Qt::Unchecked);
    QCOMPARE(selection->item(1, 0)->checkState(), Qt::Unchecked);
    QVERIFY(!createPromptButton->isEnabled());

    createPromptButton->click();
    QVERIFY(promptEdit->toPlainText().isEmpty());

    selection->item(0, 0)->setCheckState(Qt::Checked);
    QCOMPARE(selection->item(0, 0)->checkState(), Qt::Checked);
    QVERIFY(createPromptButton->isEnabled());
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogResponseEditsClearStaleReviewState()
{
    SpeakingEvalReportData alice;
    alice.englishName = QStringLiteral("Alice");
    alice.koreanName = QStringLiteral("김민지");
    alice.grade = 5;
    alice.notes =
        QStringLiteral(
            "[Did Well]\nClear pronunciation\n"
            "[Needs Improvement]\nAdd supporting details"
            );

    SpeakingEvalAiBatchDialog dialog(
        {
            { QStringLiteral("Alice (김민지)"), alice, 0 }
        }
        );

    auto* createPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCreatePrompt")
            );
    auto* promptEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchPrompt")
            );
    auto* responseEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchResponse")
            );
    auto* copyPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCopyPrompt")
            );
    auto* copyOpenButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCopyOpen")
            );
    auto* parseButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchParse")
            );
    auto* parseSummary =
        dialog.findChild<QLabel*>(
            QStringLiteral("speakingEvalAiBatchParseSummary")
            );
    auto* review =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchReviewTable")
            );
    auto* applyButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchApply")
            );
    QVERIFY(createPromptButton);
    QVERIFY(promptEdit);
    QVERIFY(responseEdit);
    QVERIFY(copyPromptButton);
    QVERIFY(copyOpenButton);
    QVERIFY(parseButton);
    QVERIFY(parseSummary);
    QVERIFY(review);
    QVERIFY(applyButton);

    createPromptButton->click();
    const QString generatedPrompt = promptEdit->toPlainText();
    QVERIFY(!generatedPrompt.isEmpty());
    QVERIFY(generatedPrompt.contains(QStringLiteral("STUDENT_01")));

    const QString initialResponse =
        QStringLiteral(
            "<<<STUDENT_01>>>\n"
            "STD_NAME spoke clearly and used strong vocabulary. "
            "Keep adding supporting details and practice difficult sounds. "
            "Your eye contact and confident voice made the presentation "
            "engaging.\n"
            "<<<END_STUDENT_01>>>"
            );
    responseEdit->setPlainText(initialResponse);
    QVERIFY(parseButton->isEnabled());
    parseButton->click();

    QCOMPARE(review->rowCount(), 1);
    QCOMPARE(review->item(0, 2)->text(), QStringLiteral("Ready"));
    QVERIFY(review->item(0, 4)->text().contains(
        QStringLiteral("Alice spoke clearly")
        ));
    QVERIFY(!parseSummary->text().isEmpty());
    QVERIFY(applyButton->isEnabled());

    QString editedResponse = initialResponse;
    editedResponse.replace(
        QStringLiteral("spoke clearly"),
        QStringLiteral("presented clearly")
        );
    responseEdit->setPlainText(editedResponse);

    QCOMPARE(responseEdit->toPlainText(), editedResponse);
    QCOMPARE(promptEdit->toPlainText(), generatedPrompt);
    QCOMPARE(review->rowCount(), 0);
    QVERIFY(parseSummary->text().isEmpty());
    QVERIFY(!applyButton->isEnabled());
    QVERIFY(parseButton->isEnabled());
    QVERIFY(copyPromptButton->isEnabled());
    QVERIFY(copyOpenButton->isEnabled());

    parseButton->click();

    QCOMPARE(review->rowCount(), 1);
    QCOMPARE(review->item(0, 2)->text(), QStringLiteral("Ready"));
    QVERIFY(review->item(0, 4)->text().contains(
        QStringLiteral("Alice presented clearly")
        ));
    QVERIFY(!parseSummary->text().isEmpty());
    QVERIFY(applyButton->isEnabled());
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogClearingResponseClearsStaleReviewState()
{
    SpeakingEvalReportData alice;
    alice.englishName = QStringLiteral("Alice");
    alice.koreanName = QStringLiteral("김민지");
    alice.grade = 5;
    alice.notes =
        QStringLiteral(
            "[Did Well]\nClear pronunciation\n"
            "[Needs Improvement]\nAdd supporting details"
            );

    SpeakingEvalAiBatchDialog dialog(
        {
            { QStringLiteral("Alice (김민지)"), alice, 0 }
        }
        );

    auto* createPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCreatePrompt")
            );
    auto* promptEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchPrompt")
            );
    auto* responseEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchResponse")
            );
    auto* copyPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCopyPrompt")
            );
    auto* copyOpenButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCopyOpen")
            );
    auto* parseButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchParse")
            );
    auto* parseSummary =
        dialog.findChild<QLabel*>(
            QStringLiteral("speakingEvalAiBatchParseSummary")
            );
    auto* review =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchReviewTable")
            );
    auto* applyButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchApply")
            );
    QVERIFY(createPromptButton);
    QVERIFY(promptEdit);
    QVERIFY(responseEdit);
    QVERIFY(copyPromptButton);
    QVERIFY(copyOpenButton);
    QVERIFY(parseButton);
    QVERIFY(parseSummary);
    QVERIFY(review);
    QVERIFY(applyButton);

    createPromptButton->click();
    const QString generatedPrompt = promptEdit->toPlainText();
    QVERIFY(!generatedPrompt.isEmpty());

    const QString validResponse =
        QStringLiteral(
            "<<<STUDENT_01>>>\n"
            "STD_NAME spoke clearly and used strong vocabulary. "
            "Keep adding supporting details and practice difficult sounds. "
            "Your eye contact and confident voice made the presentation "
            "engaging.\n"
            "<<<END_STUDENT_01>>>"
            );
    responseEdit->setPlainText(validResponse);
    QVERIFY(parseButton->isEnabled());
    parseButton->click();

    QCOMPARE(review->rowCount(), 1);
    QCOMPARE(review->item(0, 2)->text(), QStringLiteral("Ready"));
    QVERIFY(!parseSummary->text().isEmpty());
    QVERIFY(applyButton->isEnabled());

    responseEdit->clear();

    QVERIFY(responseEdit->toPlainText().isEmpty());
    QCOMPARE(promptEdit->toPlainText(), generatedPrompt);
    QCOMPARE(review->rowCount(), 0);
    QVERIFY(parseSummary->text().isEmpty());
    QVERIFY(!parseButton->isEnabled());
    QVERIFY(!applyButton->isEnabled());
    QVERIFY(copyPromptButton->isEnabled());
    QVERIFY(copyOpenButton->isEnabled());

    responseEdit->setPlainText(validResponse);
    QCOMPARE(promptEdit->toPlainText(), generatedPrompt);
    QVERIFY(parseButton->isEnabled());
    parseButton->click();

    QCOMPARE(review->rowCount(), 1);
    QCOMPARE(review->item(0, 2)->text(), QStringLiteral("Ready"));
    QVERIFY(!parseSummary->text().isEmpty());
    QVERIFY(applyButton->isEnabled());
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogParsesDuplicateMalformedAndUnknownBlocks()
{
    const auto makeReport = [](
        const QString& name,
        const int sourceRow
        )
    {
        SpeakingEvalReportData report;
        report.englishName = name;
        report.grade = 5;
        report.notes =
            QStringLiteral(
                "[Did Well]\nClear pronunciation\n"
                "[Needs Improvement]\nAdd supporting details"
                );
        return SpeakingEvalBatchReportService::StudentReport{
            name,
            report,
            sourceRow
        };
    };

    SpeakingEvalAiBatchDialog dialog(
        {
            makeReport(QStringLiteral("Alice"), 0),
            makeReport(QStringLiteral("Bob"), 1),
            makeReport(QStringLiteral("Carol"), 2)
        }
        );

    auto* createPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCreatePrompt")
            );
    auto* responseEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchResponse")
            );
    auto* parseButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchParse")
            );
    auto* parseSummary =
        dialog.findChild<QLabel*>(
            QStringLiteral("speakingEvalAiBatchParseSummary")
            );
    auto* review =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchReviewTable")
            );
    auto* applyButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchApply")
            );
    QVERIFY(createPromptButton);
    QVERIFY(responseEdit);
    QVERIFY(parseButton);
    QVERIFY(parseSummary);
    QVERIFY(review);
    QVERIFY(applyButton);

    createPromptButton->click();
    QVERIFY(!parseButton->isEnabled());

    responseEdit->setPlainText(
        QStringLiteral(
            "<<<STUDENT_01>>>\n"
            "First duplicate response.\n"
            "<<<END_STUDENT_01>>>\n"
            "<<<STUDENT_01>>>\n"
            "Second duplicate response.\n"
            "<<<END_STUDENT_01>>>\n"
            "<<<STUDENT_02>>>\n"
            "STD_NAME spoke clearly and used strong vocabulary. "
            "Keep adding supporting details and practice difficult sounds. "
            "Your eye contact and confident voice made the presentation "
            "engaging.\n"
            "<<<END_STUDENT_02>>>\n"
            "<<<STUDENT_03>>>\n"
            "This block is truncated.\n"
            "<<<STUDENT_99>>>\n"
            "Unknown student.\n"
            "<<<END_STUDENT_99>>>"
            )
        );
    QVERIFY(parseButton->isEnabled());
    parseButton->click();

    QCOMPARE(review->rowCount(), 3);
    QCOMPARE(
        review->item(0, 2)->text(),
        QStringLiteral("Duplicate response blocks")
        );
    QCOMPARE(
        review->item(1, 2)->text(),
        QStringLiteral("Ready")
        );
    QCOMPARE(
        review->item(2, 2)->text(),
        QStringLiteral("Malformed response block")
        );
    QCOMPARE(review->item(0, 0)->checkState(), Qt::Unchecked);
    QCOMPARE(review->item(1, 0)->checkState(), Qt::Checked);
    QCOMPARE(review->item(2, 0)->checkState(), Qt::Unchecked);
    QCOMPARE(
        parseSummary->text(),
        QStringLiteral(
            "1 of 3 selected students were parsed. "
            "Unknown IDs were ignored: STUDENT_99"
            )
        );
    QVERIFY(applyButton->isEnabled());
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogAppliesValidCommentWhenOtherBlockIsMissing()
{
    const auto makeReport = [](
        const QString& name,
        const int sourceRow
        )
    {
        SpeakingEvalReportData report;
        report.englishName = name;
        report.grade = 5;
        report.notes =
            QStringLiteral(
                "[Did Well]\nClear pronunciation\n"
                "[Needs Improvement]\nAdd supporting details"
                );
        return SpeakingEvalBatchReportService::StudentReport{
            name,
            report,
            sourceRow
        };
    };

    SpeakingEvalAiBatchDialog dialog(
        {
            makeReport(QStringLiteral("Alice"), 4),
            makeReport(QStringLiteral("Bob"), 17)
        }
        );
    auto* selection =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchSelectionTable")
            );
    auto* createPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCreatePrompt")
            );
    auto* promptEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchPrompt")
            );
    auto* responseEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchResponse")
            );
    auto* parseButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchParse")
            );
    auto* review =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchReviewTable")
            );
    auto* applyButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchApply")
            );
    QVERIFY(selection);
    QVERIFY(createPromptButton);
    QVERIFY(promptEdit);
    QVERIFY(responseEdit);
    QVERIFY(parseButton);
    QVERIFY(review);
    QVERIFY(applyButton);

    QCOMPARE(selection->rowCount(), 2);
    QCOMPARE(selection->item(0, 0)->checkState(), Qt::Checked);
    QCOMPARE(selection->item(1, 0)->checkState(), Qt::Checked);
    createPromptButton->click();
    QVERIFY(
        promptEdit->toPlainText().contains(
            QStringLiteral("Student ID: STUDENT_01")
            )
        );
    QVERIFY(
        promptEdit->toPlainText().contains(
            QStringLiteral("Student ID: STUDENT_02")
            )
        );

    responseEdit->setPlainText(
        QStringLiteral(
            "<<<STUDENT_02>>>\n"
            "STD_NAME spoke clearly and used strong vocabulary. "
            "Keep adding supporting details and practice difficult sounds. "
            "Your eye contact and confident voice made the presentation "
            "engaging.\n"
            "<<<END_STUDENT_02>>>"
            )
        );
    QVERIFY(parseButton->isEnabled());
    parseButton->click();

    QCOMPARE(review->rowCount(), 2);
    QCOMPARE(
        review->item(0, 2)->text(),
        QStringLiteral("Missing response block")
        );
    QCOMPARE(review->item(1, 2)->text(), QStringLiteral("Ready"));
    QCOMPARE(review->item(0, 0)->checkState(), Qt::Unchecked);
    QCOMPARE(review->item(1, 0)->checkState(), Qt::Checked);
    QVERIFY(applyButton->isEnabled());

    applyButton->click();

    QCOMPARE(dialog.result(), static_cast<int>(QDialog::Accepted));
    const auto acceptedComments = dialog.acceptedComments();
    QCOMPARE(acceptedComments.size(), 1);
    QCOMPARE(acceptedComments.first().sourceRow, 17);
    QVERIFY(acceptedComments.first().oldComment.isEmpty());
    QCOMPARE(
        acceptedComments.first().newComment,
        QStringLiteral(
            "Bob spoke clearly and used strong vocabulary. "
            "Keep adding supporting details and practice difficult sounds. "
            "Your eye contact and confident voice made the presentation "
            "engaging."
            )
        );
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogKeepsOriginalIdsAcrossIneligibleReport()
{
    const auto makeReport = [](
        const QString& name,
        const int grade,
        const int sourceRow
        )
    {
        SpeakingEvalReportData report;
        report.englishName = name;
        report.grade = grade;
        report.notes =
            QStringLiteral(
                "[Did Well]\nClear pronunciation\n"
                "[Needs Improvement]\nAdd supporting details"
                );
        return SpeakingEvalBatchReportService::StudentReport{
            name,
            report,
            sourceRow
        };
    };

    SpeakingEvalAiBatchDialog dialog(
        {
            makeReport(QStringLiteral("Alice"), 4, 5),
            makeReport(QStringLiteral("Middle"), 3, 8),
            makeReport(QStringLiteral("Carol"), 6, 14)
        }
        );
    auto* selection =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchSelectionTable")
            );
    auto* createPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCreatePrompt")
            );
    auto* promptEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchPrompt")
            );
    auto* responseEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchResponse")
            );
    auto* parseButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchParse")
            );
    auto* review =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchReviewTable")
            );
    auto* applyButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchApply")
            );
    QVERIFY(selection);
    QVERIFY(createPromptButton);
    QVERIFY(promptEdit);
    QVERIFY(responseEdit);
    QVERIFY(parseButton);
    QVERIFY(review);
    QVERIFY(applyButton);

    QCOMPARE(selection->rowCount(), 3);
    QCOMPARE(selection->item(0, 0)->checkState(), Qt::Checked);
    QVERIFY(!(selection->item(1, 0)->flags() & Qt::ItemIsEnabled));
    QCOMPARE(selection->item(1, 0)->checkState(), Qt::Unchecked);
    QCOMPARE(selection->item(2, 0)->checkState(), Qt::Checked);

    createPromptButton->click();
    const QString generatedPrompt = promptEdit->toPlainText();
    QVERIFY(
        generatedPrompt.contains(
            QStringLiteral("Student ID: STUDENT_01")
            )
        );
    QVERIFY(
        generatedPrompt.contains(
            QStringLiteral("Student ID: STUDENT_03")
            )
        );
    QVERIFY(!generatedPrompt.contains(QStringLiteral("STUDENT_02")));
    QCOMPARE(generatedPrompt.count(QStringLiteral("Student ID:")), 2);

    const QString aliceResponse =
        QStringLiteral(
            "STD_NAME spoke clearly and used strong vocabulary. "
            "Keep adding supporting details and practice difficult sounds. "
            "Your eye contact and confident voice made the presentation "
            "engaging."
            );
    const QString carolResponse =
        QStringLiteral(
            "STD_NAME shared thoughtful ideas and organized the presentation "
            "well. Keep adding examples to support each point and practice "
            "new vocabulary. Your clear voice helped the audience follow "
            "your presentation."
            );
    const auto responseBlock = [](
        const QString& studentId,
        const QString& comment
        )
    {
        return QStringLiteral(
            "<<<%1>>>\n%2\n<<<END_%1>>>"
            ).arg(studentId, comment);
    };
    responseEdit->setPlainText(
        QStringList{
            responseBlock(QStringLiteral("STUDENT_01"), aliceResponse),
            responseBlock(QStringLiteral("STUDENT_03"), carolResponse)
        }.join(QLatin1Char('\n'))
        );
    QVERIFY(parseButton->isEnabled());
    parseButton->click();

    QCOMPARE(review->rowCount(), 2);
    QCOMPARE(review->item(0, 1)->text(), QStringLiteral("Alice"));
    QCOMPARE(review->item(1, 1)->text(), QStringLiteral("Carol"));
    QCOMPARE(review->item(0, 2)->text(), QStringLiteral("Ready"));
    QCOMPARE(review->item(1, 2)->text(), QStringLiteral("Ready"));
    QCOMPARE(review->item(0, 0)->checkState(), Qt::Checked);
    QCOMPARE(review->item(1, 0)->checkState(), Qt::Checked);
    QVERIFY(applyButton->isEnabled());

    applyButton->click();

    QCOMPARE(dialog.result(), static_cast<int>(QDialog::Accepted));
    const auto acceptedComments = dialog.acceptedComments();
    QCOMPARE(acceptedComments.size(), 2);
    QCOMPARE(acceptedComments.at(0).sourceRow, 5);
    QVERIFY(acceptedComments.at(0).oldComment.isEmpty());
    QCOMPARE(
        acceptedComments.at(0).newComment,
        QStringLiteral(
            "Alice spoke clearly and used strong vocabulary. "
            "Keep adding supporting details and practice difficult sounds. "
            "Your eye contact and confident voice made the presentation "
            "engaging."
            )
        );
    QCOMPARE(acceptedComments.at(1).sourceRow, 14);
    QVERIFY(acceptedComments.at(1).oldComment.isEmpty());
    QCOMPARE(
        acceptedComments.at(1).newComment,
        QStringLiteral(
            "Carol shared thoughtful ideas and organized the presentation "
            "well. Keep adding examples to support each point and practice "
            "new vocabulary. Your clear voice helped the audience follow "
            "your presentation."
            )
        );
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogProjectsPreferredCommentLengthBoundary()
{
    SpeakingEvalReportData report;
    report.englishName = QStringLiteral("Alice");
    report.grade = 5;
    report.notes =
        QStringLiteral(
            "[Did Well]\nClear pronunciation\n"
            "[Needs Improvement]\nAdd supporting details"
            );

    SpeakingEvalAiBatchDialog dialog(
        { { QStringLiteral("Alice"), report, 23 } }
        );
    auto* selection =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchSelectionTable")
            );
    auto* createPromptButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchCreatePrompt")
            );
    auto* responseEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalAiBatchResponse")
            );
    auto* parseButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchParse")
            );
    auto* review =
        dialog.findChild<QTableWidget*>(
            QStringLiteral("speakingEvalAiBatchReviewTable")
            );
    auto* applyButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalAiBatchApply")
            );
    QVERIFY(selection);
    QVERIFY(createPromptButton);
    QVERIFY(responseEdit);
    QVERIFY(parseButton);
    QVERIFY(review);
    QVERIFY(applyButton);

    QCOMPARE(selection->item(0, 0)->checkState(), Qt::Checked);
    createPromptButton->click();
    responseEdit->setPlainText(
        QStringLiteral(
            "<<<STUDENT_01>>>\n"
            "STD_NAME spoke clearly and used strong vocabulary. "
            "Keep adding supporting details and practice difficult sounds. "
            "Your eye contact and confident voice made the presentation "
            "engaging.\n"
            "<<<END_STUDENT_01>>>"
            )
        );
    QVERIFY(parseButton->isEnabled());
    parseButton->click();

    QCOMPARE(review->rowCount(), 1);
    QCOMPARE(review->item(0, 2)->text(), QStringLiteral("Ready"));
    QCOMPARE(review->item(0, 0)->checkState(), Qt::Checked);
    QVERIFY(applyButton->isEnabled());

    const QString commentAt420 =
        QStringLiteral("STD_NAME ")
        + QString(411, QLatin1Char('x'));
    QCOMPARE(commentAt420.size(), 420);
    review->item(0, 4)->setText(commentAt420);

    QCOMPARE(review->item(0, 3)->text(), QStringLiteral("420"));
    QCOMPARE(review->item(0, 2)->text(), QStringLiteral("Ready"));
    QCOMPARE(review->item(0, 0)->checkState(), Qt::Checked);

    const QString commentAt421 =
        QStringLiteral("STD_NAME ")
        + QString(412, QLatin1Char('x'));
    QCOMPARE(commentAt421.size(), 421);
    review->item(0, 4)->setText(commentAt421);

    QCOMPARE(review->item(0, 3)->text(), QStringLiteral("421"));
    QCOMPARE(
        review->item(0, 2)->text(),
        QStringLiteral("Ready \u2014 outside preferred length")
        );
    QCOMPARE(review->item(0, 0)->checkState(), Qt::Checked);
    QVERIFY(applyButton->isEnabled());

    applyButton->click();

    QCOMPARE(dialog.result(), static_cast<int>(QDialog::Accepted));
    const auto acceptedComments = dialog.acceptedComments();
    QCOMPARE(acceptedComments.size(), 1);
    QCOMPARE(acceptedComments.first().sourceRow, 23);
    QVERIFY(acceptedComments.first().oldComment.isEmpty());
    QCOMPARE(acceptedComments.first().newComment, commentAt421);
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogConfirmsAcceptedCommentOverwrites()
{
    SpeakingEvalReportData report;
    report.englishName = QStringLiteral("Alice");
    report.grade = 5;
    report.notes =
        QStringLiteral(
            "[Did Well]\nClear pronunciation\n"
            "[Needs Improvement]\nAdd supporting details"
            );
    report.comments = QStringLiteral("Existing report comment");

    SpeakingEvalAiBatchDialog dialog(
        { { QStringLiteral("Alice"), report, 7 } }
        );
    auto* selection = dialog.findChild<QTableWidget*>(
        QStringLiteral("speakingEvalAiBatchSelectionTable")
        );
    auto* createPromptButton = dialog.findChild<QPushButton*>(
        QStringLiteral("speakingEvalAiBatchCreatePrompt")
        );
    auto* responseEdit = dialog.findChild<QPlainTextEdit*>(
        QStringLiteral("speakingEvalAiBatchResponse")
        );
    auto* parseButton = dialog.findChild<QPushButton*>(
        QStringLiteral("speakingEvalAiBatchParse")
        );
    auto* review = dialog.findChild<QTableWidget*>(
        QStringLiteral("speakingEvalAiBatchReviewTable")
        );
    auto* applyButton = dialog.findChild<QPushButton*>(
        QStringLiteral("speakingEvalAiBatchApply")
        );
    QVERIFY(selection);
    QVERIFY(createPromptButton);
    QVERIFY(responseEdit);
    QVERIFY(parseButton);
    QVERIFY(review);
    QVERIFY(applyButton);

    dialog.show();
    QApplication::processEvents();
    QVERIFY(dialog.isVisible());

    selection->item(0, 0)->setCheckState(Qt::Checked);
    createPromptButton->click();
    responseEdit->setPlainText(
        QStringLiteral(
            "<<<STUDENT_01>>>\n"
            "STD_NAME spoke clearly and used strong vocabulary. "
            "Keep adding supporting details and practice difficult sounds. "
            "Your eye contact and confident voice made the presentation "
            "engaging.\n"
            "<<<END_STUDENT_01>>>"
            )
        );
    QVERIFY(parseButton->isEnabled());
    parseButton->click();
    QCOMPARE(review->rowCount(), 1);
    QCOMPARE(review->item(0, 2)->text(), QStringLiteral("Ready"));
    QCOMPARE(review->item(0, 0)->checkState(), Qt::Checked);
    const QString commentBeforeDecline =
        review->item(0, 4)->text();
    QVERIFY(!commentBeforeDecline.isEmpty());
    QVERIFY(applyButton->isEnabled());

    struct ResetPromptService final
    {
        ~ResetPromptService()
        {
            DialogServices::setUserPromptServiceForTesting(nullptr);
        }
    };
    FakeUserPromptService promptService;
    const ResetPromptService resetPromptService;
    DialogServices::setUserPromptServiceForTesting(&promptService);
    promptService.scriptedChoices.enqueue(PromptChoice::Rejected);
    applyButton->click();
    QVERIFY(dialog.isVisible());
    QCOMPARE(review->item(0, 2)->text(), QStringLiteral("Ready"));
    QCOMPARE(review->item(0, 0)->checkState(), Qt::Checked);
    QCOMPARE(review->item(0, 4)->text(), commentBeforeDecline);
    const int rejectedResult = dialog.result();
    const auto commentsAfterReject = dialog.acceptedComments();

    promptService.scriptedChoices.enqueue(PromptChoice::Destructive);
    applyButton->click();
    const int acceptedResult = dialog.result();
    const auto acceptedComments = dialog.acceptedComments();
    const auto confirmationRequests = promptService.confirmations;

    QCOMPARE(rejectedResult, static_cast<int>(QDialog::Rejected));
    QVERIFY(commentsAfterReject.isEmpty());
    QCOMPARE(confirmationRequests.size(), 2);
    QVERIFY(confirmationRequests.first().destructive);
    QVERIFY(confirmationRequests.first().message.contains(
        QStringLiteral("1")
        ));
    QCOMPARE(acceptedResult, static_cast<int>(QDialog::Accepted));
    QCOMPARE(acceptedComments.size(), 1);
    QCOMPARE(acceptedComments.first().sourceRow, 7);
    QCOMPARE(
        acceptedComments.first().oldComment,
        QStringLiteral("Existing report comment")
        );
    QVERIFY(
        acceptedComments.first().newComment.contains(
            QStringLiteral("Alice")
            )
        );
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogCancelDiscardsReadyComment()
{
    SpeakingEvalReportData report;
    report.englishName = QStringLiteral("Alice");
    report.grade = 5;
    report.notes =
        QStringLiteral(
            "[Did Well]\nClear pronunciation\n"
            "[Needs Improvement]\nAdd supporting details"
            );

    SpeakingEvalAiBatchDialog dialog(
        { { QStringLiteral("Alice"), report, 7 } }
        );
    auto* selection = dialog.findChild<QTableWidget*>(
        QStringLiteral("speakingEvalAiBatchSelectionTable")
        );
    auto* createPromptButton = dialog.findChild<QPushButton*>(
        QStringLiteral("speakingEvalAiBatchCreatePrompt")
        );
    auto* responseEdit = dialog.findChild<QPlainTextEdit*>(
        QStringLiteral("speakingEvalAiBatchResponse")
        );
    auto* parseButton = dialog.findChild<QPushButton*>(
        QStringLiteral("speakingEvalAiBatchParse")
        );
    auto* review = dialog.findChild<QTableWidget*>(
        QStringLiteral("speakingEvalAiBatchReviewTable")
        );
    auto* applyButton = dialog.findChild<QPushButton*>(
        QStringLiteral("speakingEvalAiBatchApply")
        );
    auto* buttonBox = dialog.findChild<QDialogButtonBox*>(
        QStringLiteral("speakingEvalAiBatchButtonBox")
        );
    QVERIFY(selection);
    QVERIFY(createPromptButton);
    QVERIFY(responseEdit);
    QVERIFY(parseButton);
    QVERIFY(review);
    QVERIFY(applyButton);
    QVERIFY(buttonBox);
    auto* cancelButton =
        buttonBox->button(QDialogButtonBox::Cancel);
    QVERIFY(cancelButton);

    dialog.show();
    QApplication::processEvents();
    QVERIFY(dialog.isVisible());
    QCOMPARE(selection->item(0, 0)->checkState(), Qt::Checked);
    createPromptButton->click();
    responseEdit->setPlainText(
        QStringLiteral(
            "<<<STUDENT_01>>>\n"
            "STD_NAME spoke clearly and used strong vocabulary. "
            "Keep adding supporting details and practice difficult sounds. "
            "Your eye contact and confident voice made the presentation "
            "engaging.\n"
            "<<<END_STUDENT_01>>>"
            )
        );
    QVERIFY(parseButton->isEnabled());
    parseButton->click();

    QCOMPARE(review->rowCount(), 1);
    QCOMPARE(review->item(0, 2)->text(), QStringLiteral("Ready"));
    QCOMPARE(review->item(0, 0)->checkState(), Qt::Checked);
    QVERIFY(applyButton->isEnabled());

    cancelButton->click();

    QCOMPARE(dialog.result(), static_cast<int>(QDialog::Rejected));
    QVERIFY(dialog.acceptedComments().isEmpty());
    QVERIFY(!dialog.isVisible());
}

void SpeakingEvalBatchReportServiceTests::
    aiBatchDialogRepairsMalformedReviewComment()
{
    SpeakingEvalReportData report;
    report.englishName = QStringLiteral("Alice");
    report.grade = 5;
    report.notes =
        QStringLiteral(
            "[Did Well]\nClear pronunciation\n"
            "[Needs Improvement]\nAdd supporting details"
            );

    SpeakingEvalAiBatchDialog dialog(
        { { QStringLiteral("Alice"), report, 11 } }
        );
    auto* selection = dialog.findChild<QTableWidget*>(
        QStringLiteral("speakingEvalAiBatchSelectionTable")
        );
    auto* createPromptButton = dialog.findChild<QPushButton*>(
        QStringLiteral("speakingEvalAiBatchCreatePrompt")
        );
    auto* responseEdit = dialog.findChild<QPlainTextEdit*>(
        QStringLiteral("speakingEvalAiBatchResponse")
        );
    auto* parseButton = dialog.findChild<QPushButton*>(
        QStringLiteral("speakingEvalAiBatchParse")
        );
    auto* review = dialog.findChild<QTableWidget*>(
        QStringLiteral("speakingEvalAiBatchReviewTable")
        );
    auto* applyButton = dialog.findChild<QPushButton*>(
        QStringLiteral("speakingEvalAiBatchApply")
        );
    QVERIFY(selection);
    QVERIFY(createPromptButton);
    QVERIFY(responseEdit);
    QVERIFY(parseButton);
    QVERIFY(review);
    QVERIFY(applyButton);

    QCOMPARE(selection->item(0, 0)->checkState(), Qt::Checked);
    createPromptButton->click();
    responseEdit->setPlainText(
        QStringLiteral(
            "<<<STUDENT_01>>>\n"
            "This response block was truncated before its closing marker."
            )
        );
    QVERIFY(parseButton->isEnabled());
    parseButton->click();

    QCOMPARE(review->rowCount(), 1);
    QCOMPARE(
        review->item(0, 2)->text(),
        QStringLiteral("Malformed response block")
        );
    QCOMPARE(review->item(0, 0)->checkState(), Qt::Unchecked);
    QVERIFY(!applyButton->isEnabled());

    const QString repairedComment =
        QStringLiteral(
            "The student spoke clearly and shared useful ideas during the "
            "presentation. The speaker used a calm voice and made good eye "
            "contact. The student can add more details to explain each point. "
            "Clear pronunciation helped the audience understand."
            );
    QVERIFY(repairedComment.size() >= 100);
    QVERIFY(repairedComment.size() <= 420);
    QVERIFY(!repairedComment.contains(QStringLiteral("STD_NAME")));
    review->item(0, 4)->setText(repairedComment);

    QCOMPARE(
        review->item(0, 2)->text(),
        QStringLiteral("Ready \u2014 name placeholder was omitted")
        );
    QCOMPARE(review->item(0, 0)->checkState(), Qt::Checked);
    QVERIFY(applyButton->isEnabled());

    applyButton->click();

    QCOMPARE(dialog.result(), static_cast<int>(QDialog::Accepted));
    const auto acceptedComments = dialog.acceptedComments();
    QCOMPARE(acceptedComments.size(), 1);
    QCOMPARE(acceptedComments.first().sourceRow, 11);
    QVERIFY(acceptedComments.first().oldComment.isEmpty());
    QCOMPARE(acceptedComments.first().newComment, repairedComment);
}

void SpeakingEvalBatchReportServiceTests::
    aiPromptButtonsRequireCompleteInput()
{
    SpeakingEvalReportData reportData;
    reportData.koreanName = QString::fromUtf8("\xED\x95\x99\xEC\x83\x9D");
    reportData.grade = 5;
    reportData.notes =
        QStringLiteral(
            "[Did Well]\n• Clear pronunciation\n"
            "[Needs Improvement]\n• Add supporting ideas"
            );

    SpeakingEvalReportDialog dialog(
        { { QStringLiteral("Student"), reportData } },
        0,
        nullptr,
        true
        );

    auto* previewButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalPreviewAiPromptButton")
            );
    auto* copyOpenButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalCopyOpenAiPromptButton")
            );
    auto* didWellEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalDidWellNotes")
            );
    auto* needsImprovementEdit =
        dialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalNeedsImprovementNotes")
            );

    QVERIFY(previewButton);
    QVERIFY(copyOpenButton);
    QVERIFY(didWellEdit);
    QVERIFY(needsImprovementEdit);
    QVERIFY(reportData.englishName.trimmed().isEmpty());
    QVERIFY(!reportData.koreanName.trimmed().isEmpty());
    QVERIFY(previewButton->isEnabled());
    QVERIFY(copyOpenButton->isEnabled());

    didWellEdit->clear();
    QVERIFY(!previewButton->isEnabled());
    QVERIFY(
        previewButton->toolTip().contains(
            QStringLiteral("Did Well")
            )
        );

    didWellEdit->setPlainText(
        QStringLiteral("• Strong effort")
        );
    QVERIFY(previewButton->isEnabled());

    needsImprovementEdit->clear();
    QVERIFY(!copyOpenButton->isEnabled());
    QVERIFY(
        copyOpenButton->toolTip().contains(
            QStringLiteral("Needs Improvement")
            )
        );

    reportData.grade = 0;
    SpeakingEvalReportDialog unknownGradeDialog(
        { { QStringLiteral("Student"), reportData } },
        0,
        nullptr,
        true
        );
    auto* unknownGradeButton =
        unknownGradeDialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalPreviewAiPromptButton")
            );
    QVERIFY(unknownGradeButton);
    QVERIFY(!unknownGradeButton->isEnabled());
    QVERIFY(
        unknownGradeButton->toolTip().contains(
            QStringLiteral("E4 through E6")
            )
        );

    SpeakingEvalReportData incompleteReportData;
    incompleteReportData.grade = 0;
    SpeakingEvalReportDialog incompleteInputDialog(
        { { QStringLiteral("Unnamed Student"), incompleteReportData } },
        0,
        nullptr,
        true
        );
    auto* incompleteInputButton =
        incompleteInputDialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalPreviewAiPromptButton")
            );
    QVERIFY(incompleteInputButton);
    QVERIFY(!incompleteInputButton->isEnabled());
    QCOMPARE(
        incompleteInputButton->toolTip(),
        QStringLiteral("Enter the student's name to create an AI prompt.")
        );
}

void SpeakingEvalBatchReportServiceTests::
    aiPromptPreviewCopiesAnAnonymousPrompt()
{
    SettingsManager::instance().set(
        QString::fromUtf8(
            OptionKeys::AiCommentProvider
            ),
        std::to_underlying(
            AiCommentProvider::Gemini
            )
        );

    SpeakingEvalReportData reportData;
    reportData.englishName = QStringLiteral("Alice");
    reportData.koreanName = QStringLiteral("김민지");
    reportData.grade = 4;
    reportData.notes =
        QStringLiteral(
            "[Did Well]\n• memorization\n"
            "[Needs Improvement]\n• posture"
            );
    SpeakingEvalReportDialog dialog(
        { { QStringLiteral("Alice (김민지)"), reportData } },
        0,
        nullptr,
        true
        );

    auto* previewButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalPreviewAiPromptButton")
            );
    auto* copyOpenButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalCopyOpenAiPromptButton")
            );
    QVERIFY(previewButton);
    QVERIFY(copyOpenButton);
    QVERIFY(
        copyOpenButton->text().contains(
            QStringLiteral("Gemini")
            )
        );

    bool previewFound = false;
    bool promptEditFound = false;
    bool promptWasReadOnly = false;
    bool copyButtonFound = false;
    bool clipboardMatched = false;
    bool promptWasAnonymous = false;
    QApplication::clipboard()->clear();
    QTimer modalSafetyTimer(&dialog);
    modalSafetyTimer.setSingleShot(true);
    connect(
        &modalSafetyTimer,
        &QTimer::timeout,
        &dialog,
        [&dialog]()
        {
            if (
                auto* preview =
                    dialog.findChild<QDialog*>(
                        QStringLiteral(
                            "speakingEvalAiPromptPreviewDialog"
                            )
                        )
                )
            {
                preview->reject();
            }
        }
        );
    modalSafetyTimer.start(2000);
    QTimer::singleShot(
        50,
        [&]()
        {
            auto* preview =
                dialog.findChild<QDialog*>(
                    QStringLiteral(
                        "speakingEvalAiPromptPreviewDialog"
                        )
                    );
            if (!preview)
            {
                return;
            }

            previewFound = true;
            auto* promptEdit =
                preview->findChild<QPlainTextEdit*>(
                    QStringLiteral(
                        "speakingEvalAiPromptPreviewText"
                        )
                    );
            auto* copyButton =
                preview->findChild<QPushButton*>(
                    QStringLiteral(
                        "speakingEvalAiPromptPreviewCopy"
                        )
                    );
            promptEditFound = promptEdit != nullptr;
            promptWasReadOnly =
                promptEdit && promptEdit->isReadOnly();
            copyButtonFound = copyButton != nullptr;

            if (promptEdit && copyButton)
            {
                const QString prompt =
                    promptEdit->toPlainText();
                promptWasAnonymous =
                    prompt.contains(QStringLiteral("STD_NAME"))
                    && !prompt.contains(QStringLiteral("Alice"))
                    && !prompt.contains(QStringLiteral("김민지"));
                QTest::mouseClick(
                    copyButton,
                    Qt::LeftButton
                    );
                clipboardMatched =
                    QApplication::clipboard()->text() == prompt;
            }
            preview->accept();
        }
        );

    QTest::mouseClick(
        previewButton,
        Qt::LeftButton
        );
    modalSafetyTimer.stop();
    QVERIFY(previewFound);
    QVERIFY(promptEditFound);
    QVERIFY(promptWasReadOnly);
    QVERIFY(copyButtonFound);
    QVERIFY(clipboardMatched);
    QVERIFY(promptWasAnonymous);
}

void SpeakingEvalBatchReportServiceTests::
    aiPromptPreviewCopyOpenLabelTracksSelectedProvider()
{
    using PersistedProvider =
        ClassMngr::Next::Application::AiCommentProvider;
    using ProviderPreferences =
        ClassMngr::Next::Platform::
            SettingsManagerAiCommentProviderPreferencesPort;

    struct ProviderCase
    {
        PersistedProvider provider;
        QString expectedName;
    };

    const ProviderCase providerCases[] = {
        { PersistedProvider::ChatGPT, QStringLiteral("ChatGPT") },
        { PersistedProvider::Gemini, QStringLiteral("Gemini") },
        { PersistedProvider::Claude, QStringLiteral("Claude") },
        {
            PersistedProvider::MicrosoftCopilot,
            QStringLiteral("Microsoft Copilot")
        },
        {
            PersistedProvider::CustomWebsite,
            QStringLiteral("Custom AI Website")
        }
    };

    const ProviderPreferences providerPreferences;
    AiCommentProviderPreferenceRestorer restoreProvider(
        providerPreferences.read()
        );

    SpeakingEvalReportData reportData;
    reportData.englishName = QStringLiteral("Alice");
    reportData.koreanName = QStringLiteral("김민지");
    reportData.grade = 4;
    reportData.notes =
        QStringLiteral(
            "[Did Well]\n• memorization\n"
            "[Needs Improvement]\n• posture"
            );

    for (const ProviderCase& providerCase : providerCases)
    {
        QVERIFY(providerPreferences.write(providerCase.provider).hasValue());
        SettingsManager::instance().sync();

        SpeakingEvalReportDialog dialog(
            { { QStringLiteral("Alice (김민지)"), reportData } },
            0,
            nullptr,
            true
            );
        auto* previewButton =
            dialog.findChild<QPushButton*>(
                QStringLiteral("speakingEvalPreviewAiPromptButton")
                );
        QVERIFY(previewButton);

        bool previewFound = false;
        bool copyOpenButtonFound = false;
        QString copyOpenLabel;

        QTimer modalSafetyTimer(&dialog);
        modalSafetyTimer.setSingleShot(true);
        connect(
            &modalSafetyTimer,
            &QTimer::timeout,
            &dialog,
            [&dialog]()
            {
                if (
                    auto* preview =
                        dialog.findChild<QDialog*>(
                            QStringLiteral(
                                "speakingEvalAiPromptPreviewDialog"
                                )
                            )
                    )
                {
                    preview->reject();
                }
            }
            );
        modalSafetyTimer.start(2000);

        QTimer::singleShot(
            0,
            &dialog,
            [&]()
            {
                auto* preview =
                    qobject_cast<QDialog*>(
                        QApplication::activeModalWidget()
                        );
                if (
                    !preview
                    || preview->objectName()
                        != QStringLiteral(
                            "speakingEvalAiPromptPreviewDialog"
                            )
                    )
                {
                    return;
                }

                previewFound = true;
                auto* copyOpenButton =
                    preview->findChild<QPushButton*>(
                        QStringLiteral(
                            "speakingEvalAiPromptPreviewCopyOpen"
                            )
                        );
                if (copyOpenButton)
                {
                    copyOpenButtonFound = true;
                    copyOpenLabel = copyOpenButton->text();
                }
                preview->reject();
            }
            );

        QTest::mouseClick(
            previewButton,
            Qt::LeftButton
            );
        modalSafetyTimer.stop();

        QVERIFY2(
            previewFound,
            qPrintable(
                QStringLiteral("Preview modal did not open for %1")
                    .arg(providerCase.expectedName)
                )
            );
        QVERIFY(copyOpenButtonFound);
        QVERIFY2(
            copyOpenLabel.contains(providerCase.expectedName),
            qPrintable(copyOpenLabel)
            );
    }
}

void SpeakingEvalBatchReportServiceTests::
    aiPromptPreviewCopyOpenCopiesPromptAndOpensProvider()
{
    using PersistedProvider =
        ClassMngr::Next::Application::AiCommentProvider;
    using ProviderPreferences =
        ClassMngr::Next::Platform::
            SettingsManagerAiCommentProviderPreferencesPort;

    const ProviderPreferences providerPreferences;
    AiCommentProviderPreferenceRestorer restoreProvider(
        providerPreferences.read()
        );
    QVERIFY(
        providerPreferences.write(PersistedProvider::ChatGPT).hasValue()
        );
    SettingsManager::instance().sync();

    SpeakingEvalPromptPreviewCapturedUrlHandler capturedUrlHandler;
    SpeakingEvalPromptPreviewHttpsUrlHandlerRegistration urlHandlerRegistration(
        &capturedUrlHandler
        );

    SpeakingEvalReportData reportData;
    reportData.englishName = QStringLiteral("Alice");
    reportData.koreanName = QStringLiteral("김민지");
    reportData.grade = 4;
    reportData.notes =
        QStringLiteral(
            "[Did Well]\n• memorization\n"
            "[Needs Improvement]\n• posture"
            );
    SpeakingEvalReportDialog dialog(
        { { QStringLiteral("Alice (김민지)"), reportData } },
        0,
        nullptr,
        true
        );

    auto* previewButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalPreviewAiPromptButton")
            );
    QVERIFY(previewButton);

    QApplication::clipboard()->clear();
    QPointer<QDialog> observedPreview;
    QString displayedPrompt;
    bool previewWasObserved = false;
    bool copyOpenButtonWasFound = false;
    bool previewRemainedActiveAfterCopyOpen = false;
    bool previewClosedAfterExplicitReject = false;

    QTimer modalSafetyTimer(&dialog);
    modalSafetyTimer.setSingleShot(true);
    connect(
        &modalSafetyTimer,
        &QTimer::timeout,
        &dialog,
        [&dialog]()
        {
            if (
                auto* activeDialog =
                    qobject_cast<QDialog*>(
                        QApplication::activeModalWidget()
                        )
                )
            {
                activeDialog->reject();
            }

            if (
                auto* preview =
                    dialog.findChild<QDialog*>(
                        QStringLiteral(
                            "speakingEvalAiPromptPreviewDialog"
                            )
                        )
                )
            {
                preview->reject();
            }
        }
        );
    modalSafetyTimer.start(2000);

    QTimer::singleShot(
        0,
        &dialog,
        [&]()
        {
            auto* preview =
                qobject_cast<QDialog*>(
                    QApplication::activeModalWidget()
                    );
            if (
                !preview
                || preview->objectName()
                    != QStringLiteral(
                        "speakingEvalAiPromptPreviewDialog"
                        )
                )
            {
                return;
            }

            previewWasObserved = true;
            observedPreview = preview;
            auto* promptEdit =
                preview->findChild<QPlainTextEdit*>(
                    QStringLiteral(
                        "speakingEvalAiPromptPreviewText"
                        )
                    );
            auto* copyOpenButton =
                preview->findChild<QPushButton*>(
                    QStringLiteral(
                        "speakingEvalAiPromptPreviewCopyOpen"
                        )
                    );
            if (!promptEdit || !copyOpenButton)
            {
                preview->reject();
                return;
            }

            copyOpenButtonWasFound = true;
            displayedPrompt = promptEdit->toPlainText();
            QTest::mouseClick(
                copyOpenButton,
                Qt::LeftButton
                );

            previewRemainedActiveAfterCopyOpen =
                observedPreview.data() == preview
                && preview->isVisible()
                && QApplication::activeModalWidget() == preview;
            QVERIFY2(
                previewRemainedActiveAfterCopyOpen,
                "Copy/Open should leave the preview modal active."
                );

            preview->reject();
            previewClosedAfterExplicitReject = !preview->isVisible();
        }
        );

    QTest::mouseClick(
        previewButton,
        Qt::LeftButton
        );
    modalSafetyTimer.stop();

    QVERIFY(previewWasObserved);
    QVERIFY(copyOpenButtonWasFound);
    QVERIFY(previewRemainedActiveAfterCopyOpen);
    QVERIFY(previewClosedAfterExplicitReject);
    QVERIFY(observedPreview.isNull());
    QVERIFY(QApplication::activeModalWidget() == nullptr);
    QCOMPARE(QApplication::clipboard()->text(), displayedPrompt);
    QVERIFY(displayedPrompt.contains(QStringLiteral("STD_NAME")));
    QVERIFY(!displayedPrompt.contains(QStringLiteral("Alice")));
    QVERIFY(!displayedPrompt.contains(QStringLiteral("김민지")));
    QCOMPARE(capturedUrlHandler.urls.size(), 1);
    QCOMPARE(
        capturedUrlHandler.urls.constFirst(),
        QUrl(QStringLiteral("https://chatgpt.com/"))
        );
}

void SpeakingEvalBatchReportServiceTests::
    aiPromptPreviewCopyOpenUsesCustomWebsiteUrl()
{
    using PersistedProvider =
        ClassMngr::Next::Application::AiCommentProvider;
    using ProviderPreferences =
        ClassMngr::Next::Platform::
            SettingsManagerAiCommentProviderPreferencesPort;
    using CustomWebsitePreferences =
        ClassMngr::Next::Platform::
            SettingsManagerAiCommentCustomWebsitePort;

    const ProviderPreferences providerPreferences;
    const CustomWebsitePreferences customWebsitePreferences;
    AiCommentProviderPreferenceRestorer restoreProvider(
        providerPreferences.read()
        );
    const std::string originalCustomWebsiteUrl =
        customWebsitePreferences.read();
    SpeakingEvalCustomWebsiteUrlRestorer restoreCustomWebsiteUrl(
        originalCustomWebsiteUrl
        );

    const QString customWebsiteUrl =
        QStringLiteral(
            "https://custom.example.test/f482/preview?source=phase2"
            );
    QVERIFY(
        providerPreferences.write(PersistedProvider::CustomWebsite).hasValue()
        );
    QVERIFY(
        customWebsitePreferences.save(customWebsiteUrl.toStdString()).hasValue()
        );
    SettingsManager::instance().sync();

    SpeakingEvalPromptPreviewCapturedUrlHandler capturedUrlHandler;
    SpeakingEvalPromptPreviewHttpsUrlHandlerRegistration urlHandlerRegistration(
        &capturedUrlHandler
        );

    SpeakingEvalReportData reportData;
    reportData.englishName = QStringLiteral("Alice");
    reportData.koreanName = QStringLiteral("김민지");
    reportData.grade = 4;
    reportData.notes =
        QStringLiteral(
            "[Did Well]\n• memorization\n"
            "[Needs Improvement]\n• posture"
            );
    SpeakingEvalReportDialog dialog(
        { { QStringLiteral("Alice (김민지)"), reportData } },
        0,
        nullptr,
        true
        );

    auto* previewButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalPreviewAiPromptButton")
            );
    QVERIFY(previewButton);

    QApplication::clipboard()->clear();
    QPointer<QDialog> observedPreview;
    QString displayedPrompt;
    bool previewWasObserved = false;
    bool copyOpenButtonWasFound = false;
    bool previewRemainedActiveAfterCopyOpen = false;
    bool previewClosedAfterExplicitReject = false;

    QTimer modalSafetyTimer(&dialog);
    modalSafetyTimer.setSingleShot(true);
    connect(
        &modalSafetyTimer,
        &QTimer::timeout,
        &dialog,
        [&dialog]()
        {
            if (
                auto* activeDialog =
                    qobject_cast<QDialog*>(
                        QApplication::activeModalWidget()
                        )
                )
            {
                activeDialog->reject();
            }

            if (
                auto* preview =
                    dialog.findChild<QDialog*>(
                        QStringLiteral(
                            "speakingEvalAiPromptPreviewDialog"
                            )
                        )
                )
            {
                preview->reject();
            }
        }
        );
    modalSafetyTimer.start(2000);

    QTimer::singleShot(
        0,
        &dialog,
        [&]()
        {
            auto* preview =
                qobject_cast<QDialog*>(
                    QApplication::activeModalWidget()
                    );
            if (
                !preview
                || preview->objectName()
                    != QStringLiteral(
                        "speakingEvalAiPromptPreviewDialog"
                        )
                )
            {
                return;
            }

            previewWasObserved = true;
            observedPreview = preview;
            auto* promptEdit =
                preview->findChild<QPlainTextEdit*>(
                    QStringLiteral(
                        "speakingEvalAiPromptPreviewText"
                        )
                    );
            auto* copyOpenButton =
                preview->findChild<QPushButton*>(
                    QStringLiteral(
                        "speakingEvalAiPromptPreviewCopyOpen"
                        )
                    );
            if (!promptEdit || !copyOpenButton)
            {
                preview->reject();
                return;
            }

            copyOpenButtonWasFound = true;
            displayedPrompt = promptEdit->toPlainText();
            QTest::mouseClick(
                copyOpenButton,
                Qt::LeftButton
                );

            previewRemainedActiveAfterCopyOpen =
                observedPreview.data() == preview
                && preview->isVisible()
                && QApplication::activeModalWidget() == preview;
            QVERIFY2(
                previewRemainedActiveAfterCopyOpen,
                "Copy/Open should leave the preview modal active."
                );

            preview->reject();
            previewClosedAfterExplicitReject = !preview->isVisible();
        }
        );

    QTest::mouseClick(
        previewButton,
        Qt::LeftButton
        );
    modalSafetyTimer.stop();

    QVERIFY(previewWasObserved);
    QVERIFY(copyOpenButtonWasFound);
    QVERIFY(previewRemainedActiveAfterCopyOpen);
    QVERIFY(previewClosedAfterExplicitReject);
    QVERIFY(observedPreview.isNull());
    QVERIFY(QApplication::activeModalWidget() == nullptr);
    QCOMPARE(QApplication::clipboard()->text(), displayedPrompt);
    QVERIFY(displayedPrompt.contains(QStringLiteral("STD_NAME")));
    QVERIFY(!displayedPrompt.contains(QStringLiteral("Alice")));
    QVERIFY(!displayedPrompt.contains(QStringLiteral("김민지")));
    QCOMPARE(capturedUrlHandler.urls.size(), 1);
    QCOMPARE(
        capturedUrlHandler.urls.constFirst(),
        QUrl(customWebsiteUrl)
        );
}

void SpeakingEvalBatchReportServiceTests::
    aiPromptPreviewCopyOpenUsesGeminiUrl()
{
    using PersistedProvider =
        ClassMngr::Next::Application::AiCommentProvider;
    using ProviderPreferences =
        ClassMngr::Next::Platform::
            SettingsManagerAiCommentProviderPreferencesPort;

    const ProviderPreferences providerPreferences;
    AiCommentProviderPreferenceRestorer restoreProvider(
        providerPreferences.read()
        );
    QVERIFY(
        providerPreferences.write(PersistedProvider::Gemini).hasValue()
        );
    SettingsManager::instance().sync();

    SpeakingEvalPromptPreviewCapturedUrlHandler capturedUrlHandler;
    SpeakingEvalPromptPreviewHttpsUrlHandlerRegistration urlHandlerRegistration(
        &capturedUrlHandler
        );

    SpeakingEvalReportData reportData;
    reportData.englishName = QStringLiteral("Alice");
    reportData.koreanName = QStringLiteral("김민지");
    reportData.grade = 4;
    reportData.notes =
        QStringLiteral(
            "[Did Well]\n• memorization\n"
            "[Needs Improvement]\n• posture"
            );
    SpeakingEvalReportDialog dialog(
        { { QStringLiteral("Alice (김민지)"), reportData } },
        0,
        nullptr,
        true
        );

    auto* previewButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalPreviewAiPromptButton")
            );
    QVERIFY(previewButton);

    QApplication::clipboard()->clear();
    QPointer<QDialog> observedPreview;
    QString displayedPrompt;
    bool previewWasObserved = false;
    bool copyOpenButtonWasFound = false;
    bool previewRemainedActiveAfterCopyOpen = false;
    bool previewClosedAfterExplicitReject = false;

    QTimer modalSafetyTimer(&dialog);
    modalSafetyTimer.setSingleShot(true);
    connect(
        &modalSafetyTimer,
        &QTimer::timeout,
        &dialog,
        [&dialog]()
        {
            if (
                auto* activeDialog =
                    qobject_cast<QDialog*>(
                        QApplication::activeModalWidget()
                        )
                )
            {
                activeDialog->reject();
            }

            if (
                auto* preview =
                    dialog.findChild<QDialog*>(
                        QStringLiteral(
                            "speakingEvalAiPromptPreviewDialog"
                            )
                        )
                )
            {
                preview->reject();
            }
        }
        );
    modalSafetyTimer.start(2000);

    QTimer::singleShot(
        0,
        &dialog,
        [&]()
        {
            auto* preview =
                qobject_cast<QDialog*>(
                    QApplication::activeModalWidget()
                    );
            if (
                !preview
                || preview->objectName()
                    != QStringLiteral(
                        "speakingEvalAiPromptPreviewDialog"
                        )
                )
            {
                return;
            }

            previewWasObserved = true;
            observedPreview = preview;
            auto* promptEdit =
                preview->findChild<QPlainTextEdit*>(
                    QStringLiteral(
                        "speakingEvalAiPromptPreviewText"
                        )
                    );
            auto* copyOpenButton =
                preview->findChild<QPushButton*>(
                    QStringLiteral(
                        "speakingEvalAiPromptPreviewCopyOpen"
                        )
                    );
            if (!promptEdit || !copyOpenButton)
            {
                preview->reject();
                return;
            }

            copyOpenButtonWasFound = true;
            displayedPrompt = promptEdit->toPlainText();
            QTest::mouseClick(
                copyOpenButton,
                Qt::LeftButton
                );

            previewRemainedActiveAfterCopyOpen =
                observedPreview.data() == preview
                && preview->isVisible()
                && QApplication::activeModalWidget() == preview;
            QVERIFY2(
                previewRemainedActiveAfterCopyOpen,
                "Copy/Open should leave the preview modal active."
                );

            preview->reject();
            previewClosedAfterExplicitReject = !preview->isVisible();
        }
        );

    QTest::mouseClick(
        previewButton,
        Qt::LeftButton
        );
    modalSafetyTimer.stop();

    QVERIFY(previewWasObserved);
    QVERIFY(copyOpenButtonWasFound);
    QVERIFY(previewRemainedActiveAfterCopyOpen);
    QVERIFY(previewClosedAfterExplicitReject);
    QVERIFY(observedPreview.isNull());
    QVERIFY(QApplication::activeModalWidget() == nullptr);
    QCOMPARE(QApplication::clipboard()->text(), displayedPrompt);
    QVERIFY(displayedPrompt.contains(QStringLiteral("STD_NAME")));
    QVERIFY(!displayedPrompt.contains(QStringLiteral("Alice")));
    QVERIFY(!displayedPrompt.contains(QStringLiteral("김민지")));
    QCOMPARE(capturedUrlHandler.urls.size(), 1);
    QCOMPARE(
        capturedUrlHandler.urls.constFirst(),
        QUrl(QStringLiteral("https://gemini.google.com/app"))
        );
}

void SpeakingEvalBatchReportServiceTests::
    aiPromptPreviewCopyOpenUsesClaudeUrl()
{
    using PersistedProvider =
        ClassMngr::Next::Application::AiCommentProvider;
    using ProviderPreferences =
        ClassMngr::Next::Platform::
            SettingsManagerAiCommentProviderPreferencesPort;

    const ProviderPreferences providerPreferences;
    AiCommentProviderPreferenceRestorer restoreProvider(
        providerPreferences.read()
        );
    QVERIFY(
        providerPreferences.write(PersistedProvider::Claude).hasValue()
        );
    SettingsManager::instance().sync();

    SpeakingEvalPromptPreviewCapturedUrlHandler capturedUrlHandler;
    SpeakingEvalPromptPreviewHttpsUrlHandlerRegistration urlHandlerRegistration(
        &capturedUrlHandler
        );

    SpeakingEvalReportData reportData;
    reportData.englishName = QStringLiteral("Alice");
    reportData.koreanName = QStringLiteral("김민지");
    reportData.grade = 4;
    reportData.notes =
        QStringLiteral(
            "[Did Well]\n• memorization\n"
            "[Needs Improvement]\n• posture"
            );
    SpeakingEvalReportDialog dialog(
        { { QStringLiteral("Alice (김민지)"), reportData } },
        0,
        nullptr,
        true
        );

    auto* previewButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalPreviewAiPromptButton")
            );
    QVERIFY(previewButton);

    QApplication::clipboard()->clear();
    QPointer<QDialog> observedPreview;
    QString displayedPrompt;
    bool previewWasObserved = false;
    bool copyOpenButtonWasFound = false;
    bool previewRemainedActiveAfterCopyOpen = false;
    bool previewClosedAfterExplicitReject = false;

    QTimer modalSafetyTimer(&dialog);
    modalSafetyTimer.setSingleShot(true);
    connect(
        &modalSafetyTimer,
        &QTimer::timeout,
        &dialog,
        [&dialog]()
        {
            if (
                auto* activeDialog =
                    qobject_cast<QDialog*>(
                        QApplication::activeModalWidget()
                        )
                )
            {
                activeDialog->reject();
            }

            if (
                auto* preview =
                    dialog.findChild<QDialog*>(
                        QStringLiteral(
                            "speakingEvalAiPromptPreviewDialog"
                            )
                        )
                )
            {
                preview->reject();
            }
        }
        );
    modalSafetyTimer.start(2000);

    QTimer::singleShot(
        0,
        &dialog,
        [&]()
        {
            auto* preview =
                qobject_cast<QDialog*>(
                    QApplication::activeModalWidget()
                    );
            if (
                !preview
                || preview->objectName()
                    != QStringLiteral(
                        "speakingEvalAiPromptPreviewDialog"
                        )
                )
            {
                return;
            }

            previewWasObserved = true;
            observedPreview = preview;
            auto* promptEdit =
                preview->findChild<QPlainTextEdit*>(
                    QStringLiteral(
                        "speakingEvalAiPromptPreviewText"
                        )
                    );
            auto* copyOpenButton =
                preview->findChild<QPushButton*>(
                    QStringLiteral(
                        "speakingEvalAiPromptPreviewCopyOpen"
                        )
                    );
            if (!promptEdit || !copyOpenButton)
            {
                preview->reject();
                return;
            }

            copyOpenButtonWasFound = true;
            displayedPrompt = promptEdit->toPlainText();
            QTest::mouseClick(
                copyOpenButton,
                Qt::LeftButton
                );

            previewRemainedActiveAfterCopyOpen =
                observedPreview.data() == preview
                && preview->isVisible()
                && QApplication::activeModalWidget() == preview;
            QVERIFY2(
                previewRemainedActiveAfterCopyOpen,
                "Copy/Open should leave the preview modal active."
                );

            preview->reject();
            previewClosedAfterExplicitReject = !preview->isVisible();
        }
        );

    QTest::mouseClick(
        previewButton,
        Qt::LeftButton
        );
    modalSafetyTimer.stop();

    QVERIFY(previewWasObserved);
    QVERIFY(copyOpenButtonWasFound);
    QVERIFY(previewRemainedActiveAfterCopyOpen);
    QVERIFY(previewClosedAfterExplicitReject);
    QVERIFY(observedPreview.isNull());
    QVERIFY(QApplication::activeModalWidget() == nullptr);
    QCOMPARE(QApplication::clipboard()->text(), displayedPrompt);
    QVERIFY(displayedPrompt.contains(QStringLiteral("STD_NAME")));
    QVERIFY(!displayedPrompt.contains(QStringLiteral("Alice")));
    QVERIFY(!displayedPrompt.contains(QStringLiteral("김민지")));
    QCOMPARE(capturedUrlHandler.urls.size(), 1);
    QCOMPARE(
        capturedUrlHandler.urls.constFirst(),
        QUrl(QStringLiteral("https://claude.ai/"))
        );
}

void SpeakingEvalBatchReportServiceTests::
    aiPromptPreviewCopyOpenUsesCopilotUrl()
{
    using PersistedProvider =
        ClassMngr::Next::Application::AiCommentProvider;
    using ProviderPreferences =
        ClassMngr::Next::Platform::
            SettingsManagerAiCommentProviderPreferencesPort;

    const ProviderPreferences providerPreferences;
    AiCommentProviderPreferenceRestorer restoreProvider(
        providerPreferences.read()
        );
    QVERIFY(
        providerPreferences.write(PersistedProvider::MicrosoftCopilot).hasValue()
        );
    SettingsManager::instance().sync();

    SpeakingEvalPromptPreviewCapturedUrlHandler capturedUrlHandler;
    SpeakingEvalPromptPreviewHttpsUrlHandlerRegistration urlHandlerRegistration(
        &capturedUrlHandler
        );

    SpeakingEvalReportData reportData;
    reportData.englishName = QStringLiteral("Alice");
    reportData.koreanName = QStringLiteral("김민지");
    reportData.grade = 4;
    reportData.notes =
        QStringLiteral(
            "[Did Well]\n• memorization\n"
            "[Needs Improvement]\n• posture"
            );
    SpeakingEvalReportDialog dialog(
        { { QStringLiteral("Alice (김민지)"), reportData } },
        0,
        nullptr,
        true
        );

    auto* previewButton =
        dialog.findChild<QPushButton*>(
            QStringLiteral("speakingEvalPreviewAiPromptButton")
            );
    QVERIFY(previewButton);

    QApplication::clipboard()->clear();
    QPointer<QDialog> observedPreview;
    QString displayedPrompt;
    bool previewWasObserved = false;
    bool copyOpenButtonWasFound = false;
    bool previewRemainedActiveAfterCopyOpen = false;
    bool previewClosedAfterExplicitReject = false;

    QTimer modalSafetyTimer(&dialog);
    modalSafetyTimer.setSingleShot(true);
    connect(
        &modalSafetyTimer,
        &QTimer::timeout,
        &dialog,
        [&dialog]()
        {
            if (
                auto* activeDialog =
                    qobject_cast<QDialog*>(
                        QApplication::activeModalWidget()
                        )
                )
            {
                activeDialog->reject();
            }

            if (
                auto* preview =
                    dialog.findChild<QDialog*>(
                        QStringLiteral(
                            "speakingEvalAiPromptPreviewDialog"
                            )
                        )
                )
            {
                preview->reject();
            }
        }
        );
    modalSafetyTimer.start(2000);

    QTimer::singleShot(
        0,
        &dialog,
        [&]()
        {
            auto* preview =
                qobject_cast<QDialog*>(
                    QApplication::activeModalWidget()
                    );
            if (
                !preview
                || preview->objectName()
                    != QStringLiteral(
                        "speakingEvalAiPromptPreviewDialog"
                        )
                )
            {
                return;
            }

            previewWasObserved = true;
            observedPreview = preview;
            auto* promptEdit =
                preview->findChild<QPlainTextEdit*>(
                    QStringLiteral(
                        "speakingEvalAiPromptPreviewText"
                        )
                    );
            auto* copyOpenButton =
                preview->findChild<QPushButton*>(
                    QStringLiteral(
                        "speakingEvalAiPromptPreviewCopyOpen"
                        )
                    );
            if (!promptEdit || !copyOpenButton)
            {
                preview->reject();
                return;
            }

            copyOpenButtonWasFound = true;
            displayedPrompt = promptEdit->toPlainText();
            QTest::mouseClick(
                copyOpenButton,
                Qt::LeftButton
                );

            previewRemainedActiveAfterCopyOpen =
                observedPreview.data() == preview
                && preview->isVisible()
                && QApplication::activeModalWidget() == preview;
            QVERIFY2(
                previewRemainedActiveAfterCopyOpen,
                "Copy/Open should leave the preview modal active."
                );

            preview->reject();
            previewClosedAfterExplicitReject = !preview->isVisible();
        }
        );

    QTest::mouseClick(
        previewButton,
        Qt::LeftButton
        );
    modalSafetyTimer.stop();

    QVERIFY(previewWasObserved);
    QVERIFY(copyOpenButtonWasFound);
    QVERIFY(previewRemainedActiveAfterCopyOpen);
    QVERIFY(previewClosedAfterExplicitReject);
    QVERIFY(observedPreview.isNull());
    QVERIFY(QApplication::activeModalWidget() == nullptr);
    QCOMPARE(QApplication::clipboard()->text(), displayedPrompt);
    QVERIFY(displayedPrompt.contains(QStringLiteral("STD_NAME")));
    QVERIFY(!displayedPrompt.contains(QStringLiteral("Alice")));
    QVERIFY(!displayedPrompt.contains(QStringLiteral("김민지")));
    QCOMPARE(capturedUrlHandler.urls.size(), 1);
    QCOMPARE(
        capturedUrlHandler.urls.constFirst(),
        QUrl(QStringLiteral("https://copilot.microsoft.com/"))
        );
}

void SpeakingEvalBatchReportServiceTests::
    pastedAiCommentsReplaceStudentPlaceholder()
{
    SpeakingEvalReportData reportData;
    reportData.englishName = QStringLiteral("Alex");

    SpeakingEvalReportWidget report;
    report.setReportData(reportData);
    report.setInteractive(true);
    auto* reportComment =
        report.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalReportComments")
            );
    QVERIFY(reportComment);
    reportComment->setFocus();
    QApplication::clipboard()->setText(
        QStringLiteral(
            "Great work, STD_NAME! STD_NAME can improve. "
            "std_name should remain."
            )
        );
    QTest::keyClick(
        reportComment,
        Qt::Key_V,
        Qt::ControlModifier
        );
    QCOMPARE(
        reportComment->toPlainText(),
        QStringLiteral(
            "Great work, Alex! Alex can improve. "
            "std_name should remain."
            )
        );

    SpeakingEvalNotesDialog koreanNameDialog(
        {},
        {},
        SpeakingEvalNotesDialog::InitialSection::Comment,
        nullptr,
        {},
        QStringLiteral("김민준")
        );
    auto* notesDialogComment =
        koreanNameDialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalNotesDialogComment")
            );
    QVERIFY(notesDialogComment);
    notesDialogComment->setFocus();
    QApplication::clipboard()->setText(
        QStringLiteral("Keep going, STD_NAME!")
        );
    QTest::keyClick(
        notesDialogComment,
        Qt::Key_V,
        Qt::ControlModifier
        );
    QCOMPARE(
        notesDialogComment->toPlainText(),
        QStringLiteral("Keep going, 김민준!")
        );

    notesDialogComment->clear();
    QApplication::clipboard()->setText(
        QStringLiteral("STD_NAME ").repeated(200)
        );
    QTest::keyClick(
        notesDialogComment,
        Qt::Key_V,
        Qt::ControlModifier
        );
    QCOMPARE(
        notesDialogComment->toPlainText().size(),
        SpeakingEval::CommentMaxLength
        );

    SpeakingEvalNotesDialog missingNameDialog(
        {},
        {},
        SpeakingEvalNotesDialog::InitialSection::Comment
        );
    auto* missingNameComment =
        missingNameDialog.findChild<QPlainTextEdit*>(
            QStringLiteral("speakingEvalNotesDialogComment")
            );
    QVERIFY(missingNameComment);
    missingNameComment->setFocus();
    QApplication::clipboard()->setText(
        QStringLiteral("Well done, STD_NAME!")
        );
    QTest::keyClick(
        missingNameComment,
        Qt::Key_V,
        Qt::ControlModifier
        );
    QCOMPARE(
        missingNameComment->toPlainText(),
        QStringLiteral("Well done, STD_NAME!")
        );
}

void SpeakingEvalBatchReportServiceTests::
    notesDialogShowsNotesBesideEachOtherAndCommentBelow()
{
    const QString originalNotes =
        QStringLiteral(
            "[Did Well]\nStrong voice\n"
            "[Needs Improvement]\nUse complete sentences"
            );
    SpeakingEvalNotesDialog dialog(
        originalNotes,
        QStringLiteral("The report comment.")
        );

    auto* notesFields = dialog.findChild<QWidget*>(
        QStringLiteral("speakingEvalPrivateNotesFields")
        );
    auto* didWellEdit = dialog.findChild<QPlainTextEdit*>(
        QStringLiteral("speakingEvalDidWellNotes")
        );
    auto* needsImprovementEdit = dialog.findChild<QPlainTextEdit*>(
        QStringLiteral("speakingEvalNeedsImprovementNotes")
        );
    auto* commentEdit = dialog.findChild<QPlainTextEdit*>(
        QStringLiteral("speakingEvalNotesDialogComment")
        );

    QVERIFY(notesFields);
    QVERIFY(qobject_cast<QHBoxLayout*>(notesFields->layout()));
    QVERIFY(didWellEdit);
    QVERIFY(needsImprovementEdit);
    QCOMPARE(didWellEdit->height(), 144);
    QCOMPARE(needsImprovementEdit->height(), 144);
    QCOMPARE(
        didWellEdit->toPlainText(),
        QStringLiteral("• Strong voice")
        );
    QCOMPARE(
        needsImprovementEdit->toPlainText(),
        QStringLiteral("• Use complete sentences")
        );
    QVERIFY(commentEdit);
    QCOMPARE(
        commentEdit->toPlainText(),
        QStringLiteral("The report comment.")
        );
    QVERIFY(!dialog.hasNotesChanges());
    QVERIFY(!dialog.hasCommentChanges());
    QCOMPARE(dialog.notes(), originalNotes);

    dialog.show();
    QApplication::processEvents();
    QCOMPARE(QApplication::focusWidget(), didWellEdit);
    QVERIFY(commentEdit->width() > didWellEdit->width());
    QVERIFY(commentEdit->y() > notesFields->y());

    commentEdit->setPlainText(
        QStringLiteral("Updated report comment.")
        );
    QCOMPARE(
        dialog.comment(),
        QStringLiteral("Updated report comment.")
        );
    QVERIFY(dialog.hasCommentChanges());
    QVERIFY(!dialog.hasNotesChanges());
    QCOMPARE(dialog.notes(), originalNotes);
}

void SpeakingEvalBatchReportServiceTests::
    notesDialogPreservesUntouchedValuesAndFocusesClickedSection()
{
    const QString legacyNotes =
        QStringLiteral("Legacy unstructured notes");
    const QString originalComment =
        QStringLiteral("Original comment");
    SpeakingEvalNotesDialog dialog(
        legacyNotes,
        originalComment,
        SpeakingEvalNotesDialog::InitialSection::Comment
        );

    auto* commentEdit = dialog.findChild<QPlainTextEdit*>(
        QStringLiteral("speakingEvalNotesDialogComment")
        );
    auto* didWellEdit = dialog.findChild<QPlainTextEdit*>(
        QStringLiteral("speakingEvalDidWellNotes")
        );
    QVERIFY(commentEdit);
    QVERIFY(didWellEdit);
    QCOMPARE(
        didWellEdit->toPlainText(),
        QStringLiteral("• Legacy unstructured notes")
        );

    dialog.show();
    QApplication::processEvents();
    QCOMPARE(QApplication::focusWidget(), commentEdit);

    QCOMPARE(dialog.notes(), legacyNotes);
    QCOMPARE(dialog.comment(), originalComment);
    QVERIFY(!dialog.hasNotesChanges());
    QVERIFY(!dialog.hasCommentChanges());

    QTest::keyClicks(
        commentEdit,
        QStringLiteral(" updated")
        );
    QVERIFY(dialog.hasCommentChanges());
    QVERIFY(!dialog.hasNotesChanges());
    QCOMPARE(dialog.notes(), legacyNotes);
}

void SpeakingEvalBatchReportServiceTests::
    notesDialogEnforcesCommentLimitAndUpdatesCounter()
{
    SpeakingEvalNotesDialog dialog(
        {},
        {},
        SpeakingEvalNotesDialog::InitialSection::Comment
        );
    auto* commentEdit = dialog.findChild<QPlainTextEdit*>(
        QStringLiteral("speakingEvalNotesDialogComment")
        );
    auto* counter = dialog.findChild<QLabel*>(
        QStringLiteral("speakingEvalNotesDialogCommentCounter")
        );
    QVERIFY(commentEdit);
    QVERIFY(counter);

    commentEdit->setPlainText(
        QString(
            SpeakingEval::CommentMaxLength * 9 / 10,
            QLatin1Char('a')
            )
        );
    QCOMPARE(
        commentEdit->toPlainText().size(),
        SpeakingEval::CommentMaxLength * 9 / 10
        );
    QCOMPARE(
        counter->text(),
        QStringLiteral("Characters: 405/450")
        );
    QVERIFY(counter->styleSheet().contains(QStringLiteral("orange")));

    commentEdit->setPlainText(
        QString(
            SpeakingEval::CommentMaxLength + 50,
            QLatin1Char('b')
            )
        );
    QCOMPARE(
        commentEdit->toPlainText().size(),
        SpeakingEval::CommentMaxLength
        );
    QCOMPARE(
        counter->text(),
        QStringLiteral("Characters: 450/450")
        );
    QVERIFY(counter->styleSheet().contains(QStringLiteral("red")));

    commentEdit->moveCursor(QTextCursor::End);
    QTest::keyClicks(commentEdit, QStringLiteral("blocked"));
    QCOMPARE(
        commentEdit->toPlainText().size(),
        SpeakingEval::CommentMaxLength
        );

    QTextCursor cursor =
        commentEdit->textCursor();
    cursor.setPosition(SpeakingEval::CommentMaxLength - 10);
    cursor.setPosition(
        SpeakingEval::CommentMaxLength,
        QTextCursor::KeepAnchor
        );
    commentEdit->setTextCursor(cursor);
    QApplication::clipboard()->setText(
        QString(20, QLatin1Char('c'))
        );
    QTest::keyClick(
        commentEdit,
        Qt::Key_V,
        Qt::ControlModifier
        );
    QCOMPARE(
        commentEdit->toPlainText().size(),
        SpeakingEval::CommentMaxLength
        );
    QVERIFY(dialog.hasCommentChanges());
    QVERIFY(!dialog.hasNotesChanges());
}

void SpeakingEvalBatchReportServiceTests::
    notesDialogClearsOnlyCommentAfterConfirmation()
{
    const QString originalNotes =
        QStringLiteral(
            "[Did Well]\n• Strong voice\n"
            "[Needs Improvement]\n• Add detail"
            );
    SpeakingEvalNotesDialog dialog(
        originalNotes,
        QStringLiteral("Clear this comment")
        );
    auto* commentEdit = dialog.findChild<QPlainTextEdit*>(
        QStringLiteral("speakingEvalNotesDialogComment")
        );
    auto* clearButton = dialog.findChild<QPushButton*>(
        QStringLiteral("speakingEvalNotesDialogClearComment")
        );
    QVERIFY(commentEdit);
    QVERIFY(clearButton);
    QVERIFY(clearButton->isEnabled());

    dialog.show();
    QApplication::processEvents();
    QTimer::singleShot(
        50,
        []()
        {
            for (QWidget* widget : QApplication::topLevelWidgets())
            {
                if (
                    auto* messageBox =
                        qobject_cast<QMessageBox*>(widget)
                    )
                {
                    auto* destructiveButton =
                        messageBox->findChild<QPushButton*>(
                            QStringLiteral("promptDestructiveButton")
                            );
                    QVERIFY(destructiveButton);
                    destructiveButton->click();
                    return;
                }
            }
        }
        );
    QTest::mouseClick(
        clearButton,
        Qt::LeftButton
        );

    QVERIFY(commentEdit->toPlainText().isEmpty());
    QVERIFY(!clearButton->isEnabled());
    QVERIFY(dialog.hasCommentChanges());
    QVERIFY(!dialog.hasNotesChanges());
    QCOMPARE(dialog.notes(), originalNotes);
}

void SpeakingEvalBatchReportServiceTests::
    commentsAndNotesCellsUseTheCombinedDialog()
{
    SpeakingEvalModel model;
    const QModelIndex notesIndex =
        model.index(
            0,
            SpeakingEval::toInt(SpeakingEvalColumn::Notes)
            );
    const QModelIndex commentsIndex =
        model.index(
            0,
            SpeakingEval::toInt(SpeakingEvalColumn::Comments)
            );
    const QString originalNotes =
        QStringLiteral("Legacy notes");
    const QString originalComment =
        QStringLiteral("Original comment");
    QVERIFY(model.setData(notesIndex, originalNotes, Qt::EditRole));
    QVERIFY(model.setData(commentsIndex, originalComment, Qt::EditRole));

    SpeakingEvalTableView table;
    QUndoStack undoStack;
    table.setModel(&model);
    table.setUndoStack(&undoStack);
    SpeakingEvalDelegate delegate(&table);
    QStyleOptionViewItem option;

    const auto clickCell =
        [&](
            const QModelIndex& index,
            const QString& expectedFocusObject,
            const std::function<void(SpeakingEvalNotesDialog*)>& edit
            )
        {
            bool openedCombinedDialog = false;
            bool focusedExpectedField = false;
            QTimer::singleShot(
                50,
                [&]()
                {
                    for (QWidget* widget : QApplication::topLevelWidgets())
                    {
                        auto* dialog =
                            qobject_cast<SpeakingEvalNotesDialog*>(widget);
                        if (!dialog)
                        {
                            continue;
                        }

                        openedCombinedDialog = true;
                        QWidget* expectedFocus =
                            dialog->findChild<QWidget*>(
                                expectedFocusObject
                                );
                        focusedExpectedField =
                            expectedFocus
                            && (
                                dialog->focusWidget()
                                    == expectedFocus
                                || expectedFocus->isAncestorOf(
                                    dialog->focusWidget()
                                    )
                                );
                        edit(dialog);
                        dialog->accept();
                        return;
                    }
                }
                );

            QMouseEvent releaseEvent(
                QEvent::MouseButtonRelease,
                QPointF(2, 2),
                QPointF(2, 2),
                QPointF(2, 2),
                Qt::LeftButton,
                Qt::LeftButton,
                Qt::NoModifier
                );
            QVERIFY(
                delegate.editorEvent(
                    &releaseEvent,
                    &model,
                    option,
                    index
                    )
                );
            QVERIFY(openedCombinedDialog);
            QVERIFY(focusedExpectedField);
        };

    clickCell(
        commentsIndex,
        QStringLiteral("speakingEvalNotesDialogComment"),
        [](SpeakingEvalNotesDialog* dialog)
        {
            auto* editor = dialog->findChild<QPlainTextEdit*>(
                QStringLiteral("speakingEvalNotesDialogComment")
                );
            QVERIFY(editor);
            editor->setPlainText(
                QStringLiteral("Updated comment")
                );
        }
        );
    QCOMPARE(
        commentsIndex.data(Qt::EditRole).toString(),
        QStringLiteral("Updated comment")
        );
    QCOMPARE(
        notesIndex.data(Qt::EditRole).toString(),
        originalNotes
        );

    clickCell(
        notesIndex,
        QStringLiteral("speakingEvalDidWellNotes"),
        [](SpeakingEvalNotesDialog* dialog)
        {
            auto* editor = dialog->findChild<QPlainTextEdit*>(
                QStringLiteral("speakingEvalDidWellNotes")
                );
            QVERIFY(editor);
            editor->setPlainText(
                QStringLiteral("• New strength")
                );
        }
        );
    QCOMPARE(
        notesIndex.data(Qt::EditRole).toString(),
        QStringLiteral(
            "[Did Well]\n• New strength\n"
            "[Needs Improvement]\n"
            )
        );
    QCOMPARE(
        commentsIndex.data(Qt::EditRole).toString(),
        QStringLiteral("Updated comment")
        );
    QCOMPARE(undoStack.count(), 2);

    undoStack.undo();
    QCOMPARE(
        notesIndex.data(Qt::EditRole).toString(),
        originalNotes
        );
    QCOMPARE(
        commentsIndex.data(Qt::EditRole).toString(),
        QStringLiteral("Updated comment")
        );
    undoStack.undo();
    QCOMPARE(
        commentsIndex.data(Qt::EditRole).toString(),
        originalComment
        );
}

void SpeakingEvalBatchReportServiceTests::powerPointAvailabilityMessageIsAvailable()
{
    QCOMPARE(
        SpeakingEvalBatchReportService::rendererDisplayName(
            SpeakingEvalBatchReportService::Renderer::Internal
            ),
        QStringLiteral("Internal Template (Default)")
        );
    QCOMPARE(
        SpeakingEvalBatchReportService::rendererDisplayName(
            SpeakingEvalBatchReportService::Renderer::PowerPoint
            ),
        QStringLiteral("PowerPoint (Fallback)")
        );
    QVERIFY(
        !SpeakingEvalBatchReportService::powerPointRendererAvailabilityMessage()
             .trimmed()
             .isEmpty()
        );
}

void SpeakingEvalBatchReportServiceTests::mixedPowerPointTemplatesAreRejected()
{
    QTemporaryDir outputDirectory;
    QVERIFY(outputDirectory.isValid());

    SpeakingEvalReportData standard =
        goldenReportData(SpeakingEvalReportTemplate::Standard);
    SpeakingEvalReportData advanced =
        goldenReportData(SpeakingEvalReportTemplate::Advanced);

    SpeakingEvalBatchReportService::Request request;
    request.reports = {
        { standard.englishName, standard },
        { advanced.englishName, advanced }
    };
    request.renderer =
        SpeakingEvalBatchReportService::Renderer::PowerPoint;
    request.savePdf = true;
    request.keepIndividualPdfFiles = true;
    request.outputDirectory = outputDirectory.path();
    request.documentsRoot = outputDirectory.path();

    const SpeakingEvalBatchReportService::Result result =
        SpeakingEvalBatchReportService::exportReports(request);

    QCOMPARE(
        result.status,
        SpeakingEvalBatchReportService::Status::Failed
        );
    QVERIFY2(
        result.message.contains(
            QStringLiteral("same template"),
            Qt::CaseInsensitive
            ),
        qPrintable(result.message)
        );
    QVERIFY(
        QDir(outputDirectory.path()).entryList(
            QDir::Files | QDir::NoDotAndDotDot
            ).isEmpty()
        );
}

void SpeakingEvalBatchReportServiceTests::
    generatedAssetsMatchSvgSourcesWhenEnabled()
{
    if (!qEnvironmentVariableIsSet(
            "CLASSMNGR_ENABLE_POWERPOINT_INTEGRATION_TESTS"
            ))
    {
        QSKIP(
            "Set CLASSMNGR_ENABLE_POWERPOINT_INTEGRATION_TESTS to run template asset checks."
            );
    }

    QString powerShell =
        QStandardPaths::findExecutable(
            QStringLiteral("pwsh")
            );
    if (powerShell.isEmpty())
    {
        powerShell =
            QStandardPaths::findExecutable(
                QStringLiteral("powershell")
                );
    }
    QVERIFY2(
        !powerShell.isEmpty(),
        "PowerShell is required for the speaking-evaluation asset check."
        );

    const QString sourceDirectory =
        QStringLiteral(CLASSMNGR_SOURCE_DIR);
    const QString scriptPath =
        QDir(sourceDirectory).filePath(
            QStringLiteral(
                "scripts/speaking_eval/generate_internal_template_assets.ps1"
                )
            );
    QVERIFY(QFileInfo::exists(scriptPath));

    QProcess process;
    process.setWorkingDirectory(sourceDirectory);
    process.start(
        powerShell,
        {
            QStringLiteral("-NoProfile"),
            QStringLiteral("-File"),
            scriptPath,
            QStringLiteral("--check")
        }
        );
    QVERIFY(process.waitForStarted());
    QVERIFY2(
        process.waitForFinished(120000),
        "The SVG template asset check timed out."
        );
    const QString output =
        QString::fromUtf8(process.readAllStandardOutput())
        + QString::fromUtf8(process.readAllStandardError());
    QCOMPARE(process.exitStatus(), QProcess::NormalExit);
    QVERIFY2(
        process.exitCode() == 0,
        qPrintable(output)
        );
    QVERIFY(
        output.contains(
            QStringLiteral(
                "Speaking-evaluation SVG template assets are current."
                )
            )
        );
}

void SpeakingEvalBatchReportServiceTests::
    powerPointOwnershipPolicyRejectsPreExistingProcessIds()
{
#ifdef Q_OS_WIN
    const QString script = QtSpeakingEvalPowerPointScripts::windowsScript();
    const QString helperStartMarker =
        QStringLiteral("function Test-IsNewPowerPointProcess(");
    const QString helperEndMarker =
        QStringLiteral("$preExistingPowerPointProcessIds = @(");
    const int helperStart = script.indexOf(helperStartMarker);
    const int helperEnd = script.indexOf(helperEndMarker, helperStart);
    QVERIFY(helperStart >= 0);
    QVERIFY(helperEnd > helperStart);

    const QString decisionScript =
        script.mid(helperStart, helperEnd - helperStart)
        + QStringLiteral(
            "$rejectsExisting = -not (Test-IsNewPowerPointProcess "
            "-processId 11792 -preExistingProcessIds @(11792, 19000))\n"
            "$acceptsNew = Test-IsNewPowerPointProcess "
            "-processId 19001 -preExistingProcessIds @(11792)\n"
            "$rejectsUnknown = -not (Test-IsNewPowerPointProcess "
            "-processId 0 -preExistingProcessIds @())\n"
            "if (-not ($rejectsExisting -and $acceptsNew -and $rejectsUnknown)) { "
            "throw 'PowerPoint process ownership decision failed.' }\n"
            "Write-Output 'PowerPoint ownership policy passed.'\n"
            );

    QString powerShell =
        QStandardPaths::findExecutable(QStringLiteral("powershell.exe"));
    if (powerShell.isEmpty())
    {
        powerShell =
            QStandardPaths::findExecutable(QStringLiteral("powershell"));
    }
    if (powerShell.isEmpty())
    {
        QSKIP("PowerShell is required to verify the PowerPoint ownership policy.");
    }

    QTemporaryDir temporaryDirectory;
    QVERIFY(temporaryDirectory.isValid());
    const QString scriptPath =
        QDir(temporaryDirectory.path()).filePath(QStringLiteral("ownership.ps1"));
    QFile scriptFile(scriptPath);
    QVERIFY(scriptFile.open(QIODevice::WriteOnly | QIODevice::NewOnly));
    QCOMPARE(
        scriptFile.write(decisionScript.toUtf8()),
        decisionScript.toUtf8().size()
        );
    scriptFile.close();

    QProcess process;
    process.start(
        powerShell,
        {
            QStringLiteral("-NoLogo"),
            QStringLiteral("-NoProfile"),
            QStringLiteral("-NonInteractive"),
            QStringLiteral("-ExecutionPolicy"),
            QStringLiteral("Bypass"),
            QStringLiteral("-File"),
            scriptPath
        }
        );
    QVERIFY2(process.waitForStarted(), qPrintable(process.errorString()));
    if (!process.waitForFinished(10000))
    {
        process.kill();
        process.waitForFinished();
        QFAIL("PowerShell did not finish the ownership policy check.");
    }
    QVERIFY2(
        process.exitStatus() == QProcess::NormalExit
            && process.exitCode() == 0,
        qPrintable(QString::fromLocal8Bit(process.readAllStandardError()))
        );
    QVERIFY(
        process.readAllStandardOutput().contains(
            "PowerPoint ownership policy passed."
            )
        );
#else
    QSKIP("PowerPoint COM ownership is verified on Windows only.");
#endif
}

void SpeakingEvalBatchReportServiceTests::
    windowsPowerPointScriptUsesMsoTriStateValues()
{
    const QString script = QtSpeakingEvalPowerPointScripts::windowsScript();
    QVERIFY(script.contains(QStringLiteral("$msoFalse = 0")));
    QVERIFY(script.contains(QStringLiteral("$msoTrue = -1")));
    QVERIFY(script.contains(QStringLiteral("$ppt.Visible = $msoTrue")));
    QVERIFY(script.contains(QStringLiteral(
        "            $msoFalse,\n            $msoFalse,\n            $msoTrue")));
    QVERIFY(script.contains(QStringLiteral(
        "function Quit-OwnedPowerPoint($application)")));
    QVERIFY(script.contains(QStringLiteral("$exception.ErrorCode -ne -2147418111")));
    QVERIFY(script.contains(QStringLiteral("Start-Sleep -Milliseconds 100")));
    QVERIFY(script.contains(QStringLiteral("Quit-OwnedPowerPoint $ppt")));
    QCOMPARE(script.count(QStringLiteral("$presentation.Saved = $msoTrue")), 2);
    QVERIFY(!script.contains(QStringLiteral("$ppt.Visible = $msoFalse")));
    QVERIFY(!script.contains(QStringLiteral("$ppt.Visible = $false")));
    QVERIFY(!script.contains(QStringLiteral("$presentation.Saved = $true")));
}

void SpeakingEvalBatchReportServiceTests::
    powerPointRendererCreatesReadablePdfWhenAvailable_data()
{
    QTest::addColumn<int>("reportTemplateValue");
    QTest::addColumn<bool>("includeSignature");

    QTest::newRow("standard")
        << static_cast<int>(SpeakingEvalReportTemplate::Standard)
        << true;
    QTest::newRow("advanced")
        << static_cast<int>(SpeakingEvalReportTemplate::Advanced)
        << false;
    QTest::newRow("advanced-signature")
        << static_cast<int>(SpeakingEvalReportTemplate::Advanced)
        << true;
}

void SpeakingEvalBatchReportServiceTests::
    powerPointRendererCreatesReadablePdfWhenAvailable()
{
    QFETCH(int, reportTemplateValue);
    QFETCH(bool, includeSignature);

    if (!qEnvironmentVariableIsSet(
            "CLASSMNGR_ENABLE_POWERPOINT_INTEGRATION_TESTS"
            ))
    {
        QSKIP("Set CLASSMNGR_ENABLE_POWERPOINT_INTEGRATION_TESTS to run Office automation tests.");
    }

    if (!SpeakingEvalBatchReportService::isPowerPointRendererAvailable())
    {
        QSKIP("PowerPoint automation is not available on this machine.");
    }

    WindowsOutputReferenceCapture::OutputDirectory referenceDirectory;
    const bool isAdvancedTemplate =
        reportTemplateValue
        == static_cast<int>(SpeakingEvalReportTemplate::Advanced);
#ifdef Q_OS_WIN
    const QString captureVariant =
        isAdvancedTemplate
            ? (includeSignature
                   ? QStringLiteral("powerpoint-advanced-signature")
                   : QStringLiteral("powerpoint-advanced"))
            : QStringLiteral("powerpoint-standard-signature");
    QVERIFY2(
        WindowsOutputReferenceCapture::prepareOutputDirectory(
            WindowsOutputReferenceCapture::OutputRootEnvironmentVariable,
            captureVariant,
            &referenceDirectory
            ),
        qPrintable(referenceDirectory.error)
        );
#else
    if (qEnvironmentVariableIsSet(
            WindowsOutputReferenceCapture::OutputRootEnvironmentVariable
            ))
    {
        QSKIP("PowerPoint output references are captured on Windows only.");
    }
#endif

    QTemporaryDir outputDirectory;
    QVERIFY(outputDirectory.isValid());



    const SpeakingEvalReportTemplate reportTemplate =
        static_cast<SpeakingEvalReportTemplate>(
            reportTemplateValue
            );
    const QString firstComposedKoreanName =
        QStringLiteral("박지혜");
    const QString secondComposedKoreanName =
        QStringLiteral("김철수");
    const QString composedKoreanTeacher =
        QStringLiteral("선생님");

    SpeakingEvalReportData first;
    first.englishName = QStringLiteral("First Student");
    first.koreanName =
        firstComposedKoreanName.normalized(
            QString::NormalizationForm_D
            );
    first.classLabel =
        reportTemplate == SpeakingEvalReportTemplate::Advanced
            ? QStringLiteral("E5 Athena")
            : QStringLiteral("E6 Gaia");
    first.nativeTeacher = QStringLiteral("Teacher");
    first.koreanTeacher =
        composedKoreanTeacher.normalized(
            QString::NormalizationForm_D
            );
    first.date =
        reportTemplate == SpeakingEvalReportTemplate::Advanced
            ? QStringLiteral("Jul. 2026")
            : QStringLiteral("July 2026");
    first.comments = QStringLiteral("First batch report comments.");
    first.scores.fill(QStringLiteral("A+"));
    first.reportTemplate = reportTemplate;
    if (includeSignature)
    {
        first.signatureImage = powerPointTestSignature();
        QVERIFY(!first.signatureImage.isEmpty());
    }

    SpeakingEvalReportData second = first;
    second.englishName = QStringLiteral("Second Student");
    second.koreanName =
        secondComposedKoreanName.normalized(
            QString::NormalizationForm_D
            );
    second.comments = QStringLiteral("Second batch report comments.");
    second.scores.fill(QStringLiteral("C"));

    SpeakingEvalBatchReportService::Request request;
    request.reports = {
        { first.englishName, first },
        { second.englishName, second }
    };
    request.renderer =
        SpeakingEvalBatchReportService::Renderer::PowerPoint;
    request.savePdf = true;
    request.keepIndividualPdfFiles = true;
    request.outputDirectory = outputDirectory.path();

    QStringList actualWorkspaces;
    request.powerPointAutomation = observedPowerPointPort(&actualWorkspaces);
    const SpeakingEvalBatchReportService::Result result =
        SpeakingEvalBatchReportService::exportReports(request);

    QVERIFY2(
        result.status == SpeakingEvalBatchReportService::Status::Completed,
        qPrintable(result.message)
    );
    QCOMPARE(result.savedPdfPaths.size(), 2);

    QString officeVersion;
    QString officeVersionSource;
    if (referenceDirectory.enabled)
    {
        QString officeVersionError;
        officeVersion =
            windowsOfficeVersionForManifest(
                &officeVersionSource,
                &officeVersionError
                );
        QVERIFY2(
            !officeVersion.isEmpty(),
            qPrintable(officeVersionError)
            );
    }

    QList<QImage> renderedPages;
    QJsonArray capturedReports;
    for (int index = 0; index < result.savedPdfPaths.size(); ++index)
    {
        const SpeakingEvalReportData& expected =
            request.reports.at(index).report;
        const SpeakingEvalReportData& other =
            request.reports.at(1 - index).report;
        const QString expectedComposedKoreanName =
            expected.koreanName.normalized(
                QString::NormalizationForm_C
                );

        QPdfDocument document;
        QCOMPARE(
            document.load(result.savedPdfPaths.at(index)),
            QPdfDocument::Error::None
            );
        QCOMPARE(document.status(), QPdfDocument::Status::Ready);
        QVERIFY(document.pageCount() >= 1);

        const QString pdfText =
            document.getAllText(0).text();
        QVERIFY2(
            pdfText.contains(expected.englishName),
            qPrintable(pdfText)
            );
        QVERIFY2(
            pdfText.contains(expectedComposedKoreanName),
            qPrintable(pdfText)
            );
        QVERIFY2(
            pdfText.contains(expected.comments),
            qPrintable(pdfText)
            );
        QVERIFY(!pdfText.contains(other.englishName));
        QVERIFY(!pdfText.contains(other.comments));
        QVERIFY(
            !pdfText.contains(
                expected.koreanName.normalized(
                    QString::NormalizationForm_D
                    )
                )
            );

        const QImage page =
            document.render(0, QSize(540, 780))
                .convertToFormat(QImage::Format_ARGB32);
        QVERIFY(!page.isNull());
        renderedPages.append(page);

        if (includeSignature)
        {
            const QRect signatureBounds =
                speakingEvalReportTemplateLayout(
                    reportTemplate
                    ).signatureBounds.toAlignedRect();
            int signatureLeft = signatureBounds.right() + 1;
            int signatureBottom = -1;
            const int magentaPixels =
                matchingPixelCount(
                    page,
                    signatureBounds,
                    [](QRgb pixel)
                    {
                        return qRed(pixel) > 180
                            && qGreen(pixel) < 120
                            && qBlue(pixel) > 180;
                    }
                    );
            for (
                int y = signatureBounds.top();
                y <= signatureBounds.bottom();
                ++y
                )
            {
                for (
                    int x = signatureBounds.left();
                    x <= signatureBounds.right();
                    ++x
                    )
                {
                    const QRgb pixel = page.pixel(x, y);
                    if (qRed(pixel) > 180
                        && qGreen(pixel) < 120
                        && qBlue(pixel) > 180)
                    {
                        signatureLeft = qMin(signatureLeft, x);
                        signatureBottom = qMax(signatureBottom, y);
                    }
                }
            }
            QVERIFY2(
                magentaPixels > 20,
                qPrintable(
                    QStringLiteral(
                        "The shared signature was not visible in report %1."
                        ).arg(index + 1)
                    )
                );
            if (reportTemplate
                == SpeakingEvalReportTemplate::Advanced)
            {
                QVERIFY(
                    qAbs(
                        signatureLeft
                            - qRound(
                                speakingEvalReportTemplateLayout(
                                    reportTemplate
                                    ).signatureBounds.left()
                                )
                        ) <= 2
                    );
                QVERIFY(
                    qAbs(
                        signatureBottom
                            - qRound(
                                speakingEvalReportTemplateLayout(
                                    reportTemplate
                                    ).signatureBounds.bottom()
                                )
                        ) <= 2
                );
            }
        }

        if (referenceDirectory.enabled)
        {
            WindowsOutputReferenceCapture::PdfCapture pdfCapture;
            QString captureError;
            QVERIFY2(
                WindowsOutputReferenceCapture::capturePdf(
                    result.savedPdfPaths.at(index),
                    referenceDirectory.path,
                    index == 0
                        ? QStringLiteral("first-student")
                        : QStringLiteral("second-student"),
                    document,
                    &pdfCapture,
                    &captureError
                    ),
                qPrintable(captureError)
                );
            document.close();
            QCOMPARE(document.status(), QPdfDocument::Status::Null);

            QJsonObject capturedReport =
                WindowsOutputReferenceCapture::pdfManifestEntry(
                    pdfCapture,
                    QStringLiteral("Null")
                    );
            capturedReport.insert(
                QStringLiteral("student"),
                expected.englishName
                );
            capturedReport.insert(
                QStringLiteral("includeSignature"),
                includeSignature
                );
            capturedReports.append(capturedReport);
        }
    }

    const auto yellowPixels =
        [](const QImage& image, const QRectF& bounds)
    {
        return matchingPixelCount(
            image,
            bounds.toAlignedRect(),
            [](QRgb pixel)
            {
                return qRed(pixel) > 180
                    && qGreen(pixel) > 180
                    && qBlue(pixel) < 120;
            }
            );
    };
    const QRectF firstGradeBounds =
        speakingEvalScoreCell(
            reportTemplate,
            0,
            QStringLiteral("A+")
            );
    const QRectF lastGradeBounds =
        speakingEvalScoreCell(
            reportTemplate,
            0,
            QStringLiteral("C")
            );
    QVERIFY(
        yellowPixels(renderedPages.at(0), firstGradeBounds)
        > yellowPixels(renderedPages.at(0), lastGradeBounds)
        );
    QVERIFY(
        yellowPixels(renderedPages.at(1), lastGradeBounds)
        > yellowPixels(renderedPages.at(1), firstGradeBounds)
        );

    if (referenceDirectory.enabled)
    {
        const QJsonObject manifest{
            {QStringLiteral("schemaVersion"), 1},
            {QStringLiteral("kind"), QStringLiteral("windows-powerpoint-rendered-reports")},
            {QStringLiteral("test"), QStringLiteral("powerPointRendererCreatesReadablePdfWhenAvailable")},
            {QStringLiteral("syntheticTestContent"), true},
            {QStringLiteral("renderer"), QStringLiteral("Microsoft PowerPoint COM")},
            {QStringLiteral("operatingSystem"), QStringLiteral("Windows")},
            {QStringLiteral("officeVersion"), officeVersion},
            {QStringLiteral("officeVersionSource"), officeVersionSource},
            {QStringLiteral("reportTemplate"), isAdvancedTemplate
                 ? QStringLiteral("advanced")
                 : QStringLiteral("standard")},
            {QStringLiteral("includeSignature"), includeSignature},
            {QStringLiteral("reports"), capturedReports}
        };
        QString captureError;
        QVERIFY2(
            WindowsOutputReferenceCapture::writeManifest(
                referenceDirectory.path,
                manifest,
                &captureError
                ),
            qPrintable(captureError)
            );
    }

    QVERIFY(!actualWorkspaces.isEmpty());
    for (const QString& path : actualWorkspaces) QVERIFY(!QFileInfo::exists(path));
}

void SpeakingEvalBatchReportServiceTests::
    powerPointBatchCancellationLeavesNoFilesWhenAvailable()
{
    if (!qEnvironmentVariableIsSet(
            "CLASSMNGR_ENABLE_POWERPOINT_INTEGRATION_TESTS"
            ))
    {
        QSKIP("Set CLASSMNGR_ENABLE_POWERPOINT_INTEGRATION_TESTS to run Office automation tests.");
    }

    if (!SpeakingEvalBatchReportService::isPowerPointRendererAvailable())
    {
        QSKIP("PowerPoint automation is not available on this machine.");
    }

    QTemporaryDir outputDirectory;
    QVERIFY(outputDirectory.isValid());

    SpeakingEvalReportData first =
        goldenReportData(SpeakingEvalReportTemplate::Standard);
    first.englishName = QStringLiteral("Cancellation Student One");
    SpeakingEvalReportData second = first;
    second.englishName = QStringLiteral("Cancellation Student Two");

    SpeakingEvalBatchReportService::Request request;
    request.reports = {
        { first.englishName, first },
        { second.englishName, second }
    };
    request.renderer =
        SpeakingEvalBatchReportService::Renderer::PowerPoint;
    request.savePdf = true;
    request.outputDirectory = outputDirectory.path();
    request.progressCallback =
        [](int completed, int, const QString&)
    {
        return completed < 1;
    };

    QStringList actualWorkspaces;
    request.powerPointAutomation = observedPowerPointPort(&actualWorkspaces);
    const SpeakingEvalBatchReportService::Result result =
        SpeakingEvalBatchReportService::exportReports(request);

    QCOMPARE(
        result.status,
        SpeakingEvalBatchReportService::Status::Canceled
        );
    QCOMPARE(
        QDir(outputDirectory.path()).entryList(
            QDir::Files | QDir::NoDotAndDotDot
            ),
        QStringList()
        );

    QVERIFY(!actualWorkspaces.isEmpty());
    for (const QString& path : actualWorkspaces) QVERIFY(!QFileInfo::exists(path));
}

QTEST_MAIN(SpeakingEvalBatchReportServiceTests)

#include "speaking_eval_batch_report_service_tests.moc"
