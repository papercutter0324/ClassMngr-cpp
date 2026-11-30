#pragma once

#include "features/sub_prep/services/sub_prep_print_service.h"
#include "features/schedule/ui/schedule_view_model.h"
#include "shared/roster/roster_template_renderer.h"
#include "next/application/sub_prep_package_request_validation.h"
#include "next/application/sub_prep_roster_output_source_query.h"

#include <QDate>
#include <QList>
#include <QPageLayout>
#include <QString>
#include <QStringList>
#include <QUrl>

#include <functional>
#include <vector>

class QWidget;

namespace SubPrepPackageService
{
using FolderOpener = std::function<bool(const QUrl&)>;

enum class PrintStatus
{
    Sent,
    Canceled,
    Failed
};

struct PrintResult final
{
    PrintStatus status = PrintStatus::Failed;
    QString message;
};

using PrintLocalDocuments = std::function<PrintResult(
    QWidget*, const QStringList& orderedDocumentPaths)>;

enum class Status
{
    Completed,
    Canceled,
    Failed
};

struct Request
{
    QWidget* parent = nullptr;
    ClassMngr::Next::Application::
        SubPrepRosterOutputSourceReadPort* rosterOutputSourceReadPort = nullptr;
    SubPrepPrintService::Request subPrep;
    QList<QDate> selectedDates;
    std::vector<ClassMngr::Next::Domain::ClassId> selectedClassIds;
    bool useIntensiveSchedule = false;
    bool createFolder = true;
    QString targetRoot;
    QString userName;
    bool replaceExisting = false;
    bool printPaperCopies = false;
    bool openFolderAfterGeneration = true;
    FolderOpener folderOpener;
    PrintLocalDocuments printLocalDocuments;
    RosterTemplateRenderer::TemplateId rosterTemplate =
        RosterTemplateRenderer::TemplateId::ByDay;
    QStringList selectedExtraColumns;
    QPageLayout::Orientation perClassOrientation =
        QPageLayout::Portrait;
};

struct Result
{
    Status status = Status::Failed;
    QString message;
    QString outputDirectory;
    QStringList documentPaths;
    bool folderCreated = false;
    bool printCanceled = false;
};

[[nodiscard]] QString defaultTargetRoot();

// Pure path policy for callers that receive user locations through an
// application port. Documents wins when supplied; otherwise Home/Documents
// is used.
[[nodiscard]] QString defaultTargetRoot(
    const QString& documentsDirectory,
    const QString& homeDirectory
    );

[[nodiscard]] QString safePathComponent(
    const QString& value,
    const QString& fallback = QStringLiteral("Sub Prep")
    );

[[nodiscard]] QString datedFolderName(
    const QString& userName,
    const QList<QDate>& selectedDates
    );

[[nodiscard]] QList<int> classIdsForDays(
    const ScheduleViewModel& schedule,
    const QStringList& selectedDays
    );

// Takes ownership of this operation snapshot and releases its Sub Prep
// information-sheet input immediately after that PDF is rendered.
[[nodiscard]] Result generate(Request request);
// Both package-generation routes finalize the Sub Prep text map. Next also
// finalizes roster text maps while preserving rendered pages.
[[nodiscard]] Result generateForNext(Request request);
[[nodiscard]] Result generate(
    Request request,
    const ClassMngr::Next::Application::SubPrepGenerationPlan& plan
    );
// Takes ownership of this operation snapshot and releases its Sub Prep
// information-sheet input immediately after that PDF is rendered.
[[nodiscard]] Result generate(
    PdfGenerationPort& pdfGeneration,
    Request request,
    RosterTemplateRenderer::Fonts outputFonts
    );
// Next owns the source-aware roster text-map finalization path.
[[nodiscard]] Result generateForNext(
    PdfGenerationPort& pdfGeneration,
    Request request,
    RosterTemplateRenderer::Fonts outputFonts
    );
[[nodiscard]] Result generate(
    PdfGenerationPort& pdfGeneration,
    Request request,
    const ClassMngr::Next::Application::SubPrepGenerationPlan& plan,
    RosterTemplateRenderer::Fonts outputFonts
    );
}
