#include "update_dialog.h"
#include "ui/shared/dialogs/user_prompt_service.h"

#include "next/application/manual_update_check_use_case.h"
#include "ui/shared/widgets/text_fit_push_button.h"

#include <QCloseEvent>
#include <QCoreApplication>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLocale>
#include <QProgressBar>
#include <QPointer>
#include <QPushButton>
#include <QTimer>
#include <QTimeZone>
#include <QVBoxLayout>

#include <type_traits>

namespace
{
constexpr int UpdateDialogBaseMinimumWidth = 560;
}

namespace ClassMngr::Next::UiShared::Details
{

UpdateCheckResult toPresentationResult(
    const ClassMngr::Next::Application::ManualUpdateCheckResult& result
    )
{
    return {
        .currentVersion = Version(
            result.currentVersion.major,
            result.currentVersion.minor,
            result.currentVersion.patch
            ),
        .latestVersion = Version(
            result.latestVersion.major,
            result.latestVersion.minor,
            result.latestVersion.patch
            ),
        .artifact = {
            .platformKey = QString::fromStdString(result.artifact.platformKey.value()),
            .url = QUrl::fromEncoded(QByteArray::fromStdString(
                result.artifact.url.value())),
            .fileName = QString::fromStdString(
                result.artifact.fileName.rawValue()),
            .sha256 = QString::fromStdString(result.artifact.sha256.value()),
            .sizeBytes = result.artifact.sizeBytes.value()
        },
        .releaseDate = QDate::fromString(
            QString::fromStdString(result.releaseDateIso.value()), Qt::ISODate
            ),
        .releaseUrl = QUrl::fromEncoded(QByteArray::fromStdString(
            result.releaseUrl.value())),
        .checkedAtUtc = QDateTime::fromMSecsSinceEpoch(
            result.checkedAtUtcMilliseconds.value(), QTimeZone::utc()
            ),
        .updateAvailable = result.updateAvailable
    };
}

ClassMngr::Next::Application::UpdateArtifact applicationArtifact(
    const UpdateCheckResult& result
    )
{
    return {
        .platformKey = ClassMngr::Next::Application::UpdateArtifactPlatformKey(
            result.artifact.platformKey.toStdString()),
        .url = ClassMngr::Next::Application::EncodedUrlText(
            result.artifact.url.toEncoded().toStdString()),
        .fileName = ClassMngr::Next::Application::UpdateArtifactFileName(
            result.artifact.fileName.toStdString()),
        .sha256 = ClassMngr::Next::Application::UpdateArtifactSha256(
            result.artifact.sha256.toStdString()),
        .sizeBytes = ClassMngr::Next::Application::UpdateArtifactSizeBytes(
            result.artifact.sizeBytes)
    };
}

} // namespace ClassMngr::Next::UiShared::Details

UpdateDialog::UpdateDialog(
    ClassMngr::Next::Application::ManualUpdateCheckPort& manualUpdateCheckPort,
    ClassMngr::Next::Application::UpdateDownloadPort& updateDownloadPort,
    ClassMngr::Next::Application::UpdatePackageActionPort& packageActionPort,
    bool startupComplete,
    QWidget* parent,
    const QString& skippedVersion,
    ResourcePackPlaceholder resourcePackPlaceholder,
    DialogGeometryPreferencesCallbacks geometryPreferences
    )
    : DialogShell(
          QStringLiteral("update"),
          parent,
          std::move(geometryPreferences)
          )
    , m_updateDownloadPort(updateDownloadPort)
    , m_packageActionPort(packageActionPort)
    , m_startupComplete(startupComplete)
    , m_skippedVersion(skippedVersion.trimmed())
{
    buildUi(resourcePackPlaceholder);
    connectSignals();
    showInitialState();

    const QPointer<UpdateDialog> downloadGuard(this);
    const std::weak_ptr<int> downloadLifetime(m_callbackLifetime);
    m_updateDownloadPort.setObserver([downloadGuard, downloadLifetime](
        ClassMngr::Next::Application::UpdateDownloadEvent event
        ) mutable
        {
            if (downloadGuard && !downloadLifetime.expired())
            {
                downloadGuard->handleDownloadEvent(std::move(event));
            }
        });

    m_manualUpdateCheckUseCase = std::make_unique<
        ClassMngr::Next::Application::ManualUpdateCheckUseCase
        >(manualUpdateCheckPort);
    const QPointer<UpdateDialog> guard(this);
    m_manualUpdateCheckUseCase->setObserver([guard](
        ClassMngr::Next::Application::ManualUpdateCheckEvent event
        ) mutable
        {
            if (guard)
            {
                guard->handleManualCheckEvent(std::move(event));
            }
        });
}

UpdateDialog::~UpdateDialog()
{
    m_callbackLifetime.reset();
    m_updateDownloadPort.setObserver({});
}

void UpdateDialog::setSkippedVersion(
    const QString& version
    )
{
    m_skippedVersion =
        version.trimmed();

    if (m_hasResult && !m_updateDownloadPort.isBusy())
    {
        showResult(m_result);
    }
}

void UpdateDialog::setSkipVersionResultHandlingEnabled(
    const bool enabled
    )
{
    m_skipVersionResultHandlingEnabled = enabled;
}

void UpdateDialog::completeSkipVersion(
    const QString& version
    )
{
    m_skippedVersion = version.trimmed();
    reject();
}

void UpdateDialog::completeUnskipVersion()
{
    setSkippedVersion(QString());
}

void UpdateDialog::showSkippedVersionSaveFailure(
    const QString& message
    )
{
    showOperationFailure(
        tr("The skipped update version could not be saved: %1")
            .arg(message)
        );
}

void UpdateDialog::showSkippedVersionClearFailure(
    const QString& message
    )
{
    showOperationFailure(
        tr("The skipped update version could not be cleared: %1")
            .arg(message)
        );
}

void UpdateDialog::refreshForOpen()
{
    if (m_manualUpdateCheckUseCase)
    {
        (void)m_manualUpdateCheckUseCase->open();
    }
}

void UpdateDialog::setStartupComplete(
    bool complete
    )
{
    m_startupComplete =
        complete;

    if (
        complete
        && !m_downloadedFilePath.isEmpty()
        && m_hasResult
        && m_result.updateAvailable
        && m_updateDownloadPort.hasCompletedDownload(
            ClassMngr::Next::UiShared::Details::applicationArtifact(m_result)
            )
        )
    {
        showReadyToInstall();
    }
}

void UpdateDialog::closeEvent(
    QCloseEvent* event
    )
{
    if (m_updateDownloadPort.isBusy())
    {
        m_updateDownloadPort.pause();
    }

    DialogShell::closeEvent(event);
}

void UpdateDialog::handleCheckStarted()
{
    if (!m_hasResult)
    {
        m_notesLabel->clear();
        m_notesLabel->setVisible(false);
    }
    clearProgressText();

    m_progressBar->setRange(0, 0);
    m_progressBar->setVisible(true);

    QString details = tr("Contacting GitHub Releases...");
    if (m_hasResult)
    {
        details += QStringLiteral("\n\n") + resultDetails(m_result);
    }

    setStatus(
        QStringLiteral("◌"),
        QStringLiteral("#4da3ff"),
        tr("Checking for Updates"),
        details
        );
    configureActions(
        false,
        false,
        PrimaryAction::None,
        QString(),
        false,
        tr("Close")
        );
    configureSecondaryAction(
        SecondaryAction::None,
        QString()
        );
}

void UpdateDialog::handleCheckSucceeded(
    const UpdateCheckResult& result
    )
{
    showResult(result);
}

void UpdateDialog::handleCheckFailed(
    const QString& message
    )
{
    showFailure(message);
}

void UpdateDialog::handleManualCheckEvent(
    ClassMngr::Next::Application::ManualUpdateCheckEvent event
    )
{
    std::visit([this](auto value)
    {
        using Value = std::decay_t<decltype(value)>;
        if constexpr (std::is_same_v<
            Value,
            ClassMngr::Next::Application::ManualUpdateCheckStarted
            >)
        {
            handleCheckStarted();
        }
        else if constexpr (std::is_same_v<
            Value,
            ClassMngr::Next::Application::ManualUpdateCheckResult
            >)
        {
            emit checkResultReceived(value);
            handleCheckSucceeded(
                ClassMngr::Next::UiShared::Details::toPresentationResult(value)
                );
        }
        else
        {
            handleCheckFailed(QString::fromStdString(value.message));
        }
    }, std::move(event));
}

void UpdateDialog::handleDownloadEvent(
    ClassMngr::Next::Application::UpdateDownloadEvent event
    )
{
    std::visit([this](auto value)
    {
        using Value = std::decay_t<decltype(value)>;
        if constexpr (std::is_same_v<Value,
            ClassMngr::Next::Application::UpdateDownloadPreparing>)
        {
            handleDownloadPreparing(value.bytesAvailable, value.bytesTotal);
        }
        else if constexpr (std::is_same_v<Value,
            ClassMngr::Next::Application::UpdateDownloadStarted>)
        {
            handleDownloadStarted();
        }
        else if constexpr (std::is_same_v<Value,
            ClassMngr::Next::Application::UpdateDownloadProgress>)
        {
            handleDownloadProgress(value.bytesReceived, value.bytesTotal);
        }
        else if constexpr (std::is_same_v<Value,
            ClassMngr::Next::Application::UpdateDownloadPaused>)
        {
            handleDownloadPaused(value.bytesReceived, value.bytesTotal);
        }
        else if constexpr (std::is_same_v<Value,
            ClassMngr::Next::Application::UpdateDownloadVerifying>)
        {
            handleDownloadVerifying();
        }
        else if constexpr (std::is_same_v<Value,
            ClassMngr::Next::Application::UpdateDownloadSucceeded>)
        {
            handleDownloadSucceeded(QString::fromStdString(value.filePath));
        }
        else if constexpr (std::is_same_v<Value,
            ClassMngr::Next::Application::UpdateDownloadFailed>)
        {
            handleDownloadFailed(QString::fromStdString(value.message));
        }
        else
        {
            handleDownloadDiscarded();
        }
    }, std::move(event));
}

void UpdateDialog::forceCheck()
{
    if (m_manualUpdateCheckUseCase)
    {
        (void)m_manualUpdateCheckUseCase->retry();
    }
}

void UpdateDialog::handlePrimaryAction()
{
    switch (m_primaryAction)
    {
    case PrimaryAction::Download:
    case PrimaryAction::Resume:
        if (m_hasResult && m_result.updateAvailable)
        {
            m_updateDownloadPort.startOrResume(
                ClassMngr::Next::UiShared::Details::applicationArtifact(m_result)
                );
        }
        return;

    case PrimaryAction::Pause:
        m_updateDownloadPort.pause();
        return;

    case PrimaryAction::Install:
    case PrimaryAction::Reveal:
        installOrRevealUpdate();
        return;

    case PrimaryAction::None:
        return;
    }
}

void UpdateDialog::handleSecondaryAction()
{
    switch (m_secondaryAction)
    {
    case SecondaryAction::SkipVersion:
        if (m_hasResult && m_result.updateAvailable)
        {
            const QString requestedVersion =
                m_result.latestVersion.toString();
            emit skipVersionRequested(
                requestedVersion
                );

            if (m_skipVersionResultHandlingEnabled)
            {
                return;
            }

            m_skippedVersion = requestedVersion;
            reject();
        }
        return;

    case SecondaryAction::UnskipVersion:
        if (m_skipVersionResultHandlingEnabled)
        {
            emit unskipVersionRequested();
            return;
        }

        m_skippedVersion.clear();
        emit unskipVersionRequested();
        if (m_hasResult)
        {
            showResult(m_result);
        }
        return;

    case SecondaryAction::DiscardDownload:
        m_updateDownloadPort.discard();
        return;

    case SecondaryAction::None:
        return;
    }
}

void UpdateDialog::handleDownloadPreparing(
    qint64 bytesAvailable,
    qint64 bytesTotal
    )
{
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(
        bytesTotal > 0
            ? static_cast<int>(
                (bytesAvailable * 100) / bytesTotal
                )
            : 0
        );
    m_progressBar->setVisible(true);
    setProgressText(bytesAvailable, bytesTotal);

    setStatus(
        QStringLiteral("◌"),
        QStringLiteral("#4da3ff"),
        tr("Preparing Download"),
        tr("Verifying the saved update data before resuming...")
        );
    configureActions(
        false,
        false,
        PrimaryAction::Pause,
        tr("Pause Download"),
        true,
        tr("Close")
        );
    configureSecondaryAction(
        SecondaryAction::None,
        QString()
        );
}

void UpdateDialog::handleDownloadStarted()
{
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(0);
    m_progressBar->setVisible(true);
    setProgressText(0, m_result.artifact.sizeBytes);

    setStatus(
        QStringLiteral("↓"),
        QStringLiteral("#4da3ff"),
        tr("Downloading Update"),
        tr("The update is being downloaded.")
        );
    configureActions(
        false,
        false,
        PrimaryAction::Pause,
        tr("Pause Download"),
        true,
        tr("Close")
        );
    configureSecondaryAction(
        SecondaryAction::None,
        QString()
        );
}

void UpdateDialog::handleDownloadProgress(
    qint64 bytesReceived,
    qint64 bytesTotal
    )
{
    if (bytesTotal <= 0)
    {
        m_progressBar->setRange(0, 0);
        clearProgressText();
        return;
    }

    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(
        static_cast<int>(
            (bytesReceived * 100) / bytesTotal
            )
        );
    setProgressText(bytesReceived, bytesTotal);
}

void UpdateDialog::handleDownloadSucceeded(
    const QString& filePath
    )
{
    m_downloadedFilePath =
        filePath;
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(100);
    showReadyToInstall();
}

void UpdateDialog::handleDownloadPaused(
    qint64 bytesReceived,
    qint64 bytesTotal
    )
{
    m_downloadedFilePath.clear();
    showPausedDownload(
        bytesReceived,
        bytesTotal
        );
}

void UpdateDialog::handleDownloadVerifying()
{
    m_progressBar->setVisible(true);
    m_progressBar->setRange(0, 0);
    clearProgressText();

    setStatus(
        QStringLiteral("◌"),
        QStringLiteral("#4da3ff"),
        tr("Verifying Download"),
        tr("Checking the update size and SHA-256 checksum...")
        );
    configureActions(
        false,
        false,
        PrimaryAction::Pause,
        tr("Pause Download"),
        true,
        tr("Close")
        );
    configureSecondaryAction(
        SecondaryAction::None,
        QString()
        );
}

void UpdateDialog::handleDownloadFailed(
    const QString& message
    )
{
    showOperationFailure(
        tr("The update download failed: %1")
            .arg(message)
        );
}

void UpdateDialog::handleDownloadDiscarded()
{
    m_downloadedFilePath.clear();

    if (m_hasResult)
    {
        showResult(m_result);
    }
    else
    {
        showInitialState();
    }
}

void UpdateDialog::buildUi(ResourcePackPlaceholder resourcePackPlaceholder)
{
    setWindowTitle(
        tr("Updates")
        );
    setMinimumWidth(UpdateDialogBaseMinimumWidth);

    auto* rootLayout =
        contentLayout();

    auto* heading =
        new QLabel(
            tr("ClassMngr"),
            this
            );
    heading->setObjectName("pageTitle");
    QFont headingFont =
        heading->font();
    headingFont.setPointSize(16);
    headingFont.setWeight(QFont::DemiBold);
    heading->setFont(headingFont);
    rootLayout->addWidget(heading);

    m_programFrame =
        new QFrame(this);
    m_programFrame->setObjectName("programUpdateSection");
    m_programFrame->setFrameShape(QFrame::StyledPanel);

    auto* programLayout =
        new QGridLayout(m_programFrame);
    programLayout->setContentsMargins(16, 14, 16, 14);
    programLayout->setHorizontalSpacing(12);
    programLayout->setVerticalSpacing(6);

    // Column 0: indicator (fixed width ~32px)
    programLayout->setColumnMinimumWidth(0, 32);
    // Column 1: horizontal spacer (~24px minimum)
    programLayout->setColumnMinimumWidth(1, 24);
    // Column 2: content area expands
    programLayout->setColumnStretch(0, 0);
    programLayout->setColumnStretch(1, 0);
    programLayout->setColumnStretch(2, 1);

    // Row 0 is the stable status header. Supporting rows appear below it
    // only when the current status has supporting content to show.
    programLayout->setRowStretch(0, 0);
    programLayout->setRowStretch(1, 0);
    programLayout->setRowStretch(2, 0);
    programLayout->setRowStretch(3, 0);

    m_statusIndicator =
        new QLabel(
            QStringLiteral("○"),
            m_programFrame
            );
    m_statusIndicator->setObjectName("programUpdateIndicator");
    m_statusIndicator->setAlignment(Qt::AlignVCenter | Qt::AlignHCenter);
    QFont indicatorFont =
        m_statusIndicator->font();
    indicatorFont.setPointSize(18);
    indicatorFont.setWeight(QFont::DemiBold);
    m_statusIndicator->setFont(indicatorFont);

    // Swap font sizes: title larger (14pt), details smaller (10pt)
    m_titleLabel =
        new QLabel(m_programFrame);
    m_titleLabel->setObjectName("programUpdateTitle");
    QFont titleFont =
        m_titleLabel->font();
    titleFont.setPointSize(14);
    titleFont.setWeight(QFont::DemiBold);
    m_titleLabel->setFont(titleFont);

    m_detailsLabel =
        new QLabel(m_programFrame);
    m_detailsLabel->setObjectName("programUpdateDetails");
    m_detailsLabel->setWordWrap(true);
    QFont detailsFont =
        m_detailsLabel->font();
    detailsFont.setPointSize(10);
    m_detailsLabel->setFont(detailsFont);

    m_notesLabel =
        new QLabel(m_programFrame);
    m_notesLabel->setObjectName("programUpdateNotes");
    m_notesLabel->setOpenExternalLinks(true);
    m_notesLabel->setTextInteractionFlags(Qt::TextBrowserInteraction);
    QFont notesFont =
        m_notesLabel->font();
    notesFont.setPointSize(10);
    m_notesLabel->setFont(notesFont);

    m_progressBar =
        new QProgressBar(m_programFrame);
    m_progressBar->setObjectName("programUpdateProgress");
    m_progressBar->setVisible(false);

    m_progressLabel =
        new QLabel(m_programFrame);
    m_progressLabel->setObjectName("programUpdateProgressText");
    m_progressLabel->setVisible(false);
    m_progressLabel->setFont(detailsFont);

    // Keep the status heading and details together so the indicator always
    // aligns with the same compact header, regardless of optional rows.
    m_titleLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    m_detailsLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    m_notesLabel->setAlignment(Qt::AlignLeft);
    m_progressLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    auto* statusHeaderLayout =
        new QVBoxLayout;
    statusHeaderLayout->setContentsMargins(0, 0, 0, 0);
    statusHeaderLayout->setSpacing(6);
    statusHeaderLayout->addWidget(m_titleLabel);
    statusHeaderLayout->addWidget(m_detailsLabel);

    programLayout->addWidget(
        m_statusIndicator,
        0,
        0,
        Qt::AlignVCenter | Qt::AlignHCenter
        );
    programLayout->addLayout(statusHeaderLayout, 0, 2);
    programLayout->addWidget(m_notesLabel, 1, 2);
    programLayout->addWidget(m_progressBar, 2, 2);
    programLayout->addWidget(m_progressLabel, 3, 2);

    rootLayout->addWidget(m_programFrame);

    if (resourcePackPlaceholder == ResourcePackPlaceholder::Show)
    {
        auto* resourceFrame =
            new QFrame(this);
        resourceFrame->setObjectName("resourcePackUpdateSection");
        resourceFrame->setFrameShape(QFrame::StyledPanel);
        resourceFrame->setEnabled(false);

        auto* resourceLayout =
            new QHBoxLayout(resourceFrame);
        resourceLayout->setContentsMargins(16, 14, 16, 14);
        resourceLayout->setSpacing(12);

        auto* resourceIndicator =
            new QLabel(
                QStringLiteral("○"),
                resourceFrame
                );
        resourceIndicator->setObjectName("resourcePackUpdateIndicator");
        resourceIndicator->setFont(indicatorFont);

        auto* resourceText =
            new QLabel(
                tr("<b>Resource Packs</b><br>Coming soon"),
                resourceFrame
                );
        resourceText->setObjectName("resourcePackUpdateText");

        resourceLayout->addWidget(resourceIndicator);
        resourceLayout->addWidget(resourceText, 1);
        rootLayout->addWidget(resourceFrame);
    }

    auto* buttonLayout =
        new QHBoxLayout;

    m_checkButton =
        new TextFitPushButton(
            tr("Check Again"),
            this
            );
    m_checkButton->setObjectName("updateCheckButton");

    m_secondaryButton =
        new TextFitPushButton(this);
    m_secondaryButton->setObjectName("updateSecondaryButton");

    m_primaryButton =
        new TextFitPushButton(this);
    m_primaryButton->setObjectName("updatePrimaryButton");

    m_closeButton =
        new TextFitPushButton(
            tr("Close"),
            this
            );
    m_closeButton->setObjectName("updateCloseButton");

    buttonLayout->addWidget(m_checkButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_secondaryButton);
    buttonLayout->addWidget(m_primaryButton);
    buttonLayout->addWidget(m_closeButton);
    rootLayout->addLayout(buttonLayout);
}

void UpdateDialog::connectSignals()
{
    connect(
        m_checkButton,
        &QPushButton::clicked,
        this,
        &UpdateDialog::forceCheck
        );
    connect(
        m_secondaryButton,
        &QPushButton::clicked,
        this,
        &UpdateDialog::handleSecondaryAction
        );
    connect(
        m_primaryButton,
        &QPushButton::clicked,
        this,
        &UpdateDialog::handlePrimaryAction
        );
    connect(
        m_closeButton,
        &QPushButton::clicked,
        this,
        &QWidget::close
        );
}

void UpdateDialog::showInitialState()
{
    m_progressBar->setVisible(false);
    clearProgressText();
    m_notesLabel->clear();
    m_notesLabel->setVisible(false);

    setStatus(
        QStringLiteral("○"),
        QStringLiteral("#808080"),
        tr("ClassMngr"),
        tr("No update check has been completed yet.")
        );
    configureActions(
        true,
        true,
        PrimaryAction::None,
        QString(),
        false,
        tr("Close")
        );
    configureSecondaryAction(
        SecondaryAction::None,
        QString()
        );
}

void UpdateDialog::showResult(
    const UpdateCheckResult& result
    )
{
    const bool versionChanged =
        m_hasResult
        && m_result.latestVersion.toString()
            != result.latestVersion.toString();
    const bool artifactChanged =
        m_hasResult
        && (
            m_result.artifact.fileName != result.artifact.fileName
            || m_result.artifact.sizeBytes != result.artifact.sizeBytes
            );

    if (!result.updateAvailable || versionChanged || artifactChanged)
    {
        m_downloadedFilePath.clear();
    }

    m_result =
        result;
    m_hasResult =
        true;
    m_progressBar->setVisible(false);
    clearProgressText();

    if (result.releaseUrl.isValid())
    {
        m_notesLabel->setText(
            QStringLiteral("<a href=\"%1\">%2</a>")
                .arg(
                    result.releaseUrl.toString().toHtmlEscaped(),
                    tr("View release notes")
                    )
            );
        m_notesLabel->setVisible(true);
    }
    else
    {
        m_notesLabel->clear();
        m_notesLabel->setVisible(false);
    }

    if (result.updateAvailable)
    {
        const auto artifact =
            ClassMngr::Next::UiShared::Details::applicationArtifact(result);
        if (m_updateDownloadPort.hasCompletedDownload(artifact))
        {
            if (!m_downloadedFilePath.isEmpty())
            {
                showReadyToInstall();
                return;
            }

            // Re-enter the downloader so it can verify the saved artifact and
            // report the verified file path through downloadSucceeded().
            m_updateDownloadPort.startOrResume(artifact);
            return;
        }

        if (m_updateDownloadPort.hasResumableDownload(artifact))
        {
            showPausedDownload(
                m_updateDownloadPort.resumableBytes(artifact),
                result.artifact.sizeBytes
                );
            return;
        }

        const bool skipped =
            m_skippedVersion
            == result.latestVersion.toString();
        QString details =
            resultDetails(result);
        if (skipped)
        {
            details +=
                QStringLiteral("\n\n")
                + tr("Automatic prompts are disabled for this version.");
        }

        setStatus(
            QStringLiteral("●"),
            QStringLiteral("#e9a23b"),
            tr("Update Available"),
            details
            );
        configureActions(
            false,
            false,
            PrimaryAction::Download,
            tr("Download Update"),
            true,
            tr("Not Now")
            );
        configureSecondaryAction(
            skipped
                ? SecondaryAction::UnskipVersion
                : SecondaryAction::SkipVersion,
            skipped
                ? tr("Notify Me About This Version")
                : tr("Skip This Version")
            );
        return;
    }

    setStatus(
        QStringLiteral("●"),
        QStringLiteral("#35a853"),
        tr("You're Up to Date"),
        resultDetails(result)
        );
    configureActions(
        true,
        true,
        PrimaryAction::None,
        QString(),
        false,
        tr("Close")
        );
    configureSecondaryAction(
        SecondaryAction::None,
        QString()
        );
}

void UpdateDialog::showReadyToInstall()
{
    m_progressBar->setVisible(true);
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(100);
    clearProgressText();

    QString details =
        tr("The update was downloaded and verified.");

    if (!m_startupComplete)
    {
        details +=
            QStringLiteral("\n")
            + tr("Installation will be available after ClassMngr finishes starting.");
    }

    const bool reveal = m_packageActionPort.primaryAction()
        == ClassMngr::Next::Application::UpdatePackageActionKind::RevealInFolder;
    setStatus(
        QStringLiteral("✓"),
        QStringLiteral("#35a853"),
        reveal ? tr("Download Complete") : tr("Ready to Install"),
        details
        );
    configureActions(
        false,
        false,
        reveal ? PrimaryAction::Reveal : PrimaryAction::Install,
        reveal ? tr("Open Download Folder") : tr("Install and Close"),
        m_startupComplete,
        reveal ? tr("Close") : tr("Not Now")
        );

    configureSecondaryAction(
        SecondaryAction::None,
        QString()
        );
}

void UpdateDialog::showPausedDownload(
    qint64 bytesReceived,
    qint64 bytesTotal
    )
{
    m_progressBar->setVisible(true);
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(
        bytesTotal > 0
            ? static_cast<int>(
                (bytesReceived * 100) / bytesTotal
                )
            : 0
        );
    setProgressText(bytesReceived, bytesTotal);

    setStatus(
        QStringLiteral("Ⅱ"),
        QStringLiteral("#e9a23b"),
        tr("Download Paused"),
        tr("The download has been paused and can be resumed.")
        );
    configureActions(
        false,
        false,
        PrimaryAction::Resume,
        tr("Resume Download"),
        true,
        tr("Close")
        );
    configureSecondaryAction(
        SecondaryAction::DiscardDownload,
        tr("Discard Download")
        );
}

void UpdateDialog::showFailure(
    const QString& message
    )
{
    m_progressBar->setVisible(false);
    clearProgressText();

    if (m_hasResult)
    {
        showResult(m_result);
        m_statusIndicator->setText(
            QStringLiteral("!")
            );
        m_statusIndicator->setStyleSheet(
            QStringLiteral("color: #d9534f;")
            );
        m_detailsLabel->setText(
            m_detailsLabel->text()
            + QStringLiteral("\n\n")
            + tr("The latest refresh failed: %1")
                .arg(message)
            );
        m_checkButton->setVisible(true);
        m_checkButton->setEnabled(true);
        resizeToFitActionLayout();
        return;
    }

    m_notesLabel->clear();
    m_notesLabel->setVisible(false);
    setStatus(
        QStringLiteral("!"),
        QStringLiteral("#d9534f"),
        tr("Update Check Failed"),
        message
        );
    configureActions(
        true,
        true,
        PrimaryAction::None,
        QString(),
        false,
        tr("Close")
        );
    m_checkButton->setText(
        tr("Try Again")
        );
    configureSecondaryAction(
        SecondaryAction::None,
        QString()
        );
}

void UpdateDialog::showOperationFailure(
    const QString& message
    )
{
    m_progressBar->setVisible(false);
    clearProgressText();

    if (
        m_hasResult
        && m_updateDownloadPort.hasResumableDownload(
            ClassMngr::Next::UiShared::Details::applicationArtifact(m_result)
            )
        )
    {
        showPausedDownload(
            m_updateDownloadPort.resumableBytes(
                ClassMngr::Next::UiShared::Details::applicationArtifact(m_result)
                ),
            m_result.artifact.sizeBytes
            );
        m_statusIndicator->setText(
            QStringLiteral("!")
            );
        m_statusIndicator->setStyleSheet(
            QStringLiteral("color: #d9534f;")
            );
        m_detailsLabel->setText(
            m_detailsLabel->text()
            + QStringLiteral("\n\n")
            + message
            );
        return;
    }

    if (m_hasResult)
    {
        showResult(m_result);
    }

    m_statusIndicator->setText(
        QStringLiteral("!")
        );
    m_statusIndicator->setStyleSheet(
        QStringLiteral("color: #d9534f;")
        );
    m_detailsLabel->setText(
        m_detailsLabel->text()
        + QStringLiteral("\n\n")
        + message
        );
}

void UpdateDialog::setStatus(
    const QString& indicator,
    const QString& indicatorColor,
    const QString& title,
    const QString& details
    )
{
    m_statusIndicator->setText(indicator);
    m_statusIndicator->setStyleSheet(
        QStringLiteral("color: %1;")
            .arg(indicatorColor)
        );
    m_titleLabel->setText(title);
    m_detailsLabel->setText(details);
}

void UpdateDialog::setProgressText(
    qint64 bytesReceived,
    qint64 bytesTotal
    )
{
    if (bytesTotal <= 0)
    {
        clearProgressText();
        return;
    }

    m_progressLabel->setText(
        tr("%1 of %2")
            .arg(
                QLocale::system().formattedDataSize(bytesReceived),
                QLocale::system().formattedDataSize(bytesTotal)
                )
        );
    m_progressLabel->setVisible(true);
}

void UpdateDialog::clearProgressText()
{
    m_progressLabel->clear();
    m_progressLabel->setVisible(false);
}

void UpdateDialog::configureActions(
    bool checkVisible,
    bool checkEnabled,
    PrimaryAction primaryAction,
    const QString& primaryText,
    bool primaryEnabled,
    const QString& closeText
    )
{
    m_checkButton->setText(
        tr("Check Again")
        );
    m_checkButton->setVisible(checkVisible);
    m_checkButton->setEnabled(checkEnabled);

    m_primaryAction =
        primaryAction;
    m_primaryButton->setText(primaryText);
    m_primaryButton->setVisible(
        primaryAction != PrimaryAction::None
        );
    m_primaryButton->setEnabled(primaryEnabled);

    m_closeButton->setText(closeText);
    m_closeButton->setEnabled(true);
}

void UpdateDialog::configureSecondaryAction(
    SecondaryAction action,
    const QString& text,
    bool enabled
    )
{
    m_secondaryAction =
        action;
    m_secondaryButton->setText(text);
    m_secondaryButton->setVisible(
        action != SecondaryAction::None
        );
    m_secondaryButton->setEnabled(enabled);
    resizeToFitActionLayout();
}

void UpdateDialog::resizeToFitActionLayout()
{
    QVBoxLayout* layout = contentLayout();
    if (!layout)
    {
        return;
    }

    layout->invalidate();
    layout->activate();
    const int requiredWidth = qMax(
        UpdateDialogBaseMinimumWidth,
        layout->minimumSize().width()
        );
    setMinimumWidth(requiredWidth);
    if (width() < requiredWidth)
    {
        resize(requiredWidth, height());
    }
}

QString UpdateDialog::resultDetails(
    const UpdateCheckResult& result
    ) const
{
    QString releaseInfo;
    if (result.releaseDate.isValid())
    {
        releaseInfo = tr(" (Released: %1)")
            .arg(
                QLocale::system().toString(
                    result.releaseDate,
                    QLocale::ShortFormat
                    )
                );
    }

    if (result.updateAvailable)
    {
        return tr("ClassMngr %1 is available%2.")
            .arg(
                result.latestVersion.toString(),
                releaseInfo
                )
            + QStringLiteral("\n")
            + tr("Installed Version: %1")
                .arg(result.currentVersion.toString());
    }

    return tr("Latest Version: %1%2")
        .arg(
            result.latestVersion.toString(),
            releaseInfo.isEmpty()
                ? QString()
                : releaseInfo
            );
}

void UpdateDialog::installOrRevealUpdate()
{
    if (m_downloadedFilePath.isEmpty() || !m_startupComplete)
    {
        return;
    }

    if (m_packageActionPort.primaryAction()
        == ClassMngr::Next::Application::UpdatePackageActionKind::RevealInFolder)
    {
        const auto result = m_packageActionPort.revealInFolder(
            m_downloadedFilePath.toStdString());
        if (!result.succeeded)
        {
            showOperationFailure(QString::fromStdString(result.message));
            return;
        }

        DialogServices::showInformation(
            this,
            tr("Linux Update Downloaded"),
            tr("Extract the downloaded archive and replace your existing ClassMngr application directory when convenient.")
            );
        return;
    }

    const PromptChoice response =
        DialogServices::confirm(
            this,
            tr("Install Update"),
            tr("ClassMngr will close after opening the update package. Continue?"),
            tr("Install"),
            tr("Cancel")
            );

    if (response != PromptChoice::Accepted)
    {
        return;
    }

    const auto result = m_packageActionPort.launchInstaller(
        m_downloadedFilePath.toStdString());
    if (!result.succeeded)
    {
        showOperationFailure(QString::fromStdString(result.message));
        return;
    }

    accept();

    QTimer::singleShot(
        250,
        qApp,
        &QCoreApplication::quit
        );
}
