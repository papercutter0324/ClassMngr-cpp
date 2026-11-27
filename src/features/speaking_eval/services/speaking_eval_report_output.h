#pragma once

#include <QString>
#include <QStringList>

#include <functional>

namespace SpeakingEvalBatchReportService
{
struct Request;
}

namespace SpeakingEvalReportOutput
{
using CopyFile = std::function<bool(const QString&, const QString&)>;
using RenameFile = std::function<bool(const QString&, const QString&)>;

[[nodiscard]] bool targetFilePaths(
    const SpeakingEvalBatchReportService::Request& request,
    bool saveIndividualPdfFiles,
    QStringList* targetPaths,
    QString* errorMessage
    );

[[nodiscard]] bool commitFiles(
    const QStringList& stagedPaths,
    const QStringList& targetPaths,
    bool overwriteExisting,
    QString* errorMessage
    );

[[nodiscard]] bool commitFiles(
    const QStringList& stagedPaths,
    const QStringList& targetPaths,
    bool overwriteExisting,
    QString* errorMessage,
    RenameFile renameFile
    );

[[nodiscard]] bool commitFiles(
    const QStringList& stagedPaths,
    const QStringList& targetPaths,
    bool overwriteExisting,
    QString* errorMessage,
    CopyFile copyFile,
    RenameFile renameFile
    );
}
