#include "features/sub_prep/services/sub_prep_package_service.h"

#include "core/startup_profiler.h"
#include "core/utils/sidebar_node_naming.h"
#include "domain/models/class_info.h"
#include "domain/models/teacher.h"
#include "next/application/sub_prep_package_request_validation.h"
#include "next/application/sub_prep_selected_class_ids.h"
#include "shared/roster/roster_template_renderer.h"
#include "core/pdf_generation_port.h"
#include "ui/shared/printing/pdf_print_service.h"

#include <QByteArray>
#include <QDesktopServices>
#include <QDir>
#include <QFileInfo>
#include <QHash>
#include <QPageSize>
#include <QRegularExpression>
#include <QSet>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QUrl>
#include <QUuid>

#include <algorithm>
#include <charconv>
#include <exception>
#include <memory>
#include <optional>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

namespace SubPrepPackageService
{
namespace
{
constexpr int MaximumPathComponentLength = 120;

struct PackageClass
{
    RosterTemplateRenderer::RosterClassData rosterData;
    Teacher teacher;
    QString displayName;
    QString folderName;
};

struct GeneratedPackage
{
    bool success = false;
    QString message;
    QStringList relativeDocumentPaths;
};

struct PdfTextFinalizationPolicy final
{
    bool finalizeSubPrepText = false;
    bool finalizeRosterText = false;
};

struct TextProjectionCounts
{
    qint64 sourceUtf8Bytes = 0;
    qint64 destinationQStringUnits = 0;
};

RosterTemplateRenderer::Result saveRosterPdf(
    PdfGenerationPort& pdfGeneration,
    const RosterTemplateRenderer::Fonts& outputFonts,
    const QList<RosterTemplateRenderer::RosterClassData>& classes,
    const QString& documentPath,
    const RosterTemplateRenderer::TemplateId templateId,
    const QStringList& selectedExtraColumns = {},
    const QPageLayout::Orientation perClassOrientation =
        QPageLayout::Portrait,
    const bool finalizeText = false
    )
{
    if (documentPath.trimmed().isEmpty())
    {
        return {
            DocumentOutputStatus::Failed,
            QObject::tr("No roster print file path was provided.")
        };
    }

    QString errorMessage;
    const QList<RosterTemplateRenderer::RosterCellValue> values =
        RosterTemplateRenderer::buildTemplateCellValues(
            templateId,
            classes,
            selectedExtraColumns,
            perClassOrientation,
            &errorMessage
            );
    if (!errorMessage.isEmpty())
    {
        return {DocumentOutputStatus::Failed, errorMessage};
    }
    if (RosterTemplateRenderer::daysWithValues(templateId, values).isEmpty())
    {
        return {
            DocumentOutputStatus::Failed,
            QObject::tr("No selected classes match the roster print layout.")
        };
    }

    const auto orientation =
        templateId == RosterTemplateRenderer::TemplateId::PerClassWithExtraInfo
            ? perClassOrientation
            : RosterTemplateRenderer::templateOrientation(templateId);
    if (finalizeText)
    {
        return RosterTemplateRenderer::saveCellValuesPdfForNextSubPrep(
            pdfGeneration,
            documentPath, templateId, orientation, values, outputFonts);
    }
    return RosterTemplateRenderer::saveCellValuesPdf(
        pdfGeneration,
        documentPath, templateId, orientation, values, outputFonts);
}

class TypedSourceReleaseGuard
{
public:
    ~TypedSourceReleaseGuard()
    {
        if (m_active)
        {
            StartupProfiler::recordSubPrepOutputTypedSourceReleased();
        }
    }

    void activate() noexcept
    {
        m_active = true;
    }

private:
    bool m_active = false;
};

class PackageClassesReleaseGuard
{
public:
    ~PackageClassesReleaseGuard()
    {
        if (m_active)
        {
            StartupProfiler::recordSubPrepOutputPackageClassesReleased();
        }
    }

    void activate() noexcept
    {
        m_active = true;
    }

private:
    bool m_active = false;
};

Result failed(
    const QString& message
    )
{
    return {
        Status::Failed,
        message.trimmed().isEmpty()
            ? QObject::tr("Sub Prep package generation failed.")
            : message
    };
}

QString preflightFailureMessage(
    const ClassMngr::Next::Application::
        SubPrepGenerationPlanFailureReason reason
    )
{
    using Reason = ClassMngr::Next::Application::
        SubPrepGenerationPlanFailureReason;

    switch (reason)
    {
    case Reason::NoOutputAction:
        return QObject::tr("Choose a folder or paper-copy action.");
    case Reason::NoValidSelectedDate:
        return QObject::tr("Select at least one day to include.");
    case Reason::NoSelectedClassIds:
        return QObject::tr("No classes meet on the selected days.");
    case Reason::MissingTargetRoot:
        return QObject::tr("Choose a target folder.");
    case Reason::MissingUserName:
        return QObject::tr("Enter your name for the Sub Prep folder.");
    case Reason::InvalidSelectedScheduleWeekday:
        return QObject::tr("A selected schedule weekday is invalid.");
    case Reason::InvalidScheduleMode:
        return QObject::tr("The Sub Prep schedule mode is invalid.");
    case Reason::None:
        return {};
    }

    return {};
}

QList<QDate> normalizedDates(
    const QList<QDate>& dates
    )
{
    QList<QDate> result;

    for (const QDate& date : dates)
    {
        if (date.isValid() && !result.contains(date))
        {
            result.append(date);
        }
    }

    std::sort(result.begin(), result.end());
    return result;
}

std::optional<ClassMngr::Next::Application::SubPrepWeekday>
weekdayForScheduleLabel(const QString& label)
{
    using ClassMngr::Next::Application::SubPrepWeekday;
    if (label == QStringLiteral("Monday"))
    {
        return SubPrepWeekday::Monday;
    }
    if (label == QStringLiteral("Tuesday"))
    {
        return SubPrepWeekday::Tuesday;
    }
    if (label == QStringLiteral("Wednesday"))
    {
        return SubPrepWeekday::Wednesday;
    }
    if (label == QStringLiteral("Thursday"))
    {
        return SubPrepWeekday::Thursday;
    }
    if (label == QStringLiteral("Friday"))
    {
        return SubPrepWeekday::Friday;
    }
    if (label == QStringLiteral("Saturday"))
    {
        return SubPrepWeekday::Saturday;
    }
    if (label == QStringLiteral("Sunday"))
    {
        return SubPrepWeekday::Sunday;
    }
    return std::nullopt;
}

std::optional<QString> weekdayLabel(
    const ClassMngr::Next::Application::SubPrepWeekday weekday
    )
{
    using ClassMngr::Next::Application::SubPrepWeekday;
    switch (weekday)
    {
    case SubPrepWeekday::Monday:
        return QStringLiteral("Monday");
    case SubPrepWeekday::Tuesday:
        return QStringLiteral("Tuesday");
    case SubPrepWeekday::Wednesday:
        return QStringLiteral("Wednesday");
    case SubPrepWeekday::Thursday:
        return QStringLiteral("Thursday");
    case SubPrepWeekday::Friday:
        return QStringLiteral("Friday");
    case SubPrepWeekday::Saturday:
        return QStringLiteral("Saturday");
    case SubPrepWeekday::Sunday:
        return QStringLiteral("Sunday");
    }
    return std::nullopt;
}

ClassMngr::Next::Application::SubPrepGenerationPlanRequest
generationPlanRequest(const Request& request)
{
    using ClassMngr::Next::Application::
        SubPrepGenerationPlanRequest;
    using ClassMngr::Next::Application::ScheduleViewMode;

    SubPrepGenerationPlanRequest planRequest;
    planRequest.selectedDates.reserve(
        static_cast<std::size_t>(request.selectedDates.size())
        );
    for (const QDate& date : request.selectedDates)
    {
        if (!date.isValid())
        {
            continue;
        }

        const auto domainDate = ClassMngr::Next::Domain::GregorianDate::
            fromComponents(date.year(), date.month(), date.day());
        if (domainDate)
        {
            planRequest.selectedDates.push_back(*domainDate);
        }
    }

    planRequest.selectedClassIds = request.selectedClassIds;
    planRequest.selectedScheduleWeekdays.reserve(
        static_cast<std::size_t>(request.subPrep.schedule.days.size())
        );
    for (const QString& day : request.subPrep.schedule.days)
    {
        planRequest.selectedScheduleWeekdays.push_back(
            weekdayForScheduleLabel(day).value_or(
                static_cast<ClassMngr::Next::Application::SubPrepWeekday>(0)
                )
            );
    }
    planRequest.mode = request.useIntensiveSchedule
        ? ScheduleViewMode::Intensive
        : ScheduleViewMode::Regular;
    planRequest.createFolder = request.createFolder;
    planRequest.printPaperCopies = request.printPaperCopies;
    planRequest.openFolderAfterGeneration = request.openFolderAfterGeneration;
    planRequest.requestedRosterColumns.reserve(
        static_cast<std::size_t>(request.selectedExtraColumns.size())
        );
    for (const QString& column : request.selectedExtraColumns)
    {
        const QByteArray bytes = column.toUtf8();
        planRequest.requestedRosterColumns.emplace_back(
            bytes.constData(),
            static_cast<std::size_t>(bytes.size())
            );
    }

    const QByteArray labelBytes = request.userName.toUtf8();
    planRequest.folderLabel.assign(
        labelBytes.constData(),
        static_cast<std::size_t>(labelBytes.size())
        );
    planRequest.hasNonEmptyFolderLabel = !request.userName.trimmed().isEmpty();
    planRequest.targetRootReady = !request.targetRoot.trimmed().isEmpty();
    planRequest.replaceExisting = request.replaceExisting;
    return planRequest;
}

std::optional<int> legacyId(
    const std::string& value
    )
{
    if (value.empty())
    {
        return std::nullopt;
    }

    int parsed = 0;
    const auto [end, error] = std::from_chars(
        value.data(),
        value.data() + value.size(),
        parsed
        );
    if (error != std::errc{} || end != value.data() + value.size()
        || parsed <= 0 || std::to_string(parsed) != value)
    {
        return std::nullopt;
    }
    return parsed;
}

std::optional<qint64> teacherId(
    const std::string& value
    )
{
    if (value.empty())
    {
        return std::nullopt;
    }

    qint64 parsed = 0;
    const auto [end, error] = std::from_chars(
        value.data(),
        value.data() + value.size(),
        parsed
        );
    if (error != std::errc{} || end != value.data() + value.size()
        || parsed <= 0 || std::to_string(parsed) != value)
    {
        return std::nullopt;
    }
    return parsed;
}

std::optional<QString> decodedText(
    const std::string& value,
    TextProjectionCounts* counts = nullptr
    )
{
    const QByteArray bytes(
        value.data(),
        static_cast<qsizetype>(value.size())
        );
    const QString decoded = QString::fromUtf8(bytes);
    if (decoded.toUtf8() != bytes)
    {
        return std::nullopt;
    }
    if (counts)
    {
        counts->sourceUtf8Bytes += static_cast<qint64>(value.size());
        counts->destinationQStringUnits += decoded.size();
    }
    return decoded;
}

QString uniqueFolderName(
    const QString& preferred,
    QSet<QString>* usedNames
    )
{
    const QString base = safePathComponent(preferred, QStringLiteral("Class"));
    QString candidate = base;
    int suffix = 2;

    while (usedNames && usedNames->contains(candidate.toCaseFolded()))
    {
        candidate = QStringLiteral("%1 (%2)").arg(base).arg(suffix++);
    }

    if (usedNames)
    {
        usedNames->insert(candidate.toCaseFolded());
    }

    return candidate;
}

QList<PackageClass> loadPackageClasses(
    const Request& request,
    const ClassMngr::Next::Application::SubPrepGenerationPlan& plan,
    QString* errorMessage
    )
{
    QList<PackageClass> result;
    if (!request.rosterOutputSourceReadPort)
    {
        if (errorMessage)
        {
            *errorMessage = QObject::tr("No Teacher Profile is open.");
        }
        return result;
    }

    ClassMngr::Next::Application::SubPrepRosterOutputSourceRequest
        sourceRequest;
    sourceRequest.selectedClassIds = plan.selectedClassIds;
    sourceRequest.selectedDays = plan.rosterWeekdays;
    sourceRequest.mode = plan.mode;
    sourceRequest.selectedExtraColumns.reserve(
        plan.requestedRosterColumns.size()
        );
    for (const std::string& column : plan.requestedRosterColumns)
    {
        sourceRequest.selectedExtraColumns.push_back(column);
    }

    ClassMngr::Next::Application::SubPrepRosterOutputSourceQuery query(
        *request.rosterOutputSourceReadPort
        );
    TypedSourceReleaseGuard typedSourceReleaseGuard;
    const auto loadedSource = query.execute(sourceRequest);
    if (!loadedSource)
    {
        if (errorMessage)
        {
            const std::string& message = loadedSource.error().message;
            *errorMessage = message.empty()
                ? QObject::tr("Selected Sub Prep rosters could not be loaded.")
                : QString::fromUtf8(
                    message.data(),
                    static_cast<qsizetype>(message.size())
                    );
        }
        return result;
    }
    typedSourceReleaseGuard.activate();

    const ClassMngr::Next::Application::SubPrepRosterOutputSource& source =
        loadedSource.value();
    TextProjectionCounts textProjectionCounts;
    TextProjectionCounts* const activeTextProjectionCounts =
        StartupProfiler::isActive() ? &textProjectionCounts : nullptr;
    const bool collectProjectionCounts =
        activeTextProjectionCounts != nullptr;
    const auto decodeSourceText = [activeTextProjectionCounts](
        const std::string& value
        )
    {
        return decodedText(value, activeTextProjectionCounts);
    };
    int mappedClassCount = 0;
    int mappedRowCount = 0;
    int mappedCellCount = 0;
    QHash<qint64, Teacher> teachersById;
    teachersById.reserve(static_cast<qsizetype>(source.teachers().size()));
    for (const auto& sourceTeacher : source.teachers())
    {
        const auto parsedTeacherId = teacherId(sourceTeacher.id.value());
        const auto englishName = decodeSourceText(sourceTeacher.englishName);
        const auto koreanName = decodeSourceText(sourceTeacher.koreanName);
        const auto preferredName = decodeSourceText(sourceTeacher.preferredName);
        const auto preferredRomanization = decodeSourceText(
            sourceTeacher.preferredRomanization
            );
        if (!parsedTeacherId || !englishName || !koreanName || !preferredName
            || !preferredRomanization)
        {
            if (errorMessage)
            {
                *errorMessage = QObject::tr(
                    "A selected Sub Prep teacher cannot be mapped to roster output."
                    );
            }
            return {};
        }

        Teacher teacher;
        teacher.teacherEn = *englishName;
        teacher.teacherKr = *koreanName;
        teacher.preferredName = *preferredName;
        teacher.preferredRomanization = *preferredRomanization;
        teachersById.insert(*parsedTeacherId, std::move(teacher));
    }

    for (const auto& sourceClass : source.classes())
    {
        if (sourceClass.meetings.empty())
        {
            continue;
        }

        const auto classId = legacyId(sourceClass.id.value());
        const auto classroomName = decodeSourceText(sourceClass.classroomName);
        const auto grade = decodeSourceText(sourceClass.grade);
        const auto level = decodeSourceText(sourceClass.level);
        const auto classTeacherEnglishName = decodeSourceText(
            sourceClass.classTeacherEnglishName
            );
        const auto classTeacherKoreanName = decodeSourceText(
            sourceClass.classTeacherKoreanName
            );
        const auto room = decodeSourceText(sourceClass.room);
        const auto wifiName = decodeSourceText(sourceClass.wifiName);
        const auto wifiPassword = decodeSourceText(sourceClass.wifiPassword);
        const auto zoomId = decodeSourceText(sourceClass.zoomId);
        const auto zoomPassword = decodeSourceText(sourceClass.zoomPassword);
        if (!classId || !classroomName || !grade || !level
            || !classTeacherEnglishName || !classTeacherKoreanName || !room
            || !wifiName || !wifiPassword || !zoomId || !zoomPassword)
        {
            if (errorMessage)
            {
                *errorMessage = QObject::tr(
                    "A selected Sub Prep class cannot be mapped to roster output."
                    );
            }
            return {};
        }

        PackageClass packageClass;
        packageClass.rosterData.classroom.id = *classId;
        packageClass.rosterData.classroom.name = *classroomName;

        auto& info = packageClass.rosterData.classInfo;
        info.classGrade = *grade;
        info.classLevel = *level;
        info.teacherEn = *classTeacherEnglishName;
        info.teacherKr = *classTeacherKoreanName;
        info.roomNumber = *room;
        info.wifiName = *wifiName;
        info.wifiPassword = *wifiPassword;
        info.zoomId = *zoomId;
        info.zoomPassword = *zoomPassword;

        if (sourceClass.teacherId.has_value())
        {
            const auto parsedTeacherId =
                teacherId(sourceClass.teacherId->value());
            if (!parsedTeacherId
                || !teachersById.contains(*parsedTeacherId))
            {
                if (errorMessage)
                {
                    *errorMessage = QObject::tr(
                        "A selected Sub Prep class references an unavailable teacher."
                        );
                }
                return {};
            }
            packageClass.teacher = teachersById.value(*parsedTeacherId);
        }
        else
        {
            packageClass.teacher.id = -1;
        }

        ClassInfo displayInfo;
        displayInfo.classGrade = *grade;
        displayInfo.classLevel = *level;
        for (const auto& sourceMeeting : sourceClass.meetings)
        {
            const auto day = weekdayLabel(sourceMeeting.weekday);
            const auto startTime = decodeSourceText(sourceMeeting.startTime);
            const auto endTime = decodeSourceText(sourceMeeting.endTime);
            if (!day || !startTime || !endTime)
            {
                if (errorMessage)
                {
                    *errorMessage = QObject::tr(
                        "A selected Sub Prep meeting cannot be mapped to roster output."
                        );
                }
                return {};
            }
            info.regularSchedule.append({*day, *startTime, *endTime});
            displayInfo.classTimes.append({*day, *startTime, *endTime});
        }
        packageClass.displayName = SidebarNodeNaming::formatClassDisplayName(
            displayInfo,
            packageClass.teacher
            );

        auto& roster = packageClass.rosterData.roster;
        for (const std::string& sourceColumn : sourceClass.rosterColumns)
        {
            const auto column = decodeSourceText(sourceColumn);
            if (!column)
            {
                if (errorMessage)
                {
                    *errorMessage = QObject::tr(
                        "A selected roster column cannot be mapped to renderer data."
                        );
                }
                return {};
            }
            roster.columns.append(*column);
        }

        roster.rows.reserve(
            static_cast<qsizetype>(sourceClass.rosterRows.size())
            );
        for (const auto& sourceRow : sourceClass.rosterRows)
        {
            QStringList row;
            row.reserve(static_cast<qsizetype>(sourceRow.size()));
            for (const std::string& sourceCell : sourceRow)
            {
                const auto cell = decodeSourceText(sourceCell);
                if (!cell)
                {
                    if (errorMessage)
                    {
                        *errorMessage = QObject::tr(
                            "A selected roster cell cannot be mapped to renderer data."
                            );
                    }
                    return {};
                }
                row.append(*cell);
                if (collectProjectionCounts)
                {
                    ++mappedCellCount;
                }
            }
            roster.rows.append(std::move(row));
            if (collectProjectionCounts)
            {
                ++mappedRowCount;
            }
        }

        result.append(std::move(packageClass));
        if (collectProjectionCounts)
        {
            ++mappedClassCount;
        }
    }

    std::sort(
        result.begin(),
        result.end(),
        [](const PackageClass& left, const PackageClass& right)
        {
            const int comparison =
                QString::localeAwareCompare(
                    left.displayName,
                    right.displayName
                    );

            return comparison != 0
                ? comparison < 0
                : left.rosterData.classroom.id
                    < right.rosterData.classroom.id;
        }
        );

    QSet<QString> usedNames;
    for (PackageClass& packageClass : result)
    {
        packageClass.folderName =
            uniqueFolderName(
                packageClass.displayName,
                &usedNames
                );
        packageClass.teacher = {};
    }

    if (result.isEmpty() && errorMessage)
    {
        *errorMessage =
            QObject::tr("No classes meet on the selected days.");
    }

    if (!result.isEmpty())
    {
        StartupProfiler::recordSubPrepOutputPackageMapped(
            mappedClassCount,
            mappedRowCount,
            mappedCellCount,
            textProjectionCounts.sourceUtf8Bytes,
            textProjectionCounts.destinationQStringUnits
            );
    }

    return result;
}

GeneratedPackage generateAt(
    PdfGenerationPort& pdfGeneration,
    const RosterTemplateRenderer::Fonts& outputFonts,
    Request& request,
    const ClassMngr::Next::Application::SubPrepGenerationPlan& plan,
    const QString& packageDirectory,
    const PdfTextFinalizationPolicy& textFinalization
    )
{
    if (!QDir().mkpath(packageDirectory))
    {
        return {
            false,
            QObject::tr("Unable to create the Sub Prep package folder."),
            {}
        };
    }

    const QString subPrepRelative = QStringLiteral("Sub Prep.pdf");
    const QString subPrepPath =
        QDir(packageDirectory).filePath(subPrepRelative);
    const SubPrepPrintService::Result subPrepResult =
        SubPrepPrintService::saveSubPrepPdf(
            pdfGeneration,
            request.subPrep,
            subPrepPath,
            outputFonts.ui,
            textFinalization.finalizeSubPrepText
            );

    if (subPrepResult.status != SubPrepPrintService::Status::Sent)
    {
        return {false, subPrepResult.message, {}};
    }

    // The information-sheet inputs are not needed by roster generation.
    // Release the schedule and class/teacher projection before loading full
    // roster records for the next output stage.
    request.subPrep = {};

    QString classError;
    PackageClassesReleaseGuard packageClassesReleaseGuard;
    QList<PackageClass> classes =
        loadPackageClasses(request, plan, &classError);

    if (classes.isEmpty())
    {
        return {false, classError, {}};
    }
    packageClassesReleaseGuard.activate();

    QStringList documents{subPrepRelative};
    QList<RosterTemplateRenderer::RosterClassData> rosterClasses;
    const bool perClassRoster = request.rosterTemplate
        == RosterTemplateRenderer::TemplateId::PerClassWithExtraInfo;
    QStringList selectedExtraColumns;
    selectedExtraColumns.reserve(
        static_cast<qsizetype>(plan.requestedRosterColumns.size())
        );
    for (const std::string& column : plan.requestedRosterColumns)
    {
        selectedExtraColumns.append(
            QString::fromUtf8(
                column.data(),
                static_cast<qsizetype>(column.size())
                )
            );
    }
    if (!perClassRoster)
    {
        rosterClasses.reserve(classes.size());
    }

    for (PackageClass& packageClass : classes)
    {
        const QString classDirectory =
            QDir(packageDirectory).filePath(packageClass.folderName);

        if (!QDir().mkpath(classDirectory))
        {
            return {
                false,
                QObject::tr("Unable to create the class folder \"%1\".")
                    .arg(packageClass.folderName),
                {}
            };
        }

        if (!perClassRoster)
        {
            rosterClasses.append(std::move(packageClass.rosterData));
        }
    }

    if (perClassRoster)
    {
        for (const PackageClass& packageClass : std::as_const(classes))
        {
            const QString relativePath =
                QDir(packageClass.folderName).filePath(
                    QStringLiteral("Roster.pdf")
                    );
            const auto rosterResult = saveRosterPdf(
                    pdfGeneration,
                    outputFonts,
                    {packageClass.rosterData},
                    QDir(packageDirectory).filePath(relativePath),
                    request.rosterTemplate,
                    selectedExtraColumns,
                request.perClassOrientation,
                textFinalization.finalizeRosterText
                    );

            if (rosterResult.status != DocumentOutputStatus::Sent)
            {
                return {false, rosterResult.message, {}};
            }

            documents.append(relativePath);
        }
    }
    else
    {
        const QString relativePath = QStringLiteral("Rosters - %1.pdf")
            .arg(RosterTemplateRenderer::templateDisplayName(request.rosterTemplate));
        const auto rosterResult = saveRosterPdf(
                pdfGeneration,
                outputFonts,
                rosterClasses,
                QDir(packageDirectory).filePath(relativePath),
                request.rosterTemplate,
                {},
                QPageLayout::Portrait,
                textFinalization.finalizeRosterText
                );

        if (rosterResult.status != DocumentOutputStatus::Sent)
        {
            return {false, rosterResult.message, {}};
        }

        documents.append(relativePath);
    }

    return {true, QString(), documents};
}

QStringList absoluteDocumentPaths(
    const QString& directory,
    const QStringList& relativePaths
    )
{
    QStringList paths;
    paths.reserve(relativePaths.size());

    for (const QString& relativePath : relativePaths)
    {
        paths.append(QDir(directory).filePath(relativePath));
    }

    return paths;
}

bool isDirectChildPath(
    const QString& parent,
    const QString& child
    )
{
    const QString cleanParent =
        QDir::cleanPath(QFileInfo(parent).absoluteFilePath());
    const QString cleanChild =
        QDir::cleanPath(QFileInfo(child).absoluteFilePath());

    return QFileInfo(cleanChild).absolutePath().compare(
               cleanParent,
               Qt::CaseInsensitive
               ) == 0
        && cleanChild.compare(cleanParent, Qt::CaseInsensitive) != 0;
}

QString backupName()
{
    return QStringLiteral(".classmngr-sub-prep-backup-%1")
        .arg(
            QUuid::createUuid().toString(QUuid::WithoutBraces)
            );
}
}

QString defaultTargetRoot()
{
    const QString documentsDirectory = QStandardPaths::writableLocation(
        QStandardPaths::DocumentsLocation
        );
    QString homeDirectory;
    if (documentsDirectory.trimmed().isEmpty())
    {
        homeDirectory = QStandardPaths::writableLocation(
            QStandardPaths::HomeLocation
            );
        if (homeDirectory.trimmed().isEmpty())
        {
            homeDirectory = QDir::homePath();
        }
    }
    return defaultTargetRoot(documentsDirectory, homeDirectory);
}

QString defaultTargetRoot(
    const QString& documentsDirectory,
    const QString& homeDirectory
    )
{
    const QString root = documentsDirectory.trimmed().isEmpty()
        ? QDir(homeDirectory).filePath(QStringLiteral("Documents"))
        : documentsDirectory;
    return QDir(root).filePath(
        QStringLiteral("DYB/Sub_Prep")
        );
}

QString safePathComponent(
    const QString& value,
    const QString& fallback
    )
{
    QString result = value.trimmed();
    result.replace(QChar(0x2022), QStringLiteral(" - "));

    const QString invalid = QStringLiteral("<>\"/\\|?*");
    for (qsizetype index = 0; index < result.size(); ++index)
    {
        const QChar character = result.at(index);

        if (character == QLatin1Char(':'))
        {
            result[index] = QLatin1Char('.');
        }
        else if (invalid.contains(character) || character.unicode() < 32)
        {
            result[index] = QLatin1Char('-');
        }
    }

    result.replace(
        QRegularExpression(QStringLiteral("\\s+")),
        QStringLiteral(" ")
        );
    result.replace(
        QRegularExpression(QStringLiteral("\\s*-+\\s*")),
        QStringLiteral(" - ")
        );
    result = result.trimmed();

    while (result.endsWith(QLatin1Char('.'))
           || result.endsWith(QLatin1Char(' ')))
    {
        result.chop(1);
    }

    if (result.isEmpty())
    {
        result = fallback.trimmed();
    }
    if (result.isEmpty())
    {
        result = QStringLiteral("Sub Prep");
    }

    static const QSet<QString> reservedNames{
        QStringLiteral("CON"), QStringLiteral("PRN"),
        QStringLiteral("AUX"), QStringLiteral("NUL"),
        QStringLiteral("COM1"), QStringLiteral("COM2"),
        QStringLiteral("COM3"), QStringLiteral("COM4"),
        QStringLiteral("COM5"), QStringLiteral("COM6"),
        QStringLiteral("COM7"), QStringLiteral("COM8"),
        QStringLiteral("COM9"), QStringLiteral("LPT1"),
        QStringLiteral("LPT2"), QStringLiteral("LPT3"),
        QStringLiteral("LPT4"), QStringLiteral("LPT5"),
        QStringLiteral("LPT6"), QStringLiteral("LPT7"),
        QStringLiteral("LPT8"), QStringLiteral("LPT9")
    };

    if (reservedNames.contains(result.toUpper()))
    {
        result.prepend(QLatin1Char('_'));
    }

    if (result.size() > MaximumPathComponentLength)
    {
        result = result.left(MaximumPathComponentLength).trimmed();
        while (result.endsWith(QLatin1Char('.')))
        {
            result.chop(1);
        }
    }

    return result;
}

QString datedFolderName(
    const QString& userName,
    const QList<QDate>& selectedDates
    )
{
    const QList<QDate> dates = normalizedDates(selectedDates);

    if (dates.isEmpty())
    {
        return {};
    }

    const QDate first = dates.first();
    const QDate last = dates.last();
    QString datePart;

    if (first == last)
    {
        datePart = first.toString(QStringLiteral("dd MMM yyyy"));
    }
    else if (first.year() != last.year())
    {
        datePart = QStringLiteral("%1 - %2")
            .arg(
                first.toString(QStringLiteral("dd MMM yyyy")),
                last.toString(QStringLiteral("dd MMM yyyy"))
                );
    }
    else if (first.month() != last.month())
    {
        datePart = QStringLiteral("%1 - %2")
            .arg(
                first.toString(QStringLiteral("dd MMM")),
                last.toString(QStringLiteral("dd MMM yyyy"))
                );
    }
    else
    {
        datePart = QStringLiteral("%1 - %2")
            .arg(
                first.toString(QStringLiteral("dd")),
                last.toString(QStringLiteral("dd MMM yyyy"))
                );
    }

    return QStringLiteral("%1 (%2)")
        .arg(
            safePathComponent(userName, QStringLiteral("Sub Prep")),
            datePart
            );
}

QList<int> classIdsForDays(
    const ScheduleViewModel& schedule,
    const QStringList& selectedDays
    )
{
    using namespace ClassMngr::Next::Application;

    const auto toUtf16CodeUnits = [](const QString& value)
    {
        std::u16string codeUnits;
        codeUnits.reserve(static_cast<std::size_t>(value.size()));
        for (qsizetype index = 0; index < value.size(); ++index)
        {
            codeUnits.push_back(
                static_cast<char16_t>(value.at(index).unicode())
                );
        }
        return codeUnits;
    };
    const auto applicationEntryKind = [](const ScheduleEntryKind kind)
    {
        switch (kind)
        {
        case ScheduleEntryKind::RegularClass:
            return SubPrepSelectedClassScheduleEntryKind::RegularClass;
        case ScheduleEntryKind::TestingClass:
            return SubPrepSelectedClassScheduleEntryKind::TestingClass;
        }

        return SubPrepSelectedClassScheduleEntryKind::RegularClass;
    };

    std::vector<std::u16string> selectedDayCodeUnits;
    selectedDayCodeUnits.reserve(
        static_cast<std::size_t>(selectedDays.size())
        );
    for (const QString& selectedDay : selectedDays)
    {
        selectedDayCodeUnits.push_back(toUtf16CodeUnits(selectedDay));
    }

    std::vector<SubPrepSelectedClassScheduleRow> scheduleRows;
    scheduleRows.reserve(static_cast<std::size_t>(schedule.rows.size()));

    for (const ScheduleRowView& row : schedule.rows)
    {
        SubPrepSelectedClassScheduleRow applicationRow;
        applicationRow.cells.reserve(
            static_cast<std::size_t>(row.cells.size())
            );
        for (const ScheduleCellView& cell : row.cells)
        {
            SubPrepSelectedClassScheduleCell applicationCell;
            applicationCell.day = toUtf16CodeUnits(cell.day);
            applicationCell.entries.reserve(
                static_cast<std::size_t>(cell.entries.size())
                );
            for (const ScheduleEntry& entry : cell.entries)
            {
                const auto classId =
                    ClassMngr::Next::Domain::ClassId::fromString(
                        std::to_string(entry.classId)
                        );
                if (!classId)
                {
                    continue;
                }

                applicationCell.entries.push_back(
                    {
                        .classId = *classId,
                        .kind = applicationEntryKind(entry.kind)
                    }
                    );
            }
            applicationRow.cells.push_back(std::move(applicationCell));
        }
        scheduleRows.push_back(std::move(applicationRow));
    }

    const std::vector<ClassMngr::Next::Domain::ClassId> projectedIds =
        projectSubPrepSelectedClassIds(
            selectedDayCodeUnits,
            scheduleRows
            );
    QList<int> ids;
    ids.reserve(static_cast<qsizetype>(projectedIds.size()));
    for (const ClassMngr::Next::Domain::ClassId& id : projectedIds)
    {
        const std::optional<int> legacyClassId = legacyId(id.value());
        if (legacyClassId)
        {
            ids.append(*legacyClassId);
        }
    }
    return ids;
}

static Result generateWithPlan(
    PdfGenerationPort& pdfGeneration,
    Request request,
    const ClassMngr::Next::Application::SubPrepGenerationPlan& plan,
    const RosterTemplateRenderer::Fonts& outputFonts,
    const PdfTextFinalizationPolicy& textFinalization,
    const bool useNextPorts
    );

Result generate(
    PdfGenerationPort& pdfGeneration,
    Request request,
    RosterTemplateRenderer::Fonts outputFonts
    )
{
    const auto planned = ClassMngr::Next::Application::
        planSubPrepGeneration(generationPlanRequest(request));
    if (!planned.isValid() || !planned.plan)
    {
        return failed(preflightFailureMessage(planned.reason));
    }

    return generateWithPlan(
        pdfGeneration, std::move(request), *planned.plan, outputFonts,
        PdfTextFinalizationPolicy{
            .finalizeSubPrepText = true,
            .finalizeRosterText = false
        },
        false);
}

Result generateForNext(
    PdfGenerationPort& pdfGeneration,
    Request request,
    RosterTemplateRenderer::Fonts outputFonts
    )
{
    const auto planned = ClassMngr::Next::Application::
        planSubPrepGeneration(generationPlanRequest(request));
    if (!planned.isValid() || !planned.plan)
    {
        return failed(preflightFailureMessage(planned.reason));
    }

    if (planned.plan->output.printPaperCopies
        && !request.printLocalDocuments)
    {
        return failed(
            QObject::tr("The Sub Prep print operation is unavailable.")
            );
    }
    if (planned.plan->output.folder
        && planned.plan->output.folder->openAfterGeneration
        && !request.folderOpener)
    {
        return failed(
            QObject::tr("The Sub Prep folder opener is unavailable.")
            );
    }

    return generateWithPlan(
        pdfGeneration, std::move(request), *planned.plan, outputFonts,
        PdfTextFinalizationPolicy{
            .finalizeSubPrepText = true,
            .finalizeRosterText = true
        },
        true);
}

static Result generateWithPlan(
    PdfGenerationPort& pdfGeneration,
    Request request,
    const ClassMngr::Next::Application::SubPrepGenerationPlan& plan,
    const RosterTemplateRenderer::Fonts& outputFonts,
    const PdfTextFinalizationPolicy& textFinalization,
    const bool useNextPorts
    )
{
    const bool createFolder = plan.output.createFolder;
    const bool printPaperCopies = plan.output.printPaperCopies;
    const auto* folderPlan = plan.output.folder
        ? &*plan.output.folder
        : nullptr;

    if (createFolder
        && (!folderPlan || !folderPlan->targetRootReady
            || request.targetRoot.trimmed().isEmpty()))
    {
        return failed(QObject::tr("Choose a target folder."));
    }

    QString packageDirectory;
    QStringList documentPaths;
    std::unique_ptr<QTemporaryDir> printOnlyDirectory;
    bool folderCreated = false;

    if (createFolder)
    {
        if (!QDir().mkpath(request.targetRoot))
        {
            return failed(QObject::tr("Unable to create the target folder."));
        }

        QList<QDate> plannedDates;
        plannedDates.reserve(
            static_cast<qsizetype>(plan.normalizedDates.size())
            );
        for (const auto& date : plan.normalizedDates)
        {
            plannedDates.append(
                QDate(date.year(), date.month(), date.day())
                );
        }
        const QString finalName =
            datedFolderName(
                QString::fromUtf8(
                    folderPlan->folderLabel.data(),
                    static_cast<qsizetype>(folderPlan->folderLabel.size())
                    ),
                plannedDates
                );
        const QString finalPath =
            QDir(request.targetRoot).filePath(finalName);

        if (!isDirectChildPath(request.targetRoot, finalPath))
        {
            return failed(QObject::tr("The generated folder path is not safe."));
        }
        if (QFileInfo::exists(finalPath) && !folderPlan->replaceExisting)
        {
            return failed(
                QObject::tr("The Sub Prep folder already exists.")
                );
        }

        QTemporaryDir stagingDirectory(
            QDir(request.targetRoot).filePath(
                QStringLiteral(".classmngr-sub-prep-XXXXXX")
                )
            );
        if (!stagingDirectory.isValid())
        {
            return failed(QObject::tr("Unable to create a staging folder."));
        }

        const GeneratedPackage generated =
            generateAt(
                pdfGeneration, outputFonts, request, plan,
                stagingDirectory.path(), textFinalization);
        if (!generated.success)
        {
            return failed(generated.message);
        }

        QString backupPath;
        if (QFileInfo::exists(finalPath))
        {
            backupPath =
                QDir(request.targetRoot).filePath(backupName());

            if (!QDir().rename(finalPath, backupPath))
            {
                return failed(
                    QObject::tr("Unable to preserve the existing Sub Prep folder.")
                    );
            }
        }

        stagingDirectory.setAutoRemove(false);
        if (!QDir().rename(stagingDirectory.path(), finalPath))
        {
            stagingDirectory.setAutoRemove(true);

            if (!backupPath.isEmpty())
            {
                if (!QDir().rename(backupPath, finalPath))
                {
                    return failed(
                        QObject::tr(
                            "Unable to commit the Sub Prep package. "
                            "The previous folder remains at:\n%1"
                            )
                            .arg(backupPath)
                        );
                }
            }

            return failed(QObject::tr("Unable to commit the Sub Prep package."));
        }

        if (!backupPath.isEmpty())
        {
            QDir(backupPath).removeRecursively();
        }

        packageDirectory = finalPath;
        documentPaths =
            absoluteDocumentPaths(
                packageDirectory,
                generated.relativeDocumentPaths
                );
        folderCreated = true;
    }
    else
    {
        printOnlyDirectory = std::make_unique<QTemporaryDir>();

        if (!printOnlyDirectory->isValid())
        {
            return failed(QObject::tr("Unable to create a temporary print folder."));
        }

        const GeneratedPackage generated =
            generateAt(
                pdfGeneration, outputFonts, request, plan,
                printOnlyDirectory->path(), textFinalization);
        if (!generated.success)
        {
            return failed(generated.message);
        }

        packageDirectory = printOnlyDirectory->path();
        documentPaths =
            absoluteDocumentPaths(
                packageDirectory,
                generated.relativeDocumentPaths
                );
    }

    bool printCanceled = false;
    QString printFailure;
    QString completionMessage =
        folderCreated
            ? QObject::tr("Sub Prep package created.")
            : QString();

    if (printPaperCopies)
    {
        if (useNextPorts)
        {
            try
            {
                if (!request.printLocalDocuments)
                {
                    printFailure = QObject::tr(
                        "The Sub Prep print operation is unavailable."
                        );
                }
                else
                {
                    const PrintResult printResult = request.printLocalDocuments(
                        request.parent,
                        documentPaths
                        );
                    if (printResult.status
                        == PrintStatus::Failed)
                    {
                        printFailure = printResult.message.trimmed().isEmpty()
                            ? QObject::tr("The Sub Prep print operation failed.")
                            : printResult.message;
                    }
                    else
                    {
                        printCanceled = printResult.status
                            == PrintStatus::Canceled;
                    }
                }
            }
            catch (const std::exception&)
            {
                printFailure = QObject::tr(
                    "The Sub Prep print operation failed."
                    );
            }
            catch (...)
            {
                printFailure = QObject::tr(
                    "The Sub Prep print operation failed."
                    );
            }
        }
        else
        {
            const PdfPrintService::Result printResult =
                PdfPrintService::printPdfDocuments(
                    {
                        request.parent,
                        documentPaths,
                        QObject::tr("Print Sub Prep Package"),
                        QPageLayout::Portrait,
                        QPageSize::A4,
                        true
                    }
                    );

            if (printResult.status == PdfPrintService::Status::Failed)
            {
                printFailure = printResult.message;
            }
            else
            {
                printCanceled =
                    printResult.status == PdfPrintService::Status::Canceled;
            }
        }

        if (printFailure.isEmpty() && !printCanceled && !folderCreated)
        {
            completionMessage = QObject::tr("Sub Prep print job sent.");
        }
    }

    bool folderOpenFailed = false;
    if (folderCreated && folderPlan->openAfterGeneration)
    {
        const QUrl packageUrl = QUrl::fromLocalFile(packageDirectory);
        bool opened = false;
        if (useNextPorts)
        {
            try
            {
                opened = request.folderOpener
                    && request.folderOpener(packageUrl);
            }
            catch (const std::exception&)
            {
                opened = false;
            }
            catch (...)
            {
                opened = false;
            }
        }
        else
        {
            opened = request.folderOpener
                ? request.folderOpener(packageUrl)
                : QDesktopServices::openUrl(packageUrl);
        }
        folderOpenFailed = !opened;
        if (folderOpenFailed)
        {
            completionMessage = QObject::tr(
                "Sub Prep package created, but the folder could not be opened."
                );
        }
    }

    if (!printFailure.isEmpty())
    {
        Result result = failed(printFailure);
        result.outputDirectory = folderCreated ? packageDirectory : QString();
        result.documentPaths = documentPaths;
        result.folderCreated = folderCreated;
        return result;
    }

    if (folderOpenFailed)
    {
        Result result = failed(completionMessage);
        result.outputDirectory = packageDirectory;
        result.documentPaths = documentPaths;
        result.folderCreated = folderCreated;
        result.printCanceled = printCanceled;
        return result;
    }

    return {
        folderCreated || !printCanceled
            ? Status::Completed
            : Status::Canceled,
        completionMessage,
        folderCreated ? packageDirectory : QString(),
        documentPaths,
        folderCreated,
        printCanceled
    };
}

Result generate(
    PdfGenerationPort& pdfGeneration,
    Request request,
    const ClassMngr::Next::Application::SubPrepGenerationPlan& plan,
    RosterTemplateRenderer::Fonts outputFonts
    )
{
    return generateWithPlan(
        pdfGeneration, std::move(request), plan, outputFonts,
        PdfTextFinalizationPolicy{
            .finalizeSubPrepText = true,
            .finalizeRosterText = false
        },
        false);
}
}
