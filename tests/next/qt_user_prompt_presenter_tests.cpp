#include "next/ui/qt_user_prompt_presenter.h"

#include <QApplication>
#include <QWidget>
#include <QFileInfo>
#include <QPointer>
#include <QTemporaryDir>
#include <QTest>
#include <QTimer>
#include <QTranslator>

#include <optional>
#include <thread>

using namespace ClassMngr::Next;
using namespace ClassMngr::Next::Application;
using namespace ClassMngr::Next::Ui;

namespace
{

PromptAutomationId automationId(const char* value)
{
    const auto id = PromptAutomationId::create(value);
    if (!id)
    {
        qFatal("Invalid test prompt automation ID.");
    }
    return *id;
}

PromptActionId actionId(const char* value)
{
    const auto id = PromptActionId::create(value);
    if (!id)
    {
        qFatal("Invalid test prompt action ID.");
    }
    return *id;
}

const PromptActionSnapshot* actionWithText(
    const PromptSnapshot& prompt,
    const std::string& text
    )
{
    for (const PromptActionSnapshot& action : prompt.actions)
    {
        if (action.text == text)
        {
            return &action;
        }
    }
    return nullptr;
}

void closePromptIfCommandFailed(const bool commandSucceeded)
{
    if (commandSucceeded)
    {
        return;
    }
    QPointer<QWidget> modal = QApplication::activeModalWidget();
    if (!modal)
    {
        return;
    }
    QTimer::singleShot(
        500,
        [modal]()
        {
            if (modal)
            {
                modal->close();
            }
        }
        );
}

std::string utf8(const QString& value)
{
    const QByteArray bytes = value.toUtf8();
    return std::string(
        bytes.constData(),
        static_cast<std::size_t>(bytes.size())
        );
}

}

class QtUserPromptPresenterTests final : public QObject
{
    Q_OBJECT

private slots:
    void messageMapsValuesAndSupportsCaptureAndAcknowledge();
    void confirmationMapsTypedResponses_data();
    void confirmationMapsTypedResponses();
    void unsavedChangesMapsTypedChoices_data();
    void unsavedChangesMapsTypedChoices();
    void namedActionsMapStableIdsAndRoles_data();
    void namedActionsMapStableIdsAndRoles();
    void koreanProfileFlowPromptsRenderTemplatesAndLiteralArguments();
    void invalidNamedActionRequestsFailBeforePresentation();
    void automationIdsAreStableValues();
    void presenterReportsWrongThreadAsTechnicalFailure();
};

void QtUserPromptPresenterTests::messageMapsValuesAndSupportsCaptureAndAcknowledge()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());

    QtUserPromptPresenter presenter;
    QtPromptAutomationAdapter automation;
    const PromptAutomationId id = automationId("next.prompt.message");
    const std::string capturePath = directory.filePath("message.png").toStdString();
    std::optional<PromptSnapshot> observed;
    bool captured = false;
    bool acknowledged = false;

    QTimer::singleShot(
        0,
        [&]()
        {
            observed = automation.activePrompt(id);
            captured = automation.capture(id, capturePath);
            acknowledged = automation.acknowledge(id);
            closePromptIfCommandFailed(acknowledged);
        }
        );

    const auto result = presenter.showMessage(MessagePromptRequest{
        .title = "Saved",
        .message = "The report was saved.",
        .details = "Report id: 42",
        .severity = PromptSeverity::Information,
        .acknowledgeText = "Close"
    });

    QVERIFY(result.hasValue());
    QVERIFY(observed);
    QCOMPARE(observed->kind, PromptKind::Message);
    QCOMPARE(observed->id, id);
    QCOMPARE(observed->title, std::string("Saved"));
    QCOMPARE(observed->text, std::string("The report was saved."));
    QCOMPARE(observed->details, std::string("Report id: 42"));
    QCOMPARE(observed->severity, PromptSeverity::Information);
    QVERIFY(observed->visible);
    const auto* closeAction = actionWithText(*observed, "Close");
    QVERIFY(closeAction);
    QVERIFY(closeAction->isDefault);
    QVERIFY(closeAction->isEscape);
    QVERIFY(captured);
    QVERIFY(QFileInfo::exists(QString::fromStdString(capturePath)));
    QVERIFY(acknowledged);
    QVERIFY(!automation.activePrompt(id));
}

void QtUserPromptPresenterTests::confirmationMapsTypedResponses_data()
{
    QTest::addColumn<int>("command");
    QTest::addColumn<int>("expected");
    QTest::addColumn<int>("defaultAction");
    QTest::addColumn<int>("escapeAction");
    QTest::addColumn<int>("buttonRole");

    QTest::newRow("accept")
        << 0 << static_cast<int>(ConfirmationResponse::Accepted)
        << static_cast<int>(ConfirmationAction::Accept)
        << static_cast<int>(ConfirmationAction::Decline)
        << static_cast<int>(PromptActionRole::Accept);
    QTest::newRow("decline-by-escape")
        << 1 << static_cast<int>(ConfirmationResponse::Declined)
        << static_cast<int>(ConfirmationAction::Accept)
        << static_cast<int>(ConfirmationAction::Decline)
        << static_cast<int>(PromptActionRole::Accept);
    QTest::newRow("dismiss")
        << 2 << static_cast<int>(ConfirmationResponse::Dismissed)
        << static_cast<int>(ConfirmationAction::Accept)
        << static_cast<int>(ConfirmationAction::Decline)
        << static_cast<int>(PromptActionRole::Accept);
    QTest::newRow("destructive-role-default-declines")
        << 3 << static_cast<int>(ConfirmationResponse::Declined)
        << static_cast<int>(ConfirmationAction::Decline)
        << static_cast<int>(ConfirmationAction::Decline)
        << static_cast<int>(PromptActionRole::Destructive);
    QTest::newRow("destructive-accept-is-still-accepted")
        << 4 << static_cast<int>(ConfirmationResponse::Accepted)
        << static_cast<int>(ConfirmationAction::Decline)
        << static_cast<int>(ConfirmationAction::Decline)
        << static_cast<int>(PromptActionRole::Destructive);
    QTest::newRow("accept-by-escape")
        << 5 << static_cast<int>(ConfirmationResponse::Accepted)
        << static_cast<int>(ConfirmationAction::Accept)
        << static_cast<int>(ConfirmationAction::Accept)
        << static_cast<int>(PromptActionRole::Accept);
}

void QtUserPromptPresenterTests::confirmationMapsTypedResponses()
{
    QFETCH(int, command);
    QFETCH(int, expected);
    QFETCH(int, defaultAction);
    QFETCH(int, escapeAction);
    QFETCH(int, buttonRole);

    QtUserPromptPresenter presenter;
    QtPromptAutomationAdapter automation;
    const PromptAutomationId id = automationId("next.prompt.confirmation");
    bool inspected = false;
    bool commanded = false;
    QTimer::singleShot(
        0,
        [&]()
        {
            const auto prompt = automation.activePrompt(id);
            const auto* accept = prompt
                ? actionWithText(*prompt, "Delete")
                : nullptr;
            const auto* decline = prompt
                ? actionWithText(*prompt, "Keep")
                : nullptr;
            inspected = prompt
                && prompt->kind == PromptKind::Confirmation
                && prompt->visible
                && accept
                && decline
                && static_cast<int>(accept->role) == buttonRole
                && accept->isDefault
                    == (defaultAction == static_cast<int>(ConfirmationAction::Accept))
                && decline->isDefault
                    == (defaultAction == static_cast<int>(ConfirmationAction::Decline))
                && accept->isEscape
                    == (escapeAction == static_cast<int>(ConfirmationAction::Accept))
                && decline->isEscape
                    == (escapeAction == static_cast<int>(ConfirmationAction::Decline));

            switch (command)
            {
                case 0:
                    commanded = automation.chooseConfirmation(
                        id,
                        ConfirmationAction::Accept
                        );
                    break;
                case 1:
                    commanded = automation.reject(id);
                    break;
                case 2:
                    commanded = automation.dismiss(id);
                    break;
                case 3:
                    commanded = automation.activateDefault(id);
                    break;
                case 4:
                    commanded = automation.chooseConfirmation(
                        id,
                        ConfirmationAction::Accept
                        );
                    break;
                case 5:
                    commanded = automation.reject(id);
                    break;
            }
            closePromptIfCommandFailed(commanded);
        }
        );

    ConfirmationPromptRequest request{
        .title = "Delete report",
        .message = "Delete this report?",
        .severity = PromptSeverity::Warning,
        .acceptText = "Delete",
        .declineText = "Keep"
    };
    if (command == 3 || command == 4)
    {
        request.acceptButtonRole = ConfirmationButtonRole::Destructive;
        request.defaultAction = ConfirmationAction::Decline;
    }
    if (command == 5)
    {
        request.escapeAction = ConfirmationAction::Accept;
    }

    const auto result = presenter.confirm(request);
    QVERIFY(result.hasValue());
    QVERIFY(inspected);
    QVERIFY(commanded);
    QCOMPARE(static_cast<int>(result.value()), expected);
}

void QtUserPromptPresenterTests::unsavedChangesMapsTypedChoices_data()
{
    QTest::addColumn<int>("command");
    QTest::addColumn<int>("expected");
    QTest::addColumn<int>("escapeAction");

    QTest::newRow("save")
        << 0 << static_cast<int>(UnsavedChangesAction::Save)
        << static_cast<int>(UnsavedChangesAction::Cancel);
    QTest::newRow("discard")
        << 1 << static_cast<int>(UnsavedChangesAction::Discard)
        << static_cast<int>(UnsavedChangesAction::Cancel);
    QTest::newRow("cancel-default")
        << 2 << static_cast<int>(UnsavedChangesAction::Cancel)
        << static_cast<int>(UnsavedChangesAction::Cancel);
    QTest::newRow("escape-action-is-explicit")
        << 3 << static_cast<int>(UnsavedChangesAction::Discard)
        << static_cast<int>(UnsavedChangesAction::Discard);
    QTest::newRow("close-is-cancel")
        << 4 << static_cast<int>(UnsavedChangesAction::Cancel)
        << static_cast<int>(UnsavedChangesAction::Cancel);
    QTest::newRow("default-action")
        << 5 << static_cast<int>(UnsavedChangesAction::Save)
        << static_cast<int>(UnsavedChangesAction::Cancel);
}

void QtUserPromptPresenterTests::unsavedChangesMapsTypedChoices()
{
    QFETCH(int, command);
    QFETCH(int, expected);
    QFETCH(int, escapeAction);

    QtUserPromptPresenter presenter;
    QtPromptAutomationAdapter automation;
    const PromptAutomationId id = automationId("next.prompt.unsaved-changes");
    bool inspected = false;
    bool commanded = false;
    QTimer::singleShot(
        0,
        [&]()
        {
            const auto prompt = automation.activePrompt(id);
            const auto* save = prompt ? actionWithText(*prompt, "Save") : nullptr;
            const auto* discard = prompt
                ? actionWithText(*prompt, "Discard Changes")
                : nullptr;
            const auto* cancel = prompt
                ? actionWithText(*prompt, "Cancel")
                : nullptr;
            inspected = prompt
                && prompt->kind == PromptKind::UnsavedChanges
                && prompt->severity == PromptSeverity::Warning
                && save
                && discard
                && cancel
                && discard->role == PromptActionRole::Destructive
                && save->isDefault == (command == 5)
                && cancel->isDefault == (command != 5)
                && (escapeAction == static_cast<int>(UnsavedChangesAction::Save)
                    ? save->isEscape
                    : escapeAction == static_cast<int>(UnsavedChangesAction::Discard)
                        ? discard->isEscape
                        : cancel->isEscape);

            switch (command)
            {
                case 0:
                    commanded = automation.chooseUnsavedChanges(
                        id,
                        UnsavedChangesAction::Save
                        );
                    break;
                case 1:
                    commanded = automation.chooseUnsavedChanges(
                        id,
                        UnsavedChangesAction::Discard
                        );
                    break;
                case 2:
                    commanded = automation.reject(id);
                    break;
                case 3:
                    commanded = automation.reject(id);
                    break;
                case 4:
                    commanded = automation.dismiss(id);
                    break;
                case 5:
                    commanded = automation.activateDefault(id);
                    break;
            }
            closePromptIfCommandFailed(commanded);
        }
        );

    UnsavedChangesPromptRequest request{
        .title = "Unsaved changes",
        .message = "This page has unsaved changes.",
        .question = "Save before leaving?"
    };
    if (command == 3)
    {
        request.escapeAction = UnsavedChangesAction::Discard;
    }
    if (command == 5)
    {
        request.defaultAction = UnsavedChangesAction::Save;
    }

    const auto result = presenter.confirmUnsavedChanges(request);
    QVERIFY(result.hasValue());
    QVERIFY(inspected);
    QVERIFY(commanded);
    QCOMPARE(static_cast<int>(result.value()), expected);
}

void QtUserPromptPresenterTests::namedActionsMapStableIdsAndRoles_data()
{
    QTest::addColumn<int>("command");
    QTest::addColumn<QString>("expected");

    QTest::newRow("named-action") << 0 << QStringLiteral("open");
    QTest::newRow("default-action") << 1 << QStringLiteral("delete");
    QTest::newRow("escape-action") << 2 << QStringLiteral("cancel");
    QTest::newRow("dismissed") << 3 << QString();
}

void QtUserPromptPresenterTests::namedActionsMapStableIdsAndRoles()
{
    QFETCH(int, command);
    QFETCH(QString, expected);

    const PromptActionId apply = actionId("apply");
    const PromptActionId open = actionId("open");
    const PromptActionId remove = actionId("delete");
    const PromptActionId cancel = actionId("cancel");
    const PromptAutomationId id = automationId("next.prompt.named-action");
    QtUserPromptPresenter presenter;
    QtPromptAutomationAdapter automation;
    bool inspected = false;
    bool commanded = false;
    QTimer::singleShot(
        0,
        [&]()
        {
            const auto prompt = automation.activePrompt(id);
            const auto* applyAction = prompt
                ? actionWithText(*prompt, "Apply")
                : nullptr;
            const auto* deleteAction = prompt
                ? actionWithText(*prompt, "Delete")
                : nullptr;
            const auto* openAction = prompt
                ? actionWithText(*prompt, "Open")
                : nullptr;
            const auto* cancelAction = prompt
                ? actionWithText(*prompt, "Cancel")
                : nullptr;
            inspected = prompt
                && prompt->kind == PromptKind::NamedAction
                && prompt->id == id
                && prompt->visible
                && applyAction
                && deleteAction
                && openAction
                && cancelAction
                && !applyAction->enabled
                && deleteAction->role == PromptActionRole::Destructive
                && deleteAction->id == remove
                && openAction->id == open
                && cancelAction->id == cancel
                && deleteAction->isDefault
                && cancelAction->isEscape;

            switch (command)
            {
                case 0:
                    commanded = !automation.chooseAction(id, apply)
                        && automation.chooseAction(id, open);
                    break;
                case 1:
                    commanded = automation.activateDefault(id);
                    break;
                case 2:
                    commanded = automation.reject(id);
                    break;
                case 3:
                    commanded = automation.dismiss(id);
                    break;
            }
            closePromptIfCommandFailed(commanded);
        }
        );

    const auto result = presenter.chooseAction(NamedActionPromptRequest{
        .title = "Choose an action",
        .message = "Choose one action.",
        .informativeText = "Review the available actions.",
        .severity = PromptSeverity::Warning,
        .actions = {
            PromptAction{
                .id = apply,
                .text = "Apply",
                .role = PromptActionRole::Accept,
                .enabled = false
            },
            PromptAction{
                .id = remove,
                .text = "Delete",
                .role = PromptActionRole::Destructive
            },
            PromptAction{
                .id = open,
                .text = "Open",
                .role = PromptActionRole::Action
            },
            PromptAction{
                .id = cancel,
                .text = "Cancel",
                .role = PromptActionRole::Reject
            }
        },
        .defaultActionId = remove,
        .escapeActionId = cancel
    });

    QVERIFY(result.hasValue());
    QVERIFY(inspected);
    QVERIFY(commanded);
    if (expected.isEmpty())
    {
        QVERIFY(!result.value());
    }
    else
    {
        QVERIFY(result.value());
        QCOMPARE(QString::fromStdString(result.value()->value()), expected);
    }
}

void QtUserPromptPresenterTests::
koreanProfileFlowPromptsRenderTemplatesAndLiteralArguments()
{
    QTranslator koreanTranslator;
    const QString translationPath = QStringLiteral(
        CLASSMNGR_NEXT_TEST_TRANSLATION_DIRECTORY)
        + QStringLiteral("/ClassMngr_ko_KR.qm");
    QVERIFY2(koreanTranslator.load(translationPath), qPrintable(translationPath));
    QVERIFY(qApp->installTranslator(&koreanTranslator));

    QtUserPromptPresenter presenter;
    QtPromptAutomationAdapter automation;

    const PromptAutomationId confirmationId =
        automationId("next.prompt.confirmation");
    std::optional<PromptSnapshot> confirmationSnapshot;
    bool confirmationInspected = false;
    bool confirmationCanceled = false;
    QTimer::singleShot(
        0,
        [&]()
        {
            confirmationSnapshot = automation.activePrompt(confirmationId);
            if (confirmationSnapshot)
            {
                const auto* accept = actionWithText(
                    *confirmationSnapshot,
                    utf8(QStringLiteral("계속"))
                    );
                const auto* cancel = actionWithText(
                    *confirmationSnapshot,
                    utf8(QStringLiteral("취소"))
                    );
                confirmationInspected =
                    confirmationSnapshot->title
                        == utf8(QStringLiteral("새 교사 프로필"))
                    && confirmationSnapshot->text
                        == utf8(QStringLiteral("현재 페이지를 나가고 새 교사 프로필을 만들까요?"))
                    && accept && cancel
                    && accept->role == PromptActionRole::Accept
                    && cancel->role == PromptActionRole::Reject
                    && cancel->isDefault && cancel->isEscape;
            }
            confirmationCanceled = automation.chooseConfirmation(
                confirmationId,
                ConfirmationAction::Decline
                );
            closePromptIfCommandFailed(confirmationCanceled);
        }
        );

    const auto confirmation = presenter.confirm(ConfirmationPromptRequest{
        .severity = PromptSeverity::Information,
        .defaultAction = ConfirmationAction::Decline,
        .escapeAction = ConfirmationAction::Decline,
        .titleSourceText = PromptText{.source = "New Teacher Profile"},
        .messageSourceText = PromptText{
            .source = "Leave the current page and create a new Teacher Profile?"
        },
        .acceptSourceText = PromptText{.source = "Continue"},
        .declineSourceText = PromptText{.source = "Cancel"}
    });
    QVERIFY(confirmation.hasValue());
    QVERIFY(confirmationSnapshot);
    QVERIFY(confirmationInspected);
    QVERIFY(confirmationCanceled);
    QCOMPARE(confirmation.value(), ConfirmationResponse::Declined);

    const PromptAutomationId unsavedId =
        automationId("next.prompt.unsaved-changes");
    std::optional<PromptSnapshot> unsavedSnapshot;
    bool unsavedInspected = false;
    bool unsavedCanceled = false;
    QTimer::singleShot(
        0,
        [&]()
        {
            unsavedSnapshot = automation.activePrompt(unsavedId);
            if (unsavedSnapshot)
            {
                const auto* save = actionWithText(
                    *unsavedSnapshot,
                    utf8(QStringLiteral("저장"))
                    );
                const auto* discard = actionWithText(
                    *unsavedSnapshot,
                    utf8(QStringLiteral("변경 사항 버리기"))
                    );
                const auto* cancel = actionWithText(
                    *unsavedSnapshot,
                    utf8(QStringLiteral("취소"))
                    );
                unsavedInspected =
                    unsavedSnapshot->title
                        == utf8(QStringLiteral("저장되지 않은 변경 사항"))
                    && unsavedSnapshot->text
                        == utf8(QStringLiteral("현재 페이지 또는 프로필에 저장되지 않은 변경 사항이 있습니다."))
                    && unsavedSnapshot->informativeText
                        == utf8(QStringLiteral("이 교사 프로필을 닫기 전에 변경 사항을 저장할까요?"))
                    && save && discard && cancel
                    && save->role == PromptActionRole::Accept
                    && discard->role == PromptActionRole::Destructive
                    && cancel->role == PromptActionRole::Reject
                    && cancel->isDefault && cancel->isEscape;
            }
            unsavedCanceled = automation.chooseUnsavedChanges(
                unsavedId,
                UnsavedChangesAction::Cancel
                );
            closePromptIfCommandFailed(unsavedCanceled);
        }
        );

    const auto unsaved = presenter.confirmUnsavedChanges(
        UnsavedChangesPromptRequest{
            .defaultAction = UnsavedChangesAction::Cancel,
            .escapeAction = UnsavedChangesAction::Cancel,
            .titleSourceText = PromptText{.source = "Unsaved Changes"},
            .messageSourceText = PromptText{
                .source = "The current page or profile has unsaved changes."
            },
            .questionSourceText = PromptText{
                .source = "Save changes before %1?",
                .arguments = {
                    PromptTextArgument::sourceText(
                        "closing this Teacher Profile"
                        )
                }
            },
            .saveSourceText = PromptText{.source = "Save"},
            .discardSourceText = PromptText{.source = "Discard"},
            .cancelSourceText = PromptText{.source = "Cancel"}
        }
        );
    QVERIFY(unsaved.hasValue());
    QVERIFY(unsavedSnapshot);
    QVERIFY(unsavedInspected);
    QVERIFY(unsavedCanceled);
    QCOMPARE(unsaved.value(), UnsavedChangesAction::Cancel);

    const PromptAutomationId recoveryId =
        automationId("next.prompt.named-action");
    const PromptActionId candidateId = actionId("candidate-0");
    const PromptActionId cancelId = actionId("cancel");
    const std::string recoveryDirectory = "C:/profiles/Teacher %1";
    const std::string candidateFileName = "Teacher%2.tps";
    const std::string candidatePath = "C:/profiles/Teacher%2.tps";
    const std::string recoveryCopyPath =
        "C:/profiles/.Teacher%2.tps.recovery";
    const std::string candidatePaths = candidateFileName + "\n"
        + candidatePath + "\n" + recoveryCopyPath;
    std::optional<PromptSnapshot> recoverySnapshot;
    bool recoveryInspected = false;
    bool recoveryCancelSelected = false;
    QTimer::singleShot(
        0,
        [&]()
        {
            recoverySnapshot = automation.activePrompt(recoveryId);
            if (recoverySnapshot)
            {
                const auto* candidate = actionWithText(
                    *recoverySnapshot,
                    candidateFileName + " — " + recoveryCopyPath
                    );
                const auto* cancel = actionWithText(
                    *recoverySnapshot,
                    utf8(QStringLiteral("취소"))
                    );
                recoveryInspected =
                    recoverySnapshot->title
                        == utf8(QStringLiteral("중단된 교사 프로필 복구"))
                    && recoverySnapshot->text
                        == utf8(QStringLiteral("교사 프로필 파일에 복사할 복구 사본을 선택하세요. 원본 복구 사본은 변경되지 않습니다."))
                    && recoverySnapshot->informativeText
                        == utf8(QStringLiteral(
                            "복구 후보를 찾은 위치:\n%1\n\n대상 및 복구 사본 경로:\n\n%2"
                            ).replace(QStringLiteral("%1"), QString::fromStdString(
                                recoveryDirectory
                                )).replace(QStringLiteral("%2"), QString::fromStdString(
                                    candidatePaths
                                    )))
                    && candidate && cancel
                    && candidate->id == candidateId
                    && candidate->text
                        == candidateFileName + " — " + recoveryCopyPath
                    && candidate->role == PromptActionRole::Action
                    && cancel->id == cancelId
                    && cancel->role == PromptActionRole::Reject
                    && cancel->isDefault && cancel->isEscape;
            }
            recoveryCancelSelected = automation.chooseAction(
                recoveryId,
                cancelId
                );
            closePromptIfCommandFailed(recoveryCancelSelected);
        }
        );

    const auto recovery = presenter.chooseAction(NamedActionPromptRequest{
        .severity = PromptSeverity::Information,
        .actions = {
            PromptAction{
                .id = candidateId,
                .text = candidateFileName + " — " + recoveryCopyPath
            },
            PromptAction{
                .id = cancelId,
                .role = PromptActionRole::Reject,
                .sourceText = PromptText{.source = "Cancel"}
            }
        },
        .defaultActionId = cancelId,
        .escapeActionId = cancelId,
        .titleSourceText = PromptText{
            .source = "Recover Interrupted Teacher Profile"
        },
        .messageSourceText = PromptText{
            .source = "Choose a recovery copy to copy into a Teacher Profile file. The recovery copy will remain unchanged."
        },
        .informativeTextSourceText = PromptText{
            .source = "Candidates were found in:\n%1\n\nTarget and recovery-copy paths:\n\n%2",
            .arguments = {
                PromptTextArgument::literal(recoveryDirectory),
                PromptTextArgument::literal(candidatePaths)
            }
        }
    });
    QVERIFY(recovery.hasValue());
    QVERIFY(recoverySnapshot);
    QVERIFY(recoveryInspected);
    QVERIFY(recoveryCancelSelected);
    QVERIFY(recovery.value());
    QCOMPARE(recovery.value()->value(), cancelId.value());

    qApp->removeTranslator(&koreanTranslator);
}

void QtUserPromptPresenterTests::invalidNamedActionRequestsFailBeforePresentation()
{
    QtUserPromptPresenter presenter;
    const PromptActionId available = actionId("available");
    const PromptActionId missing = actionId("missing");

    const auto empty = presenter.chooseAction(NamedActionPromptRequest{});
    QVERIFY(!empty.hasValue());
    QCOMPARE(empty.error().code, Domain::ErrorCode::InvalidInput);

    const auto unavailableDefault = presenter.chooseAction(
        NamedActionPromptRequest{
            .title = "Invalid",
            .message = "No prompt should appear.",
            .actions = {
                PromptAction{
                    .id = available,
                    .text = "Available"
                }
            },
            .defaultActionId = missing
        }
        );
    QVERIFY(!unavailableDefault.hasValue());
    QCOMPARE(unavailableDefault.error().code, Domain::ErrorCode::InvalidInput);

    const auto duplicateIds = presenter.chooseAction(
        NamedActionPromptRequest{
            .title = "Invalid",
            .message = "Duplicate IDs should fail.",
            .actions = {
                PromptAction{
                    .id = available,
                    .text = "First"
                },
                PromptAction{
                    .id = available,
                    .text = "Second"
                }
            }
        }
        );
    QVERIFY(!duplicateIds.hasValue());
    QCOMPARE(duplicateIds.error().code, Domain::ErrorCode::InvalidInput);
}

void QtUserPromptPresenterTests::automationIdsAreStableValues()
{
    const auto id = PromptAutomationId::create("feature.delete.confirmation");
    QVERIFY(id);
    QCOMPARE(id->value(), std::string("feature.delete.confirmation"));
    QVERIFY(!PromptAutomationId::create("Feature delete"));
}

void QtUserPromptPresenterTests::presenterReportsWrongThreadAsTechnicalFailure()
{
    QtUserPromptPresenter presenter;
    std::optional<Domain::Result<ConfirmationResponse>> result;
    std::thread worker(
        [&]()
        {
            result = presenter.confirm(ConfirmationPromptRequest{});
        }
        );
    worker.join();

    QVERIFY(result);
    QVERIFY(!result->hasValue());
    QCOMPARE(result->error().code, Domain::ErrorCode::Technical);
}

QTEST_MAIN(QtUserPromptPresenterTests)

#include "qt_user_prompt_presenter_tests.moc"
