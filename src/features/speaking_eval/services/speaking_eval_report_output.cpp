#include "speaking_eval_report_output.h"

#include "speaking_eval_batch_report_service.h"
#include "speaking_eval_report_output_policy.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QObject>
#include <QSet>

namespace SpeakingEvalReportOutput
{
namespace
{
QStringList restoreBackups(
    const QStringList& backupPaths,
    const QStringList& targetPaths,
    const RenameFile& renameFile
    )
{
    QStringList recoveryPaths;
    for (int index = 0; index < backupPaths.size(); ++index)
    {
        const QString& backupPath = backupPaths.at(index);
        if (!backupPath.isEmpty()
            && !renameFile(backupPath, targetPaths.at(index)))
        {
            recoveryPaths.append(backupPath);
        }
    }
    return recoveryPaths;
}

void setFailureMessage(
    QString* errorMessage,
    const QString& failureMessage,
    const QStringList& recoveryPaths
    )
{
    if (!errorMessage)
    {
        return;
    }

    if (recoveryPaths.isEmpty())
    {
        *errorMessage = failureMessage;
        return;
    }

    *errorMessage = QObject::tr(
        "%1 Backup files are available for recovery at: %2"
        ).arg(failureMessage, recoveryPaths.join(QStringLiteral(", ")));
}
}

bool targetFilePaths(
    const SpeakingEvalBatchReportService::Request& request,
    bool saveIndividualPdfFiles,
    QStringList* targetPaths,
    QString* errorMessage
    )
{
    if (!targetPaths)
    {
        return false;
    }

    if (!request.outputFilePath.trimmed().isEmpty())
    {
        if (request.reports.size() != 1)
        {
            if (errorMessage)
            {
                *errorMessage = QObject::tr(
                    "An exact PDF file can be selected only for one report."
                    );
            }
            return false;
        }

        const QFileInfo targetInfo(request.outputFilePath);
        QDir targetDirectory(targetInfo.absolutePath());
        if (!targetDirectory.exists()
            && !QDir().mkpath(targetDirectory.path()))
        {
            if (errorMessage)
            {
                *errorMessage = QObject::tr(
                    "The selected PDF folder could not be created."
                    );
            }
            return false;
        }

        const QString targetPath = targetInfo.absoluteFilePath();
        if (!request.overwriteExisting && QFileInfo::exists(targetPath))
        {
            if (errorMessage)
            {
                *errorMessage = QObject::tr(
                    "A PDF named \"%1\" already exists."
                    ).arg(targetInfo.fileName());
            }
            return false;
        }

        *targetPaths = {targetPath};
        return true;
    }

    QDir outputDirectory(request.outputDirectory);
    if (!outputDirectory.exists() && !QDir().mkpath(outputDirectory.path()))
    {
        if (errorMessage)
        {
            *errorMessage = QObject::tr(
                "The selected PDF folder could not be created."
                );
        }
        return false;
    }

    targetPaths->clear();
    targetPaths->reserve(request.reports.size());
    QSet<QString> seenPaths;
    for (const auto& report : request.reports)
    {
        const QString path = outputDirectory.filePath(
            SpeakingEvalReportOutputPolicy::studentFileName(
                report.report.englishName,
                report.report.koreanName
                )
            );
        const QString normalizedPathKey =
            QDir::cleanPath(path).toCaseFolded();

        if (seenPaths.contains(normalizedPathKey)
            || (saveIndividualPdfFiles
                && !request.overwriteExisting
                && QFileInfo::exists(path)))
        {
            if (errorMessage)
            {
                *errorMessage = QObject::tr(
                    "A PDF named \"%1\" already exists."
                    ).arg(QFileInfo(path).fileName());
            }
            return false;
        }

        seenPaths.insert(normalizedPathKey);
        targetPaths->append(path);
    }

    return true;
}

bool commitFiles(
    const QStringList& stagedPaths,
    const QStringList& targetPaths,
    bool overwriteExisting,
    QString* errorMessage
    )
{
    return commitFiles(
        stagedPaths,
        targetPaths,
        overwriteExisting,
        errorMessage,
        [](const QString& sourcePath, const QString& targetPath)
        {
            return QFile::copy(sourcePath, targetPath);
        },
        [](const QString& sourcePath, const QString& targetPath)
        {
            return QFile::rename(sourcePath, targetPath);
        }
        );
}

bool commitFiles(
    const QStringList& stagedPaths,
    const QStringList& targetPaths,
    bool overwriteExisting,
    QString* errorMessage,
    RenameFile renameFile
    )
{
    return commitFiles(
        stagedPaths,
        targetPaths,
        overwriteExisting,
        errorMessage,
        [](const QString& sourcePath, const QString& targetPath)
        {
            return QFile::copy(sourcePath, targetPath);
        },
        renameFile
        );
}

bool commitFiles(
    const QStringList& stagedPaths,
    const QStringList& targetPaths,
    bool overwriteExisting,
    QString* errorMessage,
    CopyFile copyFile,
    RenameFile renameFile
    )
{
    if (!copyFile)
    {
        copyFile = [](const QString& sourcePath, const QString& targetPath)
        {
            return QFile::copy(sourcePath, targetPath);
        };
    }
    if (!renameFile)
    {
        renameFile = [](const QString& sourcePath, const QString& targetPath)
        {
            return QFile::rename(sourcePath, targetPath);
        };
    }

    if (stagedPaths.size() != targetPaths.size())
    {
        if (errorMessage)
        {
            *errorMessage = QObject::tr(
                "The staged output files are incomplete."
                );
        }
        return false;
    }

    QStringList backupTargets;
    backupTargets.reserve(targetPaths.size());
    for (const QString& targetPath : targetPaths)
    {
        if (!overwriteExisting || !QFileInfo::exists(targetPath))
        {
            backupTargets.append(QString());
            continue;
        }

        const QString backupPath =
            targetPath + QStringLiteral(".classmngr-backup");
        if (QFileInfo::exists(backupPath)
            || !renameFile(targetPath, backupPath))
        {
            QStringList recoveryPaths = restoreBackups(
                backupTargets,
                targetPaths,
                renameFile
                );
            if (QFileInfo::exists(backupPath)
                && !recoveryPaths.contains(backupPath))
            {
                recoveryPaths.append(backupPath);
            }
            setFailureMessage(
                errorMessage,
                QObject::tr(
                    "An existing output file could not be prepared for replacement."
                    ),
                recoveryPaths
                );
            return false;
        }
        backupTargets.append(backupPath);
    }

    QStringList temporaryTargets;
    for (int index = 0; index < stagedPaths.size(); ++index)
    {
        const QString temporaryTarget =
            targetPaths.at(index) + QStringLiteral(".classmngr-part");
        QFile::remove(temporaryTarget);

        if (!copyFile(stagedPaths.at(index), temporaryTarget))
        {
            for (const QString& createdPath : temporaryTargets)
            {
                QFile::remove(createdPath);
            }
            QFile::remove(temporaryTarget);
            const QStringList recoveryPaths = restoreBackups(
                backupTargets,
                targetPaths,
                renameFile
                );
            setFailureMessage(
                errorMessage,
                QObject::tr(
                    "An output file could not be copied to the selected folder."
                    ),
                recoveryPaths
                );
            return false;
        }

        temporaryTargets.append(temporaryTarget);
    }

    QStringList committedTargets;
    for (int index = 0; index < temporaryTargets.size(); ++index)
    {
        if (!renameFile(temporaryTargets.at(index), targetPaths.at(index)))
        {
            for (const QString& createdPath : temporaryTargets)
            {
                QFile::remove(createdPath);
            }
            for (const QString& committedPath : committedTargets)
            {
                QFile::remove(committedPath);
            }
            const QStringList recoveryPaths = restoreBackups(
                backupTargets,
                targetPaths,
                renameFile
                );
            setFailureMessage(
                errorMessage,
                QObject::tr(
                    "An output file could not be finalized in the selected folder."
                    ),
                recoveryPaths
                );
            return false;
        }

        committedTargets.append(targetPaths.at(index));
    }

    for (const QString& backupPath : backupTargets)
    {
        if (!backupPath.isEmpty())
        {
            QFile::remove(backupPath);
        }
    }

    return true;
}
}
