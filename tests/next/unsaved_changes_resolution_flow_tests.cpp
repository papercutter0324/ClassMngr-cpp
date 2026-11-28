#include "next/application/application_runtime.h"
#include "next/application/normal_workspace_creation_flow.h"
#include "next/application/unsaved_changes_resolution_flow.h"

#include <iostream>
#include <optional>
#include <string>
#include <vector>

using namespace ClassMngr::Next;
using namespace ClassMngr::Next::Application;

namespace
{

Domain::OperationError testError(std::string message)
{
    return {
        .code = Domain::ErrorCode::Technical,
        .message = std::move(message),
        .recoverable = true
    };
}

WorkspaceSession makeSession(
    const std::string& id,
    const std::string& location
    )
{
    return WorkspaceSession(
        Domain::WorkspaceId::fromString(id).value(),
        WorkspaceLocation(location)
        );
}

class WorkspaceGatewayProbe final : public WorkspaceGateway
{
public:
    Domain::Result<WorkspaceSession> createWorkspace(
        const CreateWorkspaceRequest& request
        ) override
    {
        return Domain::Result<WorkspaceSession>::success(
            makeSession("created", request.location.value())
            );
    }

    Domain::Result<WorkspaceSession> openWorkspace(
        const OpenWorkspaceRequest& request
        ) override
    {
        return Domain::Result<WorkspaceSession>::success(
            makeSession("opened", request.location.value())
            );
    }

    Domain::Result<void> closeWorkspace(
        const CloseWorkspaceRequest& request
        ) override
    {
        static_cast<void>(request);
        ++closeCount;
        return Domain::Result<void>::success();
    }

    Domain::Result<void> saveWorkspace(
        const SaveWorkspaceRequest& request
        ) override
    {
        static_cast<void>(request);
        ++saveCount;
        return saveFailure
            ? Domain::Result<void>::failure(testError("injected save failure"))
            : Domain::Result<void>::success();
    }

    Domain::Result<void> discardWorkspaceChanges(
        const DiscardWorkspaceChangesRequest& request
        ) override
    {
        static_cast<void>(request);
        ++discardCount;
        return discardFailure
            ? Domain::Result<void>::failure(testError("injected discard failure"))
            : Domain::Result<void>::success();
    }

    Domain::Result<WorkspaceLocation> saveWorkspaceAs(
        const SaveWorkspaceAsRequest& request
        ) override
    {
        return Domain::Result<WorkspaceLocation>::success(request.destination);
    }

    Domain::Result<WorkspaceLocation> exportWorkspace(
        const ExportWorkspaceRequest& request
        ) override
    {
        return Domain::Result<WorkspaceLocation>::success(request.destination);
    }

    int closeCount = 0;
    int saveCount = 0;
    int discardCount = 0;
    bool saveFailure = false;
    bool discardFailure = false;
};

class ActivePageChangesProbe final : public ActivePageChangesPort
{
public:
    [[nodiscard]] bool hasUnsavedChanges() const noexcept override
    {
        return dirty;
    }

    [[nodiscard]] Domain::Result<void> saveChanges() override
    {
        ++saveCount;
        if (saveFailure)
        {
            return Domain::Result<void>::failure(testError("injected page save failure"));
        }
        dirty = false;
        return Domain::Result<void>::success();
    }

    [[nodiscard]] Domain::Result<void> discardChanges() override
    {
        ++discardCount;
        if (discardFailure)
        {
            return Domain::Result<void>::failure(testError("injected page discard failure"));
        }
        dirty = false;
        return Domain::Result<void>::success();
    }

    bool dirty = false;
    bool saveFailure = false;
    bool discardFailure = false;
    int saveCount = 0;
    int discardCount = 0;
};

class UserPromptProbe final : public UserPromptPort
{
public:
    Domain::Result<void> showMessage(const MessagePromptRequest&) override
    {
        return Domain::Result<void>::success();
    }

    Domain::Result<ConfirmationResponse> confirm(
        const ConfirmationPromptRequest& request
        ) override
    {
        confirmationRequests.push_back(request);
        return Domain::Result<ConfirmationResponse>::success(
            confirmationResponse
            );
    }

    Domain::Result<UnsavedChangesAction> confirmUnsavedChanges(
        const UnsavedChangesPromptRequest& request
        ) override
    {
        ++promptCount;
        lastRequest = request;
        if (promptFailure)
        {
            return Domain::Result<UnsavedChangesAction>::failure(
                testError("injected prompt failure")
                );
        }
        return Domain::Result<UnsavedChangesAction>::success(action);
    }

    Domain::Result<std::optional<PromptActionId>> chooseAction(
        const NamedActionPromptRequest& request
        ) override
    {
        static_cast<void>(request);
        return Domain::Result<std::optional<PromptActionId>>::success(std::nullopt);
    }

    UnsavedChangesAction action = UnsavedChangesAction::Cancel;
    ConfirmationResponse confirmationResponse = ConfirmationResponse::Accepted;
    bool promptFailure = false;
    int promptCount = 0;
    std::vector<ConfirmationPromptRequest> confirmationRequests;
    UnsavedChangesPromptRequest lastRequest;
};

class NeverCalledCreationFileDialog final : public FileDialogPort
{
public:
    Domain::Result<FileDialogResponse<FileDialogPath>> openOneFile(
        const OpenFileDialogRequest& request
        ) override
    {
        static_cast<void>(request);
        return Domain::Result<FileDialogResponse<FileDialogPath>>::failure(
            testError("Unexpected open-file dialog call.")
            );
    }

    Domain::Result<FileDialogResponse<std::vector<FileDialogPath>>> openManyFiles(
        const OpenFileDialogRequest& request
        ) override
    {
        static_cast<void>(request);
        return Domain::Result<
            FileDialogResponse<std::vector<FileDialogPath>>>::failure(
                testError("Unexpected open-many-files dialog call.")
                );
    }

    Domain::Result<FileDialogResponse<SavedFileDialogSelection>> saveFile(
        const SaveFileDialogRequest& request
        ) override
    {
        static_cast<void>(request);
        ++saveCalls;
        return Domain::Result<
            FileDialogResponse<SavedFileDialogSelection>>::failure(
                testError("Unexpected save-file dialog call.")
                );
    }

    Domain::Result<FileDialogResponse<FileDialogPath>> selectDirectory(
        const SelectDirectoryDialogRequest& request
        ) override
    {
        static_cast<void>(request);
        return Domain::Result<FileDialogResponse<FileDialogPath>>::failure(
            testError("Unexpected select-directory dialog call.")
            );
    }

    int saveCalls = 0;
};

class NeverCalledProfilePathPolicy final
    : public WorkspaceProfilePathPolicyPort
{
public:
    Domain::Result<WorkspaceLocation> normalizeNewProfilePath(
        const FileDialogPath& path
        ) const override
    {
        static_cast<void>(path);
        return Domain::Result<WorkspaceLocation>::failure(
            testError("Unexpected profile path normalization call.")
            );
    }

    bool sameLocation(
        const WorkspaceLocation& left,
        const WorkspaceLocation& right
        ) const override
    {
        static_cast<void>(left);
        static_cast<void>(right);
        return false;
    }
};

class NeverCalledWorkspaceCreationLifecyclePort final
    : public WorkspaceCreationLifecyclePort
{
public:
    bool profileExists(const WorkspaceLocation& location) const override
    {
        static_cast<void>(location);
        return false;
    }

    WorkspaceLocation recoveryLocationFor(
        const WorkspaceLocation& profile
        ) override
    {
        static_cast<void>(profile);
        return {};
    }

    bool moveProfile(
        const WorkspaceLocation& source,
        const WorkspaceLocation& destination
        ) override
    {
        static_cast<void>(source);
        static_cast<void>(destination);
        return false;
    }

    bool removeProfile(const WorkspaceLocation& location) override
    {
        static_cast<void>(location);
        return false;
    }

    Domain::Result<void> closeActiveWorkspace() override
    {
        return Domain::Result<void>::failure(
            testError("Unexpected active-workspace close call.")
            );
    }

    Domain::Result<WorkspaceSession> createWorkspace(
        const CreateWorkspaceRequest& request
        ) override
    {
        static_cast<void>(request);
        return Domain::Result<WorkspaceSession>::failure(
            testError("Unexpected workspace creation call.")
            );
    }
};

class EmptyRecentWorkspaceHistory final : public RecentWorkspaceHistoryPort
{
public:
    RecentWorkspaceHistory load() const override { return {}; }

    Domain::Result<void> save(
        const RecentWorkspaceHistory& history
        ) const override
    {
        static_cast<void>(history);
        return Domain::Result<void>::success();
    }

    Domain::Result<void> clear() const override
    {
        return Domain::Result<void>::success();
    }
};

class IgnoreNotifications final : public NotificationPort
{
public:
    Domain::Result<void> show(const NotificationRequest& request) override
    {
        static_cast<void>(request);
        return Domain::Result<void>::success();
    }

    Domain::Result<void> clear() override
    {
        return Domain::Result<void>::success();
    }
};

struct FlowFixture final
{
    WorkspaceGatewayProbe gateway;
    ApplicationRuntime runtime{gateway};
    ActivePageChangesProbe page;
    UserPromptProbe prompt;

    FlowFixture()
    {
        static_cast<void>(runtime.workspaceCoordinator().openWorkspace(
            OpenWorkspaceRequest{WorkspaceLocation("existing.tps")}
            ));
    }

    [[nodiscard]] UnsavedChangesResolution resolve()
    {
        UnsavedChangesResolutionFlow flow(
            page,
            runtime.workspaceCoordinator(),
            prompt
            );
        return flow.resolve(UnsavedChangesPromptRequest{
            .title = "Unsaved Changes",
            .message = "The page has a pending draft.",
            .question = "Save before leaving?",
            .saveText = "Save",
            .discardText = "Discard",
            .cancelText = "Cancel"
        });
    }
};

bool cleanStateDoesNotPrompt()
{
    FlowFixture fixture;
    const auto result = fixture.resolve();
    return result.status == UnsavedChangesResolutionStatus::Ready
        && fixture.prompt.promptCount == 0
        && fixture.gateway.saveCount == 0
        && fixture.gateway.discardCount == 0;
}

bool pageSaveThenWorkspaceCommitResolvesDirtyState()
{
    FlowFixture fixture;
    fixture.page.dirty = true;
    if (!fixture.runtime.workspaceState().markDirty())
    {
        return false;
    }
    fixture.prompt.action = UnsavedChangesAction::Save;

    const auto result = fixture.resolve();
    return result.status == UnsavedChangesResolutionStatus::Ready
        && fixture.page.saveCount == 1
        && !fixture.page.dirty
        && fixture.gateway.saveCount == 1
        && !fixture.runtime.workspaceCoordinator().hasUnsavedChanges()
        && fixture.runtime.workspaceState().snapshot().session().has_value();
}

bool discardRevertsPageDraftBeforeWorkspaceRollback()
{
    FlowFixture fixture;
    fixture.page.dirty = true;
    if (!fixture.runtime.workspaceState().markDirty())
    {
        return false;
    }
    fixture.prompt.action = UnsavedChangesAction::Discard;

    const auto result = fixture.resolve();
    return result.status == UnsavedChangesResolutionStatus::Ready
        && fixture.page.discardCount == 1
        && !fixture.page.dirty
        && fixture.gateway.discardCount == 1
        && !fixture.runtime.workspaceCoordinator().hasUnsavedChanges()
        && fixture.runtime.workspaceState().snapshot().session().has_value();
}

bool cancelAndPromptFailurePreserveDirtyDraft()
{
    FlowFixture fixture;
    fixture.page.dirty = true;
    fixture.prompt.action = UnsavedChangesAction::Cancel;
    const auto canceled = fixture.resolve();
    if (canceled.status != UnsavedChangesResolutionStatus::Canceled
        || !fixture.page.dirty
        || fixture.page.saveCount != 0
        || fixture.page.discardCount != 0)
    {
        return false;
    }

    fixture.prompt.promptFailure = true;
    const auto failed = fixture.resolve();
    return failed.status == UnsavedChangesResolutionStatus::Failed
        && !failed.message.empty()
        && fixture.page.dirty
        && fixture.page.saveCount == 0
        && fixture.page.discardCount == 0;
}

bool saveAndDiscardFailuresDoNotClearDirtyState()
{
    FlowFixture fixture;
    fixture.page.dirty = true;
    if (!fixture.runtime.workspaceState().markDirty())
    {
        return false;
    }
    fixture.prompt.action = UnsavedChangesAction::Save;
    fixture.page.saveFailure = true;
    const auto pageSaveFailure = fixture.resolve();
    if (pageSaveFailure.status != UnsavedChangesResolutionStatus::Failed
        || !fixture.page.dirty
        || !fixture.runtime.workspaceCoordinator().hasUnsavedChanges()
        || fixture.gateway.saveCount != 0)
    {
        return false;
    }

    fixture.page.saveFailure = false;
    fixture.gateway.saveFailure = true;
    const auto workspaceSaveFailure = fixture.resolve();
    if (workspaceSaveFailure.status != UnsavedChangesResolutionStatus::Failed
        || fixture.page.dirty
        || !fixture.runtime.workspaceCoordinator().hasUnsavedChanges())
    {
        return false;
    }

    fixture.page.dirty = true;
    fixture.page.discardFailure = true;
    fixture.prompt.action = UnsavedChangesAction::Discard;
    const auto pageDiscardFailure = fixture.resolve();
    if (pageDiscardFailure.status != UnsavedChangesResolutionStatus::Failed
        || !fixture.page.dirty
        || !fixture.runtime.workspaceCoordinator().hasUnsavedChanges()
        || fixture.gateway.discardCount != 0)
    {
        return false;
    }

    fixture.page.discardFailure = false;
    fixture.gateway.discardFailure = true;
    const auto workspaceDiscardFailure = fixture.resolve();
    return workspaceDiscardFailure.status == UnsavedChangesResolutionStatus::Failed
        && !fixture.page.dirty
        && fixture.runtime.workspaceCoordinator().hasUnsavedChanges()
        && fixture.runtime.workspaceState().snapshot().session().has_value();
}

bool discardCanRollbackWorkspaceOnlyWhenTheStoreAcceptsIt()
{
    FlowFixture fixture;
    if (!fixture.runtime.workspaceState().markDirty())
    {
        return false;
    }
    fixture.prompt.action = UnsavedChangesAction::Discard;
    const auto result = fixture.resolve();
    return result.status == UnsavedChangesResolutionStatus::Ready
        && fixture.gateway.discardCount == 1
        && !fixture.runtime.workspaceCoordinator().hasUnsavedChanges();
}

bool newProfileConfirmationCarriesToolkitNeutralSourceTextAndDeclines()
{
    FlowFixture fixture;
    NeverCalledCreationFileDialog fileDialog;
    NeverCalledProfilePathPolicy pathPolicy;
    NeverCalledWorkspaceCreationLifecyclePort lifecyclePort;
    WorkspaceCreationLifecycle lifecycle(lifecyclePort);
    EmptyRecentWorkspaceHistory recentHistory;
    IgnoreNotifications notifications;
    fixture.prompt.confirmationResponse = ConfirmationResponse::Declined;

    NormalWorkspaceCreationFlow flow(
        fileDialog,
        fixture.prompt,
        pathPolicy,
        lifecyclePort,
        lifecycle,
        fixture.runtime.workspaceCoordinator(),
        fixture.runtime.workspaceState(),
        recentHistory,
        notifications,
        [] { return false; }
        );
    const WorkspaceStateSnapshot before =
        fixture.runtime.workspaceState().snapshot();
    const NormalWorkspaceCreationOutcome outcome = flow.run();
    if (outcome.status != NormalWorkspaceCreationStatus::Canceled
        || fixture.prompt.confirmationRequests.size() != 1
        || fileDialog.saveCalls != 0
        || fixture.runtime.workspaceState().snapshot() != before)
    {
        return false;
    }

    const ConfirmationPromptRequest& request =
        fixture.prompt.confirmationRequests.front();
    return request.title.empty()
        && request.message.empty()
        && request.titleSourceText.has_value()
        && request.titleSourceText->source == "New Teacher Profile"
        && request.titleSourceText->arguments.empty()
        && request.messageSourceText.has_value()
        && request.messageSourceText->source
            == "Leave the current page and create a new Teacher Profile?"
        && request.messageSourceText->arguments.empty()
        && request.acceptSourceText.has_value()
        && request.acceptSourceText->source == "Continue"
        && request.declineSourceText.has_value()
        && request.declineSourceText->source == "Cancel"
        && request.acceptButtonRole == ConfirmationButtonRole::Accept
        && request.defaultAction == ConfirmationAction::Decline
        && request.escapeAction == ConfirmationAction::Decline;
}

} // namespace

int main()
{
    if (!cleanStateDoesNotPrompt()
        || !pageSaveThenWorkspaceCommitResolvesDirtyState()
        || !discardRevertsPageDraftBeforeWorkspaceRollback()
        || !cancelAndPromptFailurePreserveDirtyDraft()
        || !saveAndDiscardFailuresDoNotClearDirtyState()
        || !discardCanRollbackWorkspaceOnlyWhenTheStoreAcceptsIt()
        || !newProfileConfirmationCarriesToolkitNeutralSourceTextAndDeclines())
    {
        std::cerr << "Next unsaved-changes resolution tests failed.\n";
        return 1;
    }
    std::cout << "Next unsaved-changes resolution tests passed.\n";
    return 0;
}
