# Latest Session Work

## C68 and C70 Windows Computer Use completion - 2026-12-04

C68 and C70 passed their scoped live Windows x64 workflows. C68 used the
current-source isolated ClassMngr exporter and produced a 25-PDF ZIP through a
visible owned PowerPoint handoff. Its focused Windows x64 QtTest passed. C70
used the current-source Qt URL/folder adapter to open unique HTTP and HTTPS
targets in Firefox and a proof directory in Explorer with its full path
visible. See the [C68 evidence package](../captures/next-c68-speaking-evaluation-powerpoint-20261204/README.md)
and [C70 evidence package](../captures/next-c70-windows-default-handlers-20261204/README.md).

Phase 10 remains incomplete: C71-C76 and the cross-platform exit gate remain
open. Phase 9 also remains incomplete.

## Handoff - Phase 10 Computer Use candidates - 2026-12-03

Deployment ID: `phase10-cu-handoff-20261203`; route: Heavy; branch: `Qt-Rewrite`.
The source/evidence candidate is `34a0401f30fc9cdbd4b22f138c7156533914eec6`.
Candidate work is stopped at the user's direction. The local handoff commit is
separate from that source/evidence commit.

C67 is accepted on the scoped live Windows x64 native-printing workflow. The
isolated Next app printed the PowerPoint Shortcuts catalog fixture through the
native print dialog to Microsoft Print to PDF. The reviewed output is a
three-page A4 PDF. See the [C67 evidence package](../captures/next-c67-native-print-computer-use-20261203-r1/README.md).
No physical printer was tested.

At the time of this 2026-12-03 handoff, C68 Speaking Evaluation PowerPoint
handoff remained open. The 2026-12-04 follow-up above records its completion.
The retry used the generated Speaking Evaluation fixture at
`docs/qt-rewrite/visual-baseline/release/large-speaking-evaluation-boundary/generated-large-speaking-evaluation.tps`;
the current-source exporter completed the handoff described in the linked
C68 evidence package.

C70 browser/Explorer handlers were also open at the time of this handoff.
The 2026-12-04 update above records the unique URL and folder observations.

C77 and C78 remain accepted on their scoped Windows x64 criteria. C71-C76
remain open for their required platform/runtime evidence. Phase 9 remains
incomplete, and Phase 10's cross-platform exit gate remains open. See the
[Phase 10 handoff](../plans/qt-rewrite-heavy-route-plan/Phase-10-Computer-Use-Handoff-2026-12-03.md),
[plan](../plans/qt-rewrite-heavy-route-plan/11-Phase-10-Visual-Behavioral-and-Cross-Platform-Parity.md),
and [current slice tracker](../plans/qt-rewrite-heavy-route-plan/Current-Slice-Batches.md).

No builds or tests were run for this documentation handoff.

## Handoff - Phase 10 macOS continuation - 2026-12-02

Deployment ID: `phase10-cu-20261202`; route: Heavy; branch: `Qt-Rewrite`.
The bounded macOS pass built the current-source universal Debug targets in the
standard `build/macos-clang-debug` folder. The build used the checkout's
pre-existing, user-owned `CMakeLists.txt` worktree edit; that file was preserved
and excluded from this candidate. No claim is made that the package was built
from a clean checkout.

C74 initially failed the Mac General Preferences fit check in all four
English/Korean × light/dark contexts. Independent review confirmed the Max Rows
spinbox and Rows to Display combo were visibly clipped at 680×620. The Mac-only
repair derives a content minimum from the controls' font/style metrics and
applies it after translation, including the optional PowerPoint notice. The
capture test retains its fit assertion, adds parent/visibility checks, keeps
Windows at 680×620, and uses the content minimum on macOS.

Independent verification passed `ClassMngrNextBootstrapTests`,
`ClassMngrNextCalendarPageTests`, and `ClassMngrNextSchedulePageTests` (3/3),
plus the four direct preference capture rows (6 QtTest passes, 0 failures).
The final eight images show General and Appearance in both locales and themes;
the controls, values, and Mac notice are readable. This verifies Qt's offscreen
macOS arm64 path only, not native-screen/Aqua behavior.

C71 remains open: Rosetta execution failed with `Bad CPU type` and no x86_64
process ran. C74-C76 remain open: Computer Use calls to the Mac app surface
returned `bootstrapTimedOut`, so no app was launched and no UI input was sent;
the remaining Windows ARM64 and Linux rows are also outstanding. No ordinary
profile, workspace, system permission, or host preference was touched. The
universal binary's x86_64 slice is not runtime evidence. The [C74-C76 macOS
evidence package](../captures/next-p10-macos-c74-76-arm64-20261202/README.md)
records the logs, captures, and limits. Phase 9 and the Phase 10 cross-platform
exit gate remain open; stop this batch here unless the user reopens it.

The earlier [C77/C78 Windows x64 handoff](#handoff---phase-10-local-non-computer-use-work---2026-12-02)
remains below as prior context.

## Handoff - Phase 10 local non-Computer-Use work - 2026-12-02

Deployment ID: `phase10-non-computer-use-20261201`; route: Heavy; branch:
`Qt-Rewrite`. C77 and C78 are accepted on scoped Windows x64 criteria and
committed separately: `d4c80746` (`Phase10 - C77 schedule header fit`) and
`89f669cf` (`Phase10 - C78 QSettings identity`). No push or hosted workflow was
requested or performed in this deployment. No Computer Use tool was used.

### C77 - Schedule header fit

The Next Schedule table applies compact column sizing at a header viewport of
700 px or less. The focused geometry test uses packaged Inter weights and the
production 14 pt font setting; it checks active style label areas, section
bounds, and zero horizontal scroll. Independent verification passed the
incremental standard Debug build, focused CTest 1/1, and a fresh offscreen
capture run. Elevated filesystem access was required because normal sandbox
processes could not read generated resources.

Evidence: [README](../captures/next-c77-schedule-header-fit-windows-x64-20261202/README.md),
[manifest](../captures/next-c77-schedule-header-fit-windows-x64-20261202/manifest.json).
Four Next and four Legacy captures cover 1024x720 English light/dark and Korean
light/dark. The Next captures report x=269, 755x688 PageHost, 627 px schedule
card, 587 px header viewport, no horizontal scroll, and all target headers fit.
Existing 1024x768 Schedule and Calendar gates remain valid. The outer captures
reserve the C56 sidebar/gutter width with a documented blank shell shim; they
do not show production navigation/menu controls.

### C78 - Default QSettings identity

Next now sets organization `PaperCloud` and application `ClassMngr` after
QApplication construction and before bootstrap composition, matching Legacy
and SettingsManager. The focused regression invokes that production setup and
round-trips the default file-dialog directory adapter through temporary INI
UserScope/SystemScope paths; the retained INI contains only the expected
purpose key/value. Independent target builds and focused CTest passed 1/1 under
elevated filesystem access; `git diff --check` passed. No registry or profile
data was used. The live GUI picker was not relaunched after the fix.

Evidence: [README](../captures/next-c78-qsettings-dialog-directory-identity-windows-x64-20261202/README.md).

### Remaining Phase 10 work

C67 and C68 still need native print and PowerPoint workflows. C70 still needs
browser identity, full Explorer path, and HTTPS destination observations. These
external UI steps require Computer Use. C71-C76 still need current-source
macOS x86_64, Linux GCC, native Windows ARM64, or cross-platform Preferences
runtime evidence unavailable on this host. Phase 9 remains incomplete and the
Phase 10 cross-platform exit gate remains open. Resume with the required
Computer Use session or platform runtimes; the current Phase 10 tracker records
each open candidate. The C77-queued handoff below is now historical.

## Handoff - Phase 10 C77 queued; stop point - 2026-12-01

Deployment ID: `phase10-qt-parity-2026-12-01`; route: Heavy; branch: `Qt-Rewrite`.
Candidates 57-66 and C69 are accepted on their scoped criteria. C67, C68, and
C70 remain unaccepted. C67 has not reached a native print dialog or controlled
destination. The latest C68 retry stopped before app/exporter behavior at
Computer Use pipe availability. C70 produced a loopback HTTP request and an
Explorer title with the unique folder leaf, but Edge identity, the full path,
and HTTPS navigation remain unverified.

C69 is accepted on focused Windows x64 process evidence; see the evidence
package and Phase 10 progress log. C71-C76 remain open and unaccepted because
their required current-source macOS x86_64, Linux GCC, native Windows ARM64,
or cross-platform Preferences runtime evidence is unavailable here. C75-start
Heavy-route discovery is complete; the C56 Schedule header issue is selected
as the clearest local Windows x64 candidate after C76. C54 Korean profile
prompts and Classes/Navigation Preferences remain secondary discovery leads.

The C69-C76 documentation checkpoint commits are, in order: `da387213`,
`357b9fbd`, `2471e814`, `37803ff1`, `30545d0f`, `b735ebfa`, `b31078cc`, and
`e39ef2bd`. The handoff commit will preserve these candidate records.

C77 is queued and implementation has not started. The C56 English light/dark
captures at 1024x720 show the `Class / Teacher` header clipped on the left and
`Schedule Type` clipped on the right. The current Next table sizing is in
[`my_workspace_page.cpp`](../src/next/ui/my_workspace_page.cpp): section 2
stretches, sections 0, 1, 3, and 4 resize to contents, and the last section also
stretches. Existing coverage is in
[`my_workspace_page_tests.cpp`](../tests/next/my_workspace_page_tests.cpp), but
no header-fit assertion exists. I inspected the C56 screenshots and source but
made no C77 source/test changes, ran no C77 build/test, and created no fresh
captures.

On resume, reproduce My Workspace > My Schedule at 1024x720, compare Legacy and
Next, verify English light/dark and Korean contexts, add a focused header-fit
assertion, and review fresh screenshots. Keep this bounded to header fit; it
does not close the full Phase 10 platform matrix. Phase 9 remains incomplete,
and Phase 10 remains In Progress with its exit gate open. Revisit the C61-C63
observations and C67-C68 workflows before exit.

The two pre-existing deleted PDFs under the C44 generated-package-success
directory remain untouched and unstaged.

## Earlier detailed handoffs and candidate evidence

The records below preserve earlier attempts and interim statuses. Their
next items and acceptance states are superseded by the current handoff above;
the Phase 10 progress log records later outcomes.

The existing C61 focused run passed CTests #260, #261, #321, #322, #323, #324,
and #616 (7/7) on the prior C61 package source. The new current-source UIA
attempt is recorded under
`captures/next-c61-profile-file-workflows-windows-x64-20261129-final/ui/actual-app-uia-r1-20261130/`.
The default standard Debug build failed in `ZERO_CHECK` with FileTracker
`E_ACCESSDENIED` (exit 1). The elevated retry passed `ZERO_CHECK` and compiled
into workspace code, but its log ends without a build exit code.
`ClassMngrNext.exe` was absent, so no app launched and no
Save As, Export, or recovery action or output was produced. Six MSBuild
node-reuse workers later exited; the final inventory found zero MSBuild
processes. Auto-review rejected their explicit termination because the parent
processes were gone and the workers could have been shared; no termination ran.

No Computer Use or Node REPL tool surfaced in this session, and the tool
controls did not provide a way to enable it. A targetable interactive Windows
app is still required to complete C61–C63's live UI gates. Before relying on the prior C61 evidence
packages, resolve the verified README/checksum and prompt-log/index mismatches.
The new UIA attempt files are not covered by the prior package manifest. A
separate r2 attempt directory contains six uncovered files that were not
inspected; preserve them until their purpose is established.

The repository branch is `Qt-Rewrite`; local commits include `af28761c` for C61 deferral, `9bb5b954` for the C61–C63 deferral/C64 handoff, `f935864f` for C64, `3710af54` for C65, `abe3947f` for C66, and `74dcdbde` for C67. C68's guard/test changes are included in the C68 deferral checkpoint. The live remote could not be queried. Two pre-existing deleted PDFs under the C44 generated-package-success directory remain untouched. The C57–C76 batch is incomplete and remains unpushed. Phase 9 is still In Progress, so Phase 10's cross-platform exit gate also remains open.

This handoff stops work. On resume, begin C69 as described above. Revisit C61–C63 and C67–C68 before Phase 10 exits; do not treat focused tests, incomplete build logs, or unverified executables as acceptance. At C75, begin discovering candidates beyond C76, including the Schedule table-header clipping noted in the tracker.
## Prior paused handoff — Phase 10 Batch 1 macOS follow-up after Candidate 20 — 2026-11-26 (superseded)

Deployment ID: `qtphase10-macos-20261126`; route: Heavy. At that handoff, the
user directed the macOS tasks for Phase 10, requested a local commit after each
candidate, then instructed us to commit Candidate 20 and stop. The user later
resumed Phase 10 for Windows x64, superseding the pause. No push was requested
or performed.

Candidate 20 is committed as `fdb31d2f` (`Phase10 - Record macOS Candidate 20
classes evidence`). The Candidate 8–20 macOS record commits are local and
contain only the Phase 10 progress log and current slice-batch tracker. The
checkout was clean after Candidate 20's commit; closure Git inspection records
the final branch state. Detailed evidence and per-candidate reports are linked
from `plans/qt-rewrite-heavy-route-plan/Current-Slice-Batches.md` and
`11-Phase-10-Progress-Log.md`.

Key open macOS results:

- Candidate 11's fresh universal Release app passed staged-package verification
  for 919 paths, while DMG creation failed with `hdiutil: Device not configured`.
  The offscreen launch aborted before startup because the bundle contains only
  the Cocoa platform plugin. No system install, Finder launch, or app runtime
  was accepted.
- Candidate 16's three focused signature slots passed, but the 16-image capture
  matrix is incomplete. Two arm64 runs crashed during the English/dark
  `QApplication::setStyleSheet` switch. Crash reports identify the caller, not
  the underlying cause. LLDB yielded no backtrace; Rosetta is unavailable.
- Candidates 12–15 and 17–20 have bounded reviewed evidence. Clipping and
  localization differences in captures remain observations without product
  disposition. Native Cocoa, live accessibility/input, x86_64 runtime, Windows
  ARM64, and full cross-platform Phase 10 gates remain open.

At the time, the next resume point was Candidate 21 Initial Setup Wizard, then
Candidate 22 Document Catalog. Both Windows x64 follow-ups are now recorded in
the current tracker. Phase 9 remains incomplete and deferred to Phase 14 after
Phase 13.

## Previous handoff — Phase 10 Batch 1 Windows parity follow-ups — 2026-11-26

Deployment ID: `phase10-windows-followups-20261126`. The user set a ten-minute
cutoff and directed a handoff, commit, push, and stop. This follow-up is paused;
Phase 10 itself remains In Progress. The active checkout is
`D:\Git\ClassMngr-cpp`; `C:\Git\ClassMngr-cpp` remains stale. The branch tip
before the handoff commit was `28362fed105f49f610fe481e0e8f87b170e4ca9f`,
already pushed to `origin/Qt-Rewrite`.

Candidate 2's selected `shellExitActionUsesCloseApprovalAndGeometryPersistence`
slot built and passed under `QT_QPA_PLATFORM=windows`; independent review
confirmed `qwindowsd.dll`, exact PID/slot, 12 compilation-unit hashes, and the
artifact inventory. It is limited native-QPA evidence: the shell HWND sample
belonged to a different process, and clipboard/UIA behavior remains open. Report:
`artifacts/phase10/p10-win-c2-shell-exit-native-20261126/execution-report.md`.

Candidate 11's x64 staged Release package and ARM64 Debug cross-build retain
their earlier limited acceptance. New interactive attempts remain incomplete:
the first harness rejected the provider-prefixed AutomationId; the corrected
run found the shell and moved it but foreground activation failed; the final
run stopped on a PowerShell `$PID` parameter collision before enumeration.
No app-level geometry persistence or Korean visual result is accepted. Evidence
is in `artifacts/phase10/p10-win-c11-installed-runtime-20261126/`.

Evidence: [Candidate 2 native-QPA](../artifacts/phase10/p10-win-c2-shell-exit-native-20261126/execution-report.md),
[Candidate 11 Windows x64](../artifacts/phase10/p10-win-c11-installed-runtime-20261126/report.md),
[Candidate 11 ARM64 cross-build](../artifacts/phase10/p10-win-arm64-crossbuild-20261126/report.md),
and [Candidate 9 Windows QPA](../artifacts/phase10/p10-win-qt-dialog-qpa-20261126/report.md).

The Phase 9 transition commit
`95c2d4abf3ab03ff69e6871a7b10b6a93c0efd87` is pushed to `origin/Qt-Rewrite`.
The user authorized a batch commit and push for this handoff. Keep the 101
pre-existing modified paths under `resources/assets/` and `resources/windows/`
outside that batch. The local artifacts are ignored and remain uncommitted.

The focused Windows x64 Release precheck passed Bootstrap, PageHost, Classes
Navigator Page, and Classes visual-capture CTests. Receipt:
`artifacts/phase9/p9-19-exact-release-builds/p10-release-precheck-20261125-115431-f8d41043`.
This authorizes Phase 10 start only; it is not a Phase 9 final gate.

Phase 9 remains In Progress and incomplete. The user deferred all remaining
work to Phase 14 after Phase 13: P9-17 plateau, P9-18 cold cleanup, P9-19
plateau and validator propagation, conditional P9-20, P9-21, full Windows x64
Debug CTest, and final packaged Release exit gates. Preserve Maps page
retention and all original thresholds/formulas. P9-19's Working Set, operation
peak, and cold cleanup passed; plateau cleanup failed (five baseline medians
158,613,504 B with zero envelope; cycle 10 was 163,328,000 B; fitted rise was
57,427,186 B). The report incorrectly showed pass while nested plateau fields
were false. Fix validator propagation before Phase 14 revalidation.

Windows x64 Candidates 19–21 are independently accepted. Candidate 19's
calendar report is
`artifacts/phase10/p10-win-c19-calendar-20261126/report.md`. Its capture test
passed after scroll settling and heading alignment; the page and Calendar page
tests passed in an earlier valid run. Candidate 20's report is
`artifacts/phase10/p10-win-c20-classes-20261126/review-notes.md`; both focused
tests passed, with the clipped Next read-error diagnostic noted. Candidate
21's report is
`artifacts/phase10/p10-win-c21-initial-setup-wizard-20261126/visual-review.md`;
all five capture CTests passed, the Legacy harness applies bundled fonts, and
all 60 final captures are readable. The pre-fix tofu images are diagnostics.

Candidate 4's requested checkpoint commit `6208ebe9` has been made. Preserve
the existing user-owned resource changes and keep them outside the authorized
Phase 10 follow-up batch.

Phase 10 remains In Progress. Candidate 22 was independently accepted: the
report is `artifacts/phase10/p10-win-c22-document-catalog-20261126/review-notes.md`.
It has four matched 254×630 Legacy/Next sidebar pairs plus four Next full-shell
captures. The narrow Next tree elides some long sibling labels; this evidence
does not claim full-window Legacy parity. Candidate 11 remains partial overall:
its Windows x64 package pass and ARM64 cross-build do not cover installed
geometry persistence across app relaunches, visual font/translation review, or
native ARM64 execution. Candidate 9's Qt widget dialog was created and
cancelled under Windows QPA, but UIA, navigation, visual comparison, and the
Windows common-dialog backend remain open. Candidate 6's real print dialog and
printer behavior, macOS, and other cross-host checks also remain open.

### Original Phase 10 Linux handoff — 2026-11-25 (superseded)

Batch 1 candidate 1 is the focused Linux verification of migrated Phase 7
behavior transferred by Phase 7.5. The Linux focused subset later passed
19/19; see the current Batch 1 tracker. The selected-test list below is retained
as the original scope record, not as a pending run. Do not rerun the full Phase
7 suite:

`ClassMngrNextBootstrapTests`,
`ClassMngrNextInitialSetupTeacherEntryBootstrapIntegrationTests`,
`ClassMngrNextMyWorkspacePageTests`, `ClassMngrNextMyClassesPageTests`,
`ClassMngrNextUpcomingBirthdaysFlowTests`,
`ClassMngrNextSharedStaffDirectoryTests`,
`ClassMngrNextTeacherImportWorkflowTests`,
`ClassMngrNextClassesNavigatorPageTests`,
`ClassMngrNextTestingClassesManagerTests`,
`ClassMngrNextClassTransferWorkflowTests`, `ClassMngrNextSchedulePageTests`,
`ClassMngrNextNormalScheduleImportIntegrationTests`,
`ClassMngrNextCalendarPageTests`, `ClassMngrNextRosterEditorTests`,
`ClassMngrNextRosterOutputTests`, `ClassMngrNextSpeakingEvaluationPageTests`,
`ClassMngrNextCampusDirectoryTests`, `ClassMngrNextDocumentViewerTests`, and
`ClassMngrNextSubPrepPageTests`.

Use `build/linux-gcc-debug` and `QT_QPA_PLATFORM=offscreen` for headless Qt
tests. Record source SHA, compiler/Qt/CMake/Ninja versions, selected test
results, and raw CTest output. No Linux build or CTest has run, and no GitHub
workflow was triggered. The temporary hosted-workflow fallback was removed.

Candidate 1 and subsequent candidates now have current progress in the Phase 10
tracker and log; the original handoff sequence above has been superseded.

## Superseded Phase 9 handoff — 2026-11-24

The retained material below is the prior handoff, written before P9-19 was
implemented and measured. Use the current Phase 9 progress log for its outcome
and the Phase 10 progress log for the present authorization and pause state.
P9-19 completed its route with a failed plateau-cleanup gate and remains
unaccepted.
### Historical P9-18 route evidence — 2026-11-24

The exact-source targeted-UIA route #7 is at
artifacts/phase9/packaged-next-p9-18-campus-map/20261124T122412350Z-d59e56771be74f66ad00b21cbaad38e5/.
Its build receipt is
artifacts/phase9/p9-18-exact-release-builds/20261124T120937000Z-TARGETED3/release-build-receipt.json.
The independent Tester verified source/package binding, the targeted UIA
artifacts, 85 call-phase records, lifecycle/resource/screenshots, data
read-only state, and raw gates. All 280 settled Working Set samples were below
the strict 256 MiB target (maximum 224,354,304 B); operation peak was
234,217,472 B. Plateau cleanup passed. Cold cleanup failed by 10,809,344 B.
The latest local P9-18 harness recheck passed 30/30 Python tests, five-file
Python compilation, and PowerShell 5.1 parsing; logs are under
artifacts/phase9/p9-18-targeted-uia-local-test-recheck/20261124T140621543Z-34d82d45c77e4ed18a4d1b7b9eba5253/.
The full-descendant route #6 failed both cold and plateau cleanup. Its UIA
calls correlated with repeat-window increases; this is not ownership evidence.

An opt-in Map-stage attribution attempt was stopped after the user deferred
the cleanup work to Phase 14. Its partial app/test/parser edits were removed.
The MAPSTAGE build succeeded and five prescribed CTests passed, but the added
Campus Directory test target failed with no output; no diagnostic route ran.
Artifacts remain under
artifacts/phase9/p9-18-exact-release-builds/20261124T133334000Z-MAPSTAGE/.
Its receipt is stale and must not be used for a route.

P9-17's latest exact-source route passed cold cleanup and the 256 MiB target
but failed plateau cleanup; details remain in the Phase 9 progress log. No
owner is established.

### Historical P9-19 preimplementation contract — 2026-11-24

Use a fresh 96-class / 768-schedule workspace generated from
tests/fixtures/workspaces/large_startup.sql, seed SHA-256
1b2f09be03cce809e239112b3f7b4f2af405bad83a420db0c6ffe5ef0eb597e3.
Run one warm-up, five no-action My Workspace baseline windows, then ten cycles
of entering Classes, selecting all 96 fixture classes deterministically via
PID/HWND-bound UIA, and returning to My Workspace. Preserve full app-origin
lifecycle evidence and read-only before/after DB snapshots. Verify the 96-row
class list and selection of each item. A compact app-side checkpoint must
confirm exactly one SelectedClassEditor, fewer than 250 non-roster widgets,
zero per-class class_id children, and no editor-count growth across the sweep.
At settled windows use a two-second settle and ten 100 ms samples; continuous
operation sampling is 50 ms. Keep the <256 MiB target, inclusive 450 MiB
ceiling, separate 512 MiB operation advisory, and existing cold/plateau
formulas unchanged. Run the relevant ClassesNavigator Page, visual capture,
PageHost, and Bootstrap CTests as applicable, plus local Windows exact-source
VS2022/x64/v143 Release packaging and independent Tester review. P9-20 remains
conditional on a suitable valid fixture; P9-21 follows P9-16's PrivateUsage
trend. Batch 4 is pushed after it closes and final Phase 9 gates pass.

### Historical build-folder and worktree state — 2026-11-24

The user requested emptying only C:\Git\ClassMngr-cpp\build after the build.
The approved script
artifacts/phase9/build-folder-cleanup/clean-build-folder.ps1 (SHA-256
B49DDAE27B956D584DA417EEB75D42E1E160342C5B4922068316038EE87EC4F1) failed its
preflight on an ACL-protected generated Resources directory, before deletion.
No UAC approval prompt was shown and no files were removed; 17 top-level
entries remain. Emptying it needs an actual administrator token.

Preserve unrelated user work: modified
plans/qt-rewrite-heavy-route-plan/sub-prep-class-information-memory-plan.md
and untracked $testLog, debug.log, p9-09-integration-output.txt. Do not stage
or revert these. The current pause handoff and P9-19 contract are intended for
a narrow docs commit/push. No Phase 9 implementation or validation is in
progress.

## Historical P9-17 handoff -- plateau remediation -- 2026-11-24

Deployment ID: phase9-windows-memory-hardening. Heavy for implementation and
local Windows validation; Light for Git. P9-17 remains open and uncommitted.
Preserve `$testLog`, `p9-09-integration-output.txt`, `debug.log`, PID 35864,
all prior route artifacts, and the standard `build/windows-x64-release` tree.

The exact-source VS17/v143 receipt
`artifacts/phase9/p9-17-exact-release-builds/20261123T171216444Z-10ad8ff10faf4280bee7aab5041897ff/release-build-receipt.json`
passed independent review. Source SHA `eedc28b3b50a9296267d37351757b628936be4779e567080cbdaade8bf088143`;
executable SHA `d8ea15ec884f8e615bbe902da739d8fe4582750d0e7ce232e97cd4fa40c698ad`.
The route/helper timestamp fix passed 69 validator tests, 4 fixture tests,
PowerShell 5.1 parsing, and independent review.

Latest route
`artifacts/phase9/packaged-next-p9-17-large-roster/20261123T172727262Z-c5489fce11ad4b8d898dcd935aa4b8b8/`
passed route/readback/database/natural-exit/file cleanup. All 460 Working Set
samples were below the 256 MiB target; maximum 227,966,976 B. Operation peak
223,801,344 B. Cold cleanup passed (baseline 227,966,976 B; return
142,843,904 B). Plateau cleanup failed: baseline center/envelope/upper bound
141,725,696/2,039,808/143,765,504 B; cycle 1 return 158,384,128 B, 14,618,624 B
above the bound; cycles 2–10 were below. Baseline drift was −2,598,502.4 B,
slightly outside the envelope. Diagnostic PrivateUsage rose from 198,451,200 B
at cycle 1 return to 348,467,200 B at cycle 10 and 352,763,904 B at final
re-entry while Working Set fell. This indicates growing committed bytes, not
who owns live allocations; no leak or allocation owner is established.

Next, assess a diagnostic-only matched filled/sparse fixture: keep the 100x156
grid, names, SQL row counts, same UIA actions, and three probe cells; blank the
other 14,997 custom values in the sparse arm. Compare private-byte and Working
Set deltas by load/edit/save/return stage. Keep the Working Set gates and
cleanup formulas unchanged; do not use this diagnostic in place of the normal
route.

VS Code CMake Tools configure-on-open failed against the separate
`build/windows-x64-debug` tree by selecting VS18 2026 and a missing `cl.exe`;
the VS17/v143 Release tree remains intact. The Windows base preset has no
generator/toolset, and `QT_MSVC_X64_PREFIX` is unset. Recommended remediation:
pin VS17/v143 in the Windows preset, set the documented Qt user environment
variable to `C:\Qt\6.12.0\msvc2022_64`, and use a fresh debug cache or clear only
the stale debug cache. No CMake or user-environment changes have been made.
P9-18 remains queued; commit per accepted slice and push after Batch 3 closes.

## Superseded handoff -- before the corrected P9-17 route -- 2026-11-24

Deployment ID: phase9-windows-memory-hardening. Route: Heavy for implementation
and local Windows validation; Light for Git. The exact-source VS17/v143 Release
receipt passed independent review and the first fresh ten-cycle route is
complete, but P9-17 remains open. Do not commit or push before accepted slice
gates. Preserve `p9-09-integration-output.txt`, `$testLog`, PID 35864, existing
route evidence, and `build/windows-x64-release`.

Route `20261123T162707040Z-d2a0dfa31bf44023ac03b55baa8845f5` used the accepted
receipt/source/executable hashes documented in the preceding handoff. The ten
cycles and database/readback checks passed, the process exited naturally with
code 0, and no workspace sidecars or temp files remained. Validator exit 1 was
caused by action 79 `close-main-window-naturally` lacking `completedAtUtc`; it
records `closeReturnedAtUtc` and successful natural process-exit evidence. The
close action occurs after `route.workflowCompletedAtUtc` by design; top-level
run completion is later. The route-local harness inventory omitted its
dot-sourced P9-14 helper. Keep the artifact immutable and unaccepted; source
changes require a new exact-source receipt and route.

Independent raw-sample calculations: 460 settled samples, 100 at or above the
strict 256 MiB target; maximum 309,858,304 B, below 471,859,200 B. Operation
peak 310,480,896 B, below the 536,870,912 B advisory limit. Cold baseline
240,717,824 B and return 263,516,160 B fail allowance by 22,798,336 B. Plateau
allowance 169,791,488 B fails on cycles 2–10; fitted return change is
142,282,528.6 B and baseline drift is −22,908,108.8 B. No allocation owner is
established. The helper timestamp and route inventory are being corrected;
then rebuild/revalidate and rerun locally. P9-18 remains queued until P9-17
closes. No GitHub validation.

The independent resource/observer review found no repeated font/resource
loads during cycles; an earlier full/reduced UIA comparison showed similar
return growth. Roster model-to-snapshot copies and text payload are plausible,
but accessibility-provider allocations, allocator retention, and a true leak
remain unproven. A matched filled/sparse payload comparison with identical
100x156 geometry/actions is the next diagnostic if cleanup still fails.

VS Code CMake Tools configure-on-open failed at 2026-11-24 02:02 while
targeting `build/windows-x64-debug`. It expanded `CMakePresets.json` but used
`Visual Studio 18 2026` and an absent VS18 `cl.exe` at
`C:/Program Files/Microsoft Visual Studio/18/Community/VC/Tools/MSVC/14.51.36231/bin/Hostx64/x64/cl.exe`.
The Windows x64 base preset specifies x64 but no generator/toolset. The failed
debug tree now has a VS18 cache; the verified `build/windows-x64-release` tree
remains VS17 2022/x64/v143 and is intact. The configure command also received
an empty `CMAKE_PREFIX_PATH`; `QT_MSVC_X64_PREFIX` is unset, though the Release
cache identifies Qt at `C:/Qt/6.12.0/msvc2022_64`. A durable fix is to pin
VS17/v143 in the Windows base configure preset, set the documented user-level
Qt prefix variable, and use a fresh debug cache (or clear only the stale debug
cache) before reconfiguration. No shared preset or user environment changes
have been made.

## Superseded handoff -- P9-17 before the fresh route -- 2026-11-24

Deployment ID: phase9-windows-memory-hardening. Route: Heavy for implementation
and local Windows validation; Light for Git. Preserve untracked
`p9-09-integration-output.txt`, `$testLog`, and unrelated PID 35864.

Policy remains: strict Working Set target <268,435,456 B (256 MiB), inclusive
ceiling 471,859,200 B (450 MiB), separate 536,870,912 B operation budget, and
required cold/plateau cleanup gates. P9-17 remains open; P9-18 is queued and
Batch 3 push waits until both slices close.

VS2022 Build Tools 17.14.37906.3 now has v143 14.44.35207 registered, x64
compiler 19.44.35230.0, and SDK 10.0.26100.0. The exact-source VS17
2022/x64/v143 Release build succeeded in the active standard console session
at Medium integrity without elevation. Its independently accepted v3 receipt
is `artifacts/phase9/p9-17-exact-release-builds/20261123T161233365Z-vs17-v143-current-source-release-retry01/release-build-receipt.json`.
It binds 2,422 files at SHA-256
`78a38f908b8b45a9b52a7ab0cf1f66f30af628eacfbdb05bd99bfc1bc6217077`; the
executable SHA-256 is
`b8278b445dfbd54c6cc7dc743349537c36f5a6a9968258e122bd5219c6302de7`.

The chronology validator passed 63 tests and independent review, covering
checkpoint/screenshot fallback, exact sample-window start, action ordering,
and cycle-10 return before final re-entry. The fresh local ten-cycle route is
assigned against the reviewed executable; its outcome is pending. The latest
completed memory route remains the prior normal run: max Working Set
380,026,880 B and operation peak 380,030,976 B; 380/460 samples missed the
strict target. Cold cleanup failed by 23,412,736 B and all ten returns exceeded
the reconstructed plateau bound. No allocation owner is established.

P9-18 preparation recommends one warm-up, five matched baseline windows, and
ten measured Bundang campus-map open/suspend cycles with process-bound UIA,
image, screenshot, and return-memory evidence. Start after P9-17 closes. Keep
source and docs uncommitted until P9-17 is accepted. No GitHub validation.
Preserve the standard build tree and the files above.

## Superseded handoff -- P9-17 open -- 2026-11-23

Deployment ID: phase9-windows-memory-hardening. Route: Heavy for implementation
and local Windows validation; Light for Git. Preserve untracked
`p9-09-integration-output.txt`, the failed test log `$testLog`, and unrelated
PID 35864. VS2022 Build Tools is now installed and verified: instance
17.14.37906.3, v143 toolset 14.44.35207, x64 compiler 19.44.35230, Windows
SDK 10.0.26100. Setup logs report success and no reboot required; the earlier
PowerShell wrapper returned 5002, which is not the installer result. The
standard console account uses a medium, non-elevated token; the inspection
shell `CodexSandboxOffline` (SID ending -1003) is separate.

Policy is unchanged: strict Working Set target <268,435,456 B (256 MiB),
inclusive ceiling 471,859,200 B (450 MiB), separate 536,870,912 B operation
budget, and cold/plateau cleanup gates. P9-17 remains open; P9-18 is queued and
Batch 3 push waits until both slices close.

The current source implements `RosterRepository::WindowSaveRowSource` to stream
snapshot cells synchronously into the repository within the existing
transaction. The current 2,422-file inventory before build-helper contract
edits has SHA-256
`fb4391a04bcbf6ac2f18c453ac6eb6a5f764e43a14131d07597d46e4224405fa`. Focused
validation passed: 5/5 CTest targets, the renamed Qt save test, 58/58 P9-17
Python tests, and PowerShell 5.1 parsing. The exact-source Release receipt
`artifacts/phase9/p9-17-exact-release-builds/20261123T035800Z-current-367/release-build-receipt.json`
matches this source but uses VS18/v145, so it is supplemental only.

Two v145 UIA route attempts, p9g and p9i, stopped before roster cycles at
`Open Teacher Profile`; neither has memory-gate results. Independent diagnosis
found a foreign-process hit-test HWND was rejected before its raw value/PID was
saved. The runner now records the HWND, PID, visibility, physical bounds, screen
point and root geometry before the unchanged fail-closed guards; it attempts a
failure-time screenshot. Its focused Python checks passed 55/55, PowerShell
parsing and native C# geometry compilation passed, and an independent Tester
confirmed the current PID, visibility, containment, stability and click guards
remain. A live failure screenshot is not yet verified. The normal 10-cycle
route still fails cold cleanup by 23,412,736 B and the independently
reconstructed plateau gate; no root cause or leak is established.

The builder, runner, and validator receipt chain currently accepts generic
Visual Studio generators and omits the toolset, so it cannot prove v143. The
Executor is tightening all three contracts and their tests, then will configure
the standard Release folder for VS17 2022, x64, `-T v143` and build under the
standard console user's medium, non-admin token. An independent Tester must
review the receipt before the 10-cycle local Windows route. Keep source and
docs uncommitted until P9-17 is accepted. No GitHub validation. Preserve
`build/windows-x64-release` and the unrelated files above.
## Superseded handoff -- P9-17 before stage diagnostic -- 2026-11-22

Deployment ID: phase9-windows-memory-resume-20261122. Route: Heavy for
implementation and local Windows validation; Light for Git. The user wants
standard-user work only. No admin token, ACL changes, or GitHub validation.
Preserve untracked p9-09-integration-output.txt and unrelated PID 35864.

Policy remains a strict <268,435,456-byte (256 MiB) Working Set target, an
inclusive 471,859,200-byte (450 MiB) normal-use ceiling, and separate
536,870,912-byte operation budget. Cold and post-primer cleanup gates remain
unchanged. Values under the ceiling by reclassification do not replace a
current-source acceptance route.

P9-17 remains open. Its latest complete normal ten-cycle route peaked at
435,896,320 B settled Working Set and 435,953,664 B operation peak. The route
was recorded under the prior 350 MiB ceiling; 370/460 samples miss the strict
target. Cold return failed by 22,261,760 B and every cycle return exceeded the
post-primer upper envelope (center 270,389,248 B; 409,600 B envelope). Baseline
drift was inside that envelope; process exit and sidecar/temp-file cleanup
passed. P9-18 remains queued; Batch 3 push waits until P9-18 closes.

Latest successful exact-source Release receipt before the post-delete change:
artifacts/phase9/p9-17-exact-release-builds/20261122T123245Z-p917-heap-final-audit/release-build-receipt.json
(source-tree SHA-256
1651a64458eff31820b8682bfa443de03aae30897181b00bdbe984be387b1ac4). The
four-arm diagnostic at
artifacts/p9/20261122T123519219Z-a2f5358d58e04aa6a1b56eecc6483803/comparison-manifest.json
recorded 40 heap events per arm; settled Working Set max was 327.7–349.5 MiB.
Default-heap cbAllocated grew about 41.5 MiB in reduced-observer arms and
54.7–54.9 MiB in full-observer arms from cycle 1 to 5. These diagnostic data
have no allocation-owner attribution and are not normal-route acceptance.

The old heap “released” event fired in the derived widget destructor before
owner deletion finished. Source now emits
roster-widget-after-delete-returned-after-child-destruction after delete
returns, and a focused test checks widget/child QPointer ordering. Independent
static review confirms the checkpoint carries no roster text. The full P9-17
Python tests pass 56/56, and the two PowerShell runner scripts parse in Windows
PowerShell 5.1. The updated-source Debug build succeeded for
ClassMngrNextPageHostTests and ClassMngrNextRosterEditorTests; focused CTest
passed 2/2 under SID `S-1-5-21-445605264-701173606-3743913551-1001`, Medium
integrity, non-Administrator, Session 1. The independent Tester audited the
saved logs and the QPointer assertions. Evidence is under
`artifacts/phase9/p9-17-exact-release-builds/20261122T161434055Z-post-teardown-focused-debug-link-fix/logs/`.
The first link attempt exposed a missing CMake source closure; the target now
includes `selected_class_editor.cpp` and `selected_class_analytics_model.cpp`.
The last 17-file snapshot hash reported by the Executor is
`e8e933e00d71658c073645c8a06284ed3a431096ac971ad2d678f4d798e7f60e`; the
independent audit confirmed current CMake and test-file hashes, but did not
find that aggregate hash in the run artifacts.

The user reports lower Linux/macOS RAM than Windows, with no matched numeric
comparison. Treat that as a hypothesis lead; private-memory fields differ by
platform. Windows UIA/accessibility or platform caches remain plausible, but
neither the platform cause nor a leak is established. The Executor is now
building the exact updated Release source and running matched five-cycle
full/reduced observer arms with the opt-in after-delete checkpoint. This is
diagnostic-only and not an acceptance route. No commit or push has been made
for P9-17.
## Superseded handoff - P9-07 navigation memory failure stage - 2026-11-18

Phase 9 remains In progress. Batch 1 is closed. P9-06 and P9-06R have valid
source-bound optimized local Windows x64 Release evidence, and both fail the
strict 262,144,000-byte normal-use memory limit. P9-06S independently measured
about 490 MB WS / 494 MB private added synchronously by registering the bundled
Inter TTC under Qt 6.12 DirectWrite. P9-06T found that six static Inter v4.0
faces register with a small memory increase, but those faces are version 4.000
rather than the bundled TTC's 4.001. A same-TTC GDI probe also uses little
memory, but changing Qt's global backend affects text rendering more broadly.
P9-06U verified exact-version v4.1 faces against the TTC for styles, Unicode
coverage, outlines, and horizontal metrics. P9-06V migrated production to the
six static faces, included the Inter OFL license in the package, and passed
the unchanged packaged P9-06 gate. Both empty and 96-class scenarios completed
301 samples. Their six gated WS points ranged from 199,380,992 to 207,187,968
bytes against the strict 262,144,000-byte limit. Phase 9 remains in progress.
P9-07 completed a valid three-cycle navigation and five-minute-idle trace, but
failed the strict limit at 26 checkpoints across two fixtures. Calendar
activation is the largest measured step; the allocation owner is not yet
proven and remediation is underway. P9-08 lifecycle/cleanup follows. Discovery
for the next batch is complete with ten queued Release-scenario candidates in
the current slice-batch tracker. The full Debug CTest exit check remains open.

- Final license-inclusive run
  artifacts/phase9/packaged-idle-memory/20261118T014537306Z-212490675a364c8fb30d334495d2f5f3/
  validated as valid/passed. Empty workspace WS checkpoints were 199,716,864
  startup-ready, 206,819,328 external-startup, and 206,180,352 at five-minute
  idle; 96-class values were 200,421,376, 207,167,488, and 206,553,088. The
  max idle WS was 207,187,968. Source fingerprint is
  `e717f47b15f8de5404ba55eac46ad37cdf88a367e147b355e9e98b3940d1ddb8`,
  cache hash `f71bc0c48c5bc5b5fab72c089ef2f4b7640a42e305e49161dace835523979e47`,
  and package hash `e0898b2e6517d8e26989982dad6daffc977f7ecbc65a7bc8ea4b9587c6aecc16`.
  The earlier passing run without the package license remains preserved but is
  not the accepted candidate.
- The package contains the six exact Inter v4.1 static faces and no TTC or
  alias, the unchanged Pretendard asset, and exactly one OFL license file
  (4,472 bytes, SHA-256
  `b3195af0fb14368d1b3b10fb9d3fe503b7163ea083859d2ee553bc74da07c320`). The
  gate validator requires all six successful, ordered TTF events and rejects
  a TTC alias while preserving the existing sampling and budget contract.
  Its focused suite passed 44/44; Phase 4 inventory tests passed 34 with one
  expected symlink-privilege skip.
- The valid P9-06 baseline run is
  artifacts/phase9/packaged-idle-memory/20261117T190410131Z-43f692fcd33b4a2a87cf12518dbf1386/.
  Both empty and 96-class fixtures opened successfully, each app emitted clean
  workspace-opened before startup-ready, completed 301 samples over about
  300 seconds, and exited normally. The validator reported validation=valid,
  runStatus=completed, budgetResult=failed; all six gated points exceeded
  262,144,000 bytes. See the Phase 9 progress log for per-scenario values and
  provenance hashes.
- The app was built as real MSVC optimized Release (/MD /O2 /Ob2 /DNDEBUG;
  69 app compile commands had /O2 and NDEBUG, none had /Od) using Qt 6.12.0.
  The Release cache, actual compile trace, package inventory, and portable
  PowerShell 7.7.0 runtime verification are preserved under
  artifacts/phase9/packaged-idle-memory/optimized-prerequisite-build-20261118T040000Z/
  and build/tools/PowerShell-7.7.0/.
- P9-06R run 20261117T210831970Z-bbf3d6cbbdb04455a541aba7a2175375 used
  commit e70ae0553dff97a6dd6689d707b76e8347675d84. Both fixtures completed
  301 samples with cadence gaps 0.975–1.030 seconds, clean exits, and stable
  source, cache, package, app, and Qt identities. Evidence validation returned
  validation=valid, budgetResult=failed, errors=[]. Its six WS points were
  680,534,016–688,103,424 bytes, less than 1 MB from the original baseline.
  Details and paired WS/private values are in the Phase 9 progress log.
- The Inter source asset is 13,172,948 bytes with SHA-256
  ea4e3d9970b9b6b566110a1b0e13635fe235280b83dd2443dcb3faca1e2456ef; the
  Pretendard asset is 6,739,336 bytes with SHA-256
  3090ccde0442bb347aa7685d9ba8b17436a60682df6e8f92a9a670de14056e22.
  P9-06R preserved ResourceLoader path, byte count, hash, 128 MiB bound,
  family/style checks, cleanup, and the unchanged Pretendard data route.
  Focused Windows x64 Debug ResourceLoader and Bootstrap CTests passed.
- P9-06S's first probe run
  artifacts/phase9/font-allocation-probe/20261117T220225631Z-9ff383b0a0944d9d8d36b6f38d689520/
  and the independent seven-repetition verification
  artifacts/phase9/font-allocation-probe/20261117T221147310Z-66cd20c5fc88415a852a17a5d7f15c7d/
  each ran 35 fresh processes: seven per no-font, Inter-only, Pretendard-only,
  Inter-then-Pretendard, and Pretendard-then-Inter scenario. The runner used
  packaged Qt 6.12.0 qwindows, the exact catalog-hashed fonts, and an optimized
  Release probe (/MD /O2 /Ob2 /DNDEBUG).
- Independent Tester validation passed all 35 process identities, x64/Qt/path
  checks, snapshot ordering, complete metrics, and completion records in the
  second run. It recomputed 203 operation deltas from raw snapshots and matched
  process-summary.jsonl; source fingerprints and font hashes matched.
  Median synchronous Inter registration was 489,877,504 WS / 493,740,032
  private bytes when registered alone, and about 489–490 MB WS / 493–494 MB
  private in either order with Pretendard. Pretendard's data-backed
  registration was 62,431,232 WS / 61,841,408 private alone and about 61–62 MB
  in either order. Inter family enumeration and startup-font application had no
  material immediate median delta at this precision; the later full
  QFontDatabase::families() query added about 5–6 MB WS.
- The packaged app requests six exact styles: Normal 400, Medium 500, DemiBold
  600, Bold 700, BoldItalic 700, and Black 900 upright. No Inter Display use or
  other Inter italic weight was found in production. The bundled Inter v4.001
  local OFL license has no explicit Reserved Font Name value.
- P9-06T final run
  artifacts/phase9/font-allocation-probe/20261117T232318887Z-7bb3c8eb1e274cb1991c64bdb2b6437f/
  completed 21 fresh processes, seven per arm, with stable source identity.
  Independent verification confirmed the three arms and all six styles; the
  clean PowerShell 7.7 rerun has the unchanged CSV header and no deprecated
  Export-Csv parameter. The packaged TTC under DirectWrite added 489,861,120
  WS / 493,707,264 private bytes. Six original Inter v4.0 static TTFs under
  DirectWrite added 6,287,360 / 6,213,632 cumulatively. The same TTC under Qt
  GDI added 405,504 / 0 bytes. The static files report version 4.000, unlike
  the TTC's 4.001; the GDI backend changes text rendering across Qt.
- The official Inter v4.1 release metadata reports version 4.001, matching the
  bundled TTC tag. P9-06U's independent run verified all six exact-version
  original static files and repeated the DirectWrite measurement. P9-06V
  integrated those files, packaged their license, and retained the strict
  sample protocol and memory threshold. The Phase 9 log records all source,
  archive, runtime, parity, and run hashes.

- The font-allocation probes do not construct the full app or idle for five
  minutes; they only localized the synchronous allocation. P9-06V's full
  package gate passes. P9-07's first route is valid but over budget, with
  26 strict-limit violations; the run proves zero loaded PDF bodies but does
  not prove the owner of the Calendar allocation. P9-07 remediation is active;
  P9-08 follows in Batch 2. The full Debug CTest exit check and Batch 3
  candidate discovery are recorded in the tracker. No GitHub validation is
  required or used.

The full handoff and current sequence are in the Phase 9 progress log and
current slice-batch tracker.

## Phase 9 Batch 1 closeout — phase9-windows-memory-hardening-20261117 — 2026-11-18

Phase 9 remains In progress. P9-04S is accepted, and this closeout records the
Batch 1 slice commit and single batch push. The next slice is P9-06 in Batch 2.

- Elevated local `cmake --build --preset windows-x64-debug` passed in 64.9s and
  compiled/linked the changed QtPdf session and test sources. The focused
  `ClassMngrNextPlatformQtPdfSessionReleaseTests` passed 1/1 in 10.999s. The
  fresh elevated unfiltered Windows x64 Debug CTest suite passed 620/620, zero
  skipped or not run, exit 0, in 1174.78s. Its current log is
  `build/windows-x64-debug/Testing/Temporary/LastTest.log`.
- The changed test defers a real `QPdfDocument::Status::Error` from
  `load(missingPath)` until `open()` returns, while the ResourceLoader stream is
  active. It verifies `FileNotFound`, release success, failed-document
  destruction and replacement, stream-release order, final Null state, and no
  timeout. The production close wait treats Null and Error as terminal before
  document destruction and stream release.
- The earlier malformed-PDF test drove installed QtPdf 6.14 to
  `Q_UNREACHABLE` before `open()` returned and before the queued session handler
  ran. Malformed-PDF parsing is not covered or claimed fixed. The previous
  hosted 619/620 run identified no subtest, so its cause and relationship to
  the local parser finding remain unconfirmed.
- The initial non-elevated local attempts were invalid due to generated
  resource and MSBuild FileTracker access denial. The accepted elevated runs
  passed without ACL changes or cleanup. The existing P9-05 source-bound
  package evidence is prior hosted evidence; no GitHub validation was run for
  this gate.
- Batch 2 discovery: P9-06 needs a locally packaged Windows x64 Release run for
  empty and representative workspaces, an app `startup-ready` checkpoint, and
  a five-minute idle sample. Enforce strict working set `<262,144,000` bytes
  only for complete valid evidence; preserve complete over-budget artifacts.
  Fresh Initial Setup remains advisory. No Phase 9 memory budget has passed.
  The [current batch tracker](../plans/qt-rewrite-heavy-route-plan/Current-Slice-Batches.md)
  and [Phase 9 plan](../plans/qt-rewrite-heavy-route-plan/10-Phase-9-Windows-Memory-Hardening.md)
  contain the complete gate.

## Phase 8/8a closeout — phase8_gate_close_20261117 — 2026-11-17

- Acceptance candidate `744e7ef1ffdb490205b60b8d6711b007c9bddccf` adds the
  Roster preview render-failure regression test. No production or package
  inputs changed.
- Hosted [Refactoring Baseline run 44001123251](https://github.com/papercutter0324/ClassMngr-cpp/actions/runs/44001123251)
  passed Windows x64 Debug with 618/618 CTests and Linux x64 Debug with
  621/621. Schedule, Roster, Speaking Standard/Advanced, and C53 output checks
  passed. C53 covered 17 pages per host with zero changed pixels and matching
  font provenance. Windows ARM64 Debug cross-build passed.
- The separate [resource-layout run 44001123277](https://github.com/papercutter0324/ClassMngr-cpp/actions/runs/44001123277)
  passed on macOS, Windows x64, and Linux. Existing Release package evidence
  remains source/package-equivalent: the `744e7ef1` change is test-only.
- The new `previewRenderFailureCleansUpGeneratedSession()` test passed in an
  isolated Qt 6.12 Ninja rebuild (580 steps), focused CTest 1/1, and the hosted
  Linux full suite. It verifies the visible error, no preview modal, and
  generated PDF/temp-directory cleanup. A direct local QtTest run passed.
- The source review found no remaining Phase 8 v2 boundary blocker. Previously
  stale tracker entries for feature font registration, Calendar ZIP reading,
  and PDF generation are implemented behind their ports. Phase 8 and Phase 8a
  are Complete. The unresolved local `286468ea` startup timeout was not
  reproduced hosted; retain the Phase 11 handoff without claiming a cause or
  fix. Retained historical visual/font warnings remain assigned to Phase 10.
  No warnings were suppressed.
- The focused local test emitted Qt's optional missing font-directory notice;
  it passed. The original protected Visual Studio build tree was not changed;
  the isolated Ninja build was used for the focused verification.

## Local Windows diagnostic — windows_phase8_exit_gates — 2026-11-17

- Current Windows source candidate `286468ea779a212bd43cd40a3866f38a2282d8dc`
  has clean stable provenance, configure/build pass, and full CTest 617/618.
  The single failure is the selector-unset subprocess timeout in
  `pdfLifecycleViewportPaintDiagnosticMatchesNormalAndSuppressedModes()`;
  it reproduces in an isolated rerun and its application-level cause remains
  unknown. The subprocess stays CPU-active, writes no output JSON, and emits
  empty stdout/stderr. A controlled restoration of the changed
  `src/core/theme_service.cpp` source did not resolve it.
- Schedule, Roster, Speaking, and supplemental C53 all pass. C53 covers 17
  pages with zero changed pixels; recorder tests pass 10/10. The recorder's
  own C53 call lacked `QT_MSVC_X64_PREFIX`, so only the supplemental run is a
  passing capture. Historical comparator: 41 target names registered, 40
  pass, startup target fails; prior target-only case remains unknown.
- QWARN set: 5 tagged QtTest events match prior Windows dispositions; 11 raw
  stderr lines from SubPrep Visual Capture (font directory and offscreen size
  hints) are separately recorded and assigned to Phase 10. Three QProcess
  warnings come from separate diagnostics and are not full-suite occurrences.
- This is a local diagnostic record only; it is superseded for candidate
  acceptance by the hosted results below. Evidence is under
  `build/windows-x64-debug/artifacts/phase8-windows-current-tree-286468ea-20261116/`.

## Current Deployment Handoff — windows_phase8_exit_gates — 2026-11-17

- Hosted current-source baseline run `43908745977` at docs-only commit
  `6aa3715acbd837eff71a0ebef3e58aab09fa0cbd` passed Windows x64 configure,
  clean Debug build, and 618/618 unfiltered CTests with no failures/errors/
  skips. All 41 historical Windows failure targets were registered and passed.
  Schedule, all Roster layouts, Speaking Standard/Advanced, and C53 passed;
  C53 covered 17 pages with zero changed pixels and verified font provenance,
  SQL text, and code mapping. Windows ARM64 Debug cross-build also passed.
- Current-source Windows x64 Release run `43908562397` passed installer,
  staged/installed package, checksum, and startup gates. The verifier checked
  394 manifest entries, 327 file hashes, 187 resource hashes, 22 license/SBOM
  files, and ten startup stages through `startup-ready`. Current-source hosted
  Linux passed 621/621 plus required outputs/C53. Current-source Linux Release
  package run `43939557328` passed final verification, with 521 manifest
  entries, 401 hashes, 187 resource hashes, 22 license/SBOM files, and a
  checksum-matched tarball. Together with the macOS universal Release result at
  `25190b33` (same source/package inputs; later changes were docs-only), this
  completes the current cross-platform Release package matrix.
- The local `286468ea` startup hang was not reproduced by hosted Windows; its
  local cause remains unknown and is handed to Phase 11 if it recurs. Preserve
  both records without claiming a fix.
  Windows warnings remain 5 tagged, previously dispositioned ClassAnalytics
  QWARNs plus 11 separate raw SubPrep visual-capture stderr lines assigned to
  Phase 10. Hosted bundles are under
  `build/hosted-run-43908745977-{windows,linux}/`.
- This earlier `6aa3715a` handoff is superseded by the `744e7ef1` closeout
  above. Phase 8a remains Complete with Phase 10/11 handoffs for historical
  diagnostics. See the Phase 8 and Phase 8a progress logs.

## Current Deployment Handoff — phase8-macos-windows-candidates-20261116 — 2026-11-16

- A clean Windows 11 x64 `windows-x64-debug` run at source candidate HEAD
  `3a6087780519002f2a77c4d95fd3482f8d63bb59` recorded clean/stable start/end
  provenance and passed configure, clean Debug build, and serial unfiltered
  CTest **618/618** (zero failures, errors, or skips).
- Schedule, all four Roster layouts, Speaking Standard/Advanced, and C53 passed
  their same-host output checks. C53 covered 12 Sub Prep and 5 Roster pages with
  zero changed pixels and matching font provenance. Five ClassAnalytics
  QWARNs were the already-dispositioned one Qt optional-font-folder notice and
  four offscreen `propagateSizeHints()` notices; none were suppressed.
- `python scripts/test_record_refactoring_baseline.py` passed 10/10 on Windows,
  including a mocked-process case where successful build plus failed CTest
  still runs C53 and records its outcome independently.
- Primary evidence is under
  [`phase8-windows-current-head-3a608778-20261116`](../build/windows-x64-debug/artifacts/phase8-windows-current-head-3a608778-20261116/)
  (46 files, 14,081,883 bytes); C53 evidence is under
  [`sub-prep-c53-20261115T203613426126Z`](../build/windows-x64-debug/artifacts/sub-prep-c53-20261115T203613426126Z/).
  Full details are in the [Phase 8 log](../plans/qt-rewrite-heavy-route-plan/09-Phase-8-Progress-Log.md#2026-11-16--windows-x64-debug-and-output-evidence-at-3a608778)
  and [Phase 8a log](../plans/qt-rewrite-heavy-route-plan/09.5-Phase-8a-Progress-Log.md#2026-11-16--windows-x64-current-head-exit-gate-evidence).
- A separate macOS candidate at `25190b3305dcd9bf92c31f3bf07078ddd4c78eca`
  passed the clean universal Debug build, 620/620 CTest, Schedule/Roster/
  Speaking/C53 output checks, and universal Release DMG verification. Its
  evidence is under
  [`macos-phase8a-gate-25190b33`](../build/macos-clang-debug/artifacts/macos-phase8a-gate-25190b33/)
  and [`macos-clang-release-next-package-25190b33`](../build/macos-clang-release-next-package-25190b33/).
  Full details are in the [macOS Phase 8 record](../plans/qt-rewrite-heavy-route-plan/09-Phase-8-Progress-Log.md#8718--macos-debug-output-and-release-verification-at-25190b33-2026-11-16).
- Windows candidate `3a608778` is an ancestor of macOS candidate `25190b33`.
  The macOS baseline therefore covers the merged source/build tree; the merge
  adds upstream evidence and gate documentation only. Windows verification
  predates the later `25190b33` changes, and Linux current-source evidence is
  still open. No hosted workflow or push occurred.

## Current Deployment Handoff — phase8-local-debug-ctest-20261115 — 2026-11-15

- Deployment `phase8-local-debug-ctest-20261115` ran entirely on the local
  Windows x64 Debug host; no GitHub Actions workflow was triggered. The work
  was verified atop base HEAD `aa0bac8078d65bdf75e1c716958a8cf5b1371650`,
  which matched `origin/Qt-Rewrite` before this commit. The local commit records
  the two test-file changes below; no push was made.
- The first Debug build stopped because the existing generated
  `build/windows-x64-debug/generated/ClassMngrNext/Resources` folder had 189
  files but no `resource-manifest.json`, so the resource baker correctly
  refused to overwrite output without verified ownership. It was preserved as
  `Resources.unowned-preserved-20261115`; its 187 direct resource hashes
  matched the inventory. The full `windows-x64-debug` preset build then passed
  after regenerating the catalog. A sandboxed MSBuild retry hit FileTracker
  `0x80070005`; the same full build succeeded outside the sandbox.
- The standalone `ClassMngrNextSubPrepVisualCapture` target had bypassed
  startup's bundled-font registration, causing PDF text-mapping validation to
  fail on Windows. Its test harness now keeps the verified bundled Inter and
  Pretendard resources registered during capture and routes Qt diagnostics to
  stderr; existing PDF and visual assertions remain. Two fixed one-second
  sleeps in the Bootstrap test now wait for bounded completion predicates,
  retaining the save/failure assertions and diagnostics. The focused Bootstrap
  case improved from 3.196s to 2.680s.
- After those edits, the full local Debug build passed and serial, unfiltered
  CTest passed **618/618** in 1,047.99s, with no skips. Full build and test
  logs are under `build/windows-x64-debug/phase8-final-build-elevated.log` and
  `phase8-final-ctest.log`. The prior elevated suite was 617/618 with only the
  Sub Prep capture failing; its repaired rerun passed at 11.57s.
- Nineteen tests exceeded 10s in the final run. The 183.60s startup/performance
  target and PDF, integration, large-fixture, and visual-capture workloads were
  judged proportionate; the Bootstrap waits were the only clear small
  coverage-preserving optimization. Detailed names, durations, and decisions
  are in the Phase 8 progress log. A source-level review found no material
  cross-platform issue in the test-only changes, but Linux/macOS runtime
  behavior was not exercised here. Phase 8 and 8a remain open pending their
  cross-platform evidence and remaining exit-gate work.

## Current Deployment Handoff — phase8-windows-x64-release-20261112 — 2026-11-12

- The official [Windows Release Build run 43156278197](https://github.com/papercutter0324/ClassMngr-cpp/actions/runs/43156278197)
  passed at commit `1d4cb7d1d0b4c762715ef887ced6e81f97a9d3d1` on `Qt-Rewrite`.
  Windows x64 job `130976853399` passed installer build, architecture and
  checksum verification, staged package verification, final payload
  extraction, silent install, installed package verification, and installed
  app startup through all ten stages ending in `startup-ready`.
- The Microsoft-signed VS 2022 v143 `vc_redist.x64.exe` was version
  `14.44.35211.0`, Authenticode `Valid`, SHA-256
  `CC0FF0EB1DC3F5188AE6300FAEF32BF5BEEBA4BDD6E8E445A9184072096B713B`.
  The final package verifier reported 394 paths, 327 SHA-256 hashes, 187
  direct resource hashes, and 22 license/SBOM files, then emitted
  `WINDOWS_PACKAGE_VERIFICATION_SUCCESS:x64`.
- Release artifact `ClassMngr-windows-x64`, ID `13916749851`, is 108,294,767
  bytes with archive digest
  `fbcbdd24a53dbaf99efb2b11955ed2c58aa6f8bae07af79e581e26f21484e7d0`.
  Final verifier log artifact `13917627426` has digest
  `bfa392fbeb246f0782b9a185cdd0b074ea37146fadeb901f56e6ba139ec69630`.
  Both were unexpired when checked; listed expiry is 2027-02-10. The archived
  run includes `ClassMngr-0.19.0-win-x64.exe`, its checksum, and package
  reports.
- A separate local Release attempt was incomplete: it produced an intermediate
  VS 18/v145 installer but could not run the pinned innoextract final verifier.
  It is not acceptance evidence. The official run completed the required
  stages; no source changes were necessary. No tracked changes from that local
  attempt were kept.
- The clean Windows Debug candidate at `bb37cf9` and Fedora Linux candidate
  at `e44f400c` remain recorded in the Phase 8a log. Native macOS work is still
  user-deferred; Phase 8 and the final cross-host review remain open.

## Current Deployment Handoff — phase8-8713-macos-exitgate-20261109 — 2026-11-09

- Heavy-route work on branch `Qt-Rewrite`, with Light for commits and push.
  Slice 8.7.13 is Linux-only; the macOS exit-gate candidate is separate.
- Hosted Refactoring Baseline run `42580405908` at SHA
  `666df4786ec48a0bf9fe285727ae073036ac4984` failed full CTest on macOS
  (11/620), Windows x64 (41/618), and Linux (20/619). Every baseline report
  says the checkout was dirty at both boundaries and its source fingerprint
  changed, so retain the outputs as diagnostic evidence only.
- Schedule passed on macOS and Linux but crashed on Windows with
  `0xc0000409`; all four Roster cases passed on all three hosts; Speaking
  passed on macOS, failed on Linux, and was incomplete on Windows. C53 capture
  was skipped on all hosts because the baseline step failed. Separate Windows
  C53 run `42580406156` passed at the same SHA.
- The retained inventories cover all 72 failed CTest target observations and
  2,333 macOS, 5 Windows, and 2,077 Linux QWARN occurrences. JUnit warning
  counts are not added because they repeat/subset `LastTest.log`. Exact
  warning bodies, test contexts, and available failure slots are versioned
  under `docs/qt-rewrite/phase8a/evidence/`.
- Same-SHA Linux and macOS Release package runs, Windows ARM64 Release, and
  Phase 4 resource layout passed. Windows x64 Release failed before configure
  when vcpkg download returned HTTP 504; no package artifact exists.
- The Phase 8 exit gate remains open. The Phase 8a plan starts with source
  provenance and independent C53 capture orchestration, then has separate
  macOS, Windows, and Linux batches. The Phase 8a plan/inventory commit is
  `7083bb7ea9f4d3eec3fe225742055480d043c474`; the separate Phase 8 history
  move is `2d11d3eb6729cd8e768ac1ef4dead3770245d6cf`. Both are pushed to
  `origin/Qt-Rewrite`, together with the final deployment handoff update. The
  next implementation work begins with Phase 8a Batch 1.

## Prior Deployment Handoff — configurable-roster-rows (implementation complete)

- Heavy-route feature work on branch `Qt-Rewrite`. The Legacy and Next
  Preferences dialogs now share saved settings for maximum roster rows (default
  25, range 1–100) and visible-row policy (Display All by default; optionally
  retain 5, 10, 15, 20, or 25 blank rows after the last populated row). Values
  above 40 prompt only when the previously saved maximum is 25 or lower.
- The configured capacity applies to roster editing and Speaking Evaluation.
  Populated saved rows outside the active maximum remain stored and return when
  capacity is raised. AI batch selection can cover up to 100 students, while
  each AI prompt remains limited to 25 students. Fixed print templates retain
  their 25-row By Day/Daily and 23-row Per Class-with-Extra-Info capacities and
  show an included/omitted confirmation before output.
- A clean isolated Ninja build completed 873 steps. Resource inventory
  validation and all five changed translation builds passed. The bounded 38-
  test set first passed 35/38; after correcting two stale 25-row assertions,
  both affected targets passed independent rechecks. All feature-specific cases
  passed. Combined split-run evidence is 37/38; the remaining
  `preferencesRouteRetranslatesActiveClassesNavigator` Qt assertion (`visual
  != -1`, Qt 6.12 `qheaderview.cpp:1287`) was reproduced on unchanged `HEAD`
  `d9b94aa3` with the same MSVC/offscreen environment and is pre-existing.
  The complete 38-test suite was not rerun after the two test updates.
- `git diff --check` and `python scripts/phase4/generate_resource_inventory.py
  --check` passed. No commit or push was requested.

## Prior Deployment Handoff — phase75_windows_elevated_capture (Windows capture complete)

- Heavy route; branch `Qt-Rewrite`. The pending CMake generator fix and the
  W7.5.1, W7.5.2, and Windows capture work were committed as separate slices;
  this branch is included in the requested final push.
- Shareable Windows evidence for W7.5.1–W7.5.3 is indexed in the [evidence
  directory](../evidence/windows/README.md); each bundle includes its own
  README and checksum manifest.
- W7.5.1 records the focused Windows x64 Sub Prep output result: pages 1–10
  matched the semantic oracle, pages 11–12 differed in teacher assignment, and
  all five roster pages matched. It transfers the unresolved page-break
  decision to Phase 10; the comparator and accepted Phase 0–7 statuses remain
  unchanged. The raw PDFs, workflow trace, comparisons, screenshots, and run
  records are tracked in the [W7.5.1 evidence bundle](../evidence/windows/w7.5.1-output-sub-prep/README.md)
  with a checksum manifest.
- W7.5.2 used source SHA
  `9f59e68992b753bed1cad4546808fc708573b559`. Configure passed with
  `BUILD_TESTING=ON` in 238.031 seconds. The clean-first all-target Windows x64
  Debug build timed out after 7,200.108 seconds (exit 124), with 485 project
  outputs recorded and no compiler diagnostic. CTest did not run; the Phase 5
  names/outcomes are therefore unconfirmed on current source. CMake selected
  SDK 10.0.28000.0; 10.0.26100.0 was separately added to PATH. Full details
  and evidence paths are in the [Phase 7.5 plan](../plans/qt-rewrite-heavy-route-plan/08.5-Phase-7.5-Cross-Platform-Follow-Ups.md).
  Selected baseline, toolchain, comparison, status, and launcher records are in
  the [W7.5.2 evidence bundle](../evidence/windows/w7.5.2-current-debug/README.md).
- W7.5.3's F598 marker-metrics source slice is committed as `fe25e2ff`. Its
  bounded Release build and focused serializer test passed; the supported F563
  dry run passed with all three owners and eight numeric fields at each ordered
  marker, hash-bound acknowledgments, and valid sample timing.
- A fresh elevated F564/WPR capture at
  `fe25e2ff7a82b8da34d970a3591b64b3065aeb9e` passed. The 56,623,104-byte ETL
  SHA-256 is
  `9a6301e0a68ce3947362b4107fb62d9856ed7a35c4b7d39e10fe323635b3eca2`. The
  raw ETL, fixture snapshot, token pre/postflight records, and capture sidecars
  are tracked in the [W7.5.3 evidence bundle](../evidence/windows/w7.5.3-f564-f598-capture/README.md).
  Independent review resolved `ClassMngr.exe main`, `qtEntryPoint`,
  `PageManager::showPage`, and `PageManager::ensurePage` against the matching
  app PDB. The three F598 owners and eight numeric fields are present at every
  checkpoint, including `after-view-destroyed`; all three acknowledgments bind
  the complete marker hashes. F579 and F598 are separately resolved by this
  evidence.
- xperf reported two invalid events (#129117 and #129118, PID 4248) and a
  processed-reference mismatch (406,489 total data counts versus 359,697
  processed references). These parser diagnostics limit completeness claims;
  they are not event or stack counts and do not negate the directly resolved
  ClassMngr frames. The F598 fail-closed branches were reviewed, but no focused
  negative-injection test was added. Heap allocations are not the Phase 9
  working-set measurement, and no heap pass threshold was defined.
- The Windows W7.5.3 work is complete. W7.5.2 remains incomplete because its
  full Debug build timed out before CTest, and the page-break decision remains
  assigned to Phase 10. Do not describe all Phase 7.5 follow-ups as complete.
  Full evidence and remaining platform work are in the [Phase 7.5
  plan](../plans/qt-rewrite-heavy-route-plan/08.5-Phase-7.5-Cross-Platform-Follow-Ups.md).

## Current Deployment Handoff — phase6-shared-ui-20261026 (complete)

- Heavy route; branch `Qt-Rewrite`. Phase 6 is complete at F1528; Phase 7 is
  next and has not started. Batch 1 (F1514–F1527) was pushed at `a3ff4d1c`.
  Batch 3 discovery found no further Phase 6 slices.
- F1528 adds an opt-in resident row window with a fixed capacity for the
  windowed lifetime, qint64 logical offset/total metadata, in-place reset, and
  old-generation release. Staff Directory remains unwindowed because its save
  path enumerates all rows. The incremental macOS Debug model and Staff
  Directory regression CTests passed 2/2.
- The model test visits 257 windows across a synthetic 16,387-row source with
  a 64-row resident cap, checks valid metadata above `INT_MAX`, and proves
  rejected capacity changes preserve active state. The window model bounds
  supplied resident rows; feature code owns loading each window and saving the
  complete source.
- F1527 added reviewed English/Korean shell baselines in Light and Dark themes
  at 1024×720, 1× scale. Its focused Bootstrap, ThemePresenter, Navigation,
  and PageHost CTests passed 4/4.
- The Phase 6 exit gate is recorded in the
  [Phase 6 plan](../plans/qt-rewrite-heavy-route-plan/07-Phase-6-Shared-UI-Rewrite.md).
  No full suite, cross-platform build, native-window review, or packaged memory
  measurement ran; Phase 9 owns the packaged Release memory gate.

## Historical Deployment Handoff — phase5_startup_bootstrap_rewrite_20261026 (complete)

- Heavy route; branch `Qt-Rewrite`. Phase 5 passed its documented exit gate
  at implementation head `6bbff54abc524723e23911d65130b1b198dde2b3`.
  F1501–F1513 are complete and pushed. Phase 6 is next.
- macOS Debug: eight-target incremental build passed; focused CTest 5/5,
  startup dependency boundary 1/1, resource-pack QtTest 12/12, and eight direct
  startup/workflow selectors passed without skips. The Next catalog and legacy
  manifest contain no splash pack; the tracked PNG remains Phase 4 audit input.
- Windows Release x64/ARM64 passed. The packaged x64 startup smoke checked one
  completion event, ordered page/window/completion checkpoints, and no splash,
  resource-system, or progress fields. The Phase 4 resource-install matrix
  passed on macOS, Windows x64, and Linux x64. See Actions runs
  [40301659949](https://github.com/papercutter0324/ClassMngr-cpp/actions/runs/40301659949)
  and [40301659977](https://github.com/papercutter0324/ClassMngr-cpp/actions/runs/40301659977).
- The Linux and Windows Debug full CTest suites did not pass: 11 and 14 broad
  failures/timeouts, respectively. Linux `ClassMngrStartupPerformanceTests`
  passed in 40.67 seconds; the Windows target timed out at 120 seconds after
  emitting startup metrics. Windows had zero `0xc0000135` failures after the
  CTest Qt DLL path fix. One separate Next DocumentCatalog source test expects
  a legacy member renamed in Phase 4 commit `34926f4b`; independent review
  found it stale and outside startup. These results are not described as a
  full-suite pass. See [run 40301659920](https://github.com/papercutter0324/ClassMngr-cpp/actions/runs/40301659920).
- Durable phase evidence is in the [Phase 5 plan](../plans/qt-rewrite-heavy-route-plan/06-Phase-5-Startup-and-Bootstrap-Rewrite.md),
  [Start Here](../plans/qt-rewrite-heavy-route-plan/00-Start-Here.md), and
  [current batch tracker](../plans/qt-rewrite-heavy-route-plan/Current-Slice-Batches.md).

## Historical Deployment Handoff — classmngr-phase4-respack-20261025 (complete)

- Phase 4 completed at `277de9057168e67dc0b9ebc2e39719acc204a60f`; run
  [40224983452](https://github.com/papercutter0324/ClassMngr-cpp/actions/runs/40224983452)
  passed on macOS, Windows x64, and Linux x64.
- Each platform passed the 193-file staged resource audit (187 SHA-256 checks,
  five QM files, two QML keys) and resolved its expected install root. macOS
  layout tests passed 3/3; Windows and Linux each passed 8/8, including the
  Windows real-symlink containment check.
- Portability fixes protect packaged resource bytes and Calendar QML from text
  conversion, explicitly box the 64-bit QVariant value as `qlonglong`, and use
  `CreateSymbolicLinkW` for Windows containment fixtures. Rendering parity
  remains a Phase 7/10 gate; legacy RCC removal remains a Phase 12 gate.

## Historical Deployment Handoff — phase3_resume_oct24_followup (complete)

- Heavy route; branch `Qt-Rewrite`. This continuation accepted F1417 and
  F1418, completed and pushed Batches 6 and 7, and recorded two complementary
  Batch 8 discovery scans with no other eligible slice. Phase 3 remains In
  Progress and its exit gate is not closed. No batch or candidate is active.
- F1417 moved the roster-availability read transaction behind
  `WorkspaceStore` at source/acceptance commit `1a42b6ad`; its focused
  Application query and Platform port CTests passed 2/2. F1418 moved the
  active workspace save commit into `WorkspaceStore::commit()` at
  `7e9760f3`; the focused Workspace port and DataService lifecycle CTests
  passed 2/2. Incremental macOS Debug builds passed for the affected targets.
  No full, UI, or cross-platform suite ran, and no commit-failure injection
  was run.
- Batch 6 receipt/discovery documentation commit `8b6ed541` and Batch 7
  receipt/discovery documentation commit `136b7236` were pushed. The second
  scan pair excluded the DDL-shape/all-index test gap because no production
  behavior change was identified. `DataService::save()` has no ordinary
  production caller. The backlog remains open; reevaluate if new production
  callers or persistence boundary gaps appear. Detailed evidence is in the
  [Phase 3 plan](../plans/qt-rewrite-heavy-route-plan/04-Phase-3-Persistence-Rewrite.md),
  [progress log](../plans/qt-rewrite-heavy-route-plan/04-Phase-3-Progress-Log.md),
  and [current batch tracker](../plans/qt-rewrite-heavy-route-plan/Current-Slice-Batches.md).
- Before the main-owned closure docs, `Qt-Rewrite` was clean and synchronized
  at `136b7236`; the final read-only Git handoff will inspect the closure tip.

## Historical Deployment Handoff — phase3_resume_oct24 (complete)

- Heavy route; branch `Qt-Rewrite`. This continuation accepted F1414–F1416,
  completed Batch 5 (19/19 slices), and pushed it. Phase 3 remains In Progress;
  its exit gate is not closed. The implementation tip is `61d1fc9f`; the
  source/acceptance push reached `5725e723`; follow-up push-receipt commits
  `8d74cf7a` and `ea91cb64` were also pushed.
- F1414 migrated the Teacher Import latest-source-date read to WorkspaceStore;
  missing/malformed dates remain absent and existing errors remain unchanged.
  F1415 migrated Schedule Import snapshot reads; F1416 migrated Schedule
  Import apply. Existing application, repository, and UI behavior remains.
  Detailed facts and commits are in the [Phase 3 plan](../plans/qt-rewrite-heavy-route-plan/04-Phase-3-Persistence-Rewrite.md)
  and [progress log](../plans/qt-rewrite-heavy-route-plan/04-Phase-3-Progress-Log.md).
- Focused CTests passed for each slice: F1414 2/2, F1415 2/2, and F1416 2/2.
  Incremental macOS Debug builds passed for each affected Platform target;
  no full suite, UI suite, or cross-platform build ran.
- Two complementary scans at F1415 found no new active Next persistence
  candidate; another pair focused on broader `FeatureServices`/`DataService`
  paths also found none. There is no active batch. Reopen discovery if
  production callers are added or service composition changes. The Phase 3
  tracker records this continuation point.
- The final read-only remote check before this handoff found `Qt-Rewrite`
  clean and synchronized at `ea91cb64`; no source or test changes remain.

## Historical Next Entry Point — phase3_resume_oct24_followup

At that earlier handoff, Phase 3 remained In Progress, with no active batch
or eligible next candidate from current-source discovery. Resume discovery
if a production caller reaches the compatibility fallback or
`FeatureServices` composition changes; otherwise continue from the
[Phase 3 plan](../plans/qt-rewrite-heavy-route-plan/04-Phase-3-Persistence-Rewrite.md)
and [current batch tracker](../plans/qt-rewrite-heavy-route-plan/Current-Slice-Batches.md).

## Historical Deployment Handoff — phase2_qt_rewrite_20261022 (complete)

- Heavy route; branch `Qt-Rewrite`. Phase 2 is complete. Gate 1 and Gate 2
  satisfy their exit criteria. Batch543 was pushed without force from remote
  base `2d324b08` through `4f965da5`. Follow-up documentation pushes recorded
  the deployment handoff (`4f965da5..45ac83c6`), corrected the legacy mapping
  status (`45ac83c6..be770863`), and added final focused verification
  (`be770863..646ad678`).
- Batch543 includes F1316 `11ee8d80` (Sub Prep generation planning), F1317
  `28f77666` (Class Details rejects canonical validation-context read errors
  or mismatches), and closeout docs `4f965da5`. The user's F1103 decision was
  implemented and independently verified. Phase 2 parity decisions, gate
  evidence, and limits are in the [phase plan](../plans/qt-rewrite-heavy-route-plan/03-Phase-2-Domain-Model-and-Application-Contracts.md)
  and [progress log](../plans/qt-rewrite-heavy-route-plan/03-Phase-2-Progress-Log.md);
  the [slice-batch tracker](../plans/qt-rewrite-heavy-route-plan/Current-Slice-Batches.md)
  has no active batch.
- A current-source audit confirmed the named Phase 2 deliverables and exit
  criteria. It found the legacy mapping's F1314 schema-policy note stale; the
  note now records the verified schema-v6-only policy, and prior gate-status
  statements are identified as historical. Broader legacy feature migration
  and Sub Prep memory acceptance remain outside this phase.
- Fresh focused checks passed: the three app-less gate CTests (3/3), F1316
  validation CTest (1/1), both required weekday-scope page selectors, the typed
  plan package-service selector, and F1317 CTest (1/1, 27 QtTest cases). The
  macOS run was incremental, not a clean build or full suite.
- The incremental 169-target audit built 168/169 targets; 167/170 selected
  registrations passed. One Schedule Import review-readiness target did not
  compile because its test uses raw-string initialization after the typed-key
  API change; three tests have stale `2147483648` invalid-ID expectations. No
  stale test assertions were changed and no full suite ran. The F1316 macOS
  golden-text mismatch was not rerun; controlled comparison found it unrelated
  to the slice. F629's Windows x64 requalification remains separate. The next
  milestone is Phase 3.

## Historical handoff - phase2_resume_20260929 (F384)

- This earlier handoff was paused following the user-requested F384 acceptance
  commit. F371 and F382-F384 were accepted; Batches 11 and 12 were complete and
  Batch 13 was active. Gates 1 and 2 remained Partial.
- F384 added an offscreen Calendar Preferences Restore Term Defaults test and
  a focused CMake target; no production files changed.
- Independent current and exact
  `fe24d66bbc9045f71d8af7f43b092501e831a60f` baseline verification passed:
  configure/build succeeded, focused CTest 1/1 and direct QtTest 3/3 on each.
  Normalized transcript SHA-256:
  `5a9eff69b7c24c261eef4e24d6d4a59fcc47ee285ac3d5128219039daffbad7c`.
- Restore stages the 2026 term defaults, enables linked schedules, and disables
  the linked Middle School fields; persisted schedules remain unchanged until
  a separate save. F387 event reset and Save behavior were excluded.
- F386-F390 remained provisional and unselected at that stop point.
## Local macOS Phase 1 Validation — 2026-09-18

- On macOS 27.0 arm64 with Qt 6.12.0, the Debug universal build passed for
  ClassMngr and ClassMngrNext. Source ownership passed for 654 handwritten
  files; both executables passed arm64/x86_64 and macOS 14.4 minimum-version
  checks, and ClassMngrNext remained linked only to Qt Core.
- The Release installer command completed and created the universal DMG.
  Signing, hdiutil verification, 92 bundled Mach-O architecture/minimum-version
  checks, the resource check (6 RCC packs, 7 runtime IDs, 7 references), and
  the build report passed. Qt's deployment scan printed missing dependency
  paths for optional Mimer, ODBC, and PostgreSQL SQL drivers; the deployment
  postamble removes those drivers, and the staged app contains only
  libqsqlite.dylib. Signature replacement notices and hdiutil's deprecation
  warning were nonfatal.
- The first full CTest run in the restricted Codex environment reported
  62/67. Three UI tests passed on focused reruns, and the updater test passed
  with normal loopback access. The InitialSetupWizard target then passed 4/4
  under CTest with normal macOS service access, retaining its offscreen
  platform. In the restricted run, its first test aborted at wizard.show()
  with NSInvalidArgumentException (`NSBundle initWithURL:nil`, SIGABRT 6):
  Qt's macOS QWizard background lookup asks LaunchServices for
  com.apple.KeyboardSetupAssistant, and the restricted process receives a nil
  URL. A later fresh isolated macOS universal Debug configure and 656-step
  build passed on the current working tree. The complete 67-test CTest suite
  then passed 67/67 with normal macOS service access in 67.70 seconds. The
  restricted rerun's five failures were caused by LaunchServices, display, and
  loopback restrictions; the corresponding tests passed in the normal-service
  run. The passing JUnit report and CTest log are in
  `build/phase1-macos-debug-local-20260918/Testing/normal-services.junit.xml`
  and `Testing/Temporary/LastTest.log` under that build directory. The
  executables both contain arm64/x86_64 slices and target macOS 14.4;
  `ClassMngrNext` links Qt Core only.

- The baseline runner now applies its explicit `--build-dir` to both CMake
  configure and build commands. This allowed the clean local run to use an
  isolated directory without replacing the earlier preset build's test logs.
  The hosted workflow now has one bounded macOS rerun when a failed first
  attempt publishes no baseline report artifact. Published test failures stay
  failed without a retry. The workflow change has not yet run on GitHub.

## Next Entry Point

Slices 1.1-1.6 are committed; the latest hosted baseline run
`35424488211` passed Windows x64 Debug 66/66, macOS universal Debug 67/67,
Linux x64 Debug, and the informational Windows ARM64 cross-build on commit
`0883009d`. The Phase 1 Build Quality, Dialog policy, and Release workflows
also passed. Phase 1 is closed; the next entry point is the Phase 2
application use-case contract over the new domain types.

## Historical Deployment Handoff — linux_phase0_phase1_20260919 (paused)

The user requested Linux Phase 0 and Phase 1 follow-up. The original Phase 0
official exit gate remains Windows x64 plus macOS universal; this work adds a
supplemental Linux x64 baseline without changing that gate.

- Commit `749c9ba6` adds `scripts/phase0/run_phase0_evidence_linux.py`, Linux
  validator support, runner tests, and an opt-in hosted workflow. The workflow
  installs `xauth`/`xvfb` when requested, consumes the staged Release package,
  and uploads bounded evidence. Runner tests passed 9/9; validator self-tests
  passed 17/17; Python compilation, workflow YAML parsing, and diff checks
  passed.
- The local Linux x64 Release package and Debug route harness built. The
  packaged run used the staged Qt xcb plugin. This sandbox cannot create the
  root-owned `/tmp/.X11-unix` directory required by Xvfb, so the package smoke
  and all 24 route attempts exited before app startup. Validation reports
  0/24 passing, 24 failed, 0 skipped. No Linux route baseline pass is claimed.
  The hosted opt-in workflow was not run because GitHub access was unavailable.
- Commit `898cd3fc` fixes Linux process-memory snapshots. `QFile::atEnd()`
  treated procfs files reporting size zero as exhausted, so the parser did not
  read `/proc/self/status`. The implementation now reads until `readLine()`
  returns empty; tests cover an injected procfs root, conversions/fallbacks,
  unavailable RSS, and live sampling.
- Independent checks passed `ClassMngrProcessMemorySnapshotTests` and
  `ClassMngrStartupPerformanceTests` (1/1, 43.44 seconds). Full Linux CTest
  passed 66/67; `ClassMngrUpdaterTests` had 11 loopback listener failures
  because local socket creation returns `EPERM` in this sandbox. Build,
  resource checks, build report, and `ClassMngrNextLaunch` passed. The local
  `clang-format`, `clang-tidy`, and `actionlint` tools were unavailable; PyYAML
  parsed the changed workflows. These results are local, not hosted CI.
- The last repository-recorded hosted Linux Debug run was 65/66 on commit
  `57f5dff6`; it failed the same startup memory availability check. GitHub
  queries could not verify runs after the current September 19 source. The
  previous hosted Linux Release run is historical evidence only.

## Next Entry Point

Push the two code commits only with user authorization. On a host with a
working Xvfb display socket, manually run the Linux Phase 0 baseline workflow
and retain its evidence artifact. Rerun the Linux Debug CTest suite on a host
that permits local sockets, then record hosted results separately. Do not
revise the completed Windows/macOS Phase 0 gate based on the supplemental
Linux attempt.

## Current Deployment Handoff — windows_macos_recent_commit_repair_20260919

- The user reported Windows and macOS builds failing after a recent commit.
  The failing hosted run logs were unavailable: the local GitHub token was
  invalid, network access blocked run queries, and no matching artifacts were
  present locally.
- Root cause: commit `898cd3fc` added
  `tests/process_memory_snapshot_tests.cpp` to a Linux-only test target, while
  `cmake/source_ownership.cmake` inventoried all test sources on Windows and
  macOS. CMake then failed configure with that file reported unassigned.
- The fix excludes the Linux-only source from non-Linux ownership inventory;
  Linux still inventories and assigns it to `ClassMngrProcessMemorySnapshotTests`.
- Local Windows x64 Ninja/MSVC Debug configure validated 653 source owners; a
  clean build passed 649/649 steps, and CTest passed 66/66 in 112.05 seconds
  with VS18/MSVC 19.51 and Qt 6.12. Independent clean configure validation
  passed and `git diff --check` passed. The VS17/VS2022 shipping toolchain was
  unavailable locally.
- Darwin follows the same non-Linux inventory branch by source inspection,
  but no native macOS/Xcode build or post-fix hosted run was available. The
  repair is committed locally; no push was made.

## Next Entry Point

Phase 1 hosted acceptance is closed. Continue Phase 2 with the first
application use-case input/output contract; keep the paused Linux follow-up
separate on a host with Xvfb and loopback access.

## Current Deployment Handoff — phase2_domain_contract_kickoff_20260919

- The hosted `Refactoring baseline` run `35424488211` passed all matrix jobs on
  commit `0883009d`, including macOS universal Debug 67/67 and Windows x64
  Debug 66/66. The Phase 1 Build Quality run `35424488214`, Dialog policy run
  `35424488244`, and the Windows, macOS, and Linux Release runs also passed.
  Phase 1 is closed; Linux and Windows ARM64 remain informational.
- The first Phase 2 slice is implemented locally. `ClassMngrNext::Domain`
  owns `src/next/domain/domain_types.h` and
  `src/next/domain/operation_result.h`; both are standard-library-only
  headers and are explicitly recorded by source ownership.
- `ClassMngrNextDomainContractTests` covers typed IDs and structured results
  without constructing a `QApplication`. The Windows Debug target and
  `ClassMngrNextLaunch` passed after reconfiguration.
- Next entry point: add the first application use-case input/output contract
  over these domain types, then map it to a deterministic test boundary.

## Current Deployment Handoff — async_prompt_title_20260919

- Goal: repair the asynchronous prompt test-driver snapshot so
  `PromptRequest::title` is preserved in the visible `QMessageBox` without
  changing workflows or weakening the 67-test suite.
- The Executor changed only
  `src/ui/shared/dialogs/user_prompt_service.cpp`: synchronous and
  asynchronous acknowledge prompts share configuration, and the requested
  title is reapplied to the actual widget after button setup and before
  `exec()`/`open()`. The driver still snapshots `windowTitle()`.
- Independent verification passed `ClassMngrDialogServicesTests` (1/1), the
  direct async test (3/3), synchronous/shared-policy coverage, and
  `git diff --check`. A complete local CTest run passed 62/67; the five
  failures were unrelated no-screen GUI and updater local-port restrictions.
  Only non-fatal `propagateSizeHints()`/font-alias warnings remained in the
  passing dialog tests.
- Commit `0883009d` records this production fix; the hosted baseline and
  release workflows passed on that source. A later local Phase 2 contract
  slice is recorded separately above.

## Historical Handoff — phase2_action_registry_persistence_20260923

- The user requested a pause, a handoff, a commit, and a push after the
  current Phase 2 work. The three slices completed in this continuation are
  committed as c30f13e0, 7caef52e, and df8202ed.
- Theme persistence now uses the typed ThemePreferencesPort and retains the
  options/theme values Dark=0, Light=1, and SystemDefault=2. The generic
  OptionState SettingsManager fallback and settings-key constructor argument
  were removed after all eight ActionRegistry states received typed callbacks.
- File-dialog directory preferences now use a Qt-free Application port and a
  QSettings Platform adapter. The adapter retains all eight existing
  file-dialog/directories/<purpose> keys and purpose slugs. QtFileDialogService
  receives the Application port; main constructs the adapter and service
  before MainWindow. The test-service override remains available. CMake source
  ownership and the Application dependency on ClassMngrUiShared are explicit;
  UI has no Platform dependency.
- Independent verification passed ClassMngrNextPlatformSettingsManagerThemePreferencesPortTests
  and ClassMngrAiCommentOptionsTests (2/2); ClassMngrAiCommentOptionsTests
  and ClassMngrStartupVisualSettingsTests (2/2); then ClassMngrDialogServicesTests
  and ClassMngrNextPlatformQSettingsFileDialogDirectoryPreferencesAdapterTests
  (2/2). The final configure validated 840 handwritten sources and Next target
  assertions. ClassMngr and both focused test targets built; git diff --check
  passed.
- The file-dialog home-directory fallback assertion runs only when
  QStandardPaths returns an empty writable location. Verification did not
  force that condition. No hosted cross-platform run was performed.
- Two independent scans found no other live direct application preference
  persistence candidate. Unused legacy settings helpers and a read-only
  PowerPoint registry probe remain outside the migration scope.
- This handoff recorded the pause state at that time. Later user requests
  resumed Phase 2 with one commit per slice; the current continuation below
  supersedes its next-step note. Keep the Linux Phase 0 follow-up separate.

## Current Deployment Handoff — phase2_contract_slice_resume_20260923 (complete)

- Added `src/next/application/sub_prep_schedule_summary_query.h`, a Qt-free
  schedule-scope query over typed visible class IDs, weekdays, and regular or
  intensive mode. It uses an injected read port and the existing
  `ClassSummaryProjection`; request validation, empty visibility, projection
  bounds, deterministic ordering, out-of-scope rows, selected details, and
  structured read failures are explicit.
- Added app-less coverage in
  `tests/next_application_sub_prep_schedule_summary_query_tests.cpp` and
  registered `ClassMngrNextApplicationSubPrepScheduleSummaryQueryTests`.
  CMake Release configuration validated ownership of 701 handwritten files;
  `ClassMngrNext` built, and the focused CTest passed 1/1. `git diff --check`
  passed on the test lane's owned files.
- The query contract is not connected to the live Sub Prep page and has no
  persistence adapter. No SQLite batching, output migration, UI parity, or
  memory improvement is claimed. The existing 96-class Release baseline and
  its memory failure remain the acceptance reference for later feature work.
- Next entry point: continue Phase 2 with another application-contract slice.
  Implement the Sub Prep persistence adapter under Phase 3, then connect the
  UI/model, selected details, output, and release-memory acceptance under the
  feature and memory plans. Keep the Linux Phase 0 follow-up separate.

## Current Deployment Handoff — phase2_next_contract_slice_20260923 (complete)

- Continued Phase 2 after the typed Sub Prep schedule summary query. Commit
  `389d90a6a433ae6c5c7ce7263daba02f4a27a5ce` adds the Qt-free
  `SubPrepClassDetailsQuery` and standalone validation for one bounded detail
  value. Its injected read port propagates structured errors, checks the
  returned class ID, and permits a missing teacher identity. The focused
  `ClassMngrNextApplicationSubPrepClassDetailsQueryTests` target passed 1/1.
- Commit `7959eb07` adds `SubPrepClassInformationState`, a value transition
  boundary for refresh, selection, detail application, and clear. It retains a
  class only while visible, clears details on each successful refresh or
  selection change, and matches incoming details to both the selected class
  and the teacher identity in its current summary. The focused
  `ClassMngrNextApplicationSubPrepClassInformationStateTests` target passed
  1/1. Neither target was added to the full-suite gate.
- Both targets compiled and linked in
  `build/phase1-validation-ad635ace-windows-x64-ninja` under the Visual Studio
  x64 developer environment. The three contract commits and this documentation
  handoff are recorded on `Qt-Rewrite`; the working tree is clean and nothing
  was pushed.
- Neither contract is wired to the legacy page or a persistence adapter. No
  UI fallback ordering, SQL batching, package/PDF migration, or memory
  improvement is claimed. Next entry point: define the narrow operation-scoped
  Sub Prep print-source contract, keeping roster/package output and Release
  memory acceptance as later gates. Keep the Linux Phase 0 follow-up separate.

## Current Deployment Handoff — phase2_complete_continue_20260923 (executing)

- Goal: continue Phase 2 until its application-contract exit gate is met;
  commit each finished slice and start the next. The branch is `Qt-Rewrite`.
- Commit `3802819b` adds the Qt-free `SubPrepPrintSourceQuery` contract for
  typed class/day/mode scope and an operation-owned, bounded information-sheet
  source. The query validates scope and data all-or-nothing, avoids reads for
  empty scope, preserves the port's stable order, and does not cache results.
- `ClassMngrNextApplicationSubPrepPrintSourceQueryTests` built in
  `build/phase1-validation-ad635ace-windows-x64-ninja`; focused CTest passed
  1/1. No persistence adapter, legacy page/PDF wiring, SQL batching, output
  parity, roster/package migration, source-release, or memory improvement was
  established. The Phase 2 plan, mapping, and Sub Prep memory plan now record
  this boundary and its limits.
- Commit `83163b0a` moves `ColorUtils` to the Application custom-color
  preference port and composes the Platform adapter at all seven UI callers.
  The utility no longer references `SettingsService` or the Platform adapter.
  Its new offscreen test checks all 16 load/save slots and canonical write
  values; the existing adapter test covers null-settings defaults and no-op
  writes. Both Windows x64 Ninja targets built and focused CTest passed 2/2.
- Commit `d5a5cab9` adds a Qt-free `CalendarEventImportPlan` and integrates it
  after the existing range read. It selects candidate indices in stable order,
  carries forward parser skips, and preserves the existing batch save, error,
  metric, and signal paths. The legacy six-field signature is passed as exact
  UTF-16 keys so malformed surrogate sequences retain `QString` equality.
- The new app-less planner tests cover existing and repeated candidate keys,
  stable accepted indices, skipped counts, empty input, and exact UTF-16 key
  comparison. Calendar parser tests lock all six signature fields, their
  normalization, and fields excluded from identity. The two Windows x64 Ninja
  targets built and focused CTest passed 2/2. Range retrieval and batch
  persistence remain legacy responsibilities.
- Commit `d14155c1` moves the calendar import's existing-event signature read
  behind `ApplicationServicesCalendarEventPort`. It queries the same date
  range and returns ordered UTF-16 keys using the established six-field
  signature, while leaving workbook parsing and batch save unchanged. The
  dedicated read avoids the general projection's 4,096-row cap and unrelated
  metadata checks.
- Adapter tests compare Unicode, normalization, duplicate, and ordering
  behavior against `CalendarImport::calendarEventImportSignature`; they cover
  invalid/unavailable/read failures and a successful 4,097-row range. The app
  and port test target built with Windows x64 Ninja; focused CTest passed 1/1.
  Importer network/signal integration and batch save migration remain open.
- Commit `2daae4ef` adds `ApplicationServicesSubPrepPrintSourcePort` and its
  scoped ClassService/repository read. SQL filters requested class IDs,
  weekdays, schedule mode, and usable-teacher rows before copying data. It
  applies per-class and total limit-plus-one sentinels, returns owned values
  in request order, deduplicates teacher copies, and uses validated decimal
  integer IDs so the maximum 4,096-class request stays within older SQLite
  bind limits. Missing-info, unassigned, and orphan-teacher classes are
  omitted; roster-read failures preserve the count-zero fallback.
- `ClassMngr` and the new Platform adapter test target built. The app-less
  `ClassMngrNextApplicationSubPrepPrintSourceQueryTests` and offscreen
  `ClassMngrNextPlatformApplicationServicesSubPrepPrintSourcePortTests`
  focused CTests passed 2/2; `git diff --check` passed. The test covers
  request order, mode/day/class scope, empty scopes, shared teachers,
  missing/unassigned/orphan teachers, roster failure, SQL failure, canonical
  ID aliases, per-class and aggregate overflow, the maximum class scope, and
  owning-value behavior.
- This remains a read-adapter slice. The Sub Prep page/PDF wiring, persistence
  adapter, roster/package migration, output parity, SQL batching, and Release
  memory acceptance remain open; no memory improvement is claimed. The next
  entry point after the selected-class details read is the scoped
  schedule-summary persistence read. Phase 2 remains open; nothing has been
  pushed.
- Commit `9f648b3e` adds
  `ApplicationServicesSubPrepClassDetailsPort` and its session-backed
  ClassService/repository read. It returns owning selected-class details with
  separate bounded room, WiFi, internet, Zoom, and projection values plus
  notes and preferred teacher display name. The SQL reads one class, does not
  touch schedule tables, treats absent class-info as blank details, and maps
  absent classes to `NotFound`; stale and unassigned teachers preserve empty
  teacher values. There is no `DataService` fallback.
- Windows x64 Debug builds succeeded for ClassMngr and the focused ClassSummary,
  SubPrepClassDetailsQuery, and SubPrepPrintSource Platform test targets;
  focused CTest passed 3/3. Final configure validated ownership for 855
  handwritten files and `git diff --check` passed. This read is not wired to
  the page; parity and Release memory evidence remain open. Next entry point:
  implement the scoped schedule-summary persistence read behind its existing
  Application contract. Phase 2 remains open; nothing has been pushed.
- Commit `dd429838` adds the scoped schedule-summary persistence read. The
  ClassService/Repository path filters by class IDs, weekdays, and selected
  schedule mode, returns bounded owning summary values, and gets roster counts
  in one scoped aggregate. The Platform adapter validates and projects the
  values into the existing class-summary contract, preserving request order
  and teacher deduplication. Empty scopes avoid reads; the intensive-mode test
  passes with the regular schedule table removed; and roster-query failure
  keeps the zero-count fallback. The read uses the active session and has no
  DataService fallback.
- Windows x64 Debug build succeeded for
  `ClassMngrNextPlatformApplicationServicesSubPrepPrintSourcePortTests`.
  Focused CTest passed 3/3 for
  `ClassMngrNextApplicationClassSummaryTests`,
  `ClassMngrNextApplicationSubPrepScheduleSummaryQueryTests`, and
  `ClassMngrNextPlatformApplicationServicesSubPrepPrintSourcePortTests`.
  CMake validated 857 handwritten files; `git diff --check` passed. Nothing
  was pushed.

### Phase 2 Sub Prep model-backed navigation — 2026-09-23

- The live Sub Prep class-information view now uses the Application
  schedule-summary and selected-class details queries through their Platform
  ports. `SubPrepClassInformationListModel` supplies compact grade/level class
  rows to one `QListView`; one details card is updated from
  `SubPrepClassInformationState`.
- Schedule display-mode changes refresh the projection in place. Refresh keeps
  the selected class only while it remains in scope. Focused tests cover grade
  navigation, selection retention, invalidation when the selected class leaves
  the schedule, mode refresh, and bounded list/detail widgets.
- Windows x64 Debug Ninja built `ClassMngr`, the new list-model test target,
  `ClassMngrSubPrepPageTests`, and `ClassMngrStartupPerformanceTests`. Focused
  CTest passed the list-model and page suites 2/2. CMake validated 860
  handwritten sources; `git diff --check` passed. The 96-class packaged
  Release route was not run. The Visual Studio solution build hit a sandbox
  `FileTracker` access denial before compilation; the equivalent Ninja build
  succeeded from the Visual Studio developer environment.
- Handoff: next implement Work Package E's explicit selected-details release
  when the page deactivates, with a return-to-page lifecycle test. Output/
  package/PDF migration and parity, the 96-class Release memory gate, and the
  wider Phase 2 exit gate remain open. Keep the Linux Phase 0 follow-up
  separate.

### Phase 2 Sub Prep page-leave lifecycle — 2026-09-23

- `SubPrepPage::releaseFeatureResources()` now clears the selection state,
  compact summary projection, and selected details when `PageManager` calls
  `BasePage::deactivate()`. It marks the page stale so re-entry reloads the
  current schedule scope and selected details.
- Windows x64 Debug Ninja built `ClassMngr` and `ClassMngrSubPrepPageTests`;
  focused CTest passed 1/1. The test checks that list/details state is cleared
  on deactivation and restored with a fresh detail read on activation.
- Handoff: Work Package F connects `SubPrepPrintSourceQuery` and its
  session-backed Platform adapter to package generation. Output/PDF parity,
  cancellation/error cleanup, and the 96-class packaged Release memory gate
  remain open. Keep the Linux Phase 0 follow-up separate.

### Phase 2 Sub Prep information-sheet print-source integration - 2026-09-24

- The accepted print dialog's selected class IDs, weekdays, and current
  schedule mode now feed the operation-scoped print-source query. The result
  is mapped into the existing renderer model; the query-owned source is
  released when mapping returns.
- Added the preferred-name inputs needed to preserve the legacy teacher label
  fallback order, plus a focused mapper test for teacher facts, class details,
  schedule mode, and renderer-incompatible IDs. Removed the old information-
  sheet loader that read every class, class-info record, teacher, and roster
  count.
- Windows x64 Debug Ninja built `ClassMngr`, the page, mapper, Application
  query, Platform adapter, PDF, and package test targets. Focused CTest passed
  6/6: mapper, page, PDF, package, print-source query, and Platform adapter.
- This does not complete package migration: roster PDFs still load full
  legacy class/teacher/roster records, the renderer model is copied into its
  document value, full output parity is not established, and the 96-class
  Release memory gate remains open.
- Handoff: continue Work Package F with the remaining package/roster source
  and renderer-model lifetime boundaries, then complete parity and lifecycle
  regression evidence. Phase 2 remains open.

### Phase 2 Sub Prep renderer model lifetime - 2026-09-24

- `SubPrepDocumentModel::Document` now stores a const reference wrapper to the
  request's `classInformation` list. `saveSubPrepPdf()` keeps the request alive
  for the synchronous renderer call. The page moves the request into the
  package request, avoiding a second list copy there; the PDF test asserts the
  render document borrows the same list.
- Windows x64 Debug Ninja built `ClassMngr`, the Sub Prep PDF and package
  targets, and the page test target. CTest passed the page, PDF, and package
  suites 3/3.
- The request remains alive for the rest of package generation, so its
  information-sheet projection still overlaps roster rendering. The roster
  PDF read still uses legacy full class/teacher/roster values.
- Handoff: continue Work Package F with package-owned stage release and the
  scoped roster output read. Phase 2 and the Sub Prep Release memory gate
  remain open.

### Phase 2 Sub Prep package stage release - 2026-09-24

- `SubPrepPackageService::generate` now owns its request by value, and the
  page moves its package request into the call. `generateAt()` writes the
  information-sheet PDF before loading full roster records, then clears the
  Sub Prep document input before roster generation.
- Windows x64 Debug Ninja built `ClassMngr`, the package service test, and the
  Sub Prep page test targets. CTest passed package, page, and PDF suites 3/3.
- This shortens the main-sheet model lifetime and avoids a page/service copy.
  Roster PDFs still use legacy full class, teacher, and roster reads.
- Handoff: add the operation-scoped roster output read and parity coverage.
  Phase 2 and the 96-class Release memory gate remain open.

### Phase 2 Sub Prep roster-output Application contract - 2026-09-24

- Added the Qt-free `SubPrepRosterOutputSourceQuery` contract, scoped to
  selected class IDs, weekdays, schedule mode, and requested extra columns.
  It returns bounded owning class/teacher facts and roster values, and
  validates teacher links, meeting days, row shapes, and per-class and
  aggregate row/cell/text caps.
- CMake reconfiguration validated 865 handwritten source owners. Windows x64
  Debug built `ClassMngr` and the query test target; focused CTest passed 1/1.
  Coverage includes empty-scope no-read behavior, request/source validation,
  scope forwarding/order, maximum per-class dimensions, and aggregate limits.
- Handoff: implement the session-backed Platform read and enforce caps in the
  repository query before creating roster strings. Then replace package-service
  legacy reads and verify output parity. Phase 2 and the packaged 96-class
  Release memory gate remain open.

### Phase 2 Sub Prep bounded roster repository read - 2026-09-24

- Added `RosterRepository::loadRosterForOutput`, with DataService and
  RosterService forwarding. It selects only requested columns, checks the
  highest relevant row and row-by-column cell budget before allocating the
  row matrix, streams SQL results, and reads a bounded substring while checking
  the original cell byte length.
- `ClassMngr` and `ClassMngrDataServiceLifecycleTests` built on Windows x64
  Debug Ninja. The lifecycle suite passed 1/1, covering selected-column order,
  excluded values, row/cell/text caps, an oversized stored cell, and a sparse
  out-of-range row index. `git diff --check` passed.
- Handoff: F6 completes the bounded Platform read seam recorded below. F7 now
  wires this source into package generation and verifies renderer/package
  parity. The packaged Release memory gate and Phase 2 remain open.

### Phase 2 Sub Prep roster-output Platform read - 2026-09-24

- Added `ApplicationServicesSubPrepRosterOutputSourcePort`. It validates
  canonical class IDs before mapping to legacy IDs, reads only the requested
  class/day/mode scope, preserves unassigned classes for roster output, and
  shares teacher facts across the operation. It maps renderer-facing class
  and meeting facts, requests only English/Korean plus selected extra roster
  columns, and passes remaining row/cell/text budgets into the bounded roster
  service before converting cells to Application-owned strings.
- Added database coverage for request ordering, selected days and modes,
  unassigned teachers, roster projection, sparse-row limits, and oversized
  teacher output. `classInfosForScheduleScope` now has an explicit opt-in for
  including unassigned teachers; existing callers retain their previous
  default filter.
- CMake validated 867 handwritten source owners. Windows x64 Debug built
  `ClassMngr` and the new Platform target. Focused CTest passed 3/3 for the
  roster-output Platform adapter, the existing Sub Prep print-source adapter,
  and the roster-output Application query. `git diff --check` passed.
- Handoff: F7 wires the typed roster source into `SubPrepPackageService` and
  maps its bounded values into `RosterTemplatePrintService` inputs. Then verify
  output/package parity and cleanup behavior. The 96-class packaged Release
  memory gate and broader Phase 2 exit gate remain open; nothing has been
  pushed.

### Phase 2 Sub Prep package roster-source integration - 2026-09-24

- `SubPrepPackageService::Request` now carries typed selected class IDs and a
  borrowed roster-output read port. The service issues one scoped query for
  selected classes, weekdays, schedule mode, and requested extra columns,
  validates UTF-8 and canonical legacy IDs, then maps only the bounded source
  values into the existing roster renderer model. The UI owns the
  session-backed Platform adapter for the synchronous generation call; the
  package service has no direct `ApplicationServices` or `DataService` reads.
- Package tests cover selected scope and mode, daily and per-class output,
  selected extra columns, and read/mapping errors that must not commit a
  partial package. Windows x64 Debug built `ClassMngr` and package/page tests.
  Focused CTest passed 5/5 for package, page, PDF, Application query, and
  Platform source suites; `git diff --check` passed.
- Handoff: compare generated output against retained references and finish
  cancellation/cleanup parity. The packaged 96-class Release memory gate and
  broader Phase 2 exit work remain open. Nothing has been pushed.

### Phase 2 Sub Prep output-reference parity - 2026-09-24

- `largePackageGeneratesOutputReferenceWhenConfigured` now compares both
  generated PDFs with the committed 96-class references under
  `docs/qt-rewrite/visual-baseline/release/sub-prep-output/reference/`. It
  checks page counts, each page's point dimensions, and extracted text. On
  Windows it also compares every page's 150-DPI render exactly. The Sub Prep
  PDF matches at 19 pages and the Daily roster PDF at 16 pages; their Windows
  page rasters match exactly.
- The print-only cancellation test confirms no package directory is committed
  and temporary PDFs are removed. Roster read and mapping failures also leave
  no staging folder. Windows x64 Debug built the package test target; focused
  CTest passed 5/5 for package, page, PDF, Application query, and Platform
  source suites; `git diff --check` passed.
- Handoff: run the clean packaged Windows x64 Release 96-class Sub Prep route
  against the Phase 9 memory budget. Full UI visual-state parity and the wider
  Phase 2 exit work remain open. Nothing has been pushed.

### Phase 2 Sub Prep packaged Release measurement - 2026-09-24

- The Sub Prep output-boundary test now records the working set at one and
  five seconds after the workflow settles. The Windows x64 Debug startup test
  target built, and `capturesLargeSubPrepOutputBoundaryWhenConfigured` passed
  while driving the packaged Release application.
- Route-scoped validation passed for `output-sub-prep`: two PDFs, 17 total
  pages, 139,650 PDF bytes, normal exit, and no timeout. This was a single
  selected route, so the aggregate Phase 0 exit gate correctly remains
  incomplete. The report is under
  `%TEMP%\ClassMngr-Phase2\f9-subprep-output-5s-verified-20260924`.
- The measured peak was 315,740,160 bytes working set and 351,821,824 bytes
  private usage. Working set was 306,466,816 bytes at the one-second
  checkpoint and 306,470,912 bytes at five seconds. The route stayed below
  the temporary 512 MiB diagnostic ceiling and improved over the retained
  legacy peak of 498,176,000 working-set bytes and 480,948,224 private bytes.
  It remains above the final 250 MiB settled-memory target. The validator
  recorded 25 samples at or above 250 MiB and none at or above 512 MiB.
- Handoff: continue Phase 2 with the broader typed calendar UI/page migration.
  Generic settings persistence, the remaining feature-service migrations,
  and broader document-service migration remain open. Nothing was pushed.


### Phase 2 typed calendar import batch save - 2026-09-24

- Added a Qt-free ordered import-save request over typed event-save values.
  It validates every create request, rejects event IDs, accepts a valid empty
  batch for duplicate-only imports, and caps accepted import batches at 4,096.
- `CalendarEventImportService` now maps only the duplicate planner's accepted
  candidates into that request. The Platform adapter performs one
  `CalendarService::saveEvents()` call, preserving the legacy batch
  transaction and returning typed IDs in input order. Import metrics,
  skipped counts, failure messages, and completion signals remain connected to
  that result.
- Windows x64 Debug built `ClassMngr` and the application, Platform, and
  parser test targets. CMake validated 869 explicit source owners. Focused
  CTest passed 3/3: `ClassMngrNextApplicationCalendarEventTests`,
  `ClassMngrNextPlatformApplicationServicesCalendarEventPortTests`, and
  `ClassMngrCalendarImportTests`. Database coverage verifies order, all-day
  and unknown-time mapping, empty-batch behavior, invalid-input preflight, and
  rollback when the second insert fails.
- Handoff: continue the broader typed calendar UI/page migration. Calendar
  workbook parsing and campus-directory lookup remain legacy boundaries;
  generic settings, other feature-service migrations, and the wider document
  migration remain open. Nothing was pushed.


### Phase 2 typed calendar reset mutation - 2026-09-24

- Added the Qt-free `CalendarEventDeleteAllPort` and a Platform adapter that
  maps availability and delete failures to structured results. The preferences
  panel no longer stores `CalendarService`; it checks availability before
  showing the existing destructive confirmation and preserves its warning,
  success status, and refresh signal behavior.
- Windows x64 Debug built `ClassMngr` and the Application and Platform calendar
  event test targets. CMake validated 871 explicit source owners. Focused CTest
  passed 2/2; database cases cover successful reset, unavailable service, and
  a trigger-injected delete failure. `git diff --check` passed.
- Handoff: continue Phase 2 with the calendar import signature read and broader
  typed page migration. Generic settings persistence, remaining feature-service
  migrations, wider document migration, the 250 MiB settled-memory target, and
  the separate Linux Phase 0 follow-up remain open. Nothing was pushed.


### Phase 2 typed calendar availability boundary - 2026-09-24

- `ApplicationServicesCalendarEventPort` now exposes a guarded availability
  query. Calendar import start and dialog opening use it instead of retaining
  or reading a raw `CalendarService*`; existing unavailable behavior remains
  intact. A Platform contract test checks both closed and open workspace
  states.
- Windows x64 Debug built `ClassMngr`, `ClassMngrCalendarImportTests`, and the
  Platform calendar event suite. Focused CTest passed 2/2, and a source search
  found no `calendarService()` getter calls in `src/features/calendar/`.
  `git diff --check` passed.
- Handoff: continue Phase 2 with the broader calendar UI/value migration and
  remaining feature-service calls. Generic settings persistence, wider
  document migration, the 250 MiB settled-memory target, and the separate
  Linux Phase 0 follow-up remain open. Nothing was pushed.


### Phase 2 typed calendar edit-draft flow - 2026-09-24

- Calendar day activation creates a typed draft, and event activation passes
  the typed summary directly into the dialog draft. The page no longer maps
  through the legacy `CalendarEvent` record before editing; repeat/delete/save
  decisions and requests now read from that draft. Removed the unused legacy
  upcoming-event filter overloads.
- Windows x64 Debug built `ClassMngr`, `ClassMngrDialogShellTests`, and the
  Platform calendar event suite. Focused CTest passed 2/2. The dialog tests
  preserve default, timed, all-day, and unconfirmed-time interactions;
  `git diff --check` passed.
- Handoff: continue the remaining calendar UI/value migration, then generic
  settings persistence, remaining feature-service migrations, and broader
  document migration. The 250 MiB settled-memory target and Linux Phase 0
  follow-up remain open. Nothing was pushed.


### Phase 2 calendar display-preference boundary - 2026-09-24

- `CalendarPreferencesPanel` now uses its existing typed display-preferences
  port through `ApplicationServices*` and no longer stores a `SettingsService*`
  for this preference pair. Load defaults and unavailable-save no-op behavior
  remain the same; unrelated keys and atomic save behavior stay in the adapter.
- Windows x64 Debug built `ClassMngr` and the Platform display-preferences test
  target. Focused CTest passed 1/1, including open-service pointer round-trip,
  null/unavailable defaults, and save behavior. `git diff --check` passed.
- Handoff: continue the remaining calendar and generic settings migrations,
  then remaining feature-service and broader document migrations. The 250 MiB
  settled-memory target and Linux Phase 0 follow-up remain open. Nothing was
  pushed.


### Phase 2 academic calendar preference-port injection - 2026-09-24

- AcademicCalendarProvider now owns Application schedule and first-day
  preference ports instead of SettingsService. CalendarPage and
  evaluation-default selection construct the Platform adapters and pass the
  ports in. Platform schedule, first-day, and display-preference adapters no
  longer expose SettingsService-pointer constructors.
- Windows x64 Debug built ClassMngr, ClassMngrAcademicCalendarTests, and the
  schedule, first-day, and display-preference Platform suites. Focused CTest
  passed 4/4; the provider source search found no SettingsService reference,
  and git diff --check passed.
- Handoff: continue the remaining calendar upcoming-events preference callers,
  then generic settings, feature-service, and document migrations. The 250 MiB
  settled-memory target and Linux Phase 0 follow-up remain open. Nothing was
  pushed.

### Phase 2 calendar event-type color preference boundary - 2026-09-24

- Calendar event-type color reads and writes now construct the Platform
  preference adapter from ApplicationServices*. The feature no longer gates
  these operations with or passes a raw SettingsService pointer; invalid or
  unavailable stored values retain the existing default-color fallback and
  unavailable saves remain no-ops.
- Windows x64 Debug built ClassMngr and the event-type color preference test
  target. Focused CTest passed 1/1, including ApplicationServices pointer
  round-trip and null-service fallback. git diff --check passed.
- Handoff: continue the remaining upcoming-events preferences and calendar
  service boundaries, then generic settings, feature-service, and document
  migrations. The 250 MiB settled-memory target and Linux Phase 0 follow-up
  remain open. Nothing was pushed.


### Phase 2 current-campus preference availability - 2026-09-24

- CurrentCampusPreferencesPort now reports availability through a Qt-free
  Application contract. The Platform adapter supports nullable
  ApplicationServices composition; CalendarPage uses the port to gate its
  preference reads and campus projection. The raw openSettingsService helper
  and SettingsService reference were removed from the calendar feature.
- Independent Windows x64 Debug build of ClassMngr and the current-campus
  preference test target passed; focused CTest passed 1/1, covering available,
  unavailable, null ApplicationServices, and null SettingsService cases.
  git diff --check passed. No dedicated CalendarPage behavior target exists;
  the Tester accepted the port tests plus prior-code/guard comparison for
  this refactor. No code changed after the passing build/test.
- Handoff: continue the remaining generic settings, feature-service, calendar
  import workbook/campus lookup, and document migrations using the paired
  Phase 2 inventory. The 250 MiB packaged Release gate belongs to Phase 9;
  the Phase 2 plan's app-less and forbidden-dependency exit checks remain.
  Nothing was pushed.


### Phase 2 calendar import signature-query boundary - 2026-09-24

- Added a Qt-free Application request/result and availability contract for
  calendar-import signature lookup, with a dedicated Platform adapter over
  the legacy calendar service. The import workflow uses this interface; the
  old concrete `ApplicationServicesCalendarEventPort` signature method was
  removed. The Platform dependency guard remains Application plus Qt6::Core.
- Independent Windows x64 Debug verification built `ClassMngr`, the
  Application contract target, and the Platform adapter target. Focused CTest
  passed 2/2. Coverage preserves six-field QString/UTF-16 identity, order,
  unavailable/invalid/read failures, and 4,097 rows beyond the general
  projection cap. Configure validated 874 source owners; `git diff --check`
  passed. The initial plain-shell MSVC build lacked developer include paths;
  retrying inside the x64 developer environment passed. No product defect was
  found.
- Handoff: next route the Schedule and Sub Prep personal-display-name callers
  through the existing `ApplicationServices` adapter entry point, preserving
  null-service defaults, caller trimming, and read timing. Preserve Sub Prep's
  baseline preference-write ordering before the later package `mkpath` attempt.
  My Information and Initial Setup still use the adapter's
  `SettingsService*` constructor; workbook parsing/campus lookup, generic
  settings persistence, other feature services, and broader document
  migration remain open. The 250 MiB packaged Release gate belongs to Phase 9;
  nothing was pushed.


### Phase 2 personal display-name caller cutover - 2026-09-24

- Schedule output/import and Sub Prep print-dialog now construct the existing
  typed personal-display-name adapter from `ApplicationServices&`; these
  callers no longer extract `SettingsService` for `myInfo/name`. Schedule
  output reads only after dialog acceptance and preserves stored whitespace;
  Schedule import and Sub Prep trim at their existing UI boundaries. Null and
  unavailable service behavior remains empty/default or successful no-op.
- Added ScheduleWidget regression coverage for a name changed on acceptance,
  exact whitespace in the print request, unavailable settings, and null
  services. Independent Windows x64 Debug verification built `ClassMngr` and
  the ScheduleWidget, ScheduleImportDialog, and SubPrepPage targets; CTest
  passed 3/3 and ScheduleWidget passed 19/19. `git diff --check HEAD` passed.
- Sub Prep keeps its baseline event order: after folder selection and any
  replacement confirmation, it writes the name before accepting the dialog;
  package generation later attempts `QDir::mkpath`. A later filesystem
  failure does not roll back that preference write. The paired Explorer's
  earlier “after folder creation” description was inaccurate.
- Handoff: migrate the My Information and Initial Setup display-name reads to
  the existing ApplicationServices adapter while preserving their availability
  guards and aggregate personal-details save path; then remove the
  `SettingsService*` adapter constructor after its final callers and test are
  migrated. Generic settings, other feature-service, workbook/campus, and
  broader document boundaries remain open. The 250 MiB gate belongs to Phase
  9; nothing was pushed.


### Phase 2 personal display-name adapter constructor removal - 2026-09-24

- My Information and Initial Setup now create
  `ApplicationServicesPersonalDisplayNamePreferencesPort` from
  `ApplicationServices&`. The adapter's `SettingsService*` constructor and its
  constructor-only test were removed. Existing availability guards, UTF-8 and
  whitespace handling, Setup's fill-only-if-blank condition, and aggregate
  personal-details saves remain intact.
- Independent verification configured and built a fresh isolated Ninja/MSVC
  x64 tree in `build/p2-f20-independent` (322 build steps), including both
  changed production translation units and the adapter test. Initial Setup
  and adapter CTest targets passed. In `ClassMngrMyWorkspacePageTests`, the
  F20 display-name, unavailable-storage, aggregate-save, and rollback cases
  passed; three PageManager cases failed before F20 code ran because the
  required `documents` and `campuses` resource packs were unavailable. No
  baseline checkout was run. Source review found no F20 defect and
  `git diff --check` passed. There is no direct regression test that
  pre-populates the Setup name and verifies reinitialization leaves it intact;
  the existing fill-only-if-blank condition remains in place.
- Handoff: F21 removes the unreferenced `ClassNavigationPreferences` header
  and implementation, production source entry, Classes Page test source entry,
  and unused includes. Keep the active typed Application contracts and
  Platform adapters. Then continue generic settings, remaining feature
  services, calendar workbook/campus lookup, and document boundaries until the
  Phase 2 exit gate is satisfied. The Phase 9 packaged Release memory gate is
  separate. Nothing was pushed; preserve the separately staged
  `plans/qt-rewrite-heavy-route-plan/00-Start-Here.md` user change.


### Phase 2 ClassNavigationPreferences cleanup - 2026-09-24

- Removed the unused `ClassNavigationPreferences` header and implementation,
  production source entry, Classes Page test source entry, and stale includes.
  `speaking_eval_page_p.h` now includes `class_tab_navigation_model.h`
  directly for the still-used `ClassTabNavigation`. The active Qt-free
  Application preference contracts and Platform adapters remain unchanged.
- Independent verification used fresh `build/p2-f21-independent` Ninja/MSVC
  x64 configuration and build. CMake validated 872 handwritten source owners.
  `ClassMngr`, `ClassMngrClassesPageTests`, `ClassMngrClassTabNavigationModelTests`,
  `ClassMngrEvaluationDefaultSelectionTests`, and five typed preference-port
  suites built. Focused CTest passed 8/8. No deleted API or filename references
  remain in `src`, `tests`, `cmake`, `CMakeLists.txt`, or `compile_commands.json`;
  `git diff --check` passed. No material verification gaps remain.
- Handoff: F22 moves the calendar importer's campus-code directory lookup
  behind a Qt-free Application query port and Platform adapter. Preserve the
  existing campus-name ordering, UTF-8/code values, trimming, blank removal,
  duplicate removal, and no-codes fallback for missing or empty directories.
  Leave workbook decoding, CalendarPage's separate campus lookup, generic
  settings, other feature services, and document migration for later slices.
  The formal Phase 2 exit gate remains open. Nothing was pushed; preserve the
  separately staged `plans/qt-rewrite-heavy-route-plan/00-Start-Here.md`.


### Phase 2 calendar-import campus-code query - 2026-09-24

- Added the Qt-free `CalendarEventImportCampusCodeQueryPort`, returning an
  owning `std::vector<std::string>`, and the Platform
  `CalendarEventImportCampusCodeQueryAdapter` over
  `ResourcePaths::Campuses::directory()` and `CampusJsonRepository`.
  `CalendarEventImportService` now consumes the port and converts its UTF-8
  values to QString at the feature boundary; direct repository/resource-path
  lookup is removed from the importer. Workbook decoding, parser behavior, and
  CalendarPage's separate campus lookup remain unchanged.
- Preserved repository campus-name ordering, whitespace trimming, blank-code
  removal, first exact duplicate retention, and default/malformed/unreadable
  record behavior. Adapter fixtures cover ordering, Korean UTF-8, duplicates,
  blanks, default and malformed records, and empty/missing directories.
- Independent verification used a fresh Ninja/MSVC x64 Debug configure and a
  356-step build of ClassMngr and both focused test targets. CMake validated
  875 handwritten source owners; focused CTest passed 2/2 for the parser and
  campus-code adapter suites. The importer source search, dependency
  assertions, and `git diff --check` passed. No material gaps remain.
- Handoff: F23 gives CalendarPage a separate campus metadata read port and
  Platform adapter. Preserve its current-campus availability guard, repository
  ordering, ID/name/code aliases, matching, blank removal, and duplicate
  behavior. Keep that query independent from this importer-specific code list.
  Generic settings, broader feature-service, workbook decoder, and document
  migrations remain open until the Phase 2 exit gate is met. Nothing was
  pushed; preserve the separately staged
  `plans/qt-rewrite-heavy-route-plan/00-Start-Here.md`.


### Phase 2 PersonalSignatureImagePort caller cutover - 2026-09-24

- Kept the reference constructor and added a nullable `ApplicationServices*`
  constructor to `ApplicationServicesPersonalSignatureImagePort`; removed the
  `SettingsService*` constructor. The five reads in Initial Setup (two), My
  Information (one), and Speaking Eval (two) now pass `setup->services()` or
  `m_services`. No unrelated settings reads/writes changed.
- Preserved the `myInfo/signatureImage` key, Base64 conversion, one-time
  `SignatureImage::prepareForEmbedding`, read-only behavior, empty results for
  missing/invalid/unavailable/corrupt values, and existing caller guards. The
  null-service adapter case now explicitly passes a null `ApplicationServices*`.
- Executor build succeeded for ClassMngr and the adapter, Initial Setup, and
  MyWorkspace targets; its focused CTest passed 3/3. Independent fresh
  Ninja/MSVC x64 configure validated 878 owners and built all requested
  targets. Independent CTest passed 2/3: adapter and Initial Setup passed;
  MyWorkspace failed three top-level page cases because `documents` and
  `campuses` packs were unavailable. The tester ran all 18 MyWorkspace
  functions individually: the F24 signature-image preview, missing/corrupt/
  unavailable image, display-name, and aggregate-save cases passed, while only
  the same three resource-dependent cases failed. `git diff --check HEAD`
  passed. Speaking Eval compiled through ClassMngr; it has no dedicated page
  integration test.
- Handoff: F25 removes the custom-color adapter's remaining
  `SettingsService*` caller path across seven picker call sites in five UI
  files. Preserve the `custom_colors` key, 16-slot palette, legacy payloads,
  defaults, unrelated settings, and load-before/save-after-dialog behavior,
  including cancel. Then continue workbook decoding, generic settings,
  remaining feature-service, and document migrations. Phase 2 remains open.
  Nothing was pushed; preserve the separately staged
  `plans/qt-rewrite-heavy-route-plan/00-Start-Here.md`.


### Phase 2 Sub Prep typed settings gate removal - 2026-09-24

- Removed `openSettingsService` from the Sub Prep page helper and its four
  preference paths. Saved-content and personal-Zoom reads now construct their
  existing typed ports from `ApplicationServices&`; current-campus reads use
  the nullable ApplicationServices port and check availability before loading
  or mutating campus state. `saveSubPrepInternal()` returns before stopping
  autosave or restoring grading defaults if preferences are unavailable.
- Added page coverage that preserves saved-content, Zoom, and campus sentinels
  during unavailable loads. The unavailable save case preserves field values,
  dirty state, active autosave timer, blank grading text, and stored settings.
  The test stub's database-open flag defaults to true, so the fixture explicitly
  disables it before the unavailable checks and does not close the fake service.
- Executor and independent fresh Ninja/MSVC x64 configure/builds each
  validated 878 handwritten source owners and built ClassMngr, the Sub Prep
  page tests, and all three preference adapter test targets. Both focused CTest
  runs passed 4/4; the independent repeat build returned no work, and
  `git diff --check HEAD` passed. No material verification gaps remain.
- Handoff: F27 routes the My Information campus chooser's directory lookup
  behind an Application query and Platform adapter. Preserve repository name
  ordering, trimmed display-name fallback, original IDs stored in combo data,
  saved ID/name matching, and correction writes. Personal Details atomic-save
  callers, workbook decoding, generic settings, other feature services, and
  broader document boundaries remain open. Phase 2 remains in progress.
  Nothing was pushed; preserve the separately staged
  `plans/qt-rewrite-heavy-route-plan/00-Start-Here.md`.


### Phase 2 custom-color adapter caller cutover - 2026-09-24

- Kept the adapter's `ApplicationServices&` constructor, added a nullable
  `ApplicationServices*` constructor, and removed its `SettingsService*`
  constructor. Seven picker call sites across Schedule Editor, Testing
  Classes, Schedule Import Review, shared Class Details, and Initial Setup
  now pass ApplicationServices ownership.
- Preserved the `custom_colors` key, 16 palette slots, legacy payloads,
  defaults, unrelated settings, and load-before-dialog/save-after-dialog
  behavior including cancellation. No ColorUtils logic changed.
- Executor and independent fresh Ninja/MSVC x64 builds validated 878
  handwritten source owners and built ClassMngr plus all six focused adapter,
  ColorUtils, Setup, Testing Classes, Schedule Import Dialog, and Schedule
  Widget test targets. Both CTest runs passed 6/6; the independent repeat
  build had no work, source review found the seven expected migrated callers,
  and `git diff --check HEAD` passed.
- Handoff: F26 removes Sub Prep's raw settings-service gate around its
  existing typed saved-content, personal Zoom, and current-campus preferences.
  Add page-level unavailable-settings coverage for load no-mutation and save
  no-side-effect behavior. Preserve missing-versus-present grading defaults,
  Zoom fallback/migration, campus matching/fallback, and early return before
  timer or grading changes. Keep full campus detail and the all-dates calendar
  read separate; its typed projection has a 4,096-result cap versus the
  current 1–9999-year query. Workbook, generic settings, other feature-service,
  and document migrations remain open; Phase 2 remains in progress. Nothing
  was pushed; preserve the separately staged
  `plans/qt-rewrite-heavy-route-plan/00-Start-Here.md`.


### Phase 2 CalendarPage campus metadata query - 2026-09-24

- Added a Qt-free `CalendarPageCampusDirectoryQueryPort` returning owning UTF-8
  campus IDs/names and an optional code, plus a Platform adapter over
  `CampusJsonRepository` with an injected fixture directory. CalendarPage no
  longer directly reads the campus repository or `ResourcePaths`; the F22
  importer-specific query is unchanged.
- Preserved the existing availability branch and read timing, repository
  ordering, ID/name/code alias order, case-insensitive ID/name matching,
  trimmed display-name fallback, whitespace-only campus codes, and final
  removal of empty aliases and exact duplicates. Adapter fixtures cover UTF-8,
  missing/empty/whitespace codes, blank/malformed/default records, and
  empty/missing directories.
- Executor and independent tester each configured fresh Ninja/MSVC x64 builds;
  CMake validated 878 handwritten owners. Both built ClassMngr,
  CalendarEventCache, and F22/F23 adapter targets. Focused CTest passed 3/3 for
  CalendarEventCache, F22 campus-code query, and F23 campus-directory query.
  `git diff --check` passed. There is no CalendarPage-specific behavior test;
  alias semantics were checked by source comparison.
- Handoff: F24 is the PersonalSignatureImagePort caller cutover to
  `ApplicationServices*` across Initial Setup, My Information, and Speaking
  Eval. Preserve existing availability guards, `myInfo/signatureImage`, Base64
  decoding, one-time embedding preparation, and empty-result behavior. Then
  continue custom-color, workbook decoding, generic settings, remaining
  feature-service, and document migrations. Phase 2 remains open. Nothing was
  pushed; preserve the separately staged
  `plans/qt-rewrite-heavy-route-plan/00-Start-Here.md`.


### Phase 2 My Information campus chooser query - 2026-09-24

- Added the Qt-free `MyInfoCampusDirectoryQueryPort` and the Platform
  `MyInfoCampusDirectoryQueryAdapter` over `CampusJsonRepository`. The adapter
  returns owning UTF-8 IDs and display names, preserves repository ordering,
  applies the existing trimmed-name/trimmed-ID fallback, filters empty display
  names, and retains each original ID value. My Information no longer reads
  the campus repository or `ResourcePaths::Campuses` directly. Saved campus
  matching, combo selection, correction write, and later save remain unchanged.
- App-less and adapter tests cover owning metadata, UTF-8, repository order,
  raw ID values, trimmed fallback, malformed/default records, and empty or
  missing directories. The existing MyWorkspace test covers case-insensitive
  saved-ID selection and correction write. `CampusJsonCodec` normalizes a
  blank ID/name record to `campus`, so the adapter's empty-label filter cannot
  be reached through a repository fixture; the filter remains in place.
- Executor and independent fresh Ninja/MSVC x64 configures each validated 882
  handwritten source owners, built ClassMngr, MyWorkspace, and both new test
  targets, and passed focused CTest 3/3. The independent repeat build returned
  no work; `git diff --check HEAD` passed. Campus resource generation succeeded
  with no test limitation.
- Handoff: F28 routes Sub Prep's full campus details—office number, Wi-Fi name
  and password, and photocopier code—through a separate Application query and
  Platform adapter. Preserve repository ordering/omission, saved-ID/name
  matching, first-campus fallback, “N/A” detail display, and availability
  timing. Keep settings and the all-years calendar query out of scope. Personal
  Details atomic-save callers, workbook decoding, generic settings, other
  feature services, and broader document boundaries remain open. Phase 2
  remains in progress. Nothing was pushed; preserve the separately staged
  `plans/qt-rewrite-heavy-route-plan/00-Start-Here.md`.


### Phase 2 Sub Prep campus detail query - 2026-09-24

- Added a Qt-free `SubPrepCampusDirectoryQueryPort` with owning UTF-8 values
  for campus ID, display name, office number, Wi-Fi name/password, and
  photocopier code. The Platform adapter reads `CampusJsonRepository` and
  accepts a fixture directory. Sub Prep's page/helper files no longer access
  `CampusJsonRepository`, `ResourcePaths::Campuses`, or `CampusInfo` directly.
- Preserved repository order and omission, saved case-insensitive ID/name
  matching, first-campus fallback, raw ID selection, current-campus
  availability timing before lookup/state mutation, and `N/A` for empty office
  details. Application and Platform adapter tests cover owning metadata,
  Unicode, order, trimmed-name/ID fallback, malformed/default records, and
  empty/missing directories. Page coverage checks selected details and empty
  detail display.
- Executor and independent fresh Ninja/MSVC x64 configures validated 886
  handwritten source owners. Both built ClassMngr, the Sub Prep page suite,
  and the new Application/Platform suites. Executor focused CTest passed 3/3;
  independent focused CTest passed 6/6 including the three existing Sub Prep
  preference adapters. The independent repeat build returned no work. Campus
  resource generation passed; no resource-pack test limitation remains.
- Handoff: F29 is the Personal Details atomic-save caller cutover. Remove the
  adapter's `SettingsService*` constructor and update Initial Setup and My
  Information to pass `ApplicationServices`, retaining the My Information
  early return before autosave cancellation or field normalization and the
  adapter's single atomic `saveAll`. Workbook decoding, generic settings,
  other feature services, and broader document boundaries remain open; Phase
  2's formal exit gate is not met. Nothing was pushed; preserve the separately
  staged `plans/qt-rewrite-heavy-route-plan/00-Start-Here.md`.


### Phase 2 Personal Details atomic-save caller cutover - 2026-09-24

- `ApplicationServicesPersonalDetailsSavePort` retains the reference
  constructor, adds a nullable `ApplicationServices*` constructor, and removes
  the `SettingsService*` constructor. Initial Setup and My Information now
  pass their existing `ApplicationServices` owner.
- Preserved My Information's unavailable-settings return before autosave
  cancellation and field normalization, Initial Setup's warning on failure,
  one atomic `saveAll`, all nine keys, UTF-8 conversion, signature-image
  preparation, mode/font normalization, and rollback. Added null services
  pointer coverage and an unavailable MyWorkspace save case that preserves
  whitespace Zoom fields and dirty state.
- Executor and independent fresh Ninja/MSVC x64 configures each validated 886
  handwritten source owners. Both built ClassMngr and the save adapter,
  InitialSetupWizard, and MyWorkspace targets; both focused CTest runs passed
  3/3. The independent run confirmed the two production callsites and absence
  of a `SettingsService*` constructor. `git diff --check` passed; no resource
  limitation remains.
- Handoff: F30 moves the separate read-only Personal Signature Preferences
  adapter and its two callers to `ApplicationServices`. Preserve defaults,
  mode normalization, UTF-8 signature text, availability guards, and no-write
  behavior. Workbook decoding, generic settings, other feature services, and
  broader document boundaries remain open; Phase 2's formal exit gate is not
  met. Nothing was pushed; preserve the separately staged
  `plans/qt-rewrite-heavy-route-plan/00-Start-Here.md`.


### Phase 2 Personal Signature Preferences caller cutover - 2026-09-24

- `ApplicationServicesPersonalSignaturePreferencesPort` retains its reference
  constructor, adds a nullable `ApplicationServices*` constructor, and removes
  its `SettingsService*` constructor. My Information and Initial Setup now
  pass their existing `ApplicationServices` owner.
- Preserved the adapter's exact read-only keys, defaults, UTF-8 typed text,
  mode/font normalization, unavailable failure behavior, and each caller's
  existing availability guard. No writes were introduced. The null-services
  test now covers the nullable `ApplicationServices*` path.
- Executor and independent fresh Ninja/MSVC x64 configures each validated 886
  source owners. Both built ClassMngr and the adapter, InitialSetupWizard, and
  MyWorkspace suites; both focused CTest runs passed 3/3. Source review
  confirmed both callers use ApplicationServices, the adapter checks
  availability before reading, and the read performs no writes. Diff check
  passed with no resource limitation.
- Handoff: F31 removes the raw-service constructor from the current-campus
  preferences adapter and migrates the two My Information calls (read and
  correction write) plus Initial Setup's read to nullable `ApplicationServices*`.
  Preserve `myInfo/campus`, string conversion, unavailable read/write/error
  behavior, and My Information's matching/correction timing. Workbook
  decoding, generic settings, other feature services, and broader document
  boundaries remain open; Phase 2's formal exit gate is not met. Nothing was
  pushed; preserve the separately staged
  `plans/qt-rewrite-heavy-route-plan/00-Start-Here.md`.


### Phase 2 current-campus preferences caller cutover - 2026-09-24

- Removed the `SettingsService*` constructor from
  `ApplicationServicesCurrentCampusPreferencesPort`. My Information's campus
  read and correction write, and Initial Setup's campus read, now pass their
  existing `ApplicationServices` owner.
- Preserved the `myInfo/campus` key, UTF-8 and `QVariant::toString()`
  conversion, unavailable empty-read/no-op-write behavior, technical error on
  failed writes, and My Information's broader availability guard and campus
  correction timing. Adapter coverage exercises null/unavailable services,
  round trips, unrelated settings, conversion, and write failure.
- Executor and independent fresh Ninja/MSVC x64 configures each validated 886
  handwritten owners. Both built ClassMngr and the adapter,
  InitialSetupWizard, and MyWorkspace suites; both focused CTest runs passed
  3/3. The independent repeat build had no work. Diff check and the three-call
  source scan passed; no resource limitation remained.
- Handoff: F32 removes the raw-service constructor from
  `ApplicationServicesSubPrepPersonalZoomPreferencesPort` and updates its My
  Information and Initial Setup callers to use `ApplicationServices*`.
  Preserve primary-over-legacy precedence, fallback and best-effort migration
  only when primary values are absent, and keep returning legacy values when
  migration writes fail. Preserve UTF-8, defaults, unavailable handling, and
  page display behavior. Workbook decoding, generic settings, other feature
  services, and broader document boundaries remain open; Phase 2's formal exit
  gate is not met. Nothing was pushed; preserve the separately staged
  `plans/qt-rewrite-heavy-route-plan/00-Start-Here.md`.


### Phase 2 Personal Zoom preferences caller cutover - 2026-09-24

- `ApplicationServicesSubPrepPersonalZoomPreferencesPort` retains its
  `ApplicationServices&` constructor, adds a nullable `ApplicationServices*`
  constructor, and removes its `SettingsService*` constructor. My Information
  and Initial Setup now pass their existing `ApplicationServices` owner.
- Preserved primary `myInfo/zoom*` precedence and legacy
  `subPrep/personalZoom*` fallback/migration only when primary values are
  absent. Migration writes remain best-effort and migration failure still
  returns the legacy value. UTF-8, defaults, unavailable behavior, caller
  guards, and page display behavior remain unchanged. Adapter null-service
  coverage now uses the nullable ApplicationServices path.
- Executor built ClassMngr, the adapter, MyWorkspace, and InitialSetupWizard;
  all three focused CTest suites passed. Independent fresh Ninja/MSVC x64
  configure validated 886 handwritten owners, built all four targets, and
  passed focused CTest 3/3. The adapter suite covers primary precedence,
  legacy fallback/migration, UTF-8, defaults, unavailable/null services, and
  legacy-value return when migration write fails. Source scan and diff check
  passed with no resource limitation.
- Handoff: F33 routes the remaining My Information and Initial Setup
  settings-availability checks through the existing
  `ApplicationServicesCurrentCampusPreferencesPort::isAvailable()` contract.
  Its Application contract explicitly reports persistence availability, so no
  generic contract or adapter is needed. Preserve unavailable My Information
  load/save early returns, especially return before autosave cancellation and
  Zoom-field normalization, and Initial Setup's unavailable
  initialization/validation behavior. Add My Information load coverage for
  unavailable settings. Workbook decoding, generic settings, other feature
  services, and broader document boundaries remain open; Phase 2's formal exit
  gate is not met. Nothing was pushed; keep user-owned commit `f5af92df` and its
  Start Here content unchanged.


### Phase 2 Class Notes save boundary - 2026-09-24

- Added the Qt-free `ClassNotesSavePort` request/result contract and the
  `ApplicationServicesClassNotesSavePort` Platform adapter. The page's one
  Class Notes save call now uses this boundary; its other legacy reads remain
  unchanged. The contract uses `std::u16string` so the existing 10,000
  UTF-16-code-unit validation rule is preserved rather than replaced with a
  UTF-8 byte limit.
- Preserved trimming, two-field persistence, class identity, unavailable and
  write-failure behavior, manual warning, autosave timing, dirty-state rules,
  and discard/reload. Contract, adapter, page, Classes page, and DataService
  lifecycle coverage all passed. A page integration test exercises the default
  adapter through real persistence and verifies both fields and clean state.
- Independent fresh Ninja/MSVC x64 configure validated 891 handwritten source
  owners. The executable and all five focused test targets built; exact suites
  `ClassMngrNextApplicationClassNotesSavePortTests`,
  `ClassMngrNextPlatformApplicationServicesClassNotesSavePortTests`,
  `ClassMngrNextFeatureClassNotesPageTests`, `ClassMngrClassesPageTests`, and
  `ClassMngrDataServiceLifecycleTests` passed 5/5. The Qt-free contract,
  UTF-16 boundary, source callsite, and diff checks passed.
- Handoff: F35 candidate is Sub Prep's all-years calendar read. Preserve the
  years 0001–9999 query, the empty-list fallback when unavailable or failed,
  and generation continuing. The existing generic calendar projection caps
  output at 4,096 events, so define a purpose-specific query or explicit
  capacity policy before using it. Phase 2 remains open; workbook decoding,
  generic settings, remaining feature services, broader document work, and
  the formal exit gate remain open. Nothing was pushed; keep Start Here and
  the user-owned wording commit unchanged.


### Phase 2 Sub Prep calendar interval query - 2026-09-24

- Replaced the page's generic all-years CalendarService read with a
  purpose-specific typed interval query. Per user direction, its bounds are
  January 1 of the current calendar year through December 31 of the following
  year, clamped at year 9999. One captured date supplies both the query year
  and dialog reference date.
- The query returns normalized Vacation/Holiday types and complete inclusive
  start/end intervals, using only the fields the dialog needs. It avoids the
  generic 4,096-event projection cap. Unavailable/read failures still produce
  empty calendar defaults and allow generation to continue. Dialog selection
  logic and its day-28/day-29, historical-prefix, holiday-bridge, and connected
  future-tail behavior remain covered.
- Independent fresh Ninja/MSVC x64 configure validated 894 handwritten source
  owners. The executable and focused targets built; repository, Application
  query, Platform calendar adapter, Sub Prep page, print-source mapper, PDF,
  package-service, and print-source port suites passed 8/8. Tests cover 5,000
  intervals, 4,097 adapter results, the two-year bounds, year-9999 clamp,
  full overlaps, production ApplicationServices-to-repository wiring, and
  failure fallback. Source scan and `git diff --check` passed. The exceptional
  conversion fallback was source-inspected but not fault-injected.
- Handoff: after committing F35, audit the current code against the Phase 2
  plan and formal exit gate, as requested. Phase 2 remains open; workbook
  decoding, generic settings, remaining feature services, broader document
  work, and the formal exit gate remain open. Nothing was pushed; preserve
  Start Here and the user-owned wording commit.


### Phase 2 plan and exit-gate audit - 2026-09-24

- Read-only audit was performed at committed HEAD `616545cebf1de73d9f4414bcfe75cb5efbd5ad2d`; no tests were rerun. Prior focused pass records are not fresh audit results.
- Gate 1: app-less tests and dependency declarations support behavior testing without MainWindow for implemented Domain/Application contracts. The Domain layer remains partial; it currently centers on typed IDs and Result/error contracts rather than all planned records and rules.
- Gate 2: partial/unverified against baseline fixtures. Current Next tests exercise validation, conflicts, import planning, and state transitions on constructed inputs, while legacy fixture tests remain separate.
- Gate 3: WorkspaceCoordinator boundary contracts and app-less tests cover create/open/close/save/save-as/export and snapshot preservation. The production FileController still obtains dirty-page approval from MainWindow and closes the current database before replacement; end-to-end preservation after a later create/open failure is not established.
- Gate 4: static source and target-boundary review found no direct DataService, MainWindow, PageManager, or widget-pointer dependency within `src/next`. Outer ApplicationServices Platform adapters bridge to legacy services; FileController remains MainWindow-aware. Treat the core scan and the production integration boundary as separate evidence.
- Phase 2 remains open. Workbook decoding, generic settings persistence, remaining feature-service migrations, broader calendar/UI migration, and broader document-service migration remain outstanding. Next: select the next bounded slice from these gate gaps. The legacy mapping's workspace row was also found stale and is being updated from verified source facts. Nothing was pushed; preserve Start Here and the user-owned wording commit.


### Phase 2 typed settings availability guards - 2026-09-24

- My Information now gates stored-settings load and save through
  `ApplicationServicesCurrentCampusPreferencesPort::isAvailable()`. The load
  guard precedes widget reads/mutations; the save guard precedes autosave
  cancellation and Zoom normalization. Initial Setup's initialization and
  validation checks use the same typed availability query. The raw
  `settingsService()` getter and My Information helper were removed.
- Added a My Information unavailable-load sentinel regression and an Initial
  Setup unavailable-validation regression that preserves the entered name and
  signature preview, stays on the page, and shows no warning. Existing
  unavailable initialization coverage remains.
- Executor and independent fresh Ninja/MSVC x64 configure/builds validated 886
  handwritten source owners. Both built ClassMngr, the current-campus adapter,
  MyWorkspace, and InitialSetupWizard. The three focused CTest suites passed
  3/3 in both runs. Source scans and `git diff --check` passed. The independent
  verifier initially found the validation assertion missing; the executor
  added the focused test and the same verifier reran all three suites.
- Historical F34 handoff superseded by the current Phase 2 continuation entry below.

### Phase 2 Calendar import planning parity - 2026-09-24

- F36 adds a required XLSX fixture and an integration test that drives the
  production CalendarEventImportService over loopback into a temporary
  database. It covers parser output, the typed signature query and import
  planner, and the typed batch-save adapter.
- Expected outcomes are four parsed events, one parser skip, repeated-signature
  deduplication before planning, one pre-existing Red Day match, three inserted
  events, two total skipped, preserved accepted order, and the exact final
  event set. Planner-level duplicate candidates remain covered by its separate
  application suite; the production parser prevents them from reaching this
  planner end-to-end.
- Independent fresh Ninja/MSVC x64 configure/build validated 895 handwritten
  source owners and passed all five suites: CalendarImportTests,
  CalendarEventImportPlanTests, CalendarEventImportSignatureQueryPortTests,
  ApplicationServicesCalendarEventPortTests, and CalendarEventImportParityTests.
  The test requires the fixture, binds an ephemeral server to LocalHost, and
  contains no skip path or external URL.
- F36 improves Calendar import planning parity evidence, but does not close
  Gate 2: Schedule Import matching/preview, conflict detection, and state
  transitions still need production-relevant parity coverage. Phase 2 remains
  open. The path-limited F36 commit includes the test, CMake registration,
  required fixture, and plan/deployment documentation. Next: select and start
  the next Schedule Import slice. Nothing was pushed.

### Phase 2 Schedule Import apply-time state contract - 2026-09-24

- F37 moves apply-time state validation into a typed standard-C++ Application
  contract and replaces the duplicate legacy validator. The repository
  converts snapshot identities and Qt day/time values at its edge; validation
  runs after structural plan validation and database snapshot reads, before
  write loops inside the existing transaction.
- Contract tests cover stale teacher/class targets, matching identities and
  room choices, unique exact-match skips, invalid times, overlap rejection and
  adjacency, plus Normal and Intensive schedule projections. Intensive update
  includes absent classes' current hours; replacement excludes them.
- A SQLite BEFORE UPDATE trigger sentinel attempts to distinguish early
  validation from later rollback. The new regression expects the typed stale
  class error; an attempted proposed teacher update would instead abort with a
  separate trigger message. Existing repository tests for duplicate targets,
  conflict rollback, intensive modes, exact skip, and unrelated snapshot
  preservation remain enabled.
- Executor and independent fresh Ninja/MSVC x64 configure/builds validated 895
  handwritten source owners. ClassMngrScheduleImportTests and
  ClassMngrNextApplicationScheduleImportStateValidationTests passed 2/2 in both
  runs. The optional external sample test still skips if
  CLASSMNGR_SCHEDULE_IMPORT_SAMPLE is unset.
- F37 improves production apply-time validation evidence but does not close
  Gate 2 or Phase 2. Schedule Import preview/matching and checked-in workbook
  parity remain open, as do workbook decoding and broader Domain work. Next:
  commit the F37 contract, repository cutover, CMake registrations, old
  validator removal, and tests; then select the precise fixture-backed review/
  preview slice. Nothing was pushed.

## Current Deployment Handoff - phase2_complete_continue_20260923

- F37 remains committed as `7049506fb81cce611e6a7f0ab635a3600c7f960d`.
  F38's typed Schedule Import matching/preview projection is implemented,
  independently verified, and committed as
  `bc6ac011504e0a499a8cdfd4b1533b49ea3f4bcb`.
- Production preview now calls the Qt-free Application projection. The
  repository constructs Qt-simplified, case-folded grade/level/room keys and
  maps typed results back to the legacy preview model; translations remain at
  the repository edge. The former `ScheduleImportMatcher` implementation and
  target ownership were removed.
- Required fixture `tests/fixtures/imports/schedule_review.xlsx` drives
  `ScheduleImportRepository::preview` against a temporary database. It asserts
  exact and weaker candidates `[43, 42]`, suggested class 43, exact/confident
  status, regular-only inventory of two, and initially absent IDs. The seed
  stores the exact class room as ` 416 ` while the workbook imports `416`.
  The fixture test has no skip or external URL path.
- App-less projection tests cover all seven ranking buckets, stable ties,
  no-match behavior, inventory, and Normal/Intensive fallback. The contract
  header is standard C++ and includes no Qt headers.
- Executor and independent fresh Windows x64 Ninja/MSVC configure/builds each
  validated 895 handwritten source owners. The Schedule Import and matching
  projection focused suites passed 2/2 in each run. QtTest totals were 24
  passed / 0 failed / 1 skipped for Schedule Import (only the existing
  optional external-workbook sample, unset) and 5 passed / 0 failed / 0
  skipped for matching projection. `git diff --check` passed. CMake emitted
  nonfatal warnings about long generated paths for unrelated test targets.
- Gate 1 remains partial because the broader Domain models are incomplete.
  Gate 2 now has production fixture-backed Schedule preview/matching evidence,
  but remains open for full validation/conflict/import/state parity and shared
  workbook decoding. Gate 3 remains partial because FileController replacement
  still uses MainWindow dirty approval and closes the old session before the
  new session succeeds. Gate 4's audited `src/next` dependency boundary
  remains satisfied. The formal Phase 2 exit gate is not met.
- Three independent solution reviews converged 2/3 on F39: move Schedule
  Import review-time overlap/conflict projection into Qt-free Application and
  share its semantics with F37 apply-time validation, while keeping translated
  warnings and dialog behavior at the UI edge. This slice is now independently
  verified and committed; see the F39 evidence below.
- Preserve the user's Sub Prep bound: the current calendar year and following
  calendar year at most. Preserve the pre-existing modified
  `cmake/sources.cmake`; it is outside F38. Nothing was pushed.

### F39 Schedule Import conflict projection

- F39 is committed as `3121d90c2db6af8e225048f016eec6f0843c1c18`
  (`Phase2 - Share Schedule Import conflict projection`). The F38 source and
  documentation handoffs remain `bc6ac011504e0a499a8cdfd4b1533b49ea3f4bcb`
  and `e7d1aa3ccb3934e8e800e8ef4d8913125f19b857` respectively.
- `src/next/application/schedule_import_overlap_projection.h` defines the
  standard-C++ projection. UI review formats its typed conflicts as translated
  warnings; application apply validation consumes the same overlap result.
- Required `tests/fixtures/imports/schedule_overlap_conflict.xlsx` drives
  production preview/review and apply. It verifies the review warning and
  disabled import action, then verifies conflicting apply persists no teacher,
  class, or class-time rows. The existing F37 trigger sentinel still passes.
- Independent fresh Windows x64 Ninja/MSVC configure validated 896 handwritten
  source owners. The three focused targets built and CTest passed 3/3. QtTest
  totals: Schedule Import 25/0/1 (the existing optional external sample was
  unset), review dialog 21/0/0, and app-less validation 12/0/0. Total: 58
  passed, 0 failed, 1 optional skip. `git diff --check` passed.
- App-less coverage includes half-open overlap/adjacency, weekdays,
  deterministic conflict ordering, Normal/Intensive schedules, skipped classes,
  and retained intensive schedules. The new projection header uses standard
  library headers only. UI and apply validation both call it.
- Gate audit after F39: app-less Domain/Application behavior remains partial
  because broader Domain models are incomplete; baseline parity remains partial
  despite fixture-backed Calendar import, Schedule preview, and conflict
  review/apply paths; the workspace boundary remains partial because
  FileController still asks MainWindow for dirty approval and closes the old
  session before a replacement succeeds; audited `src/next` dependency
  isolation remains satisfied. Phase 2 and its formal exit gate remain open.
- Remaining work includes wider baseline parity, shared workbook decoding,
  complete Domain models, generic settings, remaining feature-service
  migrations, and broader calendar/UI and document work. Preserve the Sub Prep
  limit of current and following calendar years at most. The user-modified
  `cmake/sources.cmake` remained untouched and uncommitted; nothing was pushed.

### F40 Domain schedule-time value

- F40 is committed as `2ab23fb1796dfb1761a4c48644869a9ae6e1060d`
  (`Phase2 - Add Domain schedule time value`). It adds standard-C++
  `Domain::Weekday` and `Domain::ScheduleTime::fromMinutes`, enforcing weekdays
  Monday-Sunday and same-day minute intervals with start 0..1439, end after
  start and below 1440. Half-open overlap is owned by the Domain value.
- Untrusted Schedule Import `ScheduleImportStateTime` inputs and display labels
  remain at the Application edge. The validator maps valid values once into
  `ScheduleImportProjectedTime` (`Domain::ScheduleTime` plus labels); invalid
  inputs still return `InvalidProjectedTime` with the original class/day/start/
  end labels before conflict projection. Review and apply use the typed
  projection and preserve F39 warning, conflict order, and rejection behavior.
- Independent fresh Windows x64 Ninja/MSVC Debug configure validated 897
  handwritten source owners. Four focused targets built and CTest passed 4/4.
  QtTest totals were Domain 8/0/0, state validation 13/0/0, Schedule Import
  repository 25/0/1, and review dialog 21/0/0 (67 passed, 0 failed, one
  existing optional external-workbook skip because
  `CLASSMNGR_SCHEDULE_IMPORT_SAMPLE` was unset). `git diff --check` passed.
- The checked-in F39 conflict workbook still produces the expected review
  warning and disabled action; conflicting apply persists no teachers, classes,
  or class times. The F37 pre-write trigger sentinel passed. Domain tests cover
  all weekdays, minute boundaries, invalid values, value/copy behavior,
  weekday separation, overlap, and adjacency. The Domain header has no Qt
  dependency.
- Post-F40 gate audit: Gate 1 is still Partial because broader Domain models
  remain incomplete; Gate 2 is Partial with wider baseline parity open; Gate 3
  is Partial due to FileController replacement preservation; audited `src/next`
  dependency isolation remains Satisfied. Phase 2 and the formal exit gate
  remain open. Remaining items include shared workbook decoding, generic
  settings, remaining feature-service migrations, and broader calendar/UI and
  document work. Preserve the Sub Prep current-and-following-year cap; F40 did
  not change Sub Prep or `cmake/sources.cmake`.

### F41 Schedule Import review decisions

- F41 is committed as `30ec8d7512a8847a5b1d32addabf25f252b0eabb`
  (`Phase2 - Validate Schedule Import review decisions`). It adds the Qt-free
  `ScheduleImportReviewDecisionRequest` contract and structured issue codes in
  `src/next/application/schedule_import_review_decisions.h`. The dialog uses
  the shared result for readiness and duplicate-target details; the plan
  validator adapts legacy choices into the same contract. Workbook content,
  colors/meeting checks, SQL writes, and F37 current-state validation remain at
  their existing owners.
- The required `schedule_review.xlsx` path now applies explicit accepted
  choices through the production repository and asserts result counts plus
  persisted teachers/classes/colors/schedule entries, retaining unrelated
  seeded metadata. The checked-in conflict fixture still displays a warning
  and disables Import; repository apply rejects it with zero teachers, classes,
  or schedule rows written. The F37 trigger sentinel passes.
- Independent fresh Windows x64 Debug/Ninja/MSVC verification validated 899
  handwritten source owners; four focused targets built and CTest passed 4/4.
  QtTest totals: review-decision Application contract 26/0/0, Schedule Import
  repository 25/0/1, review dialog 21/0/0, and state validation 13/0/0
  (85 passed, 0 failed, one existing optional external-workbook skip because
  `CLASSMNGR_SCHEDULE_IMPORT_SAMPLE` was unset). `git diff --check` passed.
- Gate audit after F41: Gate 1 Domain/Application is Partial with broader
  Domain models incomplete. Gate 2 baseline parity is Partial and improves
  with fixture-backed Schedule preview, conflict rejection, and accepted apply,
  but wider parity remains. Gate 3 workspace boundary is Partial because
  FileController still requires MainWindow dirty approval and closes the old
  session before replacement success. Gate 4 audited `src/next` dependency
  isolation remains Satisfied. Phase 2 is In Progress; the exit gate remains
  Open. Remaining work includes shared workbook decoding, broader Domain
  models, generic settings, remaining feature-service migrations, broader
  calendar/UI/document work, and the workspace replacement caveat. Preserve the
  Sub Prep current-and-following-year cap; `cmake/sources.cmake` was untouched.


### F42 failure-atomic workspace replacement

- F42 is committed as `8b2eb8a2a7a0dae6a22ce8a4163b35d5d9dd24ee`
  (`Phase2 - Preserve workspace on failed replacement`). The exact source
  paths are `src/data/database/database_session.cpp/.h`,
  `src/app/controllers/file_controller.cpp`,
  `tests/data_service_lifecycle_tests.cpp`, and
  `tests/file_controller_workspace_lifecycle_tests.cpp`.
- `DatabaseSession::open` stages a candidate on a unique SQL connection and
  only replaces the active session after candidate setup succeeds.
  `FileController` no longer closes the old session before replacement has
  succeeded. Repository adapters retain references to the database object, so
  F42 stores it at a stable heap address and transfers ownership with the
  repositories. This fixed a dangling-reference crash caught by the first
  independent test run during the initial settings write.
- Failed replacement preserves profile A, the same session/repository
  identity, readable settings, recent/current-file metadata, enabled actions,
  and autosave. Invalid candidate connections are cleaned up. Successful
  replacement switches to B, updates service reads and FileController
  metadata, and removes the old connection. Same-path reopen passes at the
  DataService/session layer. Coordinator tests cover dirty rejection, failed
  open snapshot preservation, and successful selection clearing; missing-path,
  invalid-startup, New Profile, Initial Setup backup, and close lifecycle cases
  also pass.
- Fresh isolated Windows x64 Ninja/MSVC with Qt 6.12.0 reconfigured the repaired
  source and verified 899 handwritten owners, each with exactly one explicit
  owner. Four focused targets built and CTest passed 4/4. QtTest totals:
  DataService lifecycle 17/0/0, FileController lifecycle 33/0/0, Workspace
  Coordinator 25/0/0, ApplicationServices workspace port 11/0/0 (passed/fail/
  errors; no skips; 86 passed overall). `git diff --check` passed with only
  line-ending notices; the production diff adds no `src/next` or
  `ClassMngrNext::` dependency. CMake warned that `vswhere.exe` was unavailable
  and about long object paths for unrelated targets, but all four assigned
  targets built. `cmake/sources.cmake` remains the user-owned uncommitted
  change and was untouched.
- Formal exit-gate audit after F42: Gates 1 and 2 remain Partial due to
  incomplete Domain models and wider baseline parity. The workspace criterion
  as written is Satisfied by the app-less coordinator create tests: dirty
  replacement is rejected, success opens WorkspaceState and clears
  SelectionState, and gateway/invalid-session failures preserve both snapshots.
  F42 additionally fixes failed production profile replacement. Direct
  FileController snapshot comparisons for invalid SQLite and same-path reopen
  remain integration coverage gaps outside that explicit criterion. Gate 4
  dependency isolation remains Satisfied. Phase 2 and the formal exit gate
  remain Open. Sub Prep stays limited to the current and following calendar
  years at most.
- Next: use a fresh three-lane Heavy-route investigation to select the next
  bounded slice from the remaining Domain and parity gaps; update the plan and
  mapping handoff before implementation.


### F43 Class Transfer review decisions

- F43 is committed as `c0e03e55aa5f5cc1897ccf97a25901a5e119c8e5`
  (`Phase2 - Validate Class Transfer review decisions`). The changed paths are
  `src/next/application/class_transfer_projection.h`,
  `src/features/classes/ui/class_import_dialog.cpp/.h`,
  `src/data/repositories/class_transfer_repository.cpp`,
  `tests/next_application_class_transfer_tests.cpp`,
  `tests/class_transfer_tests.cpp`, and the required
  `tests/fixtures/transfers/success_source.json`.
- The Qt-free Application decision validator is now used by both dialog
  readiness and repository apply-time plan validation. It requires complete,
  unique decisions; valid action/target combinations; targets in the current
  match set; and no duplicate replacement claims. It preserves zero-match
  Create, unique-match Keep/Replace of that target, and ambiguous-match
  Create or in-set Keep/Replace semantics. Repository apply rebuilds preview
  matches from current database state before validation. SQL matching,
  schedule preflight, transaction and writes remain repository-owned.
- The success fixture now exercises production parse, preview, ready dialog
  decisions, and apply. It asserts persisted class, teacher, roster, and
  regular schedule data, including Monday 3:30 PM to 3:50 PM. The existing
  conflict fixture continues to reject schedule collisions with no partial
  teacher/class/class-info/schedule/roster writes. App-less tests cover zero,
  one, and multiple matches; missing/duplicate choices; invalid actions;
  absent, foreign, or stale targets; and duplicate replacement claims.
- Independent fresh Windows x64 Ninja/MSVC Debug configure used MSVC
  19.51.36257.0 and Qt 6.12.0, validated 899 handwritten owners, and built
  both `ClassMngrClassTransferTests` and
  `ClassMngrNextApplicationClassTransferTests`. CTest passed 2/2. QtTest
  totals: Class Transfer 19/0/0 and Application contract 15/0/0
  (passed/failed/skipped; 34 passed total). The persisted end-time delta was
  rerun by the same tester with both targets still passing. `git diff --check`
  passed; the Application contract has no Qt/legacy dependency. The pre-existing
  `cmake/sources.cmake` modification remains untouched.
- Environment notes: the existing Visual Studio generator hit FileTracker
  `E_ACCESSDENIED` before compilation. The independent fresh Ninja build
  succeeded after loading `vcvarsall.bat x64`; harmless `vswhere.exe` and
  unrelated long-object-path warnings remained.
- Gate audit after F43: Gate 1 advances but remains Partial due to broader
  Domain records. Gate 2 improves with Class Transfer fixture-backed
  success/conflict behavior but remains Partial because wider baseline parity
  is incomplete. The formal WorkspaceCoordinator create criterion and audited
  `src/next` dependency isolation remain Satisfied. Non-gating integration
  caveats remain around MainWindow dirty approval, New Profile/Initial Setup
  close-before-create ordering, and direct FileController snapshot/same-path
  coverage. Phase 2 and the exit gate remain Open. Sub Prep stays capped at the
  current and following calendar years at most.
- F43 plan/mapping audit was committed as
  `00c5cc32e35322108c7fc6757fd5c80cdc0f879c`; it selected F44 from the remaining
  Domain and baseline-parity gaps. The current continuation is recorded below.


### Phase 2 Teacher Import review decisions - 2026-09-24

- F44 is committed as
  `28170a914a4dc76dc62f66677ad8f1067dfd42bf` (`Phase2 - Validate Teacher
  Import review decisions`). The seven paths are the Qt-free Application
  review-decision contract, the Teacher Import plan model, dialog adapter,
  repository validation, two focused test files, and the required
  `tests/fixtures/teacher_import/sectioned_review.xlsx` workbook.
- The contract is shared by dialog readiness/plan creation and repository
  apply validation. The repository checks reviewed Korean teacher identities
  before starting the transaction. Existing Qt-backed parsing, localized
  errors, SQL, and transaction ownership remain at their prior edges; direct
  legacy plans without review metadata keep their compatibility path.
- The checked-in fixture is required. The test
  `checkedInWorkbookProductionDialogPlanAppliesToRepository` loads it through
  the production dialog, obtains that dialog's `importPlan()`, and passes that
  exact plan to `TeacherImportRepository`. It verifies the import summary,
  included/omitted choices, Korean/Native English/GS Team persisted records,
  and manually maintained fields. Rejected choices preserve records and
  source date. App-less tests cover invalid modes, empty/duplicate/unknown
  groups, missing decisions, and invalid/duplicate indexes.
- Independent fresh Windows x64 MSVC/Ninja Debug verification used Qt 6.12.0.
  Both focused Teacher Import targets built and CTest passed 2/2. The named
  end-to-end case and invalid-decision case each passed 3/0/0 directly
  (passed/failed/skipped); neither required fixture case skipped. The external
  sample checks remain supplemental. `git diff --check` passed and the
  Application contract has no Qt or legacy dependency. `cmake/sources.cmake`
  retained SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF` and was
  not committed. The source commit contains only the seven F44 paths.
- The first independent pass identified that fixture import and dialog review
  were tested separately; the required exact-dialog-plan-to-repository test
  was added and independently rerun before commit.
- Gate 1 and Gate 2 advance but remain Partial; broader Domain records and
  baseline parity remain open. The formal workspace criterion and audited v2
  dependency isolation remain Satisfied. Phase 2 remains In Progress and its
  exit gate remains open. Preserve the Sub Prep cap of the current and
  following calendar years at most.
- F45 is now assigned: implement a Qt-free Domain `Course` catalog/value and
  route the existing Schedule Import grade/level validation through it,
  preserving the legacy catalog and fixture behavior. After independent
  verification, commit that slice, update the Phase 2 plan/mapping and repeat
  from the remaining Domain and parity gaps. Do not touch
  `cmake/sources.cmake`.


### Phase 2 Domain Course catalog - 2026-09-24

- F45 is committed as
  `eb2167e9d39a65446265b9506d749dc0e6be0d35` (`Phase2 - Add Domain course
  catalog`). The six paths are `src/next/domain/course.h`, the single
  `cmake/next.cmake` Domain ownership registration,
  `src/features/classes/config/class_info_config.cpp`,
  `src/features/schedule/services/schedule_import_plan_validator.cpp`,
  `tests/next_domain_contract_tests.cpp`, and
  `tests/schedule_import_tests.cpp`.
- `Domain::Course` is a Qt-free value/catalog of the existing 25 supported
  grade/level pairs, preserving order and capitalization. `ClassInfoConfig`
  converts from the Domain catalog for Qt-facing lists, and Schedule Import
  validation uses `Course::fromNames`. ClassInfoConfig and validator retain
  existing behavior at their feature boundary.
- App-less tests cover every pair, ordering, value/accessor semantics, invalid
  names and cross-grade pairs. The existing `schedule_review.xlsx` production
  path still persists accepted grade/level values. The invalid-pair repository
  test now seeds teacher, class, class-info, schedule-time, and profile-setting
  state, then compares every snapshot after rejection to prove no mutation or
  added rows.
- Independent Windows x64 MSVC/Ninja Debug verification used Qt 6.12.0 and a
  fresh out-of-tree build. Both focused targets built and CTest passed 2/2.
  All three direct Domain cases, the valid fixture import, and the repaired
  invalid-apply case passed 3/0/0 each. After the invalid-case test repair, the
  same fresh build rebuilt both targets and reran focused CTest 2/2 plus the
  repaired case 3/0/0. CMake source ownership validated 900 handwritten
  files. `git diff --check` passed.
- The first independent pass found that empty affected tables could not prove
  preservation; the test was strengthened with seeded records and exact
  snapshots, then rerun by the same independent tester. The only CMake code
  change is the owner registration in `cmake/next.cmake`.
  `cmake/sources.cmake` remains unchanged with SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- Gate 1 advances with a Domain record used by production Schedule Import;
  Gate 2 gains fixture-backed valid and rejected state behavior. Both remain
  Partial because broader Domain completeness and baseline parity remain.
  Workspace boundary and audited v2 dependency isolation remain Satisfied.
  Phase 2 is In Progress and the exit gate remains open. Preserve Sub Prep's
  current-and-following-calendar-year maximum.
- Three independent post-F45 investigators compared Domain, baseline-parity,
  and architecture candidates. F46 is assigned to centralize the duplicated
  Hangul-only Korean teacher identity rule as a Qt-free Domain key, used by
  both Teacher and Schedule matching. Preserve the exact five UTF-16 code-unit
  ranges and current empty-name handling; do not trim, case-fold, or normalize.
  Reuse the required Teacher and Schedule fixtures for production coverage.
  After independent verification, commit and audit the slice, then repeat
  against the remaining Phase 2 gates. Keep `cmake/sources.cmake` untouched.


### Phase 2 Korean teacher identity key - 2026-09-24

- F46 is committed as
  `bedb52e0045731bba3e4f4b7a576021bdc007b72` (`Phase2 - Centralize Korean
  teacher key`). Its seven paths are `cmake/next.cmake`,
  `src/next/domain/korean_teacher_key.h`,
  `src/next/application/schedule_import_matching_projection.h`,
  `src/features/teacher/import/teacher_import_name_utils.h`,
  `tests/next_domain_contract_tests.cpp`,
  `tests/next_application_schedule_import_matching_projection_tests.cpp`,
  and `tests/teacher_import_tests.cpp`.
- The Qt-free Domain value owns the existing five UTF-16 code-unit ranges:
  0x1100–0x11FF, 0x3130–0x318F, 0xA960–0xA97F, 0xAC00–0xD7AF, and
  0xD7B0–0xD7FF. It preserves code-unit order and does not trim or normalize.
  The Teacher QString adapter and Schedule Import matching use the shared
  rule. Empty-name behavior remains at the caller: contact parsing retains its
  same validation message, repository validation retains its required-name
  error, and Schedule matching retains its existing empty-key match behavior.
- Independent fresh Windows x64 MSVC 19.51/Ninja 1.13/CMake 4.4.2/Qt 6.12.0
  verification configured 901 handwritten source owners. The four focused
  Domain, matching, Teacher Import, and Schedule Import CTest targets passed
  4/4; Teacher Import Dialog passed 1/1. QtTest counts were respectively
  14/0/0, 6/0/0, 16/0/1, 26/0/1, and 5/0/1 (passed/failed/skipped). The three
  skips were supplemental external-workbook checks with unset sample variables.
  Required Teacher parser/review/repository and dialog-plan apply fixtures,
  Schedule matching/persisted fixture and overlap rejection passed. `git diff
  --check` passed. `cmake/sources.cmake` SHA-256 remains
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- One separate Hangul predicate remains in the sidebar marquee delegate with
  a different syllable endpoint; it is outside the Teacher/Schedule identity
  key paths in F46.
- Gate 1 and Gate 2 advance but remain Partial; broader Domain records and
  baseline parity remain. Workspace boundary and audited v2 dependency
  isolation remain Satisfied. Phase 2 remains In Progress with the exit gate
  open. Preserve the Sub Prep cap of the current and following calendar years
  at most.
- F47 completed the selected Domain Course weekly meeting-day rule; its
  implementation, independent verification, gate audit, and F48 handoff follow.


### Phase 2 Course weekly meeting-day rule - 2026-09-24

- F47 is committed as `7cba8abf952b5b32f90391844beec68eac2c3f69` (`Phase2 -
  Add Course meeting-day rule`). The commit contains only
  `src/next/domain/course.h`, `src/domain/rules/schedule_import_rules.cpp`,
  `tests/next_domain_contract_tests.cpp`, and `tests/schedule_import_tests.cpp`.
- `Domain::Course` owns typed weekly weekday patterns using
  `Domain::Weekday`. Schedule Import uses that policy for production parsing,
  partitioning, and apply validation; raw weekday text, course-name
  normalization, and localized messages remain at the feature edge. Grade
  trim+uppercase, trimmed case-insensitive Athena/Song's names, order-insensitive
  matching, duplicate/weekend rejection, and the `M3 Zeus` no-pattern-error
  behavior remain. The separate Course catalog still rejects `M3 Zeus`.
- App-less Domain tests cover paired, Athena/Song's, and single-day categories,
  allowed and rejected patterns, order, duplicates, weekends, and invalid
  enum values. The required `schedule_review.xlsx` production path persisted
  accepted rows. The fixture-derived one-day E4/Theseus pattern was rejected
  before writes; seeded teacher, class, class-info, class-time, and app-setting
  snapshots stayed unchanged. Existing invalid-course, overlap no-write, and
  Skip+prohibited-pattern (`E5`/`Zeus`, Tuesday-only) cases passed.
- Executor and independent Tester each configured fresh Windows x64 builds
  with MSVC 19.51.36257, Ninja 1.13.2, CMake 4.4.2, and Qt 6.12.0. Both built
  `ClassMngrNextDomainContractTests` and `ClassMngrScheduleImportTests`; focused
  CTest passed 2/2 in each build. Direct fixture and Domain cases passed. The
  full suite was not run. `git diff --check` passed. User-owned
  `cmake/sources.cmake` retained SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF` and was
  not included in the commit.
- After F47, Gate 1 and Gate 2 advance but remain Partial because broader Domain
  records and baseline parity are incomplete. The workspace boundary and
  audited v2 dependency isolation remain Satisfied. Phase 2 and its exit gate
  remain open. Sub Prep is capped at the current and following calendar years
  at most.
- F48 completed the selected Domain schedule-entry persistence slice; its
  verified handoff follows. Three investigators will compare the remaining
  Domain, baseline-parity, and architecture gaps to select F49.


### Phase 2 Domain schedule-entry persistence - 2026-09-25

- F48 is committed as `2055bbb5f74842e4f146a48e211df58e65908b6b` (`Phase2 -
  Add Domain schedule entry`). Its five paths are `cmake/next.cmake`,
  `src/next/domain/schedule_entry.h`,
  `src/data/repositories/schedule_import_repository.cpp`,
  `tests/next_domain_contract_tests.cpp`, and `tests/schedule_import_tests.cpp`.
- The Qt-free `Domain::ScheduleEntry` contains a typed `ClassId` and validated
  `ScheduleTime` with value/accessor semantics. Schedule Import constructs
  entries after real class IDs resolve and consumes them in the SQL persistence
  writer. The adapter keeps original weekday/time text and checks it against
  the typed value; write order and the transaction, Skip, Intensive, and
  rollback paths remain preserved. The Domain value is distinct from the
  existing UI schedule-row projection.
- App-less coverage verifies class-vs-teacher ID type distinction, equality,
  and schedule-time values. The required `schedule_review.xlsx` production
  apply compares persisted rows with typed facts after IDs resolve. The
  `schedule_overlap_conflict.xlsx` case now seeds teachers, classes,
  class_info, class_times, and app_settings and proves rejection leaves all five
  snapshots unchanged. Existing invalid-course/pattern, Skip, intensive, and
  write-failure rollback cases passed.
- Executor and independent Tester each configured fresh x64 MSVC
  19.51.36257/Ninja 1.13.2/CMake 4.4.2/Qt 6.12.0 builds and validated 902
  handwritten source owners. Both built `ClassMngrNextDomainContractTests` and
  `ClassMngrScheduleImportTests`; focused CTest passed 2/2 in each build.
  Direct QtTest totals were Domain 17/0/0 and Schedule Import 26/0/1; its single
  skip was the optional external-workbook sample. The Tester directly reran
  fixture apply, overlap rejection, Skip, and Intensive cases. `git diff
  --check` passed; the full suite was not run. User-owned `cmake/sources.cmake`
  remains at SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF` and was
  not part of the commit.
- Gate 1 and Gate 2 advance but remain Partial because broader Domain records
  and baseline parity are incomplete. The formal workspace boundary and
  audited v2 dependency isolation remain Satisfied. Phase 2 is In Progress and
  its exit gate remains Open. Sub Prep stays capped at the current and
  following calendar years at most.


### Phase 2 Calendar Import application use case - 2026-09-25

- F49 is committed as
  `6a41e958671b7fa93c301d8b25c9c4381178fd7f` (`Phase2 - Add Calendar Import
  use case`). The five paths are `cmake/next.cmake`,
  `cmake/tests/next.cmake`,
  `src/next/application/calendar_event_import_use_case.h`,
  `src/features/calendar/calendar_event_import_service.cpp`, and
  `tests/next_application_calendar_event_import_use_case_tests.cpp`.
- The Qt-free use case composes the existing Calendar Import signature-query,
  duplicate-planning, and batch-save ports. It pairs each exact UTF-16
  signature with its save request through planning, then saves accepted
  requests in order and reports imported/skipped counts. The production
  service delegates this flow while workbook parsing, network and campus
  handling, Qt signals, localized errors, and the observer-backed profiler
  timing remain at the feature edge.
- Six app-less fake-port cases cover ordered mapping, existing and in-batch
  duplicates, parser skip counts, truly empty and duplicate-only input, exact
  UTF-16 identity including an unpaired surrogate, and query/save failures.
  The required `calendar_import_parity_2026.xlsx` production test passed and
  checked persisted facts and counts. Truly empty input avoids port calls;
  duplicate-only nonempty input retains its empty batch-save call.
- Executor and independent Tester each configured fresh Windows x64 builds
  with MSVC 19.51.36257, Ninja 1.13.2, CMake 4.4.2, and Qt 6.12.0. Both built
  the app-less use-case and production parity targets; focused CTest passed
  2/2 in each build. Ownership validation covered 904 handwritten sources.
  `git diff --check` passed. The full suite was not run. The protected
  user-owned `cmake/sources.cmake` retained SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF` and was
  not included in the commit.
- Gate 1 advances but remains Partial because broader Domain and application
  contracts remain. Gate 2 gains a production Calendar Import fixture path but
  remains Partial because baseline parity is incomplete. The workspace
  criterion and audited v2 dependency isolation remain Satisfied. Phase 2 is
  In Progress and its exit gate remains Open. Sub Prep covers at most the
  current and following calendar years. Next, three investigators will compare
  remaining Domain, baseline-parity, and architecture gaps for the next slice.


### Phase 2 Calendar Import signature identity - 2026-09-25

- F50 is committed as
  `92d001db11d8c8eb973de5f238444abe855ea5c5` (`Phase2 - Add Calendar Import
  signature identity`). Its six paths are `cmake/next.cmake`,
  `cmake/tests/next.cmake`,
  `src/next/application/calendar_event_import_signature.h`,
  `src/features/calendar/academic_calendar_event_parser.cpp`,
  `src/next/platform/application_services_calendar_event_import_signature_query_port.h`,
  and `tests/next_application_calendar_event_import_signature_tests.cpp`.
- `Application::CalendarEventImportSignature` centralizes the legacy duplicate
  key used at workbook parsing and database lookup. The ordered fields are
  simplified title, normalized event type, ISO start and end dates, all-day
  `1`/`0`, and normalized time status, joined by the same delimiters. Qt
  normalization/date conversion remain at the adapters. The UTF-16 code units
  are preserved; event times, database ID, and repeat-series ID are excluded.
- The app-less test covers field order and formatting, changes to each key
  field, exact UTF-16 including placeholder-like title text, and absence of
  metadata fields. Existing `CalendarImportTests` retains coverage for
  normalization and ignored times/ID/series metadata. A Qt 6.12 probe confirmed
  the old six-argument `QString::arg` does not rescan inserted `%2` title text.
- Executor and independent Tester each configured fresh Windows x64 builds
  under MSVC 19.51.36257, Ninja 1.13.2, CMake 4.4.2, and Qt 6.12.0. Each
  configure validated 906 handwritten source owners; the signature contract,
  `ClassMngrCalendarImportTests`, and the required
  `ClassMngrCalendarEventImportParityTests` targets built, and focused CTest
  passed 3/3. The fixture `calendar_import_parity_2026.xlsx` verified the
  production parser/query path. `git diff --check` passed. The full suite was
  not run. Protected `cmake/sources.cmake` retained SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF` and was
  not part of the commit.
- Gate 1 and Gate 2 advance but remain Partial; workspace create and audited
  v2 dependency isolation remain Satisfied. Phase 2 is In Progress and the
  formal exit gate remains Open. Sub Prep stays capped at the current and
  following calendar years at most. Next, three investigators will compare
  remaining Domain, baseline-parity, and architecture gaps.

### Phase 2 typed Calendar Import signature flow - 2026-09-25

- F51 is committed as
  `e940f0c0ed8a63e740a3c2375631a22c08875f84` (`Phase2 - Carry Calendar Import
  signature through contracts`). It carries
  `Application::CalendarEventImportSignature` through parser outputs, query
  results, planner inputs, candidates, service mapping, and the application
  use case. The service no longer converts the typed value through QString and
  back to raw UTF-16 strings. The parser membership set hashes the existing
  exact UTF-16 payload; emitted candidate order remains unchanged.
- A fresh Windows x64 MSVC/Ninja configure passed the source ownership audit
  with 906 handwritten sources. The seven focused CTest cases each passed 1/1:
  `ClassMngrNextApplicationCalendarEventImportSignatureTests`,
  `ClassMngrNextApplicationCalendarEventImportSignatureQueryPortTests`,
  `ClassMngrNextApplicationCalendarEventImportPlanTests`,
  `ClassMngrNextApplicationCalendarEventImportUseCaseTests`,
  `ClassMngrCalendarImportTests`,
  `ClassMngrNextPlatformApplicationServicesCalendarEventPortTests`, and
  `ClassMngrCalendarEventImportParityTests`. The parity test used the checked-in
  `calendar_import_parity_2026.xlsx` fixture. After restoring detailed
  `QCOMPARE` output in all four typed signature equality checks,
  `ClassMngrCalendarImportTests` was rebuilt and independently rerun, passing
  1/1. No full suite was run.
- The plan audit left Gate 1 and baseline parity Gate 2 Partial; the formal
  workspace-create criterion and audited v2 dependency isolation remain
  Satisfied. Phase 2 remains In Progress and its exit gate Open. Sub Prep
  already queries at most the current and following calendar years; the
  dedicated Sub Prep plan now records that bound with source and test links.
- `cmake/sources.cmake` remains the sole unrelated modified path, with SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- Next: start three independent investigations to select the next bounded
  Phase 2 slice from the remaining Domain, baseline-parity, and architecture
  gaps, then continue one source commit per slice.

### Phase 2 shared Calendar event timing - 2026-09-25

- F52 is committed as
  `9cd9a2a4469482bc803cdc172d18a072c0fb3949` (`Phase2 - Centralize Calendar
  event timing`). It adds Qt-free `Domain::CalendarEventTiming` and routes
  event-save, edit-draft, and repeat-series-edit timing validation through
  it. Application boundaries retain their feature-specific errors and
  validation order; cross-day earlier/equal clock times remain valid.
- The exact date format now requires hyphens at positions 4 and 7 and ASCII
  digits elsewhere. App-less Domain cases reject `2026006010` and
  `2026-06110`, and cover Gregorian/leap-year boundaries, paired times,
  all-day/status policy, same-day ordering, and cross-day ordering.
- A fresh independent MSVC 19.51/Ninja/Qt 6.12 configure validated 907
  handwritten source owners. The Domain contract, Application calendar-event
  contract, and Calendar Import parity targets built. Their exact CTest cases
  passed 3/3; the parity test used the checked-in
  `calendar_import_parity_2026.xlsx` fixture. The full suite was not run.
- The plan audit leaves Gate 1 and Gate 2 Partial; workspace boundary and
  audited v2 dependency isolation remain Satisfied. Phase 2 remains In
  Progress with its exit gate Open. Sub Prep remains limited to the current
  and following calendar years at most. The user-owned
  `cmake/sources.cmake` change was not part of F52.
- Next: compare three independent investigations of the remaining Domain,
  baseline-parity, and architecture gaps, then implement and verify the next
  bounded slice.

### Phase 2 Roster Score Import parity - 2026-09-25

- F53 is committed as
  `de763a0e64b3139a2c51b99bcdd610364861b920` (`Phase2 - Verify Roster score
  import parity`). It adds `tests/roster_editor_widget_import_tests.cpp` and
  registers `ClassMngrRosterEditorWidgetImportTests` in
  `cmake/tests/pages_and_output.cmake`.
- The test uses `ClassMngrRuntime` and invokes the real private import slot. It
  seeds saved evaluations through production services in a temporary database;
  this workflow reads evaluations already saved in the database and does not
  parse a workbook. Assertions cover all four grade columns, full English /
  Korean name-pair matching including collisions, preservation of unmatched,
  empty, and English-only partial rows, autosave followed by a fresh
  `RosterService` read, idempotent re-import, and missing English/Korean column
  warnings with no persistence. Mixed Winter components total 16 points across
  six scores (about 2.667), yielding the expected B+ under the existing
  `>= 0.4` rounding rule.
- A fresh independent MSVC 19.51/Ninja/Qt 6.12 configure validated 908
  handwritten source owners. The three targets
  `ClassMngrRosterEditorWidgetImportTests`, `ClassMngrRosterModelTests`, and
  `ClassMngrSpeakingEvaluationServiceTests` built and passed exact CTest 3/3.
  No full suite was run. The first Visual Studio build attempt failed before
  compilation in `ZERO_CHECK`; the independent fresh Ninja build passed.
- The plan and parity mapping now record F53 as Gate 2 evidence only. Gate 1
  and Gate 2 remain Partial; workspace boundary and audited `src/next`
  dependency isolation remain Satisfied. Phase 2 remains In Progress and the
  formal exit gate remains Open. Sub Prep stays capped at the current and
  following calendar years at most. The modified user-owned
  `cmake/sources.cmake` was excluded from the commit.
- Three independent solution reviews compared grade-band classification
  against centralizing the repeated Qt-free Calendar event/status vocabulary.
  F54 is underway on the latter, retaining per-request trimming, limits,
  validation order, and error behavior. Continue with independent verification
  and commit each bounded slice.

### Phase 2 Calendar event vocabulary - 2026-09-25

- F54 is committed as
  `3739f2aaca23587c732dc77d6e77eddb16d92d88` (`Phase2 - Centralize Calendar
  event vocabulary`). It adds Domain classifiers for the six Calendar event
  types and the `Timed`, `Unknown`, and `Unconfirmed` statuses, then reuses them
  in edit-draft, single-save, and repeat-series validators.
- The Application contracts keep raw fields and trim at their own boundaries;
  existing 64-character limits, validation order, feature-specific error
  messages, and projection behavior remain unchanged. Domain and Application
  tests cover every accepted name, unknown/case/untrimmed rejection, padded
  valid strings with raw preservation, bounds, and operation-specific errors.
- A fresh independent Ninja/MSVC 19.51/Qt 6.12 Debug configure and build
  passed `ClassMngrNextDomainContractTests` and
  `ClassMngrNextApplicationCalendarEventTests`; exact CTest passed 2/2. No full
  suite was run. F54 adds Gate 1 evidence; Gate 1 and Gate 2 remain Partial,
  workspace boundary and audited `src/next` dependency isolation remain
  Satisfied, and the formal Phase 2 exit gate remains Open. Sub Prep stays
  capped at the current and following calendar years at most.
- Two independent Explorers compared remaining Phase 2 gaps and both selected
  exposing the existing `CourseGradeBand` classifier as F55. Route it through
  Classes tab visibility, evaluation defaulting, and Schedule's testing
  suppression while preserving each caller's normalization and distinct
  policy. The lack of a direct `forClass` grade-choice test is an acceptance
  concern; F55 is underway to cover that seam if practical.

### Phase 2 Course grade-band classification - 2026-09-25

- F55 is committed as
  `87b7bfff66bf13cc5b79180cd1142101875be3cf` (`Phase2 - Share Course grade
  band classification`). It exposes `Course::gradeBandForName` and uses the
  grade-only Domain classifier in Classes tab visibility, evaluation default
  selection, and Schedule testing suppression.
- Each feature retains `trimmed().toUpper()` at its Qt edge and keeps its
  policy: Classes hides Analytics/Evaluations for M1-M3 subject to preference;
  evaluation selects Middle for M1-M3 and Elementary otherwise; Schedule
  suppresses M2/M3 and M1 only when configured. Domain coverage confirms an
  incomplete grade/level pair can still classify by grade alone.
- A fresh independent MSVC 19.51/Ninja/Qt 6.12 configure validated 908
  handwritten source owners. `ClassMngrNextDomainContractTests`,
  `ClassMngrClassesPageTests`, `ClassMngrSchedulePrintModelTests`, and
  `ClassMngrEvaluationDefaultSelectionTests` built and passed exact CTest 4/4.
  No full suite was run. The evaluation test invokes the same school-level
  policy helper used by `forClass`; it does not instantiate the full
  ApplicationServices path.
- F55 adds Gate 1 evidence; Gate 1 and Gate 2 remain Partial. Workspace
  boundary and audited `src/next` dependency isolation remain Satisfied, and
  the Phase 2 exit gate remains Open. The user-owned `cmake/sources.cmake`
  change was not part of F55. Sub Prep stays capped at the current and
  following calendar years at most.
- Next: compare the remaining Domain/Application and baseline-parity gaps for
  another bounded slice. Keep commits path-limited and independently verify
  each focused acceptance target before documenting its gate impact.

### Phase 2 Speaking Evaluation aggregate grade - 2026-09-26

- F56 is committed as
  `c73e896fe34e186a045d73b653aa8ec9dfa89e83` (`Phase2 - Centralize Speaking
  Evaluation grades`). The Qt-free Domain rule defines six criteria and
  supported grade values, parses exact labels, and calculates the overall
  grade with the existing `>= 0.4` rounding and invalid/missing outcome.
- The rule now serves `SpeakingEvalRepository::buildRosterScoreImport`, the
  report data assembler, and the live report widget. Repository parsing still
  trims labels; report paths still require exact labels. The widget import
  test saves a padded component and an incomplete evaluation, then verifies
  B+ and N/A in a fresh roster read. The original mixed 16/6 -> B+ persistence
  and idempotence checks remain. Report tests compare the mixed grade and N/A
  through the assembler and rendered output; Domain coverage exhausts all
  15,625 valid combinations.
- A fresh independent MSVC 19.51/Ninja/Qt 6.12 configure validated 909
  handwritten source owners. `ClassMngrNextDomainContractTests`,
  `ClassMngrRosterEditorWidgetImportTests`,
  `ClassMngrSpeakingEvaluationServiceTests`, and
  `ClassMngrSpeakingEvalReportWidgetTests` built and passed exact CTest 4/4.
  No full suite was run.
- The three-investigator comparison selected this named Domain gap over a
  full Evaluation Default Selection `forClass` integration test. Gate 1 and
  Gate 2 both gain evidence but remain Partial; workspace boundary and audited
  `src/next` dependency isolation remain Satisfied; the formal Phase 2 exit
  gate remains Open. Full `forClass` integration and wider parity remain open.
  Sub Prep stays capped at the current and following calendar years at most.
- Next: review the remaining Phase 2 Gate 1 and Gate 2 gaps and select the next
  bounded slice. Leave the user-owned `cmake/sources.cmake` untouched and
  commit source and documentation paths separately after each slice.

### Phase 2 Evaluation Default Selection - 2026-09-26

- F57 is committed as
  `b38b3afef0088b4c05d6d540dda15600f48c7f59` (`Phase2 - Add Evaluation
  Default Selection contract`). It adds the Qt-free `EvaluationPeriod`
  current/previous selector and adapts both `forTermSchedule` and `forClass`
  while keeping dates, persisted-service access, and exact evaluation labels
  at the feature edge.
- App-less tests cover populated/current, empty/previous for all four periods,
  Winter-to-Fall wraparound, All, and invalid period. The production
  integration target uses real `ApplicationServices` and a temporary database;
  at 2026-09-07 it verifies M2 current Fall vs previous Summer and E4 current
  Summer vs previous Speech Contest, plus All, missing schedule, and unavailable
  class information. Failed evaluation-read behavior returns no default in
  code, though the integration test does not inject that specific service
  failure.
- The executor built five focused targets and passed 5/5 CTests. Independent
  fresh Ninja/MSVC 19.51/Qt 6.12 configuration validated 912 handwritten
  source owners; the new contract, integration, existing helper, and policy
  port tests passed 4/4. The unchanged Academic Calendar schedule-preferences
  port target repeatedly failed compilation at its generated `.moc` include
  with MSVC C1083, even though the file appeared in autogen output after the
  failure; its CTest did not run independently. The executor's separate run
  passed that target. No full suite was run; baseline cause is unconfirmed.
- F57 closes F55's test gap for the full `ApplicationServices::forClass` path
  and adds evidence to Gate 1 and Gate 2, both of which remain Partial. The
  workspace boundary and audited `src/next` dependency isolation remain
  Satisfied; the formal Phase 2 exit gate remains Open. Sub Prep remains capped
  at the current and following calendar years at most. The user-owned
  `cmake/sources.cmake` file was excluded.
- Next: compare the remaining Gate 1 and Gate 2 gaps and select another
  bounded slice. Keep the current Sub Prep cap and the explicit-manifest
  boundary.

### Phase 2 Schedule Import typed matching identities - 2026-09-26

- F58 is committed as
  `9b9183818fc2163d625a8ffb088a492a4aa631a9` (`Phase2 - Type Schedule Import
  matching identities`). The Qt-free matching contract now carries
  `Domain::TeacherId` and `Domain::ClassId` through inputs and results, and
  represents an absent suggested class with `std::optional<ClassId>`. The
  repository converts between these typed values and the existing integer
  preview at the compatibility edge.
- Matching order, tie order, categories, confidence/explanations, intensive
  fallback, and empty teacher-key behavior are preserved. Teacher IDs 0 and
  -1 remain matchable; class IDs 0 and -7 cannot become matches or suggestions
  but still appear in the initially absent inventory, matching the old rules.
  Compile-time assertions confirm teacher and class IDs cannot be assigned
  across categories.
- The executor built the matching projection target and passed its focused
  CTest 1/1. Independent fresh x64 Ninja/MSVC 19.51/Qt 6.12 configuration
  validated 912 handwritten source owners; the matching target and
  `ClassMngrScheduleImportTests` built, and both CTests passed 2/2. The latter
  includes `previewsAndAppliesCheckedInWorkbookAgainstSeededDatabase` with
  `schedule_review.xlsx`. No full suite was run. No direct production test
  asserts the no-suggestion `-1` adapter value; the existing preview model
  default remains `-1`.
- F58 adds Gate 1 typed-identity and Gate 2 fixture-parity evidence; Gate 1 and
  Gate 2 remain Partial. Workspace boundary and audited `src/next`
  dependency-isolation statuses remain Satisfied, and Phase 2 remains open.
  Sub Prep remains capped at the current and following calendar years at
  most. `cmake/sources.cmake` was excluded and its SHA-256 remained
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- Next: compare remaining Gate 1 and Gate 2 gaps and select another bounded
  slice; preserve the Sub Prep cap.

### Phase 2 Schedule Import state validation identities - 2026-09-26

- F59 source is committed as
  `7769912e1a8ccec02ecc3ace2de11ff98c719327` (`Phase2 - Type Schedule Import
  state validation IDs`). The Qt-free `ScheduleImportStateValidationRequest`
  now uses `Domain::TeacherId` and `Domain::ClassId` for resolution targets,
  teacher/class snapshots, teacher links, and projected classes. Candidate
  indexes remain integers. The repository constructs typed IDs and performs
  action-aware conversion of the legacy absence/sentinel values at the
  `scheduleService()` boundary; no UI or persistence behavior was moved into
  Application.
- Numeric database ordering is preserved with an explicit numeric comparator
  for projected class IDs, including the 2-versus-10 ordering case and
  synthetic negative IDs. App-less coverage includes compile-time ID
  distinction, selected/missing/absent/stale targets, exact skip uniqueness,
  a skipped class with a mismatched teacher key, and conflict behavior.
- Independent fresh x64 Ninja/MSVC 19.51/Qt 6.12 configuration validated 912
  handwritten source owners. Both
  `ClassMngrNextApplicationScheduleImportStateValidationTests` and
  `ClassMngrScheduleImportTests` built and passed exact CTest 2/2. The focused
  Schedule Import target includes
  `previewsAndAppliesCheckedInWorkbookAgainstSeededDatabase`; the state target
  includes the mismatched teacher-key skip regression. `git diff --check`
  passed before commit. No full suite was run. The targeted review did not add
  an exhaustive direct matrix for every action-specific sentinel conversion.
- Gates 1 and 2 gain evidence and remain Partial. Workspace boundary and
  audited `src/next` dependency isolation remain Satisfied; the Phase 2 exit
  gate remains Open. Sub Prep remains capped at the current and following
  calendar years. The protected user-owned `cmake/sources.cmake` was not
  staged or committed; SHA-256 remained
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- Next: compare remaining Gate 1/2 contracts and baseline parity for the next
  bounded slice. Keep source and documentation commits separate and preserve
  the protected CMake change.

### Phase 2 Schedule Import review-decision identities - 2026-09-26

- F60 is committed as
  `730955dd1feb24e5a46dd0bfef9f86b8ff619621` (`Phase2 - Type Schedule Import
  review decision IDs`). `ScheduleImportReviewClassResolution` and
  `ScheduleImportReviewDecisionIssue` now carry optional `Domain::ClassId`
  values. The feature PlanValidator and dialog explicitly convert legacy
  integer selections; targets <= 0 become absent. Application remains Qt-free.
- The validator preserves UpdateExisting's required-target rule, CreateNew's
  no-target rule, optional Skip targets, target-claim ordering, duplicate
  update/skip issue codes, and claimant-index details. The dialog converts
  typed target values only at the class-label boundary. Compile-time assertions
  distinguish class and teacher IDs. App-less cases assert CreateNew and Skip
  accept absent targets and preserve duplicate issue details.
- Independent fresh x64 Ninja/MSVC 19.51/Qt 6.12 configure validated 912
  handwritten source owners. Three targets built in 321 Ninja steps and
  `ClassMngrNextApplicationScheduleImportReviewDecisionsTests`,
  `ClassMngrScheduleImportDialogTests`, and `ClassMngrScheduleImportTests`
  passed exact CTest 3/3. The latter includes
  `previewsAndAppliesCheckedInWorkbookAgainstSeededDatabase` loading the
  checked-in `schedule_review.xlsx` fixture. The app-less target also passed
  1/1 after the added Skip-without-target regression. `git diff --check`
  passed. No full suite was run. The duplicate-target warning test also
  asserts the resolved existing class label `E5 Athena`.
- Gates 1 and 2 remain Partial; workspace boundary and audited `src/next`
  dependency isolation remain Satisfied; the Phase 2 exit gate remains Open.
  The F59 action-specific sentinel matrix remains an uncovered parity detail.
  Sub Prep stays capped to the current and following calendar years
  (2026–2027). The protected `cmake/sources.cmake` file was excluded and its
  SHA-256 remained
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- Next: select a bounded F61 slice from remaining Gate 1/2 gaps. Preserve the
  separate source/documentation commit sequence and protected CMake change.

### Phase 2 Evaluation Default Selection read failure - 2026-09-26

- F61 is committed as
  `5e08c2aab8c4c326463e969445757fa90e25d79c` (`Phase2 - Cover evaluation
  default read failure`). It adds
  `failedCurrentEvaluationReadReturnsNoDefault()` to
  `tests/evaluation_default_selection_integration_tests.cpp`; production code
  is unchanged.
- The test opens a unique temporary database, creates an M2 class with valid
  ClassInfo, saves the 2026 academic schedule, and sets
  `CurrentOrPreviousTerm`. Before altering storage, the successful empty Fall
  evaluation read produces Summer for 2026-09-07. It then drops
  `speaking_evaluations`, asserts the repository evaluation read is an error,
  and asserts the production `EvaluationDefaultSelection::forClass` result is
  empty. Existing missing-schedule and missing-class-info tests are retained.
- Executor verification built the target and passed
  `ClassMngrEvaluationDefaultSelectionIntegrationTests` (1/1). Independent
  fresh x64 Ninja/MSVC 19.51/Qt 6.12 configuration validated 912 source
  owners, built the integration target, and passed the exact CTest 1/1.
  `git diff --check` passed; no full suite was run.
- Gate 2 gains a distinct production-path error case; Gates 1 and 2 remain
  Partial. Workspace boundary and audited `src/next` dependency isolation
  remain Satisfied; Phase 2 exit gate remains Open. F59's action/sentinel
  matrix remains uncovered. Sub Prep
  remains capped to 2026-2027. Protected `cmake/sources.cmake` was excluded and
  SHA-256 remained
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- Next: compare remaining Gate 1/2 gaps for F63 and preserve the separate
  source/documentation commit sequence.

### Phase 2 Schedule Import sentinel characterization - 2026-09-26

- F62 is committed as
  `691e56fbdcc536aaaf577602feeac25fc5b7227f` (`Phase2 - Characterize Schedule
  Import sentinels`). The repository-boundary matrix covers Reuse and
  UpdateRoom with teacher IDs -1/0 and matching rows present or absent; Create
  and Skip teacher actions with nonpositive and positive foreign targets; and
  class CreateNew/Skip sentinels, exact/mismatching positive Skip targets, and
  stale positive UpdateExisting targets. Rejected cases compare persisted
  database snapshots. Positive CreateNew and nonpositive UpdateExisting class
  targets are documented as F60 PlanValidator rejections.
- A fresh independent x64 Ninja/MSVC 19.51/Qt 6.12 configure built
  `ClassMngrNextApplicationScheduleImportStateValidationTests` and
  `ClassMngrScheduleImportTests`; exact CTest passed 2/2. The latter includes
  `previewsAndAppliesCheckedInWorkbookAgainstSeededDatabase` with
  `tests/fixtures/imports/schedule_review.xlsx`. No full suite was run.
- Coverage limit: F60 already converts nonpositive class target IDs to absence
  before state validation, which does not inspect CreateNew targets. Therefore
  CreateNew class sentinel rows verify end-to-end apply behavior but do not
  isolate F59's adapter conversion.
- F62 adds reachable action/sentinel evidence to Gates 1 and 2; both remain
  Partial. Workspace boundary and audited `src/next` dependency isolation
  remain Satisfied; Phase 2 exit gate remains Open. Sub Prep remains capped at
  the current and following calendar years (2026-2027). The protected
  `cmake/sources.cmake` file was excluded; SHA-256 remains
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- Next: select F63 from the remaining Gate 1/2 gaps. Keep source and audit
  commits separate and preserve the protected CMake change.

### Phase 2 Schedule Import no-suggestion preview sentinel - 2026-09-26

- F63 is committed as
  `bf4251eca530066ba65b00021f63779d185bd64e` (`Phase2 - Cover Schedule Import
  missing suggestions`). In the checked-workbook production preview test, the
  first M3/Song's candidate has empty matching IDs, legacy suggestion `-1`,
  `exactMatch == false`, and confidence `None`. This covers the repository
  adapter result when the Qt-free matching projection has no suggested class;
  the app-less projection tests already assert optional absence.
- Two fresh independent Windows x64 Debug Ninja/MSVC 19.51/Qt 6.12 trees
  validated 912 handwritten source owners each, built
  `ClassMngrScheduleImportTests` and
  `ClassMngrNextApplicationScheduleImportMatchingProjectionTests`, and passed
  those exact CTests 2/2 in each tree. The first target includes the checked-in
  `tests/fixtures/imports/schedule_review.xlsx` apply fixture. No full suite
  was run; `git diff --check` passed.
- F63 closes the directly observable F58 no-suggestion sentinel gap. Gates 1
  and 2 remain Partial; workspace boundary and audited `src/next` dependency
  isolation remain Satisfied; Phase 2 exit gate remains Open. Sub Prep remains
  capped at the current and following calendar years (2026-2027). Protected
  `cmake/sources.cmake` remains excluded with SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- Next: select F64 from remaining Gate 1/2 gaps. Continue separate source and
  audit commits; preserve the protected CMake change.

### Phase 2 student name-pair identity - 2026-09-26

- F64 is committed as
  `559b4feaa8fd67c01cd2f4d0f3ddd7dc0f166de5` (`Add typed student name pairs
  to roster score import`). Added Qt-free
  `src/next/domain/student_name_pair.h` and registered it in
  `cmake/next.cmake`. The value stores independent UTF-16 fields, rejects
  either empty component, and compares/orders the exact fields. Only the
  roster score-import join now uses this value; `QString::trimmed()` remains
  at the feature boundary and `insert_or_assign` preserves last-write-wins.
- `tests/next_domain_contract_tests.cpp` covers empty halves, exact equality,
  case/internal-whitespace distinction, UTF-16 supplementary characters,
  ordering, and formerly ambiguous U+001F-separated component pairs.
  `tests/roster_editor_widget_import_tests.cpp` retains real full-pair,
  partial-pair, persistence, and idempotence coverage, adds a one-sided trim
  regression, and verifies a later duplicate legacy row overwrites an earlier
  score. Current validation rejects duplicates; the fixture directly populates
  existing in-range row 1 to represent legacy stored data.
- Executor and independent Tester each configured or used a fresh Windows
  x64 Debug Ninja/MSVC 19.51/Qt 6.12 tree. Both focused targets built and exact
  CTests `ClassMngrNextDomainContractTests` and
  `ClassMngrRosterEditorWidgetImportTests` passed 2/2. The Tester build
  reported 913 handwritten source owners. `git diff --check` passed; no full
  suite was run.
- Gates 1 and 2 remain Partial; workspace boundary and audited `src/next`
  dependency isolation remain Satisfied; Phase 2 exit remains Open. Sub Prep
  remains capped to 2026-2027. Protected `cmake/sources.cmake` stayed excluded
  at SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- Next: compare remaining Gate 1 and Gate 2 gaps for F65. Keep source and
  documentation commits separate and preserve the protected user change.

### Phase 2 legacy profile migration through workspace open - 2026-09-26

- F65 is committed as
  `a4fbffb91228ab1d783ac782ff572d49d3c28b65` (`Cover legacy profile migration
  through FileController`). Only
  `tests/file_controller_workspace_lifecycle_tests.cpp` changed. The new test
  materializes the checked-in `legacy_startup.sql` fixture into a temporary
  `.db` and opens it through FileController and WorkspaceCoordinator.
- The test reads teacher, class, ClassInfo, and schedule values through the
  production services and asserts the normalized active path. The legacy
  nonpositive teacher reference is repaired to SQL NULL; the service maps the
  unassigned relationship to `-1`. The active profile reaches
  `DatabaseSchemaManager::LatestSchemaVersion` (6). Migration retains
  `.pre-schema-v4-backup`, whose stored schema version is 3 and whose class
  teacher link is already repaired.
- Executor and independent Tester each configured a fresh Windows x64 Debug
  Ninja/MSVC 19.51/Qt 6.12 tree, validated 913 handwritten source owners, built
  `ClassMngrFileControllerWorkspaceLifecycleTests` and
  `ClassMngrDatabaseSchemaManagerTests`, and passed exactly those CTests 2/2.
  `git diff --check` passed; no full suite was run. Protected
  `cmake/sources.cmake` remained excluded with SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- F65 adds Gate 2 legacy `.db` production-open parity evidence; Gate 2 remains
  Partial and Gate 1 remains Partial. Workspace boundary and audited
  `src/next` dependency isolation remain Satisfied; Phase 2 exit remains Open.
  Sub Prep remains capped at 2026-2027. Next: select F66 from the remaining
  gate gaps; keep source and documentation commits separate.

### Phase 2 teacher display-name precedence - 2026-09-26

- F66 source/test commit: `9afa17f47aadb7188916cc091e370f5d0bea98bb`
  (`Extract Sub Prep teacher display name rule`). Added the Qt-free
  `src/next/domain/teacher_display_name.h` and registered it in
  `cmake/next.cmake`. It owns the selected exact UTF-16 name in legacy order:
  preferred name, English, preferred romanization, Korean.
- The Sub Prep schedule-summary and class-details adapters trim their Qt
  inputs at the platform boundary and use the shared Domain rule. Summary
  retains `N/A` for no name; class details retains an empty value. Added
  app-less precedence/empty/copy/non-ASCII tests and production adapter
  coverage for padded preferred names and both empty fallbacks. No range logic
  changed.
- Executor tree `build/phase2-f66-teacher-display-name-executor-20260926` and
  independent Tester tree
  `build/phase2-f66-teacher-display-name-tester-20260926-independent-01`
  each used a fresh Windows x64 Debug Ninja/MSVC 19.51.36257/Qt 6.12 build,
  validated 914 handwritten source owners, built
  `ClassMngrNextDomainContractTests` and
  `ClassMngrNextPlatformApplicationServicesSubPrepPrintSourcePortTests`, and
  passed those exact CTests 2/2. No full suite was run. `git diff --check`
  passed.
- Gate 1 and Gate 2 remain Partial; workspace boundary and audited `src/next`
  dependency isolation remain Satisfied; Phase 2 exit gate remains Open. Sub
  Prep remains capped at the current and following years (2026-2027). The
  protected user change `cmake/sources.cmake` stayed excluded with SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- Next: select F67 from the remaining Phase 2 gaps after the three independent
  Investigator reviews. Keep source and documentation commits separate.

### Phase 2 Schedule Import CreateNew target consistency - 2026-09-26

- F67 source/test commit: `4081cc0fcbfb504766e8e10f98839f9eeffbf6ce`
  (`Reject targeted Schedule Import CreateNew state`). The application state
  validator now returns typed `CreateNewClassHasTarget` when CreateNew carries
  a class ID; targetless CreateNew still passes. The repository maps the new
  error to a translated message. Direct app-less tests cover target ID 42 and
  the valid absent target. The existing ReviewDecisions contract continues to
  reject the same combination.
- The focused production Schedule Import CTest was rerun as a regression
  guard. Normal plan validation rejects this input upstream, so F67 does not
  directly exercise the new state-validation branch through the production
  import workflow and does not add new Gate 2 parity evidence. F62's distinct
  CreateNew adapter conversion observability limit remains.
- Executor tree `build/phase2-f67-create-new-state-target-executor-20260926`
  and independent Tester tree
  `build/phase2-f67-create-new-state-target-tester-20260926-independent-01`
  each used fresh Windows x64 Debug Ninja/MSVC 19.51/Qt 6.12 builds, validated
  914 handwritten source owners, built and passed exactly these CTests 3/3:
  `ClassMngrNextApplicationScheduleImportStateValidationTests`,
  `ClassMngrNextApplicationScheduleImportReviewDecisionsTests`, and
  `ClassMngrScheduleImportTests`. No full suite was run; `git diff --check`
  passed.
- Gate 1 gains direct app-less state-validation evidence and remains Partial.
  Gate 2 remains Partial with existing production evidence revalidated;
  workspace boundary and audited `src/next` dependency isolation remain
  Satisfied. Phase 2 exit remains Open. Sub Prep remains capped at the current
  and following calendar years (2026-2027). The protected user change
  `cmake/sources.cmake` stayed excluded at SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- Next: select F68 from the remaining gates with three independent
  Investigator reviews. Keep source and documentation commits separate.

### Phase 2 calendar campus visibility - 2026-09-26

- F68 source/test commit: `3ee0b1c6` (`Extract Qt-free calendar campus
  visibility policy`). Added the Qt-free
  `Application::CalendarEventCampusVisibilityPolicy`; the existing Qt feature
  adapter retains `QString` trimming, campus-code normalization, one-to-one
  case folding, and the legacy typed-summary and `CalendarEvent` entry points.
- App-less policy tests cover default-visible cases, exact campus identity,
  literal punctuation, token boundaries including `S2`/`S20`, and lower-case
  neighbors. Feature-adapter tests cover the Kelvin sign U+212A and dotless i
  U+0131 boundary behavior. These Unicode cases are targeted regressions, not
  an exhaustive equivalence proof for all Qt regex case folding.
- Executor tree
  `build/phase2-f68-calendar-campus-policy-executor-recheck-20260926-01` and
  independent Tester tree
  `build/phase2-f68-calendar-campus-policy-tester-20260926-independent-01`
  each used a fresh Windows x64 Debug Ninja/MSVC 19.51/Qt 6.12 build,
  validated 915 handwritten source owners, and built and passed exactly
  `ClassMngrNextApplicationCalendarEventTests`,
  `ClassMngrCalendarEventCacheTests`, and `ClassMngrCalendarImportTests`
  (3/3). `git diff --check` passed; no full suite was run.
- Gate 1 gains direct app-less policy evidence and remains Partial. Gate 2
  remains Partial; the adapter checks do not provide additional checked-in
  baseline fixture parity. Workspace boundary and audited `src/next`
  dependency isolation remain Satisfied; Phase 2 exit gate remains Open. Sub
  Prep stays capped at the current and following calendar years (2026-2027).
  Protected user change `cmake/sources.cmake` remains excluded at SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- Next: select F69 from three independent Investigator reviews. Keep source
  and documentation commits separate.

### Phase 2 Schedule Import shared state projection - 2026-09-26 (F69)

- Source/test commit: `95aaefa4` (`Extract Schedule Import state projection`).
  The Qt-free `schedule_import_state_projection.h` owns the final set of
  schedule rows, their order, typed existing-class/candidate references, and
  whether persistence replaces or keeps existing rows. Repository apply uses
  one projection vector for overlap validation and persistence; generated
  class IDs are resolved only after inserts. Intensive UpdateExisting checks
  untouched existing schedules for overlap but leaves their persisted row IDs
  unchanged.
- Changed source/test files: `cmake/next.cmake`,
  `src/data/repositories/schedule_import_repository.cpp`,
  `src/next/application/schedule_import_state_projection.h`,
  `src/next/application/schedule_import_state_validation.h`,
  `tests/next_application_schedule_import_state_validation_tests.cpp`, and
  `tests/schedule_import_tests.cpp`.
- Executor tree `build/f69x64` and independent Tester tree
  `build/f69_projection_independent_verification` each used a fresh Windows
  x64 Debug Ninja/MSVC 19.51.36257/Qt 6.12 build, validated 916 handwritten
  source owners, and passed exactly
  `ClassMngrNextApplicationScheduleImportStateValidationTests` and
  `ClassMngrScheduleImportTests` (2/2). These suites assert persisted
  `schedule_review.xlsx` rows, checked-in overlap rejection before writes,
  intensive replacement/preservation including untouched row identity, skip
  preservation, and rollback. `git diff --check` passed; no full suite was run.
- During verification, a `QCOMPARE` around a braced `QStringList` exposed its
  commas to the macro. The assertion now builds a local `QStringList` before
  comparing; both fresh trees passed afterward.
- Gate 1 gains app-less projection behavior and Gate 2 gains checked-in
  fixture-backed persisted-row parity; both remain Partial. Workspace
  boundary and audited `src/next` isolation remain Satisfied. Phase 2 exit
  gate remains Open. Sub Prep is still limited to the current and following
  calendar years (2026-2027). Protected `cmake/sources.cmake` stayed excluded
  at SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- F69 source/test and separate documentation commits are complete
  (`95aaefa4` and `4140b6b1`). F70's bounded work and verification are recorded
  below.

### Phase 2 Class Transfer matching policy - 2026-09-26 (F70)

- Source/test commit: `2f3d414c` (`Extract Class Transfer preview matching
  policy`). Added Qt-free `Application::matchClassTransferCandidates` in
  `src/next/application/class_transfer_matching_policy.h`. The repository
  adapter keeps Qt whitespace simplification and case folding, snapshots
  database candidates, delegates the rule, then maps typed domain IDs to the
  legacy integer preview.
- Changed source/test files: `cmake/next.cmake`,
  `src/next/application/class_transfer_matching_policy.h`,
  `src/data/repositories/class_transfer_repository.cpp`,
  `src/next/application/class_transfer_projection.h`,
  `tests/next_application_class_transfer_tests.cpp`, and
  `tests/class_transfer_tests.cpp`.
- App-less tests cover both-name and single-name teacher matching, empty-name
  rejection, class course and teacher identity, assigned-but-unloaded teacher
  placeholders, unassigned fallback, and result ordering. Production adapter
  coverage verifies whitespace and ASCII case normalization. The checked-in
  `success_source.json` and `conflict_source.json` paths assert preview IDs;
  the conflict path rejects a schedule collision without changing destination
  data. Unicode case-fold equivalence is not exhaustively tested.
- Executor tree
  `build/f70-class-transfer-preview-application-msvc-ninja-x64` and
  independent Tester tree
  `C:\Users\wfelt\AppData\Local\Temp\phase2-f70-transfer-matching-tester-20260926`
  each used a fresh Windows x64 Debug Ninja/MSVC 19.51.36257/Qt 6.12 build,
  validated 917 handwritten source owners, and built and passed exactly
  `ClassMngrNextApplicationClassTransferTests` and
  `ClassMngrClassTransferTests` (2/2). `git diff --check` passed; no full suite
  was run. Optional Vulkan/vswhere and long-path warnings did not affect the
  independent build or tests.
- Gate 1 gains direct app-less matching-policy evidence. Gate 2 revalidates
  checked-in preview and conflict no-write behavior through the moved rule;
  both remain Partial. Workspace boundary and audited `src/next` isolation
  remain Satisfied; Phase 2 exit remains Open. Sub Prep stays capped at the
  current and following calendar years (2026-2027). Protected
  `cmake/sources.cmake` stayed excluded at SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- F70 source/test and separate plan/mapping/deployment documentation commits
  are complete (`2f3d414c` and `91d01551`). F71's implementation and evidence
  follow below.

### Phase 2 Class Transfer typed review identities and replacement parity - 2026-09-26 (F71)

- Source/test commit: `9b090cb5` (`Type Class Transfer review decision
  identities`). `ClassTransferReviewDecisionRequest` now stores candidate IDs
  and issue targets as typed `Domain::ClassId`/`Domain::TeacherId`; selected
  targets use `std::optional` rather than an integer sentinel. The Application
  validator keeps action, membership, duplicate replacement, and missing-choice
  rules app-less. Dialog and repository adapters retain legacy integer UI and
  plan APIs, convert positive IDs, map exactly `-1` to absence, and reject
  other nonpositive IDs with the existing action-specific messages and error
  precedence.
- Changed source/test files: `src/next/application/class_transfer_projection.h`,
  `src/features/classes/ui/class_import_dialog.cpp`,
  `src/data/repositories/class_transfer_repository.cpp`,
  `tests/next_application_class_transfer_tests.cpp`, and
  `tests/class_transfer_tests.cpp`.
- App-less tests assert typed categories, absence, typed issue identity, and
  existing validation rules. The checked-in `success_source.json` path seeds
  matching destination teacher/class rows and applies dialog-selected Replace.
  It asserts the retained destination ClassId and teacher profile, replaced
  class details/schedule/roster, and cleared old evaluation rows. The existing
  checked-in Create fixture and `conflict_source.json` no-write behavior remain.
  Direct dialog checks cover class targets 0/-2 and teacher targets 0/-2 for
  both available actions; repository checks cover class Create/Replace and
  teacher Create/Keep with 0/-2 plus invalid-action precedence.
- Executor tree `build/phase2-f71-typed-class-review-msvc-ninja-x64` and
  independent Tester tree
  `C:\Users\wfelt\AppData\Local\Temp\phase2-f71-typed-review-independent-20260926-v3`
  used separate fresh Windows x64 Debug Ninja/MSVC 19.51.36257/Qt 6.12 builds.
  Each validated 917 handwritten source owners and passed exactly
  `ClassMngrNextApplicationClassTransferTests` and
  `ClassMngrClassTransferTests` (2/2). The independent Tester reran after the
  final dialog assertions. `git diff --check` passed; no full suite was run.
  An initial Ninja preset invocation failed because it supplied an unsupported
  x64 platform; direct Ninja configuration under the Visual Studio developer
  environment succeeded.
- Gate 1 gains a typed app-less review-decision contract and Gate 2 gains
  fixture-backed successful replacement parity; both remain Partial. Workspace
  boundary and audited `src/next` isolation remain Satisfied; Phase 2 exit
  remains Open. Sub Prep stays capped at current and following years
  (2026-2027). Protected `cmake/sources.cmake` stayed excluded at SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- F71 source/test and separate plan/mapping/deployment documentation commits
  are complete (`9b090cb5` and `5a9fe695`). F72's test and verification follow.

### Phase 2 synthetic Intensive workbook path - 2026-09-26 (F74)

- Source/test commit: 3e0a8d64 (Verify synthetic intensive schedule import flow).
  Added source-readable authored worksheet cells at
  tests/fixtures/imports/schedule_intensive_synthetic_worksheet.xml and
  previewsAndAppliesSyntheticIntensiveWorkbookAgainstSeededDatabase in
  tests/schedule_import_tests.cpp. The test parses them as Intensive, checks
  fixed candidate and preview expectations, selects UpdateExisting, and applies.
- Assertions verify persisted target Intensive rows, retained class identity
  and no class creation, unchanged ID/value snapshots for an untouched
  Intensive row, and unchanged regular schedule rows. Existing workbook,
  direct-plan Intensive, ReplaceWithNew, conflict, and rollback coverage remain.
- Executor used build/phase2-f69-schedule-state-projection-executor-ninja-msvc-20260926
  (Windows x64 Debug Ninja/MSVC 14.51.36231/Qt 6.12.0). Independent Tester
  used a fresh tree at
  C:\Users\wfelt\AppData\Local\Temp\f74_intensive_verify_20260926
  (Windows x64 Debug Ninja/MSVC 19.51.36257/Qt 6.12.0). CMake validated 917
  handwritten source owners; all three targets built and passed CTest 3/3:
  ClassMngrScheduleImportTests,
  ClassMngrNextApplicationScheduleImportStateValidationTests, and
  ClassMngrNextApplicationScheduleImportMatchingProjectionTests.
- Exact focused commands:
  cmake --build <build-dir> --target ClassMngrScheduleImportTests ClassMngrNextApplicationScheduleImportStateValidationTests ClassMngrNextApplicationScheduleImportMatchingProjectionTests
  and
  ctest --test-dir <build-dir> -R "ClassMngrScheduleImportTests|ClassMngrNextApplicationScheduleImportStateValidationTests|ClassMngrNextApplicationScheduleImportMatchingProjectionTests" --output-on-failure.
- git diff --check passed; no full suite was run. CMake emitted unrelated
  object-path/Vulkan-header warnings; both focused builds succeeded. F74 is
  synthetic production-flow coverage only; the repo has no historical
  Intensive workbook paired with a legacy-output oracle, so this does not close
  baseline parity. Gate 2 remains Partial; Gate 1 is unchanged. Workspace
  boundary and audited src/next isolation remain Satisfied; Phase 2 exit
  remains Open. Sub Prep remains capped at current and following years
  (2026-2027).
- The protected cmake/sources.cmake SHA-256 remains
  9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF.
  Git status marks it modified even though the Tester confirmed the worktree
  hash and index/blob match the baseline; leave it untouched and unstaged.
- F74 source/test and separate documentation commits are complete (`3e0a8d64`
  and `55581417`). F75 source/test commit `3139bdf4` extracts ordered exact
  typed duplicate-pair grouping into the existing Qt-free `StudentNamePair`
  header and adapts shared, roster, and speaking-evaluation validation.
- Executor passed four focused CTests; the independent fresh Tester passed the
  same four plus `ClassMngrRosterEditorWidgetImportTests` (5/5 total). The
  independent tree used Windows x64 Debug, CMake 4.4.2, Ninja 1.13.2, Qt 6.12.0,
  and MSVC 19.51.36257. CMake validated 917 handwritten source owners and
  `git diff --check` passed. No full suite was run.
- F75 adds Gate 1 app-less behavior evidence; Gate 1 and Gate 2 remain Partial,
  with no new historical baseline parity. Workspace boundary and audited
  `src/next` isolation remain Satisfied; Phase 2 exit remains Open. Sub Prep
  stays capped at 2026-2027. The protected `cmake/sources.cmake` remains
  excluded at SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- F76 is selected: add a populated speaking evaluation to the checked-in Class
  Transfer success fixture and assert its full persisted row through the
  fixture-driven review/apply path. This is checked-fixture regression
  coverage, not historical baseline parity.

### Phase 2 Class Transfer speaking-evaluation fixture regression - F76

- Source/test commit `7a8b80c6` adds one named 11-column Fixture Evaluation
  row to `tests/fixtures/transfers/success_source.json`. Create/apply and
  replacement paths compare all 25 persisted rows against the literal expected
  first row plus blank remainder; replacement also retains the destination-only
  evaluation-clearing assertion.
- Executor and independent fresh Windows x64 Debug builds used CMake 4.4.2,
  Ninja 1.13.2, Qt 6.12.0, MSVC 19.51.36257; CMake validated 917 source owners
  and `ClassMngrClassTransferTests` passed 1/1. `git diff --check` passed; no
  full suite. CMake reported optional Vulkan-header/object-path warnings and a
  non-blocking `vswhere.exe` setup message.
- F76 is checked-fixture regression only: the fixture has no historical export
  provenance or independent legacy-output oracle. Gate 2 gains checked-fixture
  evidence and remains Partial; Gate 1 is unchanged and remains Partial.
  Workspace boundary and audited `src/next` isolation remain Satisfied. Phase 2
  remains Open. Sub Prep remains capped at 2026-2027; protected
  `cmake/sources.cmake` stays unstaged at the recorded SHA-256.

### Phase 2 weekly Class Transfer schedule-overlap policy - F77 verified

- Source/test commit `dd3bbc01` adds `ClassTransferScheduleCandidate` and an
  ordered, Qt-free weekly overlap policy in the existing
  `class_transfer_projection.h`. The repository adapter keeps legacy weekday
  and clock parsing, class labels, localized diagnostics, and duplicate
  rendered-message suppression.
- The app-less policy tests cover half-open/touching intervals, regular versus
  intensive separation, incoming/existing order, Sunday overnight wrap, and
  equal endpoints as 24 hours. Repository tests cover parsed Sunday overnight
  and equal-endpoint conflicts with exact diagnostics and pre-write/no-write
  assertions; the checked-in conflict fixture asserts the exact combined
  regular/intensive diagnostic and unchanged destination state.
- Independent fresh verification used a temporary snapshot based on archive
  commit `4aa2d7bd` plus the current F77 files (Windows x64 Debug, CMake 4.4.2,
  Ninja 1.13.2, MSVC 19.51.36257, Qt 6.12.0). Configure validated 917
  handwritten source owners.
  `ClassMngrNextApplicationClassTransferTests` and
  `ClassMngrClassTransferTests` built and passed (2/2); `git diff --check`
  passed. Configure reported nonfatal Vulkan-header, `vswhere.exe`, and long
  object-path warnings. No full suite was run.
- F77 adds app-less Domain/Application behavior evidence to Gate 1 and
  checked-fixture conflict evidence to Gate 2; both remain Partial. The
  checked fixture is regression coverage, not an independently sourced
  historical output oracle. Workspace boundary and audited `src/next`
  isolation remain Satisfied; Phase 2 remains In Progress with its exit gate
  Open. Sub Prep remains capped at 2026-2027. Protected
  `cmake/sources.cmake` remains excluded at SHA-256
  `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.

### Phase 2 Schedule Import duplicate-target fixture coverage - F78 selected

- Use permanent `schedule_large_conflict.xlsx` in the repository apply test.
  Assign both imported classes to the same existing class, assert apply rejects
  the plan before writes, and compare seeded teacher, class, class-info,
  schedule, and settings snapshots. Keep production code unchanged unless the
  fixture path exposes a defect.
- Focused targets: `ClassMngrScheduleImportTests`,
  `ClassMngrNextApplicationScheduleImportReviewDecisionsTests`, and
  `ClassMngrScheduleImportDialogTests`. This adds required checked-fixture
  regression evidence, not an independent historical-output oracle.

### Phase 2 Schedule Import duplicate-target fixture regression - F78 verified

- Source/test commit 68ab0faa replaces the synthetic empty-candidate duplicate-target test with permanent schedule_large_conflict.xlsx coverage. It loads Current-sheet Alice E4 Hercules candidates, verifies the two candidates are distinct, directs both to one seeded existing destination, asserts the exact duplicate-target error, and compares persisted teachers, classes, class information, regular and intensive schedules, and app settings before and after rejection.
- Executor verification passed ClassMngrScheduleImportTests. Independent fresh Windows x64 Debug verification used CMake 4.4.2, Ninja 1.13.2, MSVC 19.51.36257, and Qt 6.12.0; CMake validated 917 handwritten source owners and the focused Schedule Import, review-decision, and dialog targets passed (3/3). git diff --check passed; no full suite was run. The optional external workbook sample was skipped because CLASSMNGR_SCHEDULE_IMPORT_SAMPLE was unset.
- F78 is checked-fixture regression coverage, not independent historical parity. Gate 1 and Gate 2 remain Partial; workspace boundary and audited src/next isolation remain Satisfied. Phase 2 exit remains Open. Sub Prep remains capped at 2026-2027. Protected cmake/sources.cmake remains excluded at SHA-256 9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF.

### Phase 2 Class Transfer validated weekly interval contract - F79 selected

- Source/test commit 947edd93 makes public app-less ClassTransferScheduleCandidate construction go through a factory from category, parsed weekday index, and start/end minute-of-day. It validates category/day/clock bounds and preserves end-at-or-before-start as next-day rollover, equal endpoints as 24 hours, and Sunday endpoints beyond the weekly boundary. The repository keeps QString parsing and exact legacy diagnostics.
- Executor fresh Windows x64 Debug configure used CMake 4.4.2, Ninja 1.13.2, MSVC 19.51.36257, and Qt 6.12.0; configure validated 917 handwritten source owners, all 313 build actions passed, and ClassMngrNextApplicationClassTransferTests plus ClassMngrClassTransferTests passed (2/2). Independent fresh-tree verification overlaid the protected worktree manifest at its exact SHA-256, validated 917 owners, built and passed the same two targets, and git diff --check passed. No full suite was run.
- Gate 1 gains app-less validated interval behavior and remains Partial; Gate 2 remains Partial. Workspace boundary and audited src/next isolation remain Satisfied. Phase 2 exit remains Open. Sub Prep stays capped at 2026-2027. The protected cmake/sources.cmake remains excluded at the recorded SHA-256.

### Phase 2 Korean Teacher Import sparse-update contract - F80 verified

- Source/test commit `15cd876d` adds the Qt-free Korean sparse-update policy in `src/next/application/korean_teacher_import_update.h` and adapts `TeacherImportRepository`. The policy carries typed `TeacherId` and `KoreanTeacherKey`, validates key/name consistency, canonicalizes the imported Hangul name, preserves blank room/birthday/phone values, and identifies unchanged results. Qt Unicode trimming and legacy integer SQL identity remain at the repository edge.
- App-less tests cover mixed and all-blank updates, retained ID/key, canonicalized name, and mismatched keys. The checked `sectioned_review.xlsx` repository and dialog-plan paths seed suffix-D Hong and assert update+create counts, retained database ID, imported contact fields, every seeded manual profile field, one Hong row, no omitted candidates, and source date `2026-09-01`. The repository test also proves the all-blank import fires no teacher UPDATE trigger.
- Independent verification used a fresh archive at base commit `4abfd685` with the F80 source/test overlay, Windows x64 Debug, CMake 4.4.2, Ninja 1.13.2, MSVC 19.51.36257, and Qt 6.12.0. CMake source ownership validated 919 handwritten files; all three targets built in 315 actions and passed CTest 3/3. The dialog target also passed 1/1 with both Windows and offscreen QPA. `ClassMngrTeacherImportTests` reported 16 passes and one optional external-workbook skip. `git diff --check` passed; no full suite was run. Protected `cmake/sources.cmake` remained excluded at SHA-256 `9B15C799FCD0637A4486C54CCAF5D313072A92396F35E575639AD85824347CFF`.
- F80 advances Gate 1 and checked-fixture Gate 2 evidence; both remain Partial. The fixture is not an independently sourced historical-output oracle. Workspace boundary and audited `src/next` isolation remain Satisfied; Phase 2 exit remains Open. Sub Prep remains capped at 2026-2027.

### Phase 2 Native English Teacher Import sparse update - F81 selected

- Extract the existing Native English Teacher matched-row merge into a Qt-free Application policy. Preserve adapter-owned Qt name matching/simplification and field trimming; keep the native table's integer row ID in the repository.
- Test sparse nonblank updates, blank-field preservation, name simplification, and unchanged detection app-less. Route the matching Alex row in `sectioned_review.xlsx` through the policy and assert its persisted identity and fields with no duplicate. Focused targets: the app-less policy CTest and `ClassMngrTeacherImportTests`; include the dialog target if its plan path changes.
- This is checked-fixture regression evidence, not historical-output parity. Gate 1 and Gate 2 remain Partial. Sub Prep remains capped at 2026-2027.

### Phase 2 Native English Teacher Import sparse update - F81 verified

- Source/test commit `118baceb` adds a Qt-free Native English Teacher update policy. It carries the separate native profile values as UTF-16 strings, merges the five optional fields only when incoming values normalize to nonempty, sets the imported name from the adapter-normalized value, and detects unchanged results. Qt trimming/simplification and native-table integer row identity remain in the repository adapter.
- The checked `sectioned_review.xlsx` case imports Alex with padded name/position/birthday values and verifies normalization, retained row ID `8104`, preserved blank phone/nationality/email, no duplicate, source date `2026-09-01`, and no database update on repeated import.
- Independent fresh Windows x64 Debug verification used CMake 4.4.2, Ninja 1.13.2, MSVC 19.51.36257, and Qt 6.12.0. Configure validated 921 handwritten owners; the build completed 311 actions. `ClassMngrNextApplicationNativeEnglishTeacherImportUpdateTests` and `ClassMngrTeacherImportTests` passed (2/2); `git diff --check` passed. The optional external workbook was unset; no full suite ran.
- F81 adds app-less Gate 1 evidence; Gate 1 and Gate 2 remain Partial. Fixture coverage is not historical-output parity. Workspace boundary and audited `src/next` isolation remain Satisfied. Sub Prep remains capped at 2026-2027.

### Phase 2 Schedule Import legacy differential regression - F82 verified

- Source/test commit `6d8fb296` updates only `tests/schedule_import_tests.cpp`. A fixture-driven harness ran legacy commit `48fc5c5c` and current `118baceb` on the same seeded database and `schedule_review.xlsx`; all 14 semantic records matched: parser metadata, teacher/class preview data, apply counters `(1,0,2,1,0,2,0,false)`, and normalized persisted teacher, class, and six regular-hour rows.
- The current regression now pins the missing parser/source-cell values, teacher match IDs and affected-class counts, third-candidate no-match result, apply counters, and persisted class-to-teacher names. The fixture was added later in `f5fdcc4a`, so this is common-input differential evidence, not a workbook historically present at the baseline.
- The independent Tester built the repository's normal `ClassMngrScheduleImportTests` target from a fresh archive at `118baceb` plus the test patch. CMake 3.30.5, Ninja 1.12.1, MSVC 19.51.36257, Qt 6.12.0; 921 handwritten source owners; 309 build actions; CTest passed 1/1. `git diff --check` passed. The executor's focused QtTest run reported 51 passed, 0 failed, and one optional external-workbook skip. No full suite ran.
- F82 advances Gate 2 differential evidence but leaves it Partial; Gate 1 remains Partial. Workspace boundary and audited `src/next` isolation remain Satisfied. Phase 2 exit remains open. Sub Prep remains capped at 2026-2027.

### Phase 2 Schedule Import overlap-conflict differential - F83 selected

- Run `schedule_overlap_conflict.xlsx` through the legacy `48fc5c5c` and current preview/apply paths using the same seeded database. Compare preview classification, overlap rejection, and the persisted-state snapshot. Reference the legacy `conflictsRollBackBeforeWrites()` test and current `previewsAndRejectsCheckedInOverlapWorkbookBeforeWrites` test; focus on `ClassMngrScheduleImportTests`.
- The conflict workbook was added after the baseline (`3121d90c`), so treat the result as common-input differential regression evidence. This is selected work, not implementation or verification evidence. Keep Gate 1 and Gate 2 Partial until broader exit criteria pass; Sub Prep stays capped at 2026-2027.

### Phase 2 Schedule Import overlap-conflict differential - F83 verified

- Source/test commit `2e8bbab2` changes only `tests/schedule_import_tests.cpp`. Legacy `48fc5c5c` and current `1236e9cb` used identical `schedule_overlap_conflict.xlsx` bytes (SHA-256 `2de93c4abdc5e82390adede250e8313501a38d4be2053e929c4adbed6d745312`) and deterministic SQLite seed. Their parser, preview, apply-error, and normalized state transcripts matched.
- Literal assertions now pin teacher key/display values 김선생 and 이선생, imported rooms 413 and 415, preview inventory and absent class 9901, unmatched candidates, and exact rejection text: `The proposed schedule overlaps: E4 Hercules conflicts with E4 Theseus on Monday.` The before/after persisted snapshot covers teachers, classes, class info, regular and intensive schedules, intensive slot state, and app settings.
- Independent Tester used a fresh archive at `1236e9cb` plus the final test patch. Windows x64 Debug used CMake 4.4.2, Ninja 1.13.2, MSVC 19.51.36257, Qt 6.12.0; CMake validated 921 source owners, the target built in 309 actions, and `ClassMngrScheduleImportTests` passed 1/1. `git diff --check` passed. Executor QtTest output was 51 passed, 0 failed, and one optional external-workbook skip. No full suite ran.
- The fixture was introduced at `3121d90c`, after legacy baseline `48fc5c5c`; this is common-input differential coverage, not historical production-workbook parity. Gate 2 gains conflict evidence but remains Partial; Gate 1 remains Partial. Workspace boundary and audited `src/next` isolation remain Satisfied. Phase 2 exit stays open; Sub Prep remains capped at 2026-2027.

### Phase 2 Schedule Import typed teacher key - F84 selected

- Use `Domain::KoreanTeacherKey` for the matching key in both `ScheduleImportMatchingCandidate` and `ScheduleImportMatchingTeacherProjection`. Keep teacher display names separate and perform QString conversions at the repository edge.
- Preserve the valid empty-key behavior in `preservesEmptyTeacherKeyMatchingSemantics`, existing match ordering, room aggregation, and F82/F83 repository fixture expectations. Verify `ClassMngrNextApplicationScheduleImportMatchingProjectionTests` and `ClassMngrScheduleImportTests`. This advances Gate 1 but does not complete it; it adds no new historical-parity claim. Sub Prep remains capped at 2026-2027.

### Phase 2 Schedule Import typed teacher key - F84 verified

- Source commit `5207d65a` types `ScheduleImportMatchingCandidate::teacherKey` and `ScheduleImportMatchingTeacherProjection::teacherKey` as `Domain::KoreanTeacherKey`. The repository adapter owns QString conversion; display names remain separate. Explicit initialization preserves a valid empty key, and the typed comparison keeps existing empty-key matching behavior.
- Executor and independent fresh Tester passed `ClassMngrNextApplicationScheduleImportMatchingProjectionTests` and `ClassMngrScheduleImportTests` (2/2). Fresh Windows x64 Debug verification used CMake 4.4.2, Ninja 1.13.2, MSVC 19.51.36257, Qt 6.12.0, 921 handwritten source owners, and 313 build actions. `git diff --check` passed; no full suite ran.
- Gate 1 and Gate 2 remain Partial; workspace boundary and audited `src/next` dependency isolation remain Satisfied. Phase 2 exit remains Open. Sub Prep stays capped at 2026-2027.

### Phase 2 Teacher Import full-plan validation - F85 selected

- Extract the Teacher Import plan's deterministic validation into a Qt-free Application policy. Keep Qt name normalization, date interpretation, translation, SQL, and repository transaction behavior at the adapter; preserve validation precedence and exact existing diagnostics.
- Supply normalized identity keys and date validity to the policy, retain the existing Qt-free review-decision resolver, and test policy outcomes app-less plus repository message mapping and rejection-before-write behavior. Focused targets are the new policy CTest and `ClassMngrTeacherImportTests`. This adds Gate 1 evidence; it does not claim historical-output parity. Sub Prep remains capped at 2026-2027.

### Phase 2 Teacher Import full-plan validation - F85 verified

- Source/test commit `d5971ae1` adds `TeacherImportPlanValidationInput` and a stable issue enum in a Qt-free Application header. The adapter runs existing review-choice resolution first, projects the resolved ordered Korean keys into the policy input, then maps policy issues to the exact existing translated diagnostics. Qt name normalization, `QDate` interpretation, UTF-8 conversion, SQL, and transactions remain at the repository boundary.
- App-less tests cover valid plans, review count/order mismatch, review-before-date and category precedence, date validity, missing/duplicate Korean and Native English names, missing/duplicate GS Team names, and separate GS language namespaces. Repository tests pin exact messages and verify rejected plans preserve teacher/native/GS row counts and the latest source date.
- Executor and independent fresh-archive verification passed `ClassMngrNextApplicationTeacherImportPlanValidationTests` and `ClassMngrTeacherImportTests` (2/2). The independent Windows x64 Debug tree used CMake 4.4.2, Ninja 1.13.2, MSVC 19.51.36257, and Qt 6.12.0; CMake validated 923 owners and Ninja completed 311 actions. The initial Visual Studio generator attempt hit an MSBuild FileTracker access denial in the temporary archive; reconfiguring with Ninja succeeded. Long-path and optional Vulkan-header warnings were nonfatal. `git diff --check` passed; no full suite ran.
- F85 advances Gate 1, which remains Partial; Gate 2 remains Partial without new baseline-parity evidence. Workspace boundary and audited `src/next` dependency isolation remain Satisfied. Phase 2 exit remains Open. Sub Prep stays capped at 2026-2027.

### Phase 2 Schedule Import generated baseline scenario - F86 verified

- Source/test commit `c3029f14` adds `previewsAndAppliesBaselineGeneratedWorkbookAgainstSeededDatabase` to `tests/schedule_import_tests.cpp`. It pins `scheduleWorkbookData()` at 5,352 bytes with SHA-256 `24cf273fe36278747c811ad04bb5cbf4a32a2970f50fc6abed394b5809d48b49` and asserts parsed sheets, Alice's E5 Zeus candidate from B2/D2, teacher 17 preview match, no class match/suggestion, apply counters, and the normalized state of teachers, classes, class metadata, regular/intensive schedule tables, slot states, and settings.
- Legacy `48fc5c5c` and current `31057c00` used identical generated bytes and deterministic seed and produced identical semantic transcripts (SHA-256 `8A00E7A05FBA1E86980EF324A946D9BCAD81916B8B5833856537FD94F0181DA8`). Apply creates class 41, acknowledges one ignored cell, clears one schedule, retains unrelated teacher/class metadata/settings, clears the old class 40 Friday regular time, and persists the new Monday/Wednesday times. This is source-generated synthetic baseline evidence, not historical production-workbook parity.
- Executor and independent fresh-base Tester passed `ClassMngrScheduleImportTests` (1/1). The independent CMake 4.4.2/Ninja 1.13.2/MSVC 19.51.36257/Qt 6.12.0 configure validated 923 owners; the target built 309 steps and CTest passed 1/1 in 1.12 seconds. `git diff --check` passed; no full suite ran. The legacy harness used a local Qt version-metadata override only; no project configuration changed.
- Gate 2 gained one source-generated baseline comparison but remains Partial; Gate 1 remains Partial. Workspace boundary and audited `src/next` dependency isolation remain Satisfied. Phase 2 exit remains Open. Sub Prep remains capped at 2026-2027.

### Phase 2 GS Team sparse update policy - F87 verified

- Source/test commit `b97f81be` adds `GsTeamImportProfile`, `GsTeamImportFields`, `GsTeamImportUpdate`, and `mergeGsTeamImport` in `src/next/application/gs_team_import_update.h`. The policy uses standard-library strings, retains the stored row ID, preserves blank fields, and returns a `changed` flag. The repository keeps Korean-name/English-fallback match selection, ambiguity rejection, Qt normalization, SQL, counters, diagnostics, and transactions.
- App-less tests cover mixed sparse updates, blank preservation, stable ID, and unchanged results. Repository coverage verifies Korean matching, English fallback, one create/update/unchanged count, persisted values and IDs, the existing ambiguous-match diagnostic, and an UPDATE trigger that fires only for the changed row.
- Executor and independent fresh-base Tester passed `ClassMngrNextApplicationGsTeamImportUpdateTests` and `ClassMngrTeacherImportTests` (2/2). The Tester overlaid only six F87 paths on `81f1c625`, excluding `cmake/sources.cmake`; CMake 4.4.2/Ninja 1.13.2/MSVC 19.51.36257/Qt 6.12.0 configured and validated 925 source owners. Both executables linked and focused CTest passed 2/2. `git diff --check` passed. Nonfatal warnings covered missing `vswhere.exe`, optional Vulkan headers, and long object paths. No full suite ran. The protected manifest hash remains `bf3afbe30c77e30be83df98434eda3ee466084b0`.
- F87 adds GS Team sparse merge/no-op behavior to Gate 1, which remains Partial; Gate 2 remains Partial. Workspace boundary and audited `src/next` dependency isolation remain Satisfied. Phase 2 exit remains Open. Sub Prep remains capped at 2026-2027.

### Phase 2 Schedule Import intensive generated-baseline comparison - F88 verified

- Source/test commit `4442726b` updates only `tests/schedule_import_tests.cpp`. It uses baseline-era `singleSheetWorkbookData()` and inline intensive worksheet data from `convertsIntensiveTimesAcrossNoon()`, with deterministic seed and identical 2,359-byte workbook input on legacy `48fc5c5c` and current code (SHA-256 `228fc2ce924f2fd4ee340500c92178386868bc83231b076b74e081dd628b93b4`). Their 65-slot persisted transcript matched (SHA-256 `7fdba13a48788441556050e17b6d0b5ca52b2b9df5a6d0c357815a6458f4a5cc`): 62 empty, two essay, and one lunch states.
- The regression pins parsed intensive candidates, teacher/class preview match and suggestion, apply counters, intensive persisted schedule and slot states, regular schedules, unrelated class/teacher data, metadata, and settings. This is source-generated synthetic baseline evidence, not historical production-workbook parity.
- Executor and independent fresh-base Tester passed `ClassMngrScheduleImportTests` (1/1). The independent Windows x64 Debug build used CMake 4.4.2, Ninja 1.13.2, MSVC 19.51.36257, and Qt 6.12.0; CMake validated 925 source owners and CTest passed in 1.08 seconds. `git diff --check` passed. No full suite ran. The protected `cmake/sources.cmake` manifest was excluded from the fresh archive and remains at SHA-256 `bf3afbe30c77e30be83df98434eda3ee466084b0`.
- Gate 1 and Gate 2 remain Partial; workspace boundary and audited `src/next` isolation remain Satisfied. Phase 2 exit remains Open. Sub Prep remains capped at 2026-2027.

### Phase 2 Teacher Import match-cardinality policy - F89 verified

- Source/test commit `98968408` adds `TeacherImportMatchCardinality` in `src/next/application/teacher_import_match_cardinality.h` and integrates it in all three repository import branches. The policy classifies counts 0, 1, and 2+; normalization, candidate scans/order, GS Team key preference, selected identity, localized diagnostics, SQL, and transaction/rejection behavior remain in the adapter.
- App-less tests cover 0, 1, 2, and 9. Repository cases pin the Korean and Native English ambiguity diagnostics and rollback/no-write behavior, and preserve the exact GS Team ambiguity diagnostic and rejection behavior.
- Independent fresh-base verification used archive `36b300d2` plus only six F89 paths, excluding the protected manifest (base blob `bf3afbe30c77e30be83df98434eda3ee466084b0`). Updated `tests/teacher_import_tests.cpp` was blob `3ae707417e22f9c16dbda48192dbb3fdd398a806`, SHA-256 `9DDA9F8283CCDB3BB865E66E085E0937F53664D41B5175D2DF9CF1B74CB240AD`. CMake 4.4.2/Ninja/MSVC 19.51.36257/Qt 6.12.0 configured Windows x64 Debug and validated 927 owners; both focused targets built and filtered CTest passed 2/2. `git diff --check` passed. Nonfatal warnings were the `vswhere.exe` message, missing optional Vulkan headers, and unrelated long paths. No full suite ran.
- F89 adds a small app-less policy and adapter regression to Gate 1, which remains Partial; Gate 2 remains Partial with no new parity claim. Workspace boundary and audited `src/next` isolation remain Satisfied. Phase 2 exit remains Open. Sub Prep stays capped at 2026-2027.

### Phase 2 Teacher Import apply use case - F90 verified

- Source/test commit `df8ef0cb` adds `TeacherImportUseCase`, which owns review resolution, plan validation, match cardinality, Korean/Native English/GS Team matching and mutation decisions, counts, latest-source-date advancement, and transaction decisions. A single persistence port binds reads, row writes, latest-date setting, commit, and rollback. The repository retains Qt normalization, SQL, localized diagnostics, and transaction implementation.
- App-less fake-port coverage exercises orchestration and rejection/failure paths. Repository tests preserve raw Native English and GS diagnostic labels, padded-label normalization, and rollback when the latest-date write fails after writes to all three namespaces.
- Executor focused CTest passed 2/2. Independent verification overlaid only six F90 paths on `ca72c47e`, excluded the protected manifest (base blob `bf3afbe30c77e30be83df98434eda3ee466084b0`), validated 929 source owners, built the focused targets, and passed CTest 3/3 on Windows x64 Debug with CMake 4.4.2, Ninja 1.13.2, MSVC 19.51.36257, and Qt 6.12.0. `git diff --check` passed; no full suite ran.
- Gate 1 and Gate 2 remain Partial; workspace boundary and audited `src/next` isolation remain Satisfied. Phase 2 remains In Progress with its exit gate Open. Sub Prep remains capped at 2026-2027.

### Phase 2 Teacher Import source-generated baseline differential - F91 verified

- Source/test commit `e814b4fc` strengthens `TeacherImportTests::importsIntoSeparateTablesAndPreservesManualFields`. It pins Korean/Native English/GS Team result counts, every non-ID field in each single-row table snapshot, Alex's preserved manual phone/birthday/nationality/email and updated `Team Leader` position, and the latest date remaining `2026-07-09` after importing older `2026-01-01`. Existing duplicate/no-write, ambiguity, and rollback coverage remains.
- Executor and independent current-tree verification passed `ClassMngrTeacherImportTests` CTest 1/1; the independent executable reported 20 passed, 0 failed, 1 optional external-sample skip. A narrow harness ran the same hand-built plan and deterministic seed against legacy `48fc5c5c` and current F90 repository code. Their semantic JSON matched at SHA-256 `755A2B7DF52B3DD8F111ADF2EC0D0127415689B2B08A68D008505079D887B2B6`. The final test patch was Git blob `786770ca816b40f00c7626461ed58ec0a3e66c22`, SHA-256 `8BB8206A59D27E09E1C82BE918445670B32220F2CB4FD8011041646CD2BA0720`.
- Because the current test file references `next/application/import_review_session.h`, absent at the old baseline, the legacy comparison used a narrow harness while retaining baseline repository/schema/application sources; no current production code was overlaid. The hand-built plan is source-generated synthetic evidence, not workbook or historical-production-workbook parity. Windows x64, MSVC 19.51, Ninja, Qt 6.12.0; `git diff --check` passed. No full suite ran.
- Two independent exit audits confirm Gate 1 and Gate 2 remain Partial; workspace formal acceptance and audited `src/next` dependency isolation remain Satisfied. Phase 2 exit remains Open. Sub Prep remains capped at 2026-2027.

### Phase 2 Teacher Import generated-workbook parse-to-apply differential - F92 verified

- Source/test commit `3f6ef73d64c81b8e6e5f6ee665dc85e9b976408e` updates only `tests/teacher_import_tests.cpp`. The baseline-present helper `testWorkbookData()` generates 3,422 bytes (SHA-256 `9cdccb43d7fe5e5e1abb83630ede8b18e6dd2c4824dbb288dc81d60371496daa`). Validation/parsing, explicit selection of the sole Korean M1 candidate, plan creation, repository apply, and seeded-state assertions run on legacy `48fc5c5c` and current code; the semantic transcript SHA-256 is `095d595311aaee2444d67a893d45a2d0f97fe366c2a667f90bdd690205a2bdb4`.
- The generated workbook is synthetic, not historical production-workbook evidence. Independent fresh focused verification passed `ClassMngrTeacherImportTests` CTest 1/1; its executable reported 21 passed, 0 failed, and 1 skipped optional external-sample case. The selected case passed 3 assertions. `git diff --check` passed; no full suite ran.
- Two independent post-F92 audits agree that Gate 1 and Gate 2 remain Partial, the formal workspace boundary remains Satisfied, and audited `src/next` isolation remains Satisfied. Phase 2 exit remains Open.

### Phase 2 Calendar start-of-term classification - F93 verified

- Source/test commit `c73f1469` adds `CalendarEventStartOfTermPolicy` in `src/next/application/calendar_event_start_of_term_policy.h`, registers it in `cmake/next.cmake`, routes both Calendar UI consumers through it, and removes the unused legacy classifier. The import assertion now calls the Application policy. It preserves the four aliases, title case/whitespace behavior, exact known-type normalization with unknown values mapped to `Other`, and hide preference semantics.
- App-less tests cover every alias, mixed case, ASCII and Unicode whitespace including U+0085/NEL in titles and event types, known/unknown types, hybrid near-misses, and hide off/on. Independent fresh verification used base `c999a235` plus the seven F93 paths and did not overlay the protected manifest. A Qt 6.12 probe matched legacy behavior for both NEL boundaries. Windows x64 Debug Ninja with MSVC 19.51.36257, CMake 4.4.2, Ninja 1.13.2, and Qt 6.12.0 built four targets, including `ClassMngr.exe` (358 actions); focused CTest passed 3/3. `git diff --check` passed. No full suite ran.
- Two independent post-F93 audits agree Gate 1 and Gate 2 remain Partial, the written workspace criterion remains Satisfied, and audited `src/next` isolation remains Satisfied. Phase 2 exit remains Open.

### Phase 2 Teacher Import invalid-date validation parity - F94 verified

- Source/test commit `f99d155f636d273269d805531f7ef7db7be84bed` adds `rejectsGeneratedWorkbookWithInvalidDate` to `tests/teacher_import_tests.cpp`, pinning the generated input at 3,423 bytes with SHA-256 `256b29c2f27bfe787007aaa6df28e5e084dc3788863cbf4b6a09fb265f0685d0`. Assertions cover `RecognizedButInvalid`, template `sectioned-contact-list-v1`, invalid source date, discovered `M1`, and the exact A1 date diagnostic.
- The narrow legacy/current harness used each revision's own validator, registry, sectioned template, and workbook reader over the identical input. Semantic JSON matched exactly at SHA-256 `8eee9375c47b3602b86e893092441f450c74860e2bb0f3edc53642a06322cbd9`; both saved executables were independently rerun and matched. Legacy baseline: `48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99`.
- Focused current `ClassMngrTeacherImportTests` QTest passed 3/3, and filtered CTest passed 1/1. `git diff --check` passed; no full suite ran. This negative validation path does not establish repository no-write or rollback parity. Gate 1 and Gate 2 remain Partial; the formal workspace criterion and audited `src/next` dependency isolation remain Satisfied. Phase 2 exit remains Open. Sub Prep remains capped at 2026-2027.

### Phase 2 Calendar repeat occurrence planning - F95 verified

- Source/test commit `7865963815efa256b797b85af27b9a33107e8f70` adds the Qt-free `CalendarEventRepeatFrequency` and `planCalendarEventRepeatOccurrences`, registers the header in `cmake/next.cmake`, and routes the Calendar UI through `ApplicationServicesCalendarEventSeriesCreatePort`. The four committed paths are the planner header, `cmake/next.cmake`, `src/features/calendar/ui/calendar_page_events.cpp`, and `tests/next_application_calendar_event_tests.cpp`.
- The planner validates seed and until dates, supports Gregorian dates in years 0001-9999, advances monthly from the previous occurrence with month-end clamping, includes occurrences through the inclusive start-date cutoff, preserves fixed day duration and save fields, clears occurrence IDs, and enforces the 366-occurrence cap. Invalid dates, ranges, frequency, and end-date overflow return structured errors.
- Independent verification rebuilt `ClassMngrNextApplicationCalendarEventTests` and `ClassMngr`; focused CTest passed 1/1 and `git diff --check` passed. Coverage includes daily/weekly, leap/non-leap monthly chains, date bounds, inclusive cutoff, duration/field/ID behavior, invalid cases, and 366/367 limits. No full suite ran.
- Gate 1 advances but remains Partial; Gate 2 remains Partial. The workspace criterion and audited `src/next` isolation remain Satisfied. Historical production-workbook evidence, repository rollback parity, and broader migrations remain open. Phase 2 exit remains Open. Sub Prep remains capped at 2026-2027.

The only remaining worktree change is the pre-existing `cmake/sources.cmake` status; it remains untouched and excluded from the F95 commit.

### Phase 2 Teacher Import rollback parity - F96 verified

- Baseline `48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99` and current `7865963815efa256b797b85af27b9a33107e8f70` were archived and independently verified byte-for-byte against their Git trees. The same external CMake harness compiled each revision's own `teacher_import_repository.cpp`, `database_schema_manager.cpp`, `database_transaction.cpp`, and `sql_query_utils.cpp`; no current production source was overlaid onto baseline.
- The shared harness used a fresh in-memory SQLite schema, one synthetic plan row in each of the Korean, Native English, and GS Team teacher namespaces, and a trigger rejecting insertion of `teacher_import/latest_source_date`. Both runs failed at `latest_date_write` and left zero rows in all four affected tables/settings. Normalized JSON matched exactly at SHA-256 `b53d70bf33fa0e20451a2582eb8e1a6f904e5907196c6fad4696543b95b230f3`.
- Independent fresh Release/Ninja builds and runs passed for both archives with CMake 4.4.2, MSVC 19.51, and Qt 6.12.0. The same harness hashes were confirmed by the tester. No full suite ran. This is one synthetic database rollback case, not workbook processing, historical production-workbook parity, or coverage of other failure stages.
- Gate 2 gains one rollback-parity case but remains Partial; Gate 1 remains Partial. Workspace criterion and audited `src/next` isolation remain Satisfied. Phase 2 exit remains Open. Sub Prep remains capped at 2026-2027.

The only remaining worktree change is the pre-existing `cmake/sources.cmake` status; it remains untouched and excluded.

### Phase 2 Calendar repeat-series suffix-edit planning - F97 verified

- Source/test commit `36ebb09a960fa82f633701ec83fba35bcd7f3599` adds `src/next/application/calendar_event_series_edit_plan.h`, registers it in `cmake/next.cmake`, routes `src/next/platform/application_services_calendar_event_series_edit_port.h` through the Qt-free planner, and adds app-less plus adapter tests.
- The planner preserves ordered suffix rows and IDs, shifts every selected start by the common selected-to-edited offset, assigns each the requested duration, propagates title/type/status/all-day/times and trimmed series ID, and returns Technical errors for invalid source or shifted dates. The platform adapter retains query, Qt conversions, save, and error mapping. App-less cases cover field, ID, order, empty input, and date-boundary behavior; platform regressions cover empty suffix success and no persistence on invalid-date/overflow failures.
- Independent fresh Ninja verification built `ClassMngrNextApplicationCalendarEventTests`, `ClassMngrNextPlatformApplicationServicesCalendarEventPortTests`, and `ClassMngr`. Both focused CTests passed; after the adapter regressions were added, the independent platform CTest recheck passed 1/1. `git diff --check` passed. No full suite ran.
- Gate 1 advances but remains Partial; Gate 2 remains Partial. Workspace criterion and audited `src/next` isolation remain Satisfied. Phase 2 exit remains Open; Sub Prep remains capped at 2026-2027.

F97 is committed; no unrelated source-manifest change was included.

### Phase 2 Teacher Import malformed UTF-8 parity - F98 verified

- Source/test commit `30d545a8eb198042948d233e6e10110bf364ff27` updates only `tests/teacher_import_tests.cpp` and adds `rejectsGeneratedWorkbookWithInvalidUtf8SharedString`. The helper replaces the `M` in `<t>M1</t>` with raw byte `0xFF` before `storedZip` rebuilds member CRCs. The CRC-valid six-entry fixture is 3,422 bytes, SHA-256 `7386d4eae0e7f8d54467b57f05ec909cd0c1e7f392d865f9dc7e52faf3cc8165`.
- A narrow harness compiled revision-specific `calendar_workbook_reader.cpp`, `sectioned_contact_list_template.cpp`, `teacher_import_file_validator.cpp`, and `teacher_import_template_registry.cpp` against the exact same input. Baseline `48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99` and current `36ebb09a960fa82f633701ec83fba35bcd7f3599` both returned `UnsupportedTemplate`, empty template ID/source date/discovered sections/preview records, and zero preview counts. Localized names and diagnostics were omitted.
- Executor and independent fresh Ninja builds passed the exact QTest case (3 passed, 0 failed including setup/cleanup) and focused `ClassMngrTeacherImportTests` CTest (1/1). Independent ZIP validation passed all six entries and confirmed the raw `0xFF`; `git diff --check` passed. No full suite ran.
- F98 adds one synthetic malformed-input parity case to Gate 2, which remains Partial; Gate 1 remains Partial. This is not historical production-workbook evidence. Workspace criterion and audited `src/next` isolation remain Satisfied; Phase 2 exit remains Open. Sub Prep remains capped at 2026-2027.

### Phase 2 Calendar repeated-series creation orchestration - F99 verified

- Source/test commit `794ed7c0a5de8252a1687a1be8e4612c856cf00e` adds `src/next/application/calendar_event_series_create_use_case.h`, registers it in `cmake/next.cmake`, routes the new repeat-create UI branch in `src/features/calendar/ui/calendar_page_events.cpp` through it, and adds fake-port cases in `tests/next_application_calendar_event_tests.cpp`.
- `CalendarEventSeriesCreateUseCase` composes `planCalendarEventRepeatOccurrences` with the injected `CalendarEventSeriesCreatePort`. It returns planning errors before persistence and forwards valid requests once, propagating the port result. Fake-port tests pin the full planned request, one successful call, port failure, and invalid-range rejection with zero calls. The UI keeps dialog handling, frequency/date/UUID conversions, warning display, and post-success cache invalidation.
- Executor and independent fresh Ninja verification built `ClassMngrNextApplicationCalendarEventTests`, `ClassMngrNextPlatformApplicationServicesCalendarEventPortTests`, and `ClassMngr`; all 354 independent Ninja actions passed. Focused CTest passed 2/2; `git diff --check` passed. No full suite ran.
- F99 advances Gate 1, which remains Partial; Gate 2 remains Partial. The workspace create criterion and audited `src/next` dependency isolation remain Satisfied. Phase 2 exit remains Open. Sub Prep remains capped at 2026-2027.

### Phase 2 Schedule Import seeded replacement rollback parity - F100 selected

- Three independent Investigator reviews compared a Gate 1 single-event save use case, Schedule Import parse parity, and rollback candidates. F100 selects Schedule Import rollback restoration for seeded state: it adds state-transition evidence in a second importer after F96 covered a late Teacher Import metadata-write failure. Gate 1 and Gate 2 remain Partial.
- Two independent Explorers confirmed `ScheduleImportRepository::apply()` updates teacher/class-info rows, clears selected regular `class_times`, and inserts replacements inside one transaction. The existing `writeFailureRollsBackEveryChange()` begins from empty state and does not establish restoration of existing rows. A trigger can reject a later replacement row after an earlier one has been inserted.
- Seed stable teacher, class, class-info, and multiple prior regular schedule rows. Apply one deterministic normal-mode plan that updates teacher/class-info, deletes prior schedule rows, inserts an earlier replacement row, and then triggers failure on a later `class_times` insert. Compare the normalized injected failure and ordered before/after snapshots for `teachers`, `classes`, `class_info`, `class_times`, `class_intensive_times`, `intensive_slot_states`, and `app_settings`, and `sqlite_sequence`.
- Use baseline `48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99` and F99 current commit `794ed7c0a5de8252a1687a1be8e4612c856cf00e`, compiling each revision own repository/schema/transaction/source closure against identical plan, seed, and trigger. Add or strengthen the current `ClassMngrScheduleImportTests` regression and run focused CTest plus a narrow differential harness. This remains synthetic repository-plan parity, not historical production-workbook or parse-to-apply evidence. No full suite; Sub Prep remains capped at 2026-2027.

## Latest continuation - F103 verified; F104 selected

F102 commit `ef418996` adds Qt-free request validation and a use case for repeat-series suffix deletion. Only “This and following” routes through it; ordinary single-event deletion and delete-all remain separate. The existing diagnostic, ID bytes, Qt date conversion, service/error mappings, warnings, and success-only cache invalidation are preserved.

An independent short-path archive based on `c08c0f93` plus the seven intended F102 paths built 358/358 actions; repository, Application, and Platform focused CTests passed 3/3. A max-boundary test-only assertion then rebuilt in four Ninja actions and the Application CTest passed 1/1. Protected `cmake/sources.cmake` SHA-256 matched `5E798E0A643F499D8E8F6F3AD3732E1C87BF1301429257E6E431B32B75EBE3EC`. `git diff --check` passed with line-ending warnings. No full suite or parity claim was made.

Two independent exit audits agree Gate 1 and Gate 2 remain Partial and the workspace-create criterion is Satisfied. Direct `src/next` isolation is Satisfied in the audited scope; strict transitive ApplicationServices-to-DataService reads remain unresolved. Historical production-workbook provenance is a tracked risk, not a separate literal exit criterion. Phase 2 remains In Progress with exit Open.

F103 commit 61e3d797 routes ordinary single-event deletion through CalendarEventDeleteUseCase. It forwards the opaque typed ID once; Platform retains legacy integer parsing and service/error/exception mapping. The app-less tests cover exact forwarding and structured failure propagation. The repository fixture asserts seeded sibling and unrelated snapshots exist, then checks full-row preservation, target removal, row count, and sqlite_sequence.

Independent fresh Ninja/MSVC/Qt verification built ClassMngrNextApplicationCalendarEventTests, ClassMngrNextPlatformApplicationServicesCalendarEventPortTests, ClassMngrCalendarEventRepositoryTests, and ClassMngr; the three focused CTests passed 3/3. The same QtTest fixture passed against baseline 48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99 and F102 ef418996, each using its own repository source closure. Both observations matched: target absent, sibling/unrelated rows preserved, count 2, sequence 3 before and after. This is seeded repository parity only; no UI or historical-workbook parity claim. No full suite ran.

Gate 1 and Gate 2 remain Partial. Workspace create and audited direct src/next isolation remain Satisfied; strict transitive ApplicationServices-to-DataService reads remain unresolved. Historical production-workbook provenance remains a tracked risk, not a literal exit criterion. Phase 2 exit remains Open.

F104 is selected: add CalendarEventDeleteAllUseCase around CalendarEventDeleteAllPort, route the pre-confirm availability guard and post-confirm operation through it, and preserve confirmation/cancel, warning, and success notification behavior. Add app-less port tests plus a seeded baseline/current deleteAllCalendarEvents case using each revision's own sources. The comparison checks all rows removed, count zero, and matching sequence behavior; claim repository behavior only. Focused verification covers the Application and Platform Calendar targets, repository target, and ClassMngr, with only the three focused CTests.

The user-committed Sub Prep rule uses the reference year and the following year, ending December 31 of that following year; 2026-2027 is an example only. The Phase 2 plan/log commit 4a65da25 carries this wording forward.

Only one of the two requested Explorer lanes for next-slice mapping could run; the second lane and replacement were unavailable at the agent thread limit. F104 was selected from the written open scope, the available Explorer report, and direct evidence of the Calendar reset path. Revisit if later evidence changes the candidate.

## Current continuation - 2026-09-28 (F119 verified; F120 selected)

The active deployment objective is to complete Phase 2 under the formal plan using bounded implementation slices, an independent verification for every slice, canonical documentation updates, and per-slice commits. The user selected Heavy via `00-Start-Here`; deployment ID `qt-rewrite-phase2-resume-20260928` was emitted at deployment entry and must not be emitted again.

### F117 - app-less Teacher Profile Edit contract

Source/test commit `3fd2b93f0fd87077aa59654265cda8b53b658ba9` adds checked Teacher identity and profile values, a validation-policy boundary returning normalized fields and structured field-addressable issues, and a persistence port with separate update and reload operations. It rejects invalid IDs before policy calls, blocks only error-severity issues while preserving all details, accepts warning-only results, updates with normalized values, differentiates update/reload errors, marks a reload error as following a successful write, and returns the canonical profile after reload.

An independent Tester extracted base `47844dfc087d47da9426e0aa06d948a1ab2264a9` with `git archive`, overlaid exactly the five source/test/CMake paths from F117, and verified their SHA-256 values. A forced clean Ninja/MSVC rebuild passed; `ClassMngrNextApplicationTeacherProfileEditTests` passed 1/1 with `--no-tests=error`. The two new production headers and test target have no Qt linkage or legacy production dependency. `git diff --check` passed. MSVC emitted nonfatal C4530 because the test target lacks `/EHsc`; no full suite ran.

The formal Phase 2 plan/log update is committed as `5263aebf`. Main-owned `project_progress.md`, `project_diary.md`, and `latest_session_work.md` F117 records are committed as `a9b2f2b7`. F117 does not add the production validation adapter or wire `TeacherInfoPage`; the adapter must delegate to existing `TeacherValidator` rules and normalization.

### F118 - Gate 2 Class Transfer common-input comparison

Source/test commit `b68eba6dd93c1eaa6473ec9494a4d9e7da9980ef` changes only `tests/class_transfer_tests.cpp` (SHA-256 `71FA243D9C641EA955A5B33201478C76BCEDFAE7A333D0AF7727AE8E14FFB1E8`). The case pins `tests/fixtures/transfers/conflict_source.json` (SHA-256 `BED9CBEE84A7946F51029EFC4AA2B2850BDA9784757250FBF6CE90CAB7FB173`), seeded preview matches, normalized review choices and plan, exact combined regular/intensive conflict diagnostic, unchanged snapshots of all application tables and `sqlite_sequence`, and zero `total_changes` while SQLite query-only is enabled.

Independent verification used a fresh current archive at `5263aebf8222e16e3085498af851a7f0d3041818` with only the test file overlay and a fresh baseline archive at `48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99` with the unchanged fixture and only the F118 helpers/includes/slot/case transplanted into its older test file. Both focused `ClassMngrClassTransferTests` CTests passed 1/1. Baseline CMake rejected installed Qt 6.12 against its 6.11.1 minimum; the Tester changed three minimum references in the temporary tree only. CMake 4.4.2, Ninja 1.13.2, MSVC 19.51.36257.0, and Qt 6.12.0 were used. Diff hygiene passed. This is common-input comparison on a checked-in post-baseline fixture, not historical production-workbook parity. No full suite or separate serialized cross-version bundle was produced.

### Exit-gate status and next work

Gate 1 and Gate 2 remain Partial. Workspace-create acceptance and the audited direct `src/next` source scan remain Satisfied. F119 removes the dual-bound factory edge; strict transitive `ApplicationServices`-to-`DataService` isolation remains unresolved because Workspace still uses DataService-backed operations through ApplicationServices. Historical production-workbook provenance is a tracked risk, not a literal exit criterion. The Phase 2 exit gate remains Open.

F119 source/test commit `80fbf034` changes exactly `src/data/data_service.h`, `src/data/data_service.cpp`, `src/core/application_services.h`, `src/core/application_services.cpp`, and `tests/data_service_lifecycle_tests.cpp`. The prior handoff's five SHA-256 values were incorrect. Independent verification archived exact commit `80fbf034d96b7d04b9be19c61de20de2c44a2f9d`; each archive file matched its Git blob and the corrected exact-commit SHA-256 values are:

| File | SHA-256 |
| --- | --- |
| `src/data/data_service.h` | `E6EAF02E21693E9B5B687F8E657FD6687D3DEBC85B81AB05693C6C4179BCCFA7` |
| `src/data/data_service.cpp` | `9EA5BB3BCD4034D07F8A21A87747E81141D5D2A98A9875A1AA99FC4F4F80F8C3` |
| `src/core/application_services.h` | `B085423CEE89A53D262DF0A7E595BF5C2357E29043F945F07C87DAE99B1883F3` |
| `src/core/application_services.cpp` | `33CAFC7EC764E0BB9E97C223157AFA0BCA7E316B8DCE245C93EEA9AF647AAC8B` |
| `tests/data_service_lifecycle_tests.cpp` | `E3DAA625158F103CE4E95D9215397C09F7F66483C4B38353D3AF3BF38B180137` |

Two independent Explorers found that DataService owned the canonical session, ApplicationServices created seven feature services with both session and DataService pointers, and the Workspace port still delegates lifecycle/save/save-as/export to DataService. F119 moves canonical session ownership to ApplicationServices, keeps DataService as a borrowing compatibility facade while preserving its standalone owner constructor, and changes all seven ApplicationServices factories to session-only construction.

The independent Tester built `ClassMngr` and six focused targets from the fresh archive in 370 Ninja steps using Windows x64 Debug, CMake 4.4.2, Ninja 1.13.2, MSVC 19.51.36257.0, and Qt 6.12.0. `ClassMngrDataServiceLifecycleTests`, `ClassMngrNextPlatformApplicationServicesWorkspacePortTests`, `ClassMngrDocumentCatalogTests`, `ClassMngrSubPrepPrintPdfTests`, `ClassMngrNextPlatformApplicationServicesClassNotesSavePortTests`, and `ClassMngrNextFeatureClassNotesPageTests` passed 6/6; `git diff --check` passed. CMake reported optional missing `WrapVulkanHeaders` notices and long-path warnings for 19 unselected targets; the selected targets built without those warnings. No full suite ran. A focused follow-up established that the old handoff hashes were incorrect and not explained by CRLF conversion; the corrected fresh-archive hashes are listed above. Workspace remains open, so strict transitive isolation and the Phase 2 exit gate remain open.

The user resumed this deployment on 2026-09-28. The branch includes the user-authored `a606b592` commit linking phase plans to `00-Start-Here`, followed by the F119 verification handoff documentation commit. No push was requested; commits after the prior pushed F118 source commit remain local.

Three independent Investigator reviews agree F120 should be one gate-closing slice: a partial reroute would leave the transitive edge open or the compatibility facade unsafe after session swaps. They compared a dedicated Workspace service/port rewire with keeping the existing `ApplicationServices` boundary. The selected boundary keeps the current `ApplicationServices` API and makes its seven workspace operation implementations use `DatabaseSession` and a small DataService-independent file-copy helper; `DataService` will resolve repositories live from its owned or borrowed session instead of caching raw pointers. Do not use a refresh callback from the Workspace path. This removes the recorded operation edge while preserving FileController and port call sites that already use ApplicationServices for open-state and path.

F120 acceptance: audit the seven Workspace operations to confirm they call only `DatabaseSession` and the shared file helper, with no `m_dataService` operation call; confirm `src/next` still has no direct DataService dependency. Preserve path/error normalization, open/close postconditions, save commit behavior, save-as copy then port reopen with Workspace identity retained, and export's unchanged active path. Add lifecycle coverage for a borrowed facade after opening from closed, successful A-to-B replacement, failed replacement preserving A, close, and reopening B; keep standalone/sessionless legacy coverage. Focused verification covers `ClassMngrDataServiceLifecycleTests`, `ClassMngrNextPlatformApplicationServicesWorkspacePortTests`, and `ClassMngrFileControllerWorkspaceLifecycleTests` as needed, plus a `ClassMngr` build and diff hygiene. F120 implementation has not started. Phase 2 remains In Progress with Gate 1 and Gate 2 Partial, Workspace-create acceptance Satisfied, audited direct `src/next` isolation Satisfied, strict transitive isolation unresolved, and the exit gate Open. Continue with implementation, independent verification, documentation, a per-slice commit, and the next slice. At Phase 2 deployment closure, verify the formal exit checklist and provide the required deployment-token report through the Archivist workflow.

## Phase 2 continuation handoff - 2026-09-28 (F122 verified; stop point)

The user requested a handoff after the current task and asked work to stop. The
active deployment ID is `qt-rewrite-phase2-resume-20260928`; the branch is
`Qt-Rewrite`; F122 source commit is
`e3411e733d2ce402a03096e715150e45b4244dff` (`Phase2 - pin Schedule Import Skip
parity`). It changes only `tests/schedule_import_tests.cpp` (Git blob
`eb422208842551eb37a4783f31982b82cab674b3`, fresh-archive SHA-256
`9697009E56FE575EE0303F54413CCBA205B17EF716278E9E5C1158E7343BB066`). The
F122 archive tree ID is `ca903158a6e8ff2866987b4873e5be3f5e92f845`; TAR SHA-256
is `402DB5014595E72B84836AA131B08C482FC23551B6D3FC192C6AB6ED52895440`.

Independent verification built and ran the exact focused
`skippedExactMatchPreservesItsSchedule` case in current and pinned baseline
`48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99`; each reported 3 passed, 0 failed.
Both final snapshots hash to
`08ad64ed3d853e52a1a686c1683d0d1fe8a289026e21d21081e09ee4840c5ebe`, including
row IDs and `sqlite_sequence`. The test proves Tuesday-then-Monday insertion
order survives Skip, `classesSkipped == 1`, `schedulesCleared == 0`, and the
profile behavior. Baseline used the exact F122 test/helper overlay plus only
the missing `QCryptographicHash` and `QSqlRecord` includes; the shared
checkout was untouched. Windows 11 x64, MSVC 19.51.36257.0, Ninja 1.13.2;
current Qt 6.12.0, baseline Qt 6.11.1. No full suite ran. The baseline build
had an optional Vulkan-header notice and an unrelated object-path warning.

The Phase 2 plan and Start Here handoff record F122 as verified and retain the
gates as open. `00-Start-Here.md` previously pointed to Work Package D, but the
Phase 2 progress log records D completed on 2026-09-23. Two independent
Explorers recommend F123 as a candidate to integrate F117's existing-teacher
edit use case with `TeacherInfoPage`, preserving `TeacherValidator` behavior,
session-backed update/reload, validation feedback, autosave, canonical reload,
header updates, and `teacherSaved`. The bounded Investigator solution review
was interrupted at the user's stop request; F123 is a candidate, not an
accepted implementation scope. On resume, perform the required three-lane
solution review, compare the reports, update acceptance, then implement and
independently verify F123. Phase 2 remains In Progress/Open; Gate 1 and Gate 2
are Partial, while workspace-create and active-v2 DataService isolation are
Satisfied. The deployment-token report remains for Phase 2 deployment
closure; this task handoff does not close the phase. No push was requested.

## Phase 2 continuation - 2026-09-29 (F124 verified; F125 review next)

The user requested a commit after every completed slice, then immediate work on
the next slice. F124 source/test commit
`a159591e48e312f96378302b105a3ad1276382b3` (`Phase2 - integrate co-teacher
assignment use case`) connects `ClassCoTeacherPage` to the app-less
`ClassCoTeacherAssignmentUseCase`. The use case rejects invalid IDs and maps
the legacy `-1` unassigned sentinel to a missing teacher ID. The session-bound
platform adapter reads the existing `ClassInfo`, changes only `teacherId`, and
saves through `ClassService::saveClassInfo`; all class-owned details, notes,
and schedule rows remain intact. The page preserves its manual warning,
dirty-state handling, title refresh, and `classInfoSaved` signal.

The configured `windows-x64-debug` preset built `ClassMngr`, the app-less
use-case test, the platform adapter test, and the page integration test. Their
focused CTest selection passed 3/3. Coverage checks invalid IDs, assigned and
unassigned teacher values, persisted fields and schedule preservation,
unavailable service handling, success title/signal refresh, and manual failure
warning/dirty behavior. `git diff --check` passed. Visual Studio FileTracker
first denied access under the default sandbox; the build passed after the
required access was granted. The existing `ClassMngrClassesPageTests` target
also built but failed 22 checks, including `page.openClass(42, ...)` and
widget validation assertions; its initial Details open failure occurs before
the co-teacher editor opens. That target emitted duplicate-stub `/FORCE` linker
warnings and a stale dependency warning for
`class_navigation_preferences.h`. No baseline comparison, full suite, or
independent archive verification ran.

F125's candidate is routing the existing `ClassNotesSaveRequest` through an
app-less `ClassNotesSaveUseCase` in `ClassNotesPage`. Preserve its 10,000
UTF-16 code-unit text bound, trimmed fields, session-backed platform save,
manual warning, and dirty-state behavior. The page currently calls the port
directly while the request already owns limit validation. Candidate scope is
pending review; implementation has not begun. Gate 1 and Gate 2 remain
Partial; workspace-create acceptance and active-v2 DataService isolation
remain Satisfied. Phase 2 is In Progress/Open. No push was requested.

## Phase 2 continuation - 2026-09-29 (F128 verified; F129 implementation in progress)

The user requested a commit after every completed slice, then immediate work on
the next slice. F125 source/test commit
`42bdbbea7e1d2cbc2c9eeb8c0631fd22b335a17d` (`Phase2 - integrate class notes
save use case`) adds `ClassNotesSaveUseCase` and routes `ClassNotesPage` through
it. The app-less use case enforces `ClassNotesSaveRequest`'s 10,000 UTF-16
code-unit bound before port invocation and preserves port failures. The
platform adapter retains its defensive check and session-backed
`ClassService::saveClassNotes` call. The page keeps trimming, manual warning,
and dirty-state behavior; oversized manual text is rejected before calling
the port and remains dirty.

The `windows-x64-debug` preset built `ClassMngr`,
`ClassMngrNextApplicationClassNotesSavePortTests`,
`ClassMngrNextPlatformApplicationServicesClassNotesSavePortTests`, and
`ClassMngrNextFeatureClassNotesPageTests`. The F125 focused CTest selection
passed 3/3. The combined F124/F125 selection passed 6/6. `git diff --check`
passed. No full suite or baseline comparison ran.

F126 source/test commit `ca4c1a97` (`Phase2 - integrate class details save
use case`) adds the app-less `ClassDetailsSaveUseCase`, the session-backed
platform adapter, and page integration. The Qt-free request carries a typed
class ID, editable text, and typed regular/intensive schedule values. The page
retains normalized `ClassInfoValidator` feedback and separate regular and
intensive conflict checks. The adapter reloads the existing session-backed
record, updates only requested fields, and preserves teacher assignment,
notes, and time-filler activities. Page success still clears dirty state,
updates the title, and emits `classInfoSaved`; port failure preserves warning
and dirty-state behavior.

The focused F126 CTest selection passed 3/3. The implementation build included
the production `ClassMngr` target and all focused targets. Independent
verification reran the three focused tests successfully; its build command
was up to date. A clean independent rebuild was unavailable because Ninja
could not find `rc` and the Visual Studio generator could not find a C++
compiler. `git diff --check` passed. No full suite or baseline comparison ran.

F127 source/test commit `988b7de7` (`Phase2 - integrate class details page
read query`) adds a Qt-free typed-ID query and owning snapshot for the class
details display path. The snapshot carries class fields, ordered raw schedule
rows, teacher display name, and student count with independent source outcomes.
The platform port reads through the active `ApplicationServices` session. The
page uses the query for initial/reload display and title retranslation; after
a successful save it refreshes title data while retaining the just-saved
fields and current form state. The existing fresh read for save validation
remains separate.

The app query, platform port, page display, and F126 save-page tests passed
4/4. The page title-refresh regression verifies that a changed teacher name is
used after save while the form, schedules, and student count remain loaded.
`ClassMngr` and the focused targets rebuilt successfully through the Visual
Studio developer environment; `git diff --check` passed. No full suite or
baseline comparison ran. Malformed schedule values are covered at the
app/platform boundary; malformed-value widget rendering was not changed.

F128 source/test commit `93ad5afb` (`Phase2 - integrate schedule slot state
save use case`) adds a Qt-free command with typed weekday, start minute,
selected state, and default state. The UI/view model retains the transition
rule; the session-backed adapter maps the command to the existing global
day/start-time slot-state key, preserving delete-on-default behavior. The
shared ordinary handler covers regular and intensive views. The separate
testing-assignment path remains unchanged.

The app command, platform adapter, schedule widget, and testing-classes CTest
targets passed 4/4. The regular and intensive toggle tests assert exact
weekday/time/state/default mapping. Coverage includes invalid requests,
session persistence and deletion, failed-write warning/no-reload, unavailable
service skip/reload, read-only/time-column no-op, and testing-assignment
behavior. `ClassMngr` built and `git diff --check` passed. No full suite or
baseline comparison ran.

## Phase 2 continuation - 2026-09-29 (F136 verified; F137 candidate review interrupted)

The user requested a commit after every completed slice, then immediate work
on the next slice. The active deployment ID is
`f126-class-details-20260929`; branch `Qt-Rewrite`. F129 source/test commit
`a0e3c98a` (`Phase2 - integrate roster save use case`) adds a Qt-free save
contract for one selected class's complete roster snapshot and a
session-backed platform adapter. It preserves ordered columns, widths, all 25
row positions, UTF-16 values, and the existing questionable Korean-name
confirmation flag. The widget retains validation/focus, interactive
confirmation, autosave/manual timing, warning and dirty-state behavior, and
class-selection save gating.

Focused app/platform/page CTests passed 3/3; the existing roster-import widget
regression passed, and `ClassMngr` built. The independent follow-up rebuilt
`ClassMngrRosterEditorWidgetSaveTests` and passed 1/1. It directly verifies
invalid-cell focus, silent autosave failure with dirty state retained, and
rollback of the selected testing class after a roster-save failure. Source and
test review found no remaining acceptance gap; `git diff --check` passed. No
full suite or baseline comparison ran.

F129 verification handoff is recorded in `project_progress.md`,
`project_diary.md`, and this file. The handoff documentation commit is
separate from the source commit. No push was requested.

F130 source/test commit `70f3ddc9` (`Phase2 - integrate speaking evaluation
save use case`) adds a Qt-free typed save request and a session-backed adapter
for one selected speaking evaluation. The request preserves the ordered
25-by-11 UTF-16 matrix, evaluation name, changed-cell coordinates, and
questionable Korean-name flag. Empty changed-cell lists retain the legacy
write-all behavior. The page keeps validation/focus, confirmation, save
notices, dirty-baseline updates, autosave/manual timing, and failed
class/evaluation selection rollback.

The app, platform, and page focused CTests passed 3/3; `ClassMngr` built.
Independent verification reran the platform target after adding a
non-empty-delta case and passed 1/1. The added case proves that a changed
in-memory cell outside the delta does not overwrite stored data while the
listed cell persists. `git diff --check` passed. No full suite or baseline
comparison ran.

F130's source/test commit is `70f3ddc9`; its verification handoff is recorded
in `project_progress.md`, `project_diary.md`, and this file. The handoff
documentation commit is separate from the source commit.

F131 source/test commit `d0828493` (`Phase2 - integrate speaking evaluation
read query`) adds a Qt-free typed-ID query and a session-backed adapter for one
selected evaluation. It preserves the exact evaluation-name key and ordered
UTF-16 rows. The page reads through the query, then keeps its existing model
normalization and blank 25-by-11 clean fallback on empty or failed reads.

The app, platform, and page focused CTests passed 3/3; `ClassMngr` built.
Independent verification confirmed exact-name behavior (`" Winter "` does
not match `"Winter"`), ordered Unicode rows, structured read failures, and
empty/failed page fallbacks. `git diff --check` passed. There is no direct
page-load test for partial/malformed-row normalization; the existing model
path remains in place. No full suite or baseline comparison ran.

The F131 verification handoff is recorded in `project_progress.md`,
`project_diary.md`, and this file. Its documentation commit is separate from
the source commit.

F132 source/test commit `e878906c` (`Phase2 - integrate roster read query`)
adds a shared Qt-free `RosterSnapshot`, a typed class-ID read query, and a
session-backed platform adapter. `RosterEditorWidget::loadClass` reads through
the query. Ordered columns, widths, all raw rows, and UTF-16 values pass through
the app/platform boundary without a 25-row cap; the existing model applies
column/name/width normalization and the UI row limit. Failed and empty reads
retain the blank-roster behavior, while loading keeps autosave clean and
refreshes output capabilities.

The app, platform, and page focused CTests passed 3/3; `ClassMngr` built.
Independent verification confirmed 38 raw rows at the adapter, a missing-roster
success, structured repository failure, closed-session failure, page custom
columns/widths and normalized values, 25-row presentation, blank/failed
fallback, clean state, and capability signals. `git diff --check` passed. No
single page test loads 38 rows end-to-end; the raw and displayed limits are
covered separately. No full suite or baseline comparison ran.

F132's source/test commit is `e878906c`; its verification handoff is recorded
in `project_progress.md`, `project_diary.md`, and this file. The handoff
documentation commit is separate from the source commit.

F133 source/test commit `b111b799` (`Phase2 - integrate classes navigation
snapshot`) adds a Qt-free typed-ID navigation snapshot and active-session
platform adapter. The repository loads compact class metadata and teacher
display names with one join, then reads regular and intensive schedules with
two ordered batch queries. The application snapshot preserves exact UTF-16
names and raw schedule rows. `ClassesPage` retains its existing filtering,
selection, and refresh behavior, and keeps class names with blank metadata
when the read fails.

`ClassMngr` and four focused test targets built; the app, platform, ClassesPage,
and navigation-model CTests passed 4/4. Independent verification confirmed
three-query batching across multiple classes, missing class-info and teacher
rows, exact schedule strings/order, filtering and selection, read-failure
fallback, and refresh after class-info save. The independent build used
Ninja/MSVC after the Visual Studio FileTracker reported access denied.
`git diff --check` passed. No full suite or baseline comparison ran.
F133's verification handoff is recorded in the canonical deployment documents;
their commit is separate from the source commit.

F134 source/test commit `cbb15e32` (`Phase2 - integrate schedule builder
source query`) adds a Qt-free source snapshot and active-session Platform
adapter, then keeps schedule parsing and row construction in the service-free
builder. It reuses the repository's existing ordered batch read; this is an
application-boundary improvement, not a database query-count optimization.
The snapshot preserves raw schedule strings and current parser behavior,
including blank-day defaulting, invalid-start skipping, invalid-end inclusion,
offsets, and source order. The repaired Platform test distinguishes creation
order from repository order and checks the exact intensive end time.

The independent fresh Ninja/MSVC build passed for `ClassMngr` and the four
focused targets. The app snapshot, Platform read port, builder, and ScheduleWidget
CTest targets passed 4/4; `git diff --check` passed. No full suite or baseline
comparison ran. Once `setPreviewModel()` installs a ScheduleWidget preview,
subsequent renders and refreshes bypass source, slot-state, and
testing-assignment reads. Before that, `ScheduleImportReviewDialog::buildUi()`
calls two setters that render the live schedule, and `prepare()` performs its
normal refresh to load display preferences. With services available, setup can
perform three pre-preview reads. This call order is present at the F134 parent.

F135 source/test commit `91806e5d` (`Phase2 - integrate schedule slot-state
read query`) adds a Qt-free query for intensive slot-state overrides and a
Platform adapter that reads directly from the active `DatabaseSession`
repository. The ordered raw UTF-16 day/start/state values preserve unknown
stored text. `ScheduleWidget::reloadSlotStates()` uses the query; unavailable
reads remain silent and retain state, read failures warn and retain state, and
successful reads replace all overrides, including clearing them on an empty
result. The adapter has no `ScheduleService` or `DataService` path.

Independent fresh Windows x64 Debug Ninja/MSVC verification built `ClassMngr`
and the Application, Platform, and ScheduleWidget targets. These CTest suites
passed 3/3: `ClassMngrNextApplicationScheduleSlotStateReadQueryTests`,
`ClassMngrNextPlatformApplicationServicesScheduleSlotStateReadPortTests`, and
`ClassMngrScheduleWidgetTests`. The widget warning assertion pins the existing
`Failed to load intensive slot states:` prefix and injected error. The tester
confirmed the root production target already links `ClassMngrNext::Platform`;
the F135 widget test and Application/Platform test registrations are explicit.
`git diff --check` passed. No full suite or baseline comparison ran.

The Heavy-route candidate review compared the testing-assignment read,
`ScheduleViewProjection` production integration, and Schedule Import review
ownership. Two independent Explorers and all three independent Investigators
ranked the testing-assignment read as the best bounded next slice.

F136 source/test commit `0295543a` adds a Qt-free ordered UTF-16 assignment
snapshot, active-session Platform adapter, and one joined repository read for
assignment and optional special-class display fields. The widget now consumes
that boundary without `ScheduleService`/`DataService` fallback or per-
assignment detail reads. It preserves plain and special assignments,
unavailable clearing, warning and previous-state retention on assignment-read
failure, the missing-special-class warning and card skip, blank/default class
metadata, and preview bypass. Assignment writes, full `ScheduleViewProjection`
integration, and Schedule Import review ownership remain separate.

Independent fresh Windows x64 Debug Ninja/MSVC 19.51/Qt 6.12 verification in
`build/f136-independent-verification` built `ClassMngr` and the Application,
Platform, and ScheduleWidget targets. The matching focused CTests passed 3/3:
`ClassMngrNextApplicationScheduleTestingAssignmentReadQueryTests`,
`ClassMngrNextPlatformApplicationServicesScheduleTestingAssignmentReadPortTests`,
and `ClassMngrScheduleWidgetTests`. The query-count check verifies one
statement at one and 41 assignments. Independent review initially found that
the missing-special-class warning had been dropped; the snapshot/UI boundary
was corrected, and the independent rebuild and 3/3 rerun passed. `git diff
--check` passed. No full suite or baseline comparison ran.

F137 candidate review then started at `0295543a` with two independent Explorer
lanes. The user requested that work stop before either report arrived; both
lanes were interrupted. No F137 candidate was selected, and no F137 files were
changed. On continuation, resume Heavy-route Phase 2 review from commit
`0295543a`, rerun the bounded candidate discovery, then select and implement
the next slice.

Gate 1 and Gate 2 remain Partial. Formal workspace-create acceptance and
active-v2 DataService isolation remain Satisfied. Phase 2 remains In Progress
with the exit gate Open. The deployment-token report remains required at
Phase 2 closure. No push was requested.

## 2026-09-29 — Phase 2 continuation: F144 accepted

The active deployment is phase2_resume_20260929 on the Heavy route. The user
requires a commit after every accepted slice, followed by work on the next
slice; no push was requested.

F144 moves the TestingClassesPage teacher-choice read through a Qt-free typed
Application query and an active-session Platform adapter backed by
teacherRepository()->getAllTeachers(). It preserves repository order and typed
IDs; the page trims labels and rooms, filters blank Korean labels, restores
selection by ID, retains None, stays silent when the session is unavailable,
and keeps the existing load warning on other failures. The original partial
implementation is checkpointed at 56c76f412b246230fcfe00c249b195dcc6ccd95f.
The acceptance test update is committed as
89fbbaa250ddf98fae2ab1d80385fb99164ac055 (Phase2 - accept F144 teacher
choices).

Fresh Windows x64 Debug Ninja/MSVC 19.51/Qt 6.12 verification passed:

- build/phase2-f144-independent-ninja-x64-20260929 built and passed the F144
  Application query, Platform adapter, and TestingClassesPage CTests (3/3);
  source ownership validated 1,025 handwritten files.
- build/p2-f142f143 built and passed the F142/F143 Application and Platform
  regression CTests (4/4) in a fresh short-path tree.
- All seven distinct required CTests passed. git diff --check passed. No full
  suite or full ClassMngr application build ran.

An earlier F142/F143 Platform build attempt reported MSVC C1083 before tests
ran. The fresh short-path build then passed; the cause of the first failure is
unknown. The adapter's defensive null-teacherRepository branch is not
independently injectable while an open DatabaseSession exists; null services,
unopened sessions, and closed sessions cover the observable unavailable path.
No production defect was observed.

The earlier note that F145 was unselected is superseded by the F145 acceptance
record below. F144 owns the teacher-choice read; the detailed Phase 2 plan and
handoff resolve the earlier Start Here ambiguity.

## 2026-09-30 — macOS Qt checksum retrieval

Deployment ID: `macos-aqt-checksum-20260930`.

The user reported the macOS Qt 6.12.0 install failing in aqt 3.3.0 while retrieving the qtbase archive checksum from `download.qt.io`. Independent upstream source review established that this is a checksum-sidecar retrieval failure, not a checksum mismatch; the exact response status and URL were not available, and the `MacOS_26-X86_64-ARM64` archive name alone does not prove aqt parser incompatibility.

Updated `.github/workflows/macos-release.yml` and `.github/workflows/refactoring-baseline.yml`: both macOS Qt install commands now use a 30-second timeout, retry the complete install up to three times, and wait 10 seconds after each of the first two failures. They preserve Qt 6.12.0, `clang_64`, qtpdf, output paths, and aqt 3.3.0. Final failure remains nonzero and checksum verification remains enabled.

`git diff --check`, Ruby YAML parsing on both full workflows, and `bash -n` on both changed run blocks passed. The independent Tester reviewed the retry paths and retained settings with no findings. `actionlint` was unavailable. No tests, live Qt installation, or GitHub Actions run were performed. If the error recurs after retries, capture the exact sidecar URL and HTTP response to distinguish transient availability from a persistent Qt repository publication issue. The user subsequently requested a commit; no push was requested.

## 2026-09-30 — Phase 2 continuation: F145 accepted

Deployment: `phase2_resume_20260929`, Heavy route. The user requires each
accepted slice to be committed before work starts on the next one; no push was
requested.

F145 routes existing Testing Class details updates through the Qt-free
`TestingClassDetailsUpdateUseCase` and an active-session Platform adapter to
`TestingClassRepository::updateTestingClass()`. It validates canonical
positive class and optional teacher IDs and has no legacy fallback. The page
preserves the create and delete service paths and the roster-first ordering.
If a later detail update fails, a previously successful roster save remains
persisted and clean while the details draft stays dirty.

Production commit `26a916df9994217ffd3f12f45148207e9cf5e0c2` and test commit
`ba1b7cdec15f6f163bb1620897fb4c2e2b3baccb` are accepted. Fresh Windows x64
Debug Ninja/MSVC verification passed all ten requested CTests. The build also
validated source ownership and built the new standalone targets plus the page
target. Passed CTests:

- `ClassMngrNextApplicationTestingClassDetailsUpdateUseCaseTests`
- `ClassMngrNextPlatformApplicationServicesTestingClassDetailsUpdatePortTests`
- `ClassMngrTestingClassesPageF145UpdateTests`
- `ClassMngrTestingClassesPageTests`
- `ClassMngrNextApplicationTestingTeacherChoicesReadQueryTests`
- `ClassMngrNextPlatformApplicationServicesTestingTeacherChoicesReadPortTests`
- `ClassMngrNextApplicationScheduleTestingClassChoicesReadQueryTests`
- `ClassMngrNextPlatformApplicationServicesScheduleTestingClassChoicesReadPortTests`
- `ClassMngrNextApplicationTestingClassDetailsReadQueryTests`
- `ClassMngrNextPlatformApplicationServicesTestingClassDetailsReadPortTests`

The run log is `build/f145-verification-ninja-x64-debug/Testing/Temporary/LastTest.log`.
`git diff --check` passed. No
full suite or full `ClassMngr` application build ran. Configure emitted
existing object-path length warnings for long test targets; all requested
targets built. No product defect remains open.

F146 was selected and accepted as a new-class creation slice, including the
existing optional pending weekday/start-time assignment. Its acceptance and
the next F147 handoff are recorded below.

## 2026-09-30 — Phase 2 continuation: F146 accepted

Deployment: `phase2_resume_20260929`, Heavy route. Each accepted slice is
committed before work starts on the next one; no push was requested.

F146 adds `TestingClassCreateUseCase` with a typed `ClassId` result and an
active-session Platform adapter to
`TestingClassRepository::createTestingClass()`. The page passes an optional
pending weekday and start time into that same repository operation, so the
repository transaction still covers class, details, room, and assignment.
The existing-class F145 update and delete paths remain unchanged. No new UI
flow was added.

Production commit `d7acb516cd9261e2199f742b46f90de48aa907d1` and acceptance
test commit `14d2d124a3d8b0548d241f1d2dcea136dbee55d9` are accepted. Fresh x64
Debug Ninja verification with Visual Studio 2026 tools and Qt 6.12.0 passed
14/14 focused CTests. Coverage includes Application validation/result
propagation, active-session persistence with and without a slot, slot
normalization, unavailable-session behavior, rollback across `classes`,
`class_info`, `testing_classes`, and `schedule_testing_blocks`, page pending
slot and draft behavior, and the F145/F142–F144 regressions. `git diff
--check` passed. No full suite or full `ClassMngr` application build ran.

Passed CTests:

- `ClassMngrTestingClassRepositoryTests`
- `ClassMngrTestingClassesPageTests`
- `ClassMngrTestingClassesPageF145UpdateTests`
- `ClassMngrTestingClassesPageF146CreateTests`
- `ClassMngrNextApplicationScheduleTestingClassChoicesReadQueryTests`
- `ClassMngrNextApplicationTestingClassDetailsReadQueryTests`
- `ClassMngrNextApplicationTestingClassDetailsUpdateUseCaseTests`
- `ClassMngrNextApplicationTestingClassCreateUseCaseTests`
- `ClassMngrNextPlatformApplicationServicesScheduleTestingClassChoicesReadPortTests`
- `ClassMngrNextApplicationTestingTeacherChoicesReadQueryTests`
- `ClassMngrNextPlatformApplicationServicesTestingTeacherChoicesReadPortTests`
- `ClassMngrNextPlatformApplicationServicesTestingClassDetailsReadPortTests`
- `ClassMngrNextPlatformApplicationServicesTestingClassDetailsUpdatePortTests`
- `ClassMngrNextPlatformApplicationServicesTestingClassCreatePortTests`

The run log is `build/f146-verification-ninja-x64-debug/Testing/Temporary/LastTest.log`.
Initial test-fixture issues were corrected in test assets; all 14 final tests
passed. The next step is a Heavy-route candidate review for F147. Gate 1 and
Gate 2 remain Partial, Phase 2 is In Progress/Open, and the worktree was clean
after the test commit.

F147 was selected and accepted as the Testing Class delete boundary; its
acceptance evidence and F148 handoff follow.

## 2026-09-30 — Phase 2 continuation: F147 accepted

Deployment: `phase2_resume_20260929`, Heavy route. Each accepted slice is
committed before work starts on the next one; no push was requested.

F147 routes `TestingClassesPage::deleteCurrentClass()` through the Qt-free
`TestingClassDeleteUseCase` and an active-session Platform adapter to the
existing repository cascade. The adapter has no legacy fallback. The prompt
now names the class, roster, notes, speaking evaluations, regular and
intensive class times, and every schedule assignment. Repository transaction
semantics were not changed.

The first independent page run exposed a crash after successful deletion when
the deleted class had dirty editor/roster state and a sibling was selected: the
selection callback tried to save the stale draft through the new-class path.
Commit `315b3ff33b7e2ab42b43d52cd168ce21a92158c9` resets the deleted class
state before list rebuild/reselection. The repaired regression confirms the
sibling loads cleanly, with zero accidental create/update calls and exactly
one `testingDataChanged` signal. Delete failure still warns and retains the
current draft.

Production commit `b037b4216b71c55c7793df5f7bbbfc4a00690065`, page transition
fix commit above, and acceptance test commit
`397376e439f4b5955c82948ab0c225aaf776d679` are accepted. Fresh Windows x64
Debug Ninja/MSVC verification with Qt 6.12.0 passed 17/17 focused CTests.
Repository tests verify all cascade categories, sibling preservation, and
transaction rollback after a trigger fails the final class deletion. Page
tests cover no selection, cancel, prompt contents/controls, failure, and
success with and without siblings. `git diff --check` passed. No full 220-test
suite or full `ClassMngr` application build ran. The configure emitted
object-path length warnings for unrelated targets; `VsDevCmd` reported
missing `vswhere.exe`, but configure and requested builds succeeded. One
duplicate intensive-time fixture key was corrected before the final run.

Passed CTests:

- `ClassMngrTestingClassRepositoryTests`
- `ClassMngrTestingClassesPageTests`
- `ClassMngrTestingClassesPageF145UpdateTests`
- `ClassMngrTestingClassesPageF146CreateTests`
- `ClassMngrTestingClassesPageF147DeleteTests`
- `ClassMngrNextApplicationScheduleTestingClassChoicesReadQueryTests`
- `ClassMngrNextApplicationTestingClassDetailsReadQueryTests`
- `ClassMngrNextApplicationTestingClassDetailsUpdateUseCaseTests`
- `ClassMngrNextApplicationTestingClassCreateUseCaseTests`
- `ClassMngrNextApplicationTestingClassDeleteUseCaseTests`
- `ClassMngrNextPlatformApplicationServicesScheduleTestingClassChoicesReadPortTests`
- `ClassMngrNextApplicationTestingTeacherChoicesReadQueryTests`
- `ClassMngrNextPlatformApplicationServicesTestingTeacherChoicesReadPortTests`
- `ClassMngrNextPlatformApplicationServicesTestingClassDetailsReadPortTests`
- `ClassMngrNextPlatformApplicationServicesTestingClassDetailsUpdatePortTests`
- `ClassMngrNextPlatformApplicationServicesTestingClassCreatePortTests`
- `ClassMngrNextPlatformApplicationServicesTestingClassDeletePortTests`

The run log is `build/f147-verification-ninja-x64-debug/Testing/Temporary/LastTest.log`.
The next step is a Heavy-route candidate review for F148. Gate 1 and Gate 2
remain Partial, Phase 2 is In Progress/Open, and the worktree was clean after
the test commit.

## 2026-09-30 — Phase 2 continuation: F148 and F149 accepted; F150 selected

Deployment: `phase2_resume_20260929`, Heavy route. F148's test/CMake commit is
`6c7211d6427b6dbcddd4d109d9d09f9eeff14f28` (`Phase2 - add class details save
parity test`). The test target is
`ClassMngrClassDetailsPageSaveParityTests`; its sole case,
`successfulUiSaveMatchesSeededCommonInputState`, creates the same teacher and
class seed, edits fields through a live `ClassDetailsPage` with real
`ApplicationServices`, and saves without a fake port. It asserts persisted
teacher/details/notes/activities, exact ordered regular and intensive times,
one `classInfoSaved` signal with the class ID, and a clean dirty state.

Independent fresh Windows x64 builds used CMake 4.4.2, Ninja 1.13.2, MSVC
19.51.36257.0, and Qt 6.12.0. The case passed CTest 1/1 on both current code
(archive source commit `2956df18f3f0c0c53623ad0945b2d75d90d725f4`, 310 Ninja
actions) and pinned baseline
`48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99` (313 actions). Both used test
source overlay SHA-256
`7D73E3F8425022BFA4006B9667D9D7E7CDA0B8BC0AA4CB0DD2ECCAFD15EF8F26` and
the same target registration. The temporary baseline overlay changed only
the three Qt minimum versions from 6.11.1 to the installed 6.12.0 and added
the test registration; production sources were not overlaid. Exact command:
`ctest --test-dir "<build>" -R "^ClassMngrClassDetailsPageSaveParityTests$" --output-on-failure --no-tests=error`.
The F148 case adds one common-input successful-save comparison to Gate 2;
validation and conflict parity remain open. No full suite ran. The CMake
warnings were nonfatal and affected missing `vswhere`, optional Vulkan headers,
or object-path lengths for unrelated targets.

Review of latest commits `2956df18` and `397376e4` found no blocker. The
independent review noted two low-priority test gaps: closed/unavailable-session
cases do not themselves distinguish a direct active-session adapter from a
same-session fallback, and the delete cancel/failure cases keep the roster
clean (the success regression covers dirty roster state). Production code uses
the active repository directly; the focused F147 17/17 result remains the
recorded run, not a rerun during review.

Three independent F149 Investigators agreed on a narrow typed regular/intensive
schedule-conflict query behind the Class Details page and an active-session
Platform adapter to `ClassInfoRepository::getClassTimeConflicts()`. The page
will keep validation-first ordering, Regular-before-Intensive short-circuiting,
warning/silent-autosave behavior, and the existing ClassService save-time
validation/conflict recheck. The adapter will not call `ClassService` or
`DataService`. F149 does not move the repository overlap algorithm into
Application, and will preserve the current same-display-name warning behavior.
The selected acceptance includes app-less contract tests, active-session
Platform tests, page behavior tests, and common-input regular/intensive
conflict parity against baseline `48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99`.

F149 production/test commit `2e7d8866` (`Phase2 - route class details
conflict checks through typed query`) is accepted. Fresh current verification
used CMake 4.4.2, Ninja 1.13.2, MSVC 19.51.36257, and Qt 6.12.0. The short-path
build at `C:\Users\wflet\AppData\Local\Temp\p2f149\current` completed
successfully. The focused current selector
`^(ClassMngrNextApplicationClassDetailsScheduleConflictQueryTests|ClassMngrNextPlatformApplicationServicesClassDetailsScheduleConflictPortTests|ClassMngrClassDetailsSavePageTests|ClassMngrClassDetailsPageSaveParityTests)$`
passed 4/4. The pinned baseline
`48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99` parity CTest passed 1/1, covering
both F148 successful save and F149 regular/intensive conflicts.

The baseline overlay added the same parity test and registration, and changed
only three Qt minimum versions from 6.11.1 to installed 6.12.0; no production
source was overlaid. Because the baseline dialog API predates the current
prompt driver, its temporary parity harness uses
`setUserPromptServiceForTesting` and a recording `IUserPromptService`; it keeps
the same seed, save action, warning title/body, no-write, and dirty/header
assertions. Current source SHA-256 is
`FF7C5A35C33D5F38E290E4DCFCC943BE5A38DC6E1E98DC659788DCACBA98E74F`; adapted
baseline harness SHA-256 is
`41AA9B1F7C5D26DF50645FDD8D6FCC2A5EB17BF3E7D9350033DA5FFFBA5D3F41`.
The first current build hit MSVC C1083 because an object path was 265
characters; the fresh short-path build reduced it to 233 and passed. No full
suite or full application build ran.

Three independent F150 reviews and the main review selected Class Details
pre-save normalization/validation as the next bounded slice. It will use a
Qt-free typed Domain/Application policy and preserve current page feedback,
save-blocking, and exact validation order. Keep the ClassService save-time
validation guard and F149 conflict query unchanged. Preserve book-catalog
rules, raw malformed schedule diagnostics, duplicate-slot semantics, hidden
field checks, and stable issue ordering. Use deterministic first-seen order
for duplicate-slot groups because the legacy QHash group order is unspecified.
The main implementation risk is avoiding a second book catalog while
representing raw schedule text in the typed input.
F150 implementation/test commit `854f9849` (`Phase2 - move class details
validation into typed policy`) is accepted. The policy takes typed fields,
raw regular/intensive schedule rows, and a catalog snapshot sourced from the
existing `ClassInfoConfig`. The page maps structured issues to its existing
validation binder, blocks invalid saves before F149 conflict queries, and
converts normalized values back to the save model. The `ClassService`
save-time validation guard and F149 conflict order/warnings remain unchanged.

Independent fresh Windows x64 Debug verification used CMake 4.4.2, Ninja
1.13.2, MSVC 19.51.36257.0, and Qt 6.12.0. Configure validated 1,047
handwritten source owners. `ClassMngrNextApplicationClassDetailsValidationPolicyTests`,
`ClassMngrClassDetailsSavePageTests`, `ClassMngrClassDetailsPageSaveParityTests`,
and `ClassMngrSharedPolicyTests` passed 4/4. The pinned baseline
`48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99` parity target passed 1/1. Its
overlay included only parity source/registration and Qt minimum changes from
6.11.1 to installed 6.12.0; no production source was overlaid. Common inputs
cover successful save, regular/intensive conflicts, and invalid save. The
hidden notes/activity whitespace regression passed on both revisions. The
page-level mapping tests are representative rather than exhaustive for every
field/focus pair. No full suite or full application build ran. A first
baseline scratch attempt failed during incomplete extraction; the clean
re-extracted baseline run passed. The production fix after review ensured
normalized hidden fields are applied during save conversion.

F151 parity-test commit `f232301e` (`Phase2 - add class details validation
parity cases`) is accepted. It adds four common-input live-page cases for
malformed regular input, malformed intensive input, end-before-start, and two
duplicate groups with a unique row. They check issue feedback and locations,
dirty state, no visible conflict warning, no saved signal, and unchanged
target/source records. Duplicate membership and row-specific feedback are
asserted without comparing cross-group order.

Independent fresh Windows x64 Debug verification used CMake 4.4.2, Ninja
1.13.2, MSVC 19.51.36257.0, and Qt 6.12.0. Current CTests passed 4/4:
`ClassMngrNextApplicationClassDetailsValidationPolicyTests` (8 QtTest cases),
`ClassMngrClassDetailsSavePageTests` (12),
`ClassMngrClassDetailsPageSaveParityTests` (6), and
`ClassMngrSharedPolicyTests` (83). Configure validated 1,047 handwritten
source owners. The pinned baseline
`48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99` parity target passed 1/1 CTest
(6/6 QtTest cases); baseline production source matched its pinned Git blob.
The overlay was limited to parity test source/registration and three Qt
minimum changes to installed 6.12.0. The parity cases use a seeded conflict as
a warning trap; they do not count repository queries. Current page tests
assert zero conflict-port requests. No full suite or full app build ran.

F152 implementation/test commit `f70e3e23` (`Phase2 - add typed class details
validation context read`) is accepted. The Qt-free query uses typed `ClassId`,
checks returned identity, and preserves raw signed teacher ID and exact UTF-16
notes/activity. Its Platform adapter reads through the active session's
`ClassInfoRepository::loadClassInfo()` with no `ClassService` or `DataService`
fallback. `ClassDetailsPage` queries on every save immediately before
validation; it does not reuse the load-time display snapshot. Query failure
uses `ClassInfo{}` values and continues through validation, F149 conflict
checks, and save. The context is not in the save request; the existing save
adapter reread and `ClassService` guard remain.

Independent Windows x64 Debug verification used CMake 4.4.2, Ninja 1.13.2,
MSVC 19.51.36257.0, and Qt 6.12.0. Configure validated 1,051 handwritten
source owners. The new Application query, Platform adapter, F150 policy,
ClassDetails page save/display, parity, and shared-policy targets passed 7/7.
The pinned baseline `f232301e48f1e198d301acdfa3d8f704569f7ddc` parity CTest
passed 1/1 with only parity-test source overlaid; its production page source
matches the pinned Git blob. Parity verifies persisted hidden fields changed
after page load and valid visible save preservation. No full suite or app
build ran. Initial verification found a missing `QSqlError` include and
unseeded `class_info` test rows; both fixtures were repaired and the fresh
recheck passed with `CL` cleared and embedded debug info.

F153 parity test commit `477ed151` (`Phase2 - add teacher ID validation parity
case`) is accepted. Independent Windows x64 Debug verification passed current
parity and page-save targets 2/2; page-save includes the F152 direct
no-conflict-query regression. The original pinned baseline
`48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99` passed the focused F153 parity
harness 1/1. Baseline overlays were limited to adapted parity test source,
registration, and three Qt minimum bumps; production page source matched blob
`cdc48da8e3bab73dd0e064cf8364899f67ad1021`. Toolchain: CMake 4.4.2, Ninja
1.13.2, MSVC 19.51.36257.0 x64, Qt 6.12.0; `CL` cleared, embedded debug info.
The baseline run was a focused F153 harness, not the full expanded parity
suite. Parity uses a seeded conflict warning trap and does not count repository
queries; current-only tests assert no conflict requests. No full suite or app
build ran. Gates 1 and 2 remain Partial; Phase 2 remains In Progress/Open. No
push was requested.

F154 implementation commit `8bcbf136` (`Phase2 - add Class Notes typed read
boundary`) is accepted. It adds a typed Qt-free page read query/port and
active-session Platform adapter with independent class/teacher results; the
page uses it for load/discard while preserving text trimming, subtitle
formatting/fallback, and the existing save port. No `DataService` fallback is
used, and refresh/save add no read.

Independent Windows x64 Debug verification passed six current focused CTest
targets 6/6, including both save-port targets. It verified query identity and
error behavior, mapping and independent source failures, load/discard counts,
and no reads on refresh/save. The original baseline
`48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99` parity harness passed 1/1 for
initial text/subtitle and discard reload. Baseline overlays contained only
parity source/registration and Qt minimum bumps; no production overlay. Pinned
baseline page/header match blobs `bbc9bc24a053aca83434eba6efac1e4ad5801bc2`
and `5c825327f1393791d7101ab33c10999768ff639a`. Toolchain was CMake 4.4.2,
Ninja 1.13.2, MSVC 19.51.36257.0 x64, Qt 6.12.0; `CL` cleared with embedded
debug info. Current tree configure validated 1,058 handwritten source owners.
The F154 current-source test ran at prior HEAD `a8c909dd` with the uncommitted
F154 patch, then that same source was committed unchanged as `8bcbf136`. Logs:
`%TEMP%\p2f152\testsc-f154.log` and
`%TEMP%\p2f153\test-baseline-notes-parity.log`. No full suite/app build
ran. Gates 1 and 2 remain Partial; Phase 2 remains In Progress/Open. F155
is selected for a dedicated Class Co-Teacher page read query and active-session
Platform adapter. Return selected teacher ID and the class/teacher display
fields used by `SidebarNodeNaming`, with independent read outcomes. Use the
query on load/discard and after successful assignment; preserve missing/read-
error fallbacks. Keep the existing teacher-choice catalogue and assignment
use case/adapter out of scope. Current tests should verify call timing and
failures; original-pinned-baseline parity should cover selected value/title,
discard reload, and post-save title updates. Gates 1 and 2 remain Partial;
Phase 2 remains In Progress/Open. No push was requested.

An older F123 candidate handoff predates commit `9f7e736b`, which contains
TeacherInfoPage use-case integration and page tests. That production integration
is present in the current checkout; this continuation did not re-verify its
CTest target or baseline parity and makes no new acceptance claim for it.

F155 commit `2d810d0e21f85233575b700e927ec3a36c907f21` adds a dedicated typed
Co-Teacher page read query and active-session Platform adapter for selected
teacher ID and class/teacher title inputs. The page uses it on load/discard
and after successful assignment. The teacher-choice catalogue and assignment
save boundary remain separate; read failures preserve existing fallback
behavior.

Windows x64 Debug verification passed six current focused CTest targets 6/6
(read query, Platform adapter, page, parity, and existing Application and
Platform assignment tests) using CMake 4.4.2, Ninja 1.13.2, MSVC 19.51, and
Qt 6.12.0. The pinned baseline
`48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99` parity harness passed 1/1 with only
test source/registration and Qt minimum overlays; its production page/header
blobs are `d25263eda8d464b2a3b17a35f44d6376ee5db588` and
`bba856ebb2ed907072d266a38bf3abe4e939d95e`. Both revisions cover initial
selection/title, discard after an external change, and post-save selection,
title, and persistence. No full suite/app build or baseline query-count claim.

F156 is selected for a separate typed Application teacher-catalogue read and
active-session Platform adapter for Co-Teacher. Replace the page's
`TeacherService::teachers()` read with a projection limited to fields consumed
by `TeacherInfoSection`; preserve bilingual ordering, selection, displayed
details, and load-failure warning/clear behavior. Keep F155's selected-class
snapshot and assignment save unchanged. Three independent reviews recommend
this boundary. Gates 1 and 2 remain Partial; Phase 2 remains In Progress/Open.
No push was requested.

F156 commit `3581078bdca61cfe76489ff19c5d518d8b3145bb` adds a Qt-free teacher-
choice snapshot/query/port and active-session Platform adapter. It returns
typed teacher IDs, Korean/English names, room, internet type, Wi-Fi fields,
projection type, and Zoom fields. The feature boundary reconstructs the UI
`Teacher`; `TeacherInfoSection` retains sorting and formatting. The page reads
choices on load/discard, preserves the load-failure warning/clear path, and
keeps F155's selected-class snapshot and the existing save port/use case
separate. The adapter uses `TeacherRepository::getAllTeachers()` directly
without `DataService` or `TeacherService` fallback.

Fresh Windows x64 Debug configure validated 1,071 handwritten source owners.
The serial focused build and combined CTest run passed 8/8 in 1.91 seconds
with CMake 4.4.2, Ninja 1.13.2, MSVC 19.51, and Qt 6.12.0. The pinned baseline
`48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99` parity harness passed 1/1 using
only adapted parity-test database calls/registration and Qt minimum changes;
no production overlay. Baseline ClassCoTeacherPage page/header blobs match
`d25263eda8d464b2a3b17a35f44d6376ee5db588` /
`bba856ebb2ed907072d266a38bf3abe4e939d95e`. Both parity runs assert crossed
Korean/English ordering, None first, selected details and title on load and
discard. The current tests also cover save/post-save behavior. No full suite or
app build; baseline query counts are not compared. Three independent reviews
recommended distinct next candidates. F157 is selected to replace
`TeacherInfoPage`'s page-local `TeacherServiceProfileEditPort` with an
active-session Platform adapter to `TeacherRepository`, retaining the existing
edit use case and validation policy. Acceptance covers adapter field/error
mapping with no fallback, valid common-input save and canonical reload parity,
invalid-write blocking, dirty state and save signal on current and baseline.
## F157 accepted; F158 selected - 2026-09-30

F157 commit `cb6199f3369420c0e2e6c77d11f853d2799d9f92` replaces the page-local
Teacher Profile `TeacherService` persistence port with an active-session
Platform adapter using `TeacherRepository` for update and canonical reload.
All profile fields map in both directions. The edit use case and validation
policy remain in place, as do warning, dirty-state, and save-signal behavior.

Fresh Windows x64 Debug configure validated 1,074 source owners. The serial
focused build and CTest passed 4/4: Teacher Profile Application use case,
Platform persistence port, TeacherInfoPage, and public-page parity. Toolchain:
CMake 4.4.2, Ninja 1.13.2, MSVC 19.51, Qt 6.12. The pinned baseline
`48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99` parity test passed 1/1 with only
the parity source and single CMake registration overlaid; no production
overlay. Baseline page/header blobs are
`49e9ee45226ddb2f456d73c369901ad459a6eb27` and
`e279133ab8c601d5e514b3531b9e2e25a62604f1`. The parity case covers valid
normalized save/reload and invalid-write blocking. No full suite/app build or
baseline query-count claim. The current page target and baseline page parity
reverify the tested F123 save/use-case behavior; no broader F123 acceptance is
claimed.

Three independent reviews compared a Native English Staff Directory read with
the adjacent Teacher Profile navigation read. F158 is selected for a typed
Application read query and active-session Platform adapter at
`NavigationController::handleTeacher`, backed directly by
`TeacherRepository::getTeacher()`. Keep it distinct from F157's edit port and
preserve lookup/failure/leave-confirmation/page-load behavior. Acceptance will
cover typed IDs, field mapping, session and repository errors, no fallback,
current route behavior, and pinned-baseline visible parity. No query-count
comparison on the baseline. Gates 1 and 2 remain Partial; Phase 2 remains In
Progress/Open. No push was requested.

## F158 and F159 accepted; F160 selected - 2026-09-30

F158 source commit `4d099893071d4271ea8873d2219dfc7642de1e5c` adds a typed
Teacher Profile read query and active-session Platform adapter backed by
`TeacherRepository::getTeacher()`. `NavigationController::handleTeacher()`
retains lookup-before-confirmation order and silently leaves the current page
unchanged when lookup fails. Focused current build and CTest passed 8/8,
including F157 edit regressions, the read query/adapter, route behavior, and
visible parity.

Pinned baseline `48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99` navigation parity
passed 1/1. Baseline production blobs remained pinned. Because the installed
Qt is 6.12.0 while baseline CMake requests 6.11.1, configure used
`QT_NO_PACKAGE_VERSION_CHECK=TRUE` and a temporary three-line Qt version
metadata shim before `qt_standard_project_setup()` in the scratch checkout;
the shim was removed afterward and the CMake file hash restored to
`cc8a061dfa64977926805167cc10418ca15d83d8`. The copied scratch parity test
used the baseline's three-argument `NavigationController` constructor; no
repository test or production source was changed for that adaptation. No full
suite/app build or baseline query-count claim.

F159 source commit `1849ed23327538e2d21b05dfe0cebcc97e99d78c` adds a typed
Qt-free Application read query and active-session Platform adapter for only
the Native English branch of `StaffDirectoryPage::loadDirectory()`, backed by
`NativeEnglishTeacherRepository::getAll()`. It preserves six displayed fields,
row ID role, repository order, navigation confirmation-before-read, and
silent unavailable-session versus warned repository-error behavior. The
dedicated `NativeEnglishTeacherId` remains separate from Korean teacher IDs.

The focused current build and CTest passed 5/5 targets: Application query,
Platform adapter, Native English page behavior, pinned-baseline parity, and
`StaffDirectoryPage` regression. Pinned baseline
`48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99` public-page parity passed 1/1. The
scratch parity setup used the existing verified baseline cache, a temporary
Qt 6.12 metadata shim (removed afterward), and test-only API/registration
adaptations; production files and pinned baseline blobs were not overlaid. No
full suite/app build or baseline query-count claim.

## 2026-09-30 — Phase 2 continuation: F161-F166 accepted; F167 selected

At continuation start, reviewed commits `314f4d5b` and `0c5d5566`. No blocking
issue was found. One non-blocking review note: `314f4d5b` changed a PDF text
assertion to use `.simplified()`, which collapses internal whitespace and no
longer checks exact spacing. F160 was accepted in source commit
`b703d3260a01b783594ffe6b87d10d9f7b02d193` and acceptance-doc commit
`58494d91406cb24f41e89292f1d5174a2918fcd5`.

F161 source commit `ac173977d8d517d4af3236ee7794368bbe9a6bdc` adds a typed
Qt-free Application save/validation operation and active-session Platform
adapter for only the Native English branch of
`StaffDirectoryPage::saveDirectory()`, backed by
`NativeEnglishTeacherRepository::saveDirectory()`. Application owns empty and
duplicate comparison-key validation plus valid-or-blank birthday decisions;
the feature edge supplies Qt-normalized keys and date facts, retaining current
Unicode/date semantics and localized messages. Typed row/deleted IDs represent
existing, added, and removed rows. GS Team remains on its own save path.

Independent Tester evidence: focused current CTest passed 12/12, covering the
app-less policy/use case, direct active-session mapping and rollback, page
update/insert/delete, persisted state, reload/signal, warning and quiet
autosave, invalid dates/duplicate Unicode keys, and F159/F160/page regressions.
Pinned-baseline save parity passed 1/1 on
`48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99`, with only the parity test and
registration overlaid and no production overlay. The scratch test adapted the
baseline database-session API; temporary Qt 6.12 metadata setup was restored,
and root CMake returned to pinned hash
`cc8a061dfa64977926805167cc10418ca15d83d8`. No full suite/application build or
baseline query-count claim.

Two independent Explorers mapped remaining paths; three independent
Investigators compared cohesion, feasibility, and parity.

F162 source commit `00a56324f1435475e3a7479fec99bc2e01653495` adds a
GS Team-specific typed Application save operation and active-session Platform
adapter backed by `GsTeamRepository::saveDirectory()`. It uses
`GsTeamMemberId`; requires at least one English or Korean name; enforces key
uniqueness within each language namespace while allowing cross-namespace
matches; and accepts valid or blank birthdays. The page preserves typed row
and deleted IDs, transaction behavior, warning and quiet autosave, dirty state
on failure, reload, and `directorySaved`.

Independent Tester evidence: focused current CTest passed 16/16, covering the
F159-F162 policy, adapter, persistence, and page regressions. Pinned-baseline
GS Team save parity passed 1/1 on
`48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99`, with only the parity test and
registration overlaid and no production overlay. Current C: linking exhausted
disk; a serial focused build and test passed from D: scratch. Baseline setup
adapted three database-session calls and used a temporary Qt metadata shim;
root CMake was restored to pinned hash
`cc8a061dfa64977926805167cc10418ca15d83d8`. No full suite/application build or
baseline query-count claim.

F163 source commit `a556c0441dcebbb3b6a7baecef6e293b5644b149` adds a typed
class ID/name list query and active-session Platform adapter backed directly by
`ClassRepository::getClasses()`. `ClassesPage::openClass()` and the
post-ClassInfo-save handler use the typed read; the separate navigation
metadata read and other legacy class calls remain unchanged. The adapter
preserves repository order, names, and IDs and has no DataService fallback.
The page preserves selection and existing open/reload failure behavior.

Focused current Application and Platform CTests passed 2/2. Direct ClassesPage
slots for active-repository reads, post-save visible refresh, ClassInfo
navigation refresh, and navigation metadata failure passed. Current and pinned
baseline `48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99` both passed visible
all-grade list parity and the post-save refresh slot. The post-save fixture
changes visible class order from `[43 Athena, 42 Hercules]` to
`[42 Hercules, 43 Zulu]` while retaining class 42. The baseline was extracted
from the exact commit; only `tests/classes_page_tests.cpp` and
`tests/schedule_widget_test_stubs.cpp` were overlaid. Production hashes
matched the pin. Its Debug/Ninja build used Qt 6.12.0 with
`QT_NO_CONFIG_VERSION_OVERRIDE_FILES=ON` for the older pinned Qt requirement.
Current and baseline builds ran from D: scratch because C: had about 30 MB
free. The full `ClassMngrClassesPageTests` CTest stalled in the existing
`classDetailsAndCoTeacherTabsSeparateTheirSectionCards()` slot after
`nestedEditorsAreDeferredUntilTheirSectionIsOpened()` passed. No full suite or
application build and no query-count claim.

F164 source commit `85af7830708f062e34c94fde8fa0ff40310a8d9e` adds a typed
selected-class ID/grade query and active-session Platform adapter directly to
`ClassInfoRepository::loadClassInfo()`. Only
`ClassesPage::rebuildSectionTabs()` uses it. The adapter has no DataService
fallback; the page preserves the service-availability guard, middle-school
normalization, preference override, current section, and fail-open result for
missing or failed grades.

Independent Tester evidence: the Application and Platform QtTest runs each
passed 4/4 test slots; focused page tests passed for grade/preference
visibility, no-fallback failure behavior, and section selection. The existing
`middleSchoolAnalyticsAndEvaluationsTabsFollowPreference` slot passed on both
current code and pinned baseline `48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99`.
The baseline tree was extracted from the exact commit and production blobs
matched. A separate real-database parity harness timed out after 300 seconds
on both current and baseline builds; its logs show no mismatch or cause. The
stub-backed visible-tab parity slot passed on both. A fresh D: Visual Studio
build succeeded after the earlier Ninja CRT assertion; baseline configuration
used Qt 6.12.0 with `QT_NO_CONFIG_VERSION_OVERRIDE_FILES=ON`. No full
ClassesPage suite or application build and no query-count claim.

F165 source commit `e0b9d61213af57a79a685264c9f64fabf841bd1a` adds a typed
Qt-free subtitle query and active-session Platform adapter. The repository
projection carries class grade/level, regular schedule day/start time, and the
four teacher display-name fields; class and teacher results remain independent.
Only `ClassesPage::updateHeaderText()` uses it. Formatting and the visible
fallback chain remain in the page. F163 list loading and F164 tab visibility
are unchanged.

Focused current Application and Platform CTests passed. Three page slots
passed: independent subtitle outcomes/refresh, trimmed display/name/ID
fallbacks, and F164's grade-read fail-open regression. The no-fallback page
case kept legacy services available while closing the active session and
asserted no legacy class-info read. On exact baseline
`48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99`, a test-only page slot passed the
same visible subtitle, `E4 Hercules • Susan • Tues (4:00)`. Only the baseline
test source was overlaid; all 584 `src/` blobs matched. The baseline configure
used VS 18 2026 and Qt 6.12 with
`QT_NO_CONFIG_VERSION_OVERRIDE_FILES=ON`. `git diff --check` passed. No full
ClassesPage suite, application build, or query-count comparison was run.

F166 source commit `577aea078a01b3a3986c07336c06631394620fcc` moves only
`RosterEditorWidget::updateHeaderText()` to F165's typed subtitle query and
active-session adapter. `SidebarNodeNaming` formatting remains in the UI. An
unavailable outer read keeps the roster-specific trimmed classroom-name or `Class N` fallback; failed class fields still use formatter defaults, and failed
teacher fields leave class details available. Invalid-ID text, title, embedded
heading, and roster load/save behavior remain unchanged.

The current `ClassMngrClassesPageTests` target built with the existing VS 18
2026/Qt 6.12 Debug cache. Focused QtTest slots
`rosterEditorSubtitleUsesSelectedClassSubtitleRead`,
`rosterEditorSubtitleKeepsNameFallbackWhenReadIsUnavailable`, and
`selectedClassSubtitleUsesIndependentReadOutcomesAndRefreshes` passed (5/5
including init and cleanup). The visible subtitle `E4 Hercules • Susan • Tues (4:00)` passed on exact pinned baseline
`48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99` with a temporary test-source-only
slot; the baseline scratch source was restored, and no production source was
overlaid. `git diff --check` passed. An unfiltered ClassesPage run stalled at
startup and was stopped after 30 seconds. No full suite, application build,
or query-count claim.

F167 is selected: migrate the existing `ClassDetailsPage` display read
adapter, `ApplicationServicesClassDetailsPageReadPort`, from legacy class,
teacher, and roster service calls to active-session `ClassInfoRepository`,
`TeacherRepository`, and `RosterRepository` reads. Reuse
`ClassDetailsPageReadSnapshot`; preserve independent class, teacher, and roster
count outcomes, raw schedule text/order, current defaults/fallbacks, and
`Teacher::preferredDisplayName()` precedence. Acceptance covers adapter
mapping and source failures without DataService fallback, existing display
regressions, and pinned-baseline visible fields, schedule, teacher, count, and
fallback parity. Gates 1 and 2 remain Partial; Phase 2 remains In Progress/Open.
A separate worker owns workflow repair; this work does not modify
`.github/workflows/refactoring-baseline.yml`. No push was requested.

## 2026-09-30 - F167 accepted; F168 selected

F167 source commit `97efac8b` switches
`ApplicationServicesClassDetailsPageReadPort` to the active session's
`ClassInfoRepository`, `TeacherRepository`, and `RosterRepository`. It keeps
class fields, teacher display name, and roster count independent; preserves
raw schedule row order and defaults; and constructs `Teacher` from all four
display-name fields before calling `preferredDisplayName()`.

The VS 18 2026 / Qt 6.12 Debug build passed for the adapter, page display, and
page read parity targets. Focused current results: 8/8 adapter, 5/5 existing
display, and 4/4 live read parity. The same parity source passed 4/4 on the
exact pinned baseline `48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99`, using
temporary test-source and CMake registration overlays only; production files
were not overlaid, and scratch source/CMake were restored. Successful visible
fields, schedule order, teacher, count, and missing-teacher fallback matched.
An exploratory missing-class-info case exposed a pre-existing UI fallback
delta (current selected-name fallback; baseline `Unknown Class • No Teacher`);
F167 changed no UI code. `git diff --check` passed. No full suite, application
build, or query-count claim.

F168 is selected: migrate the class-info load/save in
`ApplicationServicesClassDetailsSavePort` from `ClassService` to the active
session's `ClassInfoRepository`. Preserve validation, hidden fields and
schedules, and typed result behavior. Acceptance covers no DataService
fallback, source failures, current save/display regressions, and
pinned-baseline visible save parity. Implementation is underway in the
assigned port and test files; no F168 commit exists yet. Phase 2 remains In
Progress/Open; Gates 1 and 2 remain Partial. Workflow repair belongs to the
other worker; no workflow file was changed here.

## 2026-09-30 - F168 accepted; F169 selected

F168 source commit `07493cab` migrates
`ApplicationServicesClassDetailsSavePort` to the active session's
`ClassInfoRepository`. The VS 18 2026 / Qt 6.12 Debug build completed the four
focused targets. CTest passed 4/4: save-port tests 9/9, page display tests 5/5,
page save tests 14/14, and save-parity tests 9/9. The common visible-save case
passed on current code and pinned baseline
`48fc5c5cc7dee78d82f8bf5f1bf8b51725575b99`, using only temporary test-source
and CMake-registration overlays on the baseline. `git diff --check` passed.
No full suite or application build was run.

F169 is selected: migrate `ApplicationServicesClassNotesSavePort` from
`ClassService` to active-session `ClassInfoRepository`. Preserve positive-ID
and request validation, trimming, `ClassInfoValidator::validateNotes()` and
typed failures; require an open session and remove the `DataService` fallback.
Acceptance covers trimmed persistence of both fields, the UTF-16 limit,
invalid input before writes, unavailable session, and repository write failure
retaining existing notes. Run the focused save-port target and Class Notes page
regression. Phase 2 remains In Progress/Open; Gates 1 and 2 remain Partial.
Workflow repair remains with the other worker. Do not push.

## 2026-09-30 - F169 accepted; F170 selected

F169 source commit `56dec15a` moves
`ApplicationServicesClassNotesSavePort` to the open session's
`ClassInfoRepository`. It trims notes and activities before
`ClassInfoValidator::validateNotes`, preserves request/positive-ID validation
and typed failure mapping, and has no `ClassService` or `DataService` fallback.

The save-port and Class Notes page targets built with the VS 2026 developer
environment. Independent verification ran
`ctest --test-dir build/f168 -R "ClassMngrNextPlatformApplicationServicesClassNotesSavePortTests|ClassMngrNextFeatureClassNotesPageTests" --output-on-failure`;
2/2 passed (port 0.18s, page 2.91s). Coverage includes trimmed exact-limit
UTF-16 persistence, malformed/nonpositive IDs, over-limit rejection before
writes, unavailable/closed sessions, and repository write failure retaining
both existing fields. `git diff --check` passed. No full suite or application
build was run.

## 2026-10-01 - F175 accepted; F176 selected

F172 source commit `2daa209e` migrates
`ApplicationServicesClassCoTeacherAssignmentPort` to the active session's
`ClassInfoRepository`, with no `ClassService` or `DataService` fallback. It
preserves positive-ID behavior, typed assignment/unassignment, stored class
fields and schedules, and joined teacher metadata behavior. It also retains
`ClassInfoValidator` normalization/validation and regular-before-intensive
conflict checks with the existing error message. Tests cover invalid IDs and
loaded data, exact regular and intensive conflict errors and priority,
complete no-write preservation, injected transactional failure, and
open/closed session behavior.

Independent CTest ran
`ctest --test-dir build/f168 -R "ClassMngrNextApplicationClassCoTeacherAssignmentTests|ClassMngrNextPlatformApplicationServicesClassCoTeacherAssignmentPortTests|ClassMngrNextFeatureClassCoTeacherPageTests" --output-on-failure`;
3/3 passed. The independent Tester also passed 3/3. `git diff --check` passed.
No full suite or application build was run.

F173 source commit `a214dec4` migrates
`ApplicationServicesScheduleSlotStateSavePort` from the feature service to the
open session's `IntensiveSlotStateRepository`, with no `DataService` fallback.
The port retains typed request validation, weekday and minute formatting,
state-token mapping, default-state deletion, and availability checks against
the active session/repository. Platform tests cover saved-value readback,
deletion of only the selected override, invalid-input no-write behavior,
injected repository failure, and unavailable/closed sessions. The widget test
double now implements repository writes, preserving the existing assertions
for arguments, reloads, warnings, and unavailable saves.

Focused verification ran
`ctest --test-dir build/f168 -R "ClassMngrNextApplicationScheduleSlotStateSaveTests|ClassMngrNextPlatformApplicationServicesScheduleSlotStateSavePortTests|ClassMngrScheduleWidgetTests" --output-on-failure`;
3/3 passed. The independent Tester also ran the three focused targets and
passed 3/3. `git diff --check` passed with only line-ending conversion
warnings. No full suite or application build was run.

F174 source commit `16188918` migrates
`ApplicationServicesSpeakingEvaluationReadPort` from
`SpeakingEvaluationService::evaluation()` to the open session's
`SpeakingEvalRepository::loadSpeakingEval()`, with no service or `DataService`
fallback. The port retains canonical positive class-ID checks, exact
evaluation-name lookup, ordered 25x11 UTF-16 matrix conversion, successful
empty results for missing evaluations, Technical repository-error mapping,
closed-session `NotFound`, and the page's blank clean grid after a failed read.
The application query permits whitespace-only names while the repository
rejects them as technical failures; tests preserve that behavior. Focused CTest
ran `ClassMngrNextApplicationSpeakingEvaluationQueryTests`,
`ClassMngrNextPlatformApplicationServicesSpeakingEvaluationReadPortTests`, and
`ClassMngrSpeakingEvalPageSaveTests`; 3/3 passed. The independent Tester also
passed 3/3. `git diff --check` passed with line-ending conversion warnings. No
full suite or application build was run.

F175 source commit `4009fcd5` changes
`ApplicationServicesScheduleBuilderSourcePort` from constructing
`ClassService(session, nullptr)` to calling the active session's
`ClassInfoRepository::loadScheduleClassInfos()`. The port retains active-session
availability, `NotFound` and `Technical` mappings, snapshot fields and source
order, raw regular/intensive schedules, teacher/profile edge cases, and widget
modes. Both the implementation run and independent Tester passed the four
focused targets: `ClassMngrNextApplicationScheduleBuilderSourceSnapshotTests`,
`ClassMngrNextPlatformApplicationServicesScheduleBuilderSourcePortTests`,
`ClassMngrScheduleBuilderTests`, and `ClassMngrScheduleWidgetTests` (4/4).
`git diff --check` passed with a line-ending conversion warning. No full suite
or application build was run.

Two independent Explorer lanes selected F176: migrate
`ApplicationServicesSubPrepClassDetailsPort` from
`ClassService::subPrepClassDetails()` to the active session's
`ClassInfoRepository::loadSubPrepClassDetails()`. Preserve canonical ID and
record-identity checks, preferred teacher-name selection, bounded UTF-8 fields,
missing/stale teacher and class-info defaults, and existing error classes.
Keep the page's details refresh/display path. Existing focused targets are
`ClassMngrNextApplicationSubPrepClassDetailsQueryTests`,
`ClassMngrNextPlatformApplicationServicesSubPrepPrintSourcePortTests`, and
`ClassMngrSubPrepPageTests`; all exist in `build/f168`. Add explicit tests for
closed/unavailable session and SQL repository read failure if still uncovered.
Retain the no-schedule-table dependency already exercised by the Platform test.
The Speaking Evaluation save migration remains deferred until its validator
normalization and Korean-name-length policy have a safe owner.

The active deployment objective is Phase 2 under the Heavy route; deployment
ID `phase2_resume_20260929`. Gates 1 and 2 remain Partial and Phase 2 remains
In Progress/Open. Workflow repair belongs to the other worker. Do not push.

## 2026-10-01 - F176 accepted; F177 selected

F176 source commit `e111d5be` migrates
`ApplicationServicesSubPrepClassDetailsPort` to the active session's
`ClassInfoRepository::loadSubPrepClassDetails()`. The adapter preserves
canonical IDs and record identity, preferred teacher-name selection, bounded
UTF-8 fields, missing/stale teacher defaults, structured errors, and a
post-read closed-session check. Tests cover unavailable/closed session and SQL
read failure. Implementation and independent Tester each passed 3/3 focused
targets: `ClassMngrNextApplicationSubPrepClassDetailsQueryTests`,
`ClassMngrNextPlatformApplicationServicesSubPrepPrintSourcePortTests`, and
`ClassMngrSubPrepPageTests`. `git diff --check` passed. No full suite or
application build was run.

Two independent Explorer lanes selected F177: migrate
`ApplicationServicesSubPrepScheduleSummaryPort` to the active session's
`ClassInfoRepository::loadSubPrepClassSummaries()`. Preserve ID/day/mode and
scope validation, empty-scope success without I/O, requested class ordering,
omission of unusable or out-of-scope records, bounded values, meeting
formatting, and unavailable/read error mapping. Focused targets are
`ClassMngrNextApplicationSubPrepScheduleSummaryQueryTests`,
`ClassMngrNextPlatformApplicationServicesSubPrepPrintSourcePortTests`, and
`ClassMngrSubPrepPageTests`. The configured `build/f168` tree is retained. The
workflow file remains with the other worker; no push was requested.

## 2026-10-01 - F177 accepted; F178 selected

F177 source commit `25b9719c` migrates
`ApplicationServicesSubPrepScheduleSummaryPort` to the active session's
`ClassInfoRepository::loadSubPrepClassSummaries()`. Implementation and
independent Tester each passed all three focused targets:
`ClassMngrNextApplicationSubPrepScheduleSummaryQueryTests`,
`ClassMngrNextPlatformApplicationServicesSubPrepPrintSourcePortTests`, and
`ClassMngrSubPrepPageTests`. Coverage retains
empty-scope success without a repository read, request validation, order and
omission behavior, bounded meeting projection, and error classifications.
`git diff --check` passed; no full suite or application build was run.

Two independent Explorer lanes selected F178: migrate
`ApplicationServicesSubPrepPrintSourcePort` to the active session's class-info,
teacher, and roster repositories. Preserve request bounds, selected schedule
filtering and order, teacher lookup caching and missing-teacher omission,
bounded copied output, and the zero-count fallback when roster counts fail.
Keep class/teacher read failures distinct from roster-count fallback and avoid a
`DataService` fallback. Focused targets are
`ClassMngrNextApplicationSubPrepPrintSourceQueryTests`,
`ClassMngrNextPlatformApplicationServicesSubPrepPrintSourcePortTests`,
`ClassMngrSubPrepPrintSourceMapperTests`, and `ClassMngrSubPrepPageTests`; all
four exist in the retained `build/f168` target list. The workflow fix remains
with the other worker. No push was requested.

## Previous handoff - 2026-10-01 (F178 accepted; F179 selected)

F178 source commit `afeab035` migrates
`ApplicationServicesSubPrepPrintSourcePort` to direct class-info, teacher, and
roster repository reads through the active session. The implementation and
independent Tester passed all four focused targets: the Application query,
Platform port, print-source mapper, and Sub Prep page. Added tests verify
unopened and closed sessions return `NotFound`; existing tests retain schedule
filtering/order, missing and unassigned teachers, and zero-count roster failure
fallback. `git diff --check` passed. CMake emitted a nonfatal `vswhere.exe`
warning. No full suite or application build ran.

Two independent Explorer lanes selected F179: migrate
`ApplicationServicesSubPrepRosterOutputSourcePort` from feature services to the
active session's class-info, class, teacher, and roster repositories. Preserve
validation, selected class order, schedule filtering, class/schedule identity,
teacher behavior, extra-column normalization, and bounded row/cell/text output
through remaining-budget repository arguments. Errors must not yield partial
output, and no `DataService` fallback is allowed. Focused targets are
`ClassMngrNextApplicationSubPrepRosterOutputSourceQueryTests`,
`ClassMngrNextPlatformApplicationServicesSubPrepRosterOutputSourcePortTests`,
`ClassMngrSubPrepPackageServiceTests`, and `ClassMngrSubPrepPageTests`; all four
exist in the retained `build/f168` target list. The workflow repair remains
with the other worker. No push was requested.

## Previous handoff - 2026-10-01 (F196 accepted; F197 selected)

F196 source commit `b9f0a07d` moves
`ApplicationServicesCurrentCampusPreferencesPort` to the active session's
`SettingsRepository`. It preserves the exact `myInfo/campus` key, verbatim
UTF-8 and QVariant conversion, availability, empty reads/no-op writes for
unavailable or closed sessions, Technical write errors, and unrelated
settings. The focused suite has nine substantive slots; the Executor passed
all nine and the independent registered CTest passed 1/1. The Tester verified
closed-session no-fallback while `DataService` remains present, repository
read-error empty behavior, and no service references in the adapter. The
initialized MSVC rebuild succeeded and `git diff --check` passed. No full
suite ran.

Two independent Explorer lanes proposed next-slice options. F197 is selected
for the smaller typed `ApplicationServicesMiddleSchoolAnalyticsPreferencesPort`
boundary, continuing the preference-port sequence. Preserve its exact key,
`QVariant::toBool()`, missing/invalid false fallback and default-materializing
attempt, unavailable/closed behavior, and existing callers. Add explicit
closed-session no-fallback coverage. Target:
`ClassMngrNextPlatformApplicationServicesMiddleSchoolAnalyticsPreferencesPortTests`.
Phase 2 remains In Progress/Open; Gates 1 and 2 remain Partial. Next: implement
F197, then independently verify and commit it before selecting F198.

## Previous handoff - 2026-10-01 (F197 accepted; F198 selected)

F197 source commit `26c0f23b` migrates
`ApplicationServicesMiddleSchoolAnalyticsPreferencesPort` to the active
session's `SettingsRepository`. It preserves the exact key,
`QVariant::toBool()`, false fallback and default-materialization attempt,
unavailable/closed behavior, and silent write failures. The focused target
passed CTest 1/1 in both implementation and independent verification. Added
coverage includes closed-session no-fallback with `DataService` still present,
read failure, and a rejected SQLite-trigger save that stays silent and
preserves the stored value. The adapter has no service/facade access;
`git diff --check` passed. No full suite ran.

F198 is selected for `ApplicationServicesPersonalDetailsSavePort`: migrate its
nine-key aggregate to the active session's `SettingsRepository::saveSettings()`
in one transaction. Preserve all key/value conversions, prepared signature
image encoding, mode/font normalization, Technical failures, rollback, and
existing callers. Add closed-session no-fallback coverage. The implementation
is underway in the Platform adapter and its focused test; no F198 results yet.
Target: `ClassMngrNextPlatformApplicationServicesPersonalDetailsSavePortTests`.
Phase 2 remains In Progress/Open; Gates 1 and 2 remain Partial.

## Previous handoff - 2026-10-01 (F198 accepted; F199 selected)

F198 source commit `0e8361eb` migrates
`ApplicationServicesPersonalDetailsSavePort` to one active-session
`SettingsRepository::saveSettings()` transaction. It preserves the exact nine
keys, UTF-8 values, prepared signature-image encoding, signature mode/font
normalization, and typed Technical failure mapping. The closed-session test
keeps `DataService` present, confirms the adapter fails without fallback, then
reopens the database and verifies all nine seeded values and an unrelated
setting remain unchanged. The independent Tester rebuilt the focused target
with x64 MSVC and CTest passed 1/1. `git diff --check` passed; no full suite
ran.

Two independent Explorer lanes proposed different F199 candidates. Selected
`ApplicationServicesPersonalDisplayNamePreferencesPort` because it completes
the `myInfo/name` repository read path paired with F198's aggregate write. Keep
the interface and callers unchanged; preserve the exact key, UTF-8 bytes and
whitespace, empty read/successful no-op behavior while unavailable, and
Technical write-error mapping. Add closed-session-with-`DataService`
no-fallback coverage and verify the read port sees the name written by the
F198 aggregate port. Focused target:
`NextPlatformApplicationServicesPersonalDisplayNamePreferencesPort`.
Class Visibility remains a candidate for a later preference slice. Phase 2
remains In Progress/Open; Gates 1 and 2 remain Partial. Next: implement F199,
independently verify it, commit it, then select F200.

## Previous handoff - 2026-10-01 (F199 accepted; F200 selected)

F199 source commit `dc489863` migrates
`ApplicationServicesPersonalDisplayNamePreferencesPort` to the active
session's `SettingsRepository`. It preserves exact `myInfo/name` UTF-8 and
whitespace, empty reads and successful no-op writes while unavailable, and
Technical write errors. The adapter has no `SettingsService`/`DataService`
fallback and retains the legacy warning when repository reads fail. Closed
session coverage keeps `DataService` present, verifies empty read/no-op write,
then reopens the database and confirms stored values are unchanged. An
integration test confirms the port reads the name written by F198's aggregate
save. The independent Tester rebuilt the focused x64 MSVC target and CTest
passed 1/1; `git diff --check` passed. No full suite ran.

Two independent Explorer lanes agreed on F200:
`ApplicationServicesPersonalSignaturePreferencesPort`, a three-key read port
for `myInfo/signatureMode`, `myInfo/typedSignatureFont`, and
`myInfo/typedSignatureText`, already written by the F198 aggregate save.
Keep callers unchanged. Preserve `1`-means-Type mode conversion, `toInt()`
font conversion, UTF-8 text/whitespace, Image/empty/zero defaults without
writes for missing/invalid settings, Technical failure when unavailable, and
warnings plus defaults on read errors. Add closed-session-with-`DataService`
no-fallback coverage. Existing focused target:
`NextPlatformApplicationServicesPersonalSignaturePreferencesPort`. Phase 2
remains In Progress/Open; Gates 1 and 2 remain Partial. Next: implement F200,
independently verify it, commit it, then select F201.

## Previous handoff - 2026-10-01 (F200 accepted; F201 selected)

F200 source commit `ef603583` migrates
`ApplicationServicesPersonalSignaturePreferencesPort` to the active
session's `SettingsRepository`, with no settings-service or facade fallback.
It preserves all three keys, mode/font/text conversions, defaults without
writes for missing/invalid values, warning/default behavior for each failed
repository read, and the existing Technical result when unavailable. Tests
cover invalid values remaining stored after reads, repository read errors,
closed-session failure with `DataService` present and values unchanged after
reopen, and values read from F198's aggregate writer. The independent Tester
passed focused x64 MSVC CTest 1/1; `git diff --check` passed. No full suite ran.

Two independent Explorer lanes agreed on F201:
`ApplicationServicesPersonalSignatureImagePort`, a read port for
`myInfo/signatureImage`. Preserve the existing Base64 and image-preparation
pipeline, exact-key lookup, empty values for missing/corrupt/unavailable/read
failure cases, and the warning on repository read error. Add closed-session
no-fallback coverage with `DataService` present; keep callers unchanged.
Focused target: `NextPlatformApplicationServicesPersonalSignatureImagePort`.
Phase 2 remains In Progress/Open; Gates 1 and 2 remain Partial. Next:
implement F201, independently verify it, commit it, then select F202.

## 2026-10-01 - F201 accepted; F202 selected

F201 source commit `59133929` migrates
`ApplicationServicesPersonalSignatureImagePort` to the active session's
`SettingsRepository`, with no compatibility-service fallback. It preserves
the exact key, Latin-1 Base64 decoding, one-time signature-image preparation,
and empty results for missing, corrupt, unavailable, and repository-read-error
cases while retaining read warnings. Closed-session coverage keeps `DataService`
present, confirms the read is empty, then reopens and verifies the image and
unrelated setting remain unchanged. The independent Tester rebuilt the x64
target and CTest passed 1/1; `git diff --check` passed. No full suite ran.

Two independent Explorer lanes recommended F202:
`ApplicationServicesClassVisibilityPreferencesPort`, a one-key typed
preference. Move it to the active session's `SettingsRepository`; preserve the
exact `classes_navigation_visibility_scope` key, trimmed/lowercased
`all_classes` mapping, ActiveSchedule defaults, and default materialization for
missing/invalid/read errors. Valid but unrecognized values default without
rewrite. Unavailable/closed storage returns ActiveSchedule and ignores saves;
write failures remain silent. Add closed-session-with-`DataService` no-fallback
coverage and a failed-write preservation test. Keep callers and the typed
interface unchanged. Focused target:
`NextPlatformApplicationServicesClassVisibilityPreferencesPort`. Phase 2
remains In Progress/Open; Gates 1 and 2 remain Partial. Next: implement F202,
independently verify it, commit it, then select F203.

## 2026-10-01 - F202 accepted; F203 selected

F202 source commit `c9ff5731` migrates
`ApplicationServicesClassVisibilityPreferencesPort` to the active session's
`SettingsRepository`, with no compatibility-service fallback. It preserves
the exact preference key, trimmed/lowercased `all_classes` mapping,
ActiveSchedule fallback and missing-key materialization, and leaves valid
unsupported values unchanged. Closed-session coverage keeps `DataService`
present, then reopens the database to verify the original preference and an
unrelated setting; a SQLite-trigger failure stays silent and preserves the
stored value. The read-error path also defaults silently. The independent
Tester built the x64 Visual Studio target, focused CTest passed 1/1, and
`git diff --check` passed. No full suite ran.

Two independent Explorer lanes proposed F203 options: the one-key Evaluation
Default Policy preference and the broader Custom Color Palette adapter. F203
is selected for `ApplicationServicesEvaluationDefaultPolicyPort` because its
small typed boundary continues the current preference-port sequence. Move its
exact-key read/write to the active session's `SettingsRepository`; preserve
trimmed/lowercased `current_or_previous_term`, `All` fallback, default
materialization for missing/invalid/read errors, no rewrite of valid unknown
values, and silent save failures. Add closed-session no-fallback, read-error,
and failed-write coverage; callers and the typed interface stay unchanged.
Focused CTest:
`ClassMngrNextPlatformApplicationServicesEvaluationDefaultPolicyPortTests`.
F203's adapter and focused tests are now implemented in the working tree. The
Executor's x64 Visual Studio build and focused CTest passed 1/1; independent
verification is pending. F203 has no source commit yet. The root and four
public plan-document updates for F202 acceptance/F203 selection are prepared
but not committed. Phase 2 remains In Progress/Open; Gates 1 and 2 remain
Partial. Next: finish independent verification, review and commit the
documentation update separately, commit F203 source, then select F204.

## 2026-10-01 - F203 accepted; F204 selected

F203 source commit `4f128b01` migrates
`ApplicationServicesEvaluationDefaultPolicyPort` to the active session's
`SettingsRepository`, with no compatibility-service fallback. It preserves the
exact key, normalized `current_or_previous_term` mapping, canonical saved
values, All fallback and missing-key materialization, valid unknown values
unchanged, and silent save failures. Closed-session coverage retains
`DataService` and confirms settings stay unchanged after reopen; a trigger
failure preserves the prior value silently. The read-error test verifies
silent defaulting, and the implementation attempts to persist `all`. The
independent Tester passed focused x64 Visual Studio CTest
`ClassMngrNextPlatformApplicationServicesEvaluationDefaultPolicyPortTests`
1/1; `git diff --check` passed. No full suite ran.

Two independent Explorer lanes considered the Class Day Filter Reset policy
and Custom Color Palette adapter for F204. Select
`ApplicationServicesClassDayFilterResetPolicyPort` as the adjacent one-key
class-navigation preference. Move its exact-key read/write to the active
session's `SettingsRepository`; preserve trimmed/lowercased `on_page_leave`,
the OnApplicationClose default, default materialization for missing/invalid/
read-error values, no rewrite of valid unrecognized values, and silent save
failures. Add closed-session no-fallback, read-error, and failed-write tests;
keep the three existing callers and typed interface unchanged. Focused CTest:
`ClassMngrNextPlatformApplicationServicesClassDayFilterResetPolicyPortTests`.
Phase 2 remains In Progress/Open; Gates 1 and 2 remain Partial. Next: update
the four Phase 2 plan documents, implement F204, independently verify and
commit it, then select F205.

## 2026-10-01 - F204 accepted; F205 selected

F204 source commit `3cf2ab80` migrates
`ApplicationServicesClassDayFilterResetPolicyPort` to the active session's
`SettingsRepository`, with no compatibility-service fallback. It preserves the
exact key, normalized `on_page_leave` mapping, OnApplicationClose fallback,
missing-key materialization, valid unknown values unchanged, and silent save
failures. Closed-session coverage keeps `DataService` present and verifies the
stored policy and unrelated setting after reopening; a trigger-based write
failure is silent and preserves the prior value. The read-error case defaults
silently. The independent Tester passed focused x64 Visual Studio CTest
`ClassMngrNextPlatformApplicationServicesClassDayFilterResetPolicyPortTests`
1/1; `git diff --check` passed. No full suite ran.

Both independent Explorer scans recommend F205:
`ApplicationServicesClassSelectionResetPolicyPort`, the adjacent one-key
class-navigation preference. Move its exact-key read/write to the active
session's `SettingsRepository`; preserve trimmed/lowercased `on_page_leave`,
OnApplicationClose fallback and default materialization for missing/invalid/
read-error values, no rewrite of valid unknown values, and silent save
failures. Add closed-session no-fallback, read-error, failed-write, and
valid-unknown preservation tests. Keep callers and typed interface unchanged.
Focused CTest:
`ClassMngrNextPlatformApplicationServicesClassSelectionResetPolicyPortTests`.
The existing Classes Page tests exercise page-leave clearing versus
application-close retention and their interaction with day-filter state.
F205 adapter and focused tests are now implemented in the working tree. The
Executor's x64 Visual Studio build and focused CTest passed 1/1. Independent
review agreed with the adapter behavior and focused CTest result. The two
Classes Page lifecycle slots initially exposed closed-database fixtures; they
now open temporary databases, and the rebuilt target passes both filtered
slots. `git diff --check` passed. No full suite ran. F205 has no source commit
yet. The root and four public plan-document updates for F204 acceptance/F205
selection are prepared but not committed. Phase 2 remains In Progress/Open;
Gates 1 and 2 remain Partial. Next: commit the documentation update
separately, commit F205 source and test-fixture changes, then select F206.

## 2026-10-01 - F205 accepted; F206 selected

F205 source commit `bf9ca8a7` moves
`ApplicationServicesClassSelectionResetPolicyPort` to the active session's
`SettingsRepository`. Focused registered CTest
`ClassMngrNextPlatformApplicationServicesClassSelectionResetPolicyPortTests`
passed 1/1. The independent reviewer accepted the adapter and focused test.
The two Classes Page lifecycle checks initially had closed-database fixtures;
both now open temporary databases and pass in the rebuilt target. Their
results preserve page-leave clearing versus application-close retention and
the day-filter interaction. `git diff --check` passed; no full suite ran.

Both independent Explorer lanes selected F206:
`ApplicationServicesCustomColorPalettePreferencesPort`. Move its persistence
to the active open session's `SettingsRepository` without changing callers or
the typed contract. Preserve key `custom_colors`, the 16-entry defaults and
normalization, QColor canonicalization, compact JSON writes, QStringList/JSON/
newline/semicolon/comma legacy reads, default-without-write behavior for
missing/unavailable storage, warning/default behavior on repository read
errors, and warning plus previous-value preservation on failed writes. Add
closed-session no-fallback and repository read-error coverage. The existing
focused palette CTest and `ColorUtilsCustomColorPalette` coverage remain
available. No F206 source changes have started. Phase 2 remains In
Progress/Open; Gates 1 and 2 remain Partial. Next: finish the four public plan
updates, commit the F205 acceptance/F206 selection documentation, then
implement and verify F206 before selecting F207.

## 2026-10-01 — F206 accepted; F207 selected

F206 source commit `7d0291d3` migrates
`ApplicationServicesCustomColorPalettePreferencesPort` to the active session's
`SettingsRepository`. It preserves the `custom_colors` key, 16-color
normalization, QColor canonicalization, compact JSON writes, legacy payload
formats, and warning/default behavior. The `.cpp` implementation is registered
under `ClassMngrFeatures`, keeping QtSql headers out of the shared UI header.
The source owner check validated 1,138 owners. The focused adapter CTest and
related ColorUtils CTest each passed 1/1; independent review found no acceptance
gap; `git diff --check` passed. No full suite ran.

Two independent Explorer lanes found the remaining Sub Prep
`SettingsService`-backed ports. One preferred the four-key saved-content
aggregate, while the other preferred Personal Zoom as the smaller load-only
contract. F207 is selected for
`ApplicationServicesSubPrepPersonalZoomPreferencesPort`. Move reads and
best-effort legacy migration writes to the active open session's
`SettingsRepository`; preserve exact primary and legacy keys, primary
precedence, legacy fallback and migration, UTF-8 and `QVariant::toBool()`
conversions, `N/A`/true defaults, the typed Technical unavailable error, and
successful legacy reads after migration-write failures. Add closed-session
no-fallback coverage with `DataService` present and repository read-error
coverage. Keep callers and the typed contract unchanged. Focused CTest:
`ClassMngrNextPlatformApplicationServicesSubPrepPersonalZoomPreferencesPortTests`.
The four-key saved-content port remains a separate candidate. Phase 2 remains
In Progress/Open; Gates 1 and 2 remain Partial. Next: implement F207,
independently verify and commit it, then select F208.

## 2026-10-01 — F207 accepted; F208 selected

F207 source commit `12cb021a` migrates
`ApplicationServicesSubPrepPersonalZoomPreferencesPort` to the active open
session's `SettingsRepository`. It preserves all three primary and legacy key
pairs, primary precedence, fallback and best-effort migration, UTF-8 and
`toBool()` conversion, `N/A`/true defaults, typed Technical unavailability,
and successful legacy results after migration-write failure. The focused CTest
passed 1/1 in both executor and independent runs. Source ownership validated
1,139 owners; `git diff --check` passed. No full suite ran.

Both independent Explorer scans selected F208:
`ApplicationServicesSubPrepPreferencesPort`, the only remaining
`SettingsService`-backed preferences adapter under `src/next/platform`. Move
load and save to the active open session's `SettingsRepository`. Preserve the
four exact keys, UTF-8 and whitespace, absent-versus-empty optional values,
missing-value defaults without materialization, atomic save/rollback,
unrelated settings, and typed Technical errors. Add closed-session
no-fallback coverage with `DataService` present and repository read-error/
default coverage. Keep the typed interface and callers unchanged, and keep
QtSql headers out of the shared UI header. Focused CTest:
`ClassMngrNextPlatformApplicationServicesSubPrepPreferencesPortTests`.
Phase 2 remains In Progress/Open; Gates 1 and 2 remain Partial. Next:
implement F208, independently verify and commit it, then select F209.

## 2026-10-01 — F208 accepted; F209 selected

F196 is already acceptance-complete: source commit `b9f0a07d` was accepted in
`fd64318d`, with its active-session repository migration, closed-session
no-fallback/read-error coverage, focused CTest, and independent verification
recorded. No separate unfinished F196 requirement was identified during this
continuation.

F208 source commit `d17ddd25` migrates Sub Prep saved-content preferences to the
active session's `SettingsRepository`. The focused x64 build passed; CMake
validated 1,140 handwritten source owners; the independent focused CTest passed
1/1 in `build/f168`. Coverage verifies all four exact settings, UTF-8 and
whitespace, missing versus present-empty optionals, atomic rollback, unrelated
settings, closed-session no-fallback, repository read warnings/defaults, and
zero database rows after a missing-value load. No full suite ran.

Two independent scans found no remaining `SettingsService` or `DataService`
references under `src/next`. F209 is selected to move
`ApplicationServicesSpeakingEvaluationSavePort` from
`SpeakingEvaluationService` to the active session's `SpeakingEvalRepository`.
Preserve the service's trimmed name, `SpeakingEvalValidator` normalization and
validation, 25-by-11 matrix, exact changed-cell delta, Korean-name-length
decision, session availability, and Technical error mapping. The platform
implementation will move to a `.cpp` registered under `ClassMngrFeatures`;
callers and the typed interface stay unchanged. Focused CTest:
`ClassMngrNextPlatformApplicationServicesSpeakingEvaluationSavePortTests`.
Gates 1 and 2 remain Partial. Next: implement F209, then independently verify
and commit it.

## 2026-10-01 — F209 accepted; F210 selected

F209 source commit `7b2f8226` moves
`ApplicationServicesSpeakingEvaluationSavePort` from the feature service to
the active session's `SpeakingEvalRepository`. The adapter preserves canonical
IDs, open-session behavior, name trimming, `SpeakingEvalValidator`
normalization/validation, the Korean-name-length decision, the full 25-by-11
matrix, original changed-cell deltas, and nonrecoverable Technical save-error
mapping. The focused x64 build passed; CMake validated 1,141 handwritten
sources; independent focused CTest passed 1/1 in `build/f168`. Trigger-based
failure coverage confirms full rollback. No full suite ran.

Two independent Explorer lanes found no direct `DataService`,
`SettingsService`, or `SpeakingEvaluationService` references under `src/next`.
F210 is selected to move recent-workspace history mutation policy out of
`FileController` into a Qt-free Application use case. Preserve raw/normalized
alias removal, newest-first insertion, cap-at-ten, lastPath record/prune
behavior, and unrelated fallback paths. Qt path normalization and menu work
stay in the controller. The new use-case target will have app-less tests, with
`FileControllerWorkspaceLifecycle` retained for integration. No F210 results
are recorded yet. Phase 2 remains In Progress/Open; Gates 1 and 2 remain
Partial.

## 2026-10-01 — F210 accepted; F211 selected

F210 source commit `22cec99b` moves recent-workspace history mutation from
`FileController` into the Qt-free `RecentWorkspaceHistoryUseCase`. It preserves
raw/normalized alias removal, normalized newest-first insertion, the ten-entry
cap, `lastPath` record/prune semantics, and unrelated fallback state. The
controller retains Qt path normalization, UTF-8 conversion, persistence,
database-directory updates, and menu work. Independent focused CTest passed
2/2 in `build/f168`:
`ClassMngrNextApplicationRecentWorkspaceHistoryUseCaseTests` and
`ClassMngrFileControllerWorkspaceLifecycleTests`. No full suite ran.

Two independent Explorer scans selected F211: move
`ApplicationServicesSpeakingEvaluationReadPort` implementation from its
shared header into a `.cpp`, following F209's save-port extraction. Preserve
canonical positive class IDs and query identity validation, exact UTF-16
evaluation names and row order, active open-session/repository availability
behavior, Technical repository and exception errors, and the page's blank-grid
behavior on read failure. The existing focused target is
`ClassMngrNextPlatformApplicationServicesSpeakingEvaluationReadPortTests`.
This is a structural boundary cleanup; no new behavioral Gate 1 gap was found.
Phase 2 remains In Progress/Open; Gates 1 and 2 remain Partial. Next: implement
F211, independently verify, and commit it.

## 2026-10-01 — F211 accepted; F212 selected

F211 source commit `2347739c` moves Speaking Evaluation read-port database
access, Qt conversions, and error mapping from the shared header into a `.cpp`
registered under `ClassMngrFeatures`. It preserves canonical positive IDs,
query identity, exact UTF-16 evaluation names and row order, active-session
availability behavior, and Technical repository/exception errors. The three
focused targets built; CMake validated 1,144 handwritten source owners; the
independent focused CTest passed 3/3 in `build/f168`:
`ClassMngrNextApplicationSpeakingEvaluationQueryTests`,
`ClassMngrNextPlatformApplicationServicesSpeakingEvaluationReadPortTests`,
and `ClassMngrSpeakingEvalPageSaveTests`. Tests cover repository error returns;
thrown-exception mapping was source-reviewed. No full suite ran.

Two independent Explorer scans compared F212 candidates. F212 is selected to
move upcoming-birthday date parsing, occurrence selection, and today/this-week/
next-week bucketing from the Qt feature into a Qt-free Application use case.
Preserve trimmed `MM-dd` parsing, invalid/blank omission, Sunday week
boundaries, empty results for an invalid reference date, year rollover,
February 29 fallback in non-leap years, all three staff groups, and display-name
fallback rules. Keep Qt date/text conversion, locale-aware sorting, and dialog
presentation at the feature/UI edge. Add app-less policy tests and retain
`UpcomingBirthdaysTests` for dialog/action behavior. This advances Gate 1 by
moving actual feature policy; the structural
`ApplicationServicesWorkspacePort` extraction remains a candidate for later.
Phase 2 remains In Progress/Open; Gates 1 and 2 remain Partial. Next:
implement F212, independently verify, and commit it.

## Previous handoff - 2026-10-01 (F218 accepted; F219 selected)

F218 source commit `9bb936ee` migrates SpeakingEval page class-list,
navigation metadata, and selected-class subtitle reads to existing Application
queries and Platform ports. The independent focused build and CTest run passed
all eight relevant targets, including page integration for ordering, selection,
regular/intensive schedule and visibility filters, subtitle parity,
closed-session behavior, technical list-read warnings, and name-only metadata
fallback. `git diff --check` passed. No full suite ran.

F219 is selected to call the existing `validateScheduleImportState()` as an
additional review-readiness preflight after valid review decisions and current
class/teacher snapshots are available. The concrete gap is that an ambiguous
exact class match can be suggested as a positive Skip target and appear ready,
while repository apply correctly rejects it. Preserve earlier dialog message
priority, detailed overlap warnings, targetless Skip behavior, intensive
schedule preservation, and the repository's final pre-write validation.
Focused acceptance includes the Application state and decision validators,
`ClassMngrScheduleImportDialogTests`, and `ClassMngrScheduleImportTests`.
Phase 2 remains In Progress/Open with Gates 1 and 2 Partial. Next: finish F219,
independently verify and commit it, then choose the following slice.

## Current handoff - 2026-10-02 (F232 accepted; F233 selected)

F219 source commit `57aefadf` adds the shared state validator as a live
Schedule Import readiness preflight. The Application state-validation,
review-decision, and repository import CTests passed; all three new Skip cases
passed. The dialog CTest has three failures that reproduce on clean F218 source
baseline `9bb936ee`: 18 passed/3 failed at baseline versus 21 passed/3 failed
under F219 with the same failure names. These are recorded as pre-existing;
no full suite ran. `git diff --check` passed.

F220 source commit `4a87ab1e` moves intrinsic Schedule Import plan
eligibility into a Qt-free Application contract while preserving the existing
validation order, weekday/color rules, and user-facing errors through the
feature adapter. The app-less policy target and `ClassMngrScheduleImportTests`
passed 2/2, including multi-candidate precedence; `git diff --check` passed.
No full suite ran.

F221 source commit `ec65c0c6` adds a Qt-free Application current-state
snapshot query and active-session Platform adapter for Schedule Import review.
The dialog uses it for readiness, validation, conflict labels, schedule
preservation, preview projection, and cleared-schedule counts, preserving
repository ordering without legacy-service fallback. The Application
snapshot, Platform snapshot, and `ClassMngrScheduleImportTests` passed.
`ClassMngrScheduleImportDialogTests` reported 23 passed/3 failed; its only
failures are the documented F218/F219 baseline cases:
`acceptedReviewCanTearDownSourceDialog`,
`mismatchedProfileRequiresConfirmation`, and
`reviewPreviewUsesSavedScheduleDisplaySettings`. Both new dialog tests
passed. `git diff --check` passed; no full suite ran.

F222 source commit `6920e019` migrates resolution choice construction to the
F221 typed state snapshot, removing the choice builder's service reads while
keeping widget construction in the feature UI. Independent focused app
snapshot, Platform snapshot, and `ClassMngrScheduleImportTests` passed. The
dialog target reported 24 passed/3 failed; the only failures were the
documented baseline cases `acceptedReviewCanTearDownSourceDialog`,
`mismatchedProfileRequiresConfirmation`, and
`reviewPreviewUsesSavedScheduleDisplaySettings`. `git diff --check` passed;
no full suite ran. Independent review confirmed choice ordering, labels,
room matching, suggested/exact/supplemental targets, actions, and defaults.

F223 source commit `4b46adc7` replaces review-time preview matching with the
Qt-free Application projection over the F221 typed snapshot and adds mapped
class room number to that snapshot. Independent focused verification passed
the matching-projection, Platform snapshot-port, and Schedule Import targets.
The dialog target reported 27 passed and only the three documented baseline
failures: `acceptedReviewCanTearDownSourceDialog`,
`mismatchedProfileRequiresConfirmation`, and
`reviewPreviewUsesSavedScheduleDisplaySettings`. The duplicate-target warning
test asserts both initial targets are 44 and passes. `git diff --check` passed;
no full suite ran.

F224 source commit `3c45c74b` removes the ScheduleService availability probe
from review preparation and relies on the typed snapshot outcome. Independent
focused verification passed the Application matching-projection, Platform
snapshot-port, and Schedule Import targets. The dialog target reported 28
passed and only the three documented baseline failures:
`acceptedReviewCanTearDownSourceDialog`,
`mismatchedProfileRequiresConfirmation`, and
`reviewPreviewUsesSavedScheduleDisplaySettings`. A new closed-session test
verifies the typed warning, no controls, and zero legacy preview calls. The
apply-time service write remains unchanged. `git diff --check` passed; no full
suite ran.

F225 source commit `7d842339` adds a Qt-free Schedule Import apply request,
summary, use case, and typed write port, and routes confirmed dialog applies
through that boundary. The Platform adapter maps the typed request to the
legacy plan and calls `ScheduleService::importSchedule()`, preserving the
existing service/repository/DataService dispatch. The Application use case
validates review decisions and plan eligibility before dispatch and rejects
missing Reuse/UpdateRoom targets or forbidden Create/Skip targets without a
port call. Existing-teacher availability and fresh apply-time validation stay
repository-owned. Independent ApplyUseCase and ApplyPort tests passed, along
with the existing decision, plan-validation, and repository targets. Dialog
reported 29 passed and only its three recorded baseline failures. The
independent target-pairing correction check passed ApplyUseCase 1/1; `git diff
--check` passed. No full suite ran.

F226 source commit `6c6210b0` adds a Qt-free review-readiness use case that
returns typed decision issues, state-evaluation status, and an optional state
error. The dialog calls the use case once and no longer directly calls either
validator. Typed request construction, snapshot reads, duplicate-target
conflicts, and user-visible message priority remain unchanged. Independent
readiness, review-decision, state-validation, and Schedule Import repository
tests passed 4/4. Dialog reported 29 passed and only the three recorded
baseline failures; `git diff --check` passed. No full suite ran.

F227 source commit `cb61f2ab` moves proposed Schedule Import action counts into
a Qt-free Application projection consuming the already-built
`ScheduleImportReviewDecisionRequest`, ignored-diagnostic count, and
UI-computed schedules-cleared count. It preserves teacher Create/UpdateRoom/
Skip and class CreateNew/UpdateExisting/Skip counts, ignores Reuse/Unselected/
Invalid, and leaves localized wording in the dialog. `importPlan()` and the
actual applied-result summary remain on the apply path. Independent projection
and Schedule Import repository CTests passed 2/2. Direct offscreen Dialog
reported 30 passed and only the three documented baseline failures:
`acceptedReviewCanTearDownSourceDialog`, `mismatchedProfileRequiresConfirmation`,
and `reviewPreviewUsesSavedScheduleDisplaySettings`. `git diff --check` passed;
no full suite ran.

F228 source commit `d90f475f` adds the Qt-free
`projectScheduleImportSchedulesCleared()` calculation over the typed state
snapshot and review decisions. It preserves full-parse numeric ID matching,
counts classes with selected schedule hours that have no selected target, and
returns zero in intensive preserve mode. The dialog invokes it only with an
available snapshot, so refresh failure retains zero. The new Application CTest
passed 1/1. The Dialog target reported 30 passed and only the three documented
baselines: `acceptedReviewCanTearDownSourceDialog`,
`mismatchedProfileRequiresConfirmation`, and
`reviewPreviewUsesSavedScheduleDisplaySettings`. The new nonzero summary
parity assertion and the no-snapshot zero-count assertion both passed.
Independent source ownership validation found one owner for all 1,170
handwritten files; `git diff --check` passed. No full suite ran.

F229 source commit `e8a2a5b5` reuses the Qt-free
`projectScheduleImportStateSchedules()` projection for review-preview
membership and intensive-preservation rows. The dialog keeps class-control
order, snapshot times for targeted Skip rows, UI enrichment, localized
conflicts, snapshot-failure fallback, and snapshot cadence. The Application
state-validation and Schedule Import repository CTests passed; the Dialog
target reported 32 passed with only the three named baselines:
`acceptedReviewCanTearDownSourceDialog`, `mismatchedProfileRequiresConfirmation`,
and `reviewPreviewUsesSavedScheduleDisplaySettings`. Both new F229 preview
parity slots passed. Independent source ownership validation found one owner
for 1,170 handwritten files and `git diff --check` passed. No full suite ran.

F230 source commit `547ccb5b` removes the intermediate legacy plan at the
UI/Application boundary: the dialog builds and passes the typed
`ScheduleImportApplyRequest` directly. The Platform adapter keeps only the
typed-to-legacy conversion at the service persistence boundary. Candidate and
resolution mappings, typed IDs, confirmation-before-write, and detailed
policy-error text have explicit parity coverage. Application Apply use case,
Platform apply port, and Schedule Import repository CTests passed. The Dialog
target reported 34 passed and only the three documented baselines:
`acceptedReviewCanTearDownSourceDialog`, `mismatchedProfileRequiresConfirmation`,
and `reviewPreviewUsesSavedScheduleDisplaySettings`. All three new F230 dialog
slots passed individually. `git diff --check` passed; no full suite ran.

F231 source commit `6ebf6d33` adds the Qt-free Application projection from
`ScheduleImportApplyRequest` to `ScheduleImportReviewDecisionRequest`, shared
by ApplyUseCase and dialog readiness/summary. The five Application targets
passed 1/1 each. The Dialog target reported 34 passed and only the three
documented baseline failures: `acceptedReviewCanTearDownSourceDialog`,
`mismatchedProfileRequiresConfirmation`, and
`reviewPreviewUsesSavedScheduleDisplaySettings`. The modified summary test
also confirmed that skipping a teacher auto-skips its class and updates the
summary; confirmation and snapshot checks passed. Source ownership validation
found one owner for 1,172 files; `git diff --check` passed. No full suite ran.

F232 source commit `075b4335` routes the typed Platform apply port directly to
the active session repository, bypassing `ScheduleService` and `DataService`
fallback. `ScheduleImportRepository::applyTyped()` adapts to the existing
plan-backed transaction core; v1 service/repository APIs remain unchanged.
ApplyUseCase, Platform ApplyPort, and Schedule Import repository CTests passed
3/3. The focused dialog confirmation slot passed. Typed success/persisted
summary, missing/closed session, legacy service route, stale/overlap rejection
before writes, rollback after a forced write failure, and intensive
mode/slot-state mapping passed. Source ownership found one owner for 1,172
files; `git diff --check` passed. No full suite ran.

F233 source commit `2cb853e9` is accepted. The typed
`ScheduleImportApplyRequest` is the shared repository-core input; the legacy
`ScheduleImportPlan` API remains a validated v1 edge adapter. This avoids the
typed-to-plan round trip and reuses one transaction core. The Application
ApplyUseCase, Platform ApplyPort, and repository CTests passed 3/3. New direct
typed rejection tests cover out-of-range candidate indexes and teacher/class
action-target mismatches, checking persisted snapshots after every failure;
the malformed slot passed 3/0 and the repository CTest passed 1/1. Focused
dialog Apply and policy-message checks passed. The full Dialog aggregate had
34 passes and only the established three baseline failures. Source ownership
found one owner for 1,173 handwritten files; `git diff --check` passed. No full
suite ran.

F234 source commit `d6d4bdc6` is accepted. The new Qt-free
`schedule_import_apply_validation.h` is used by both the UseCase and direct
repository typed entrypoint. It checks plan eligibility first, then whether
the intensive mode is valid, then teacher target shape. Invalid mode enum
values on normal schedules are rejected at both boundaries; diagnostic
failures keep their precedence. Localized error formatting stays at the UI
and persistence edges. The v1 `ScheduleImportPlanValidator::validate` path is
unchanged.

Independent VsDevCmd x64 configure/build validated one owner for 1,174
handwritten sources. The Application ApplyUseCase, Platform ApplyPort, and
Schedule Import repository CTests passed 3/3; `git diff --check` passed. No
full suite ran.

F236 source commit `5877bba0` preserves typed policy, teacher-target, and
fresh-state validation issues across Repository, Platform, and dialog. State
codes/context include overlap start/end times. Independent x64 Debug build
completed 330 actions and source ownership found one owner for 1,174
handwritten files. Application and Platform CTests passed 2/2; 11 focused
repository functions and 4 dialog functions passed, including direct dialog
visibility after failure. `git diff --check` passed. No full suite ran.

F237 source commit `8ef76074` adds Qt-free Speaking Evaluation content
normalization and validation shared by the save use case and page feedback.
The independent x64 Debug build completed 323 steps and source ownership found
one owner for 1,177 handwritten sources. Application, Platform SavePort, and
page-save tests passed 9/9, 10/10, and 14/14. A legacy differential check
covers both questionable Korean-name flag settings; declining confirmation
leaves stored data unchanged. `git diff --check` passed; no full suite ran.

F238 source commit `7b832bcc` moves initial-setup profile replacement into a
Qt-free Application lifecycle contract with a Platform file/workspace adapter.
Independent x64 Debug verification validated one owner for 1,181 handwritten
sources. Three focused CTest entries passed; the Application runner passed all
11 scenarios, Platform tests passed 7/7, and FileController tests passed 37/37.
Coverage includes finish with and without an original profile, failed create,
cancel restoration and recovery failures. `git diff --check` passed; no full
suite ran.

F239 source commit `d3e9cded` moves roster row reordering into an app-less
contract and reuses it from `RosterModel`. The independent x64 Debug build
validated one owner for 1,183 handwritten sources. The Application contract,
RosterModel, and roster editor widget CTests passed 3/3. Coverage includes both
move directions, invalid/equal indexes, blank and Unicode whitespace-only
rows, complete cell/metadata preservation, selection/current-column behavior,
and autosave. `git diff --check` passed; no full suite ran.

F240 source commit `4be18aa5` extracts roster row removal and compaction into a
Qt-free operation over `RosterSnapshot`; `RosterModel` retains its localized
messages, validation refresh, notifications, and dirty behavior. Independent
fresh x64 Debug verification validated one owner for 1,185 handwritten files;
the app-less removal, RosterModel, and roster editor widget save CTests passed
3/3. Coverage includes complete-row and column/width preservation, invalid and
empty/Unicode-whitespace-only rows, final-slot clearing, and widget confirmation,
selection, autosave, and persisted rows. `git diff --check` and new-file
whitespace checks passed; no full suite ran.

F241 source commit `746ef0bb` extracts custom-column name admission into a
Qt-free Application policy. It preserves `QString::simplified()` whitespace,
the Autumn-to-Fall alias, Qt's case-insensitive duplicate/required checks, and
existing messages. `RosterModel` keeps insertion, notifications, row extension,
validation refresh, and dirty state. A shared Qt adapter copies UTF-16 code
units exactly; leading U+FEFF content survives the F239/F240 row policies.
Independent fresh x64 Debug verification built four focused targets; CTest
passed 4/4. Ownership found one owner for 1,188 handwritten files, and
`git diff --check` plus new-file whitespace checks passed. No full suite ran.

F242 source commit `5525cade` extracts custom-column removal eligibility into
a Qt-free Application policy. It preserves invalid-index and required-column
rejection, the Autumn-to-Fall alias, Qt comparison, and existing messages.
`RosterModel` retains mutation, notifications, validation refresh, dirty state,
width/layout work, destructive confirmation, and autosave. Fresh x64
Debug/Ninja/MSVC 19.51/Qt 6.12 verification validated one owner for 1,190
handwritten sources; five focused CTests passed. Diff and new-file whitespace
checks passed. No full suite ran.

F243 source commit `68260142` extracts Qt-free custom-column append over roster
columns and rows, reusing F241 admission. It preserves existing cells and width
metadata while the model and widget retain their current UI effects. Independent
fresh x64 Debug/Ninja/MSVC 19.51/Qt 6.12 verification validated one owner for
1,192 handwritten sources; five focused CTests passed. `git diff --check` and
both new-file whitespace checks passed. No full suite ran.

F244 source commit `86fe782f` extracts destination-side roster transfer
preparation into Qt-free Application. It preserves matching and normalization,
empty/full/duplicate rejection order, first-empty-slot selection, and the legacy
pair-key behavior. The model retains mutation and UI effects; the widget retains
class lookup, source removal, width handling, and atomic save. Independent fresh
x64 Debug/Ninja/MSVC 19.51/Qt 6.12 verification validated one owner for 1,194
handwritten sources; six focused CTests passed. `git diff --check` and both
new-file whitespace checks passed. No full suite ran.

F245 source commit `99c95146` moves first-unused Korean-name suffix suggestion
into a Qt-free Application policy shared by RosterModel and SpeakingEvalModel.
The models project exact legacy `StudentNameUtils::baseKoreanName()` and
`koreanNameSuffix()` outputs; Application compares trimmed English names
case-sensitively, groups equal bases, marks used A-Z suffixes, and chooses the
first free letter. Duplicate-pair grouping and the suffix choice/apply flow
remain at their current owners. The lossless UTF-16 adapter moved to neutral
`src/ui/shared/qt_text_adapter.h`, avoiding a Speaking Evaluation dependency on
Roster UI.

Independent fresh verification used `build/f245_independent_x64_debug` with
Windows x64 Debug, Ninja, MSVC 19.51.36257, and Qt 6.12.0. Configure validated
one owner for 1,196 handwritten files; the suffix policy, RosterModel,
SpeakingEval page-save, and Speaking Evaluation save-use-case targets built,
and all four focused CTests passed. Differential coverage includes U+3000 and
unpaired-surrogate suffix boundaries, malformed names, and choosing/applying
the page action. `git diff --check` and new-file whitespace checks passed. No
full suite ran.

F246 source commit `b1a86db2` extracts same-grade roster transfer-target
eligibility into Qt-free Application. The policy rejects invalid/current
class IDs, requires a nonempty source grade, and compares Qt-compatible trimmed
grades case-sensitively. The widget retains all service reads/failures, labels,
ordering, fullness, menus, and the transfer/save sequence. Independent fresh
x64 Debug/Ninja/MSVC 19.51/Qt 6.12 verification validated one owner for 1,198
handwritten sources; the policy, RosterEditorWidgetSave, and
TestingClassesPage CTests passed 3/3. `git diff --check` and new-file
whitespace checks passed. No full suite ran. Coverage limitation: existing UI
tests did not reach nonempty-grade target enumeration or assert class-info
lookup counts; the app-less tests directly cover the policy's ID and grade
decisions.

F247 source commit `7021e657` extracts Speaking Evaluation roster-name import
planning into a Qt-free Application policy. It preserves Qt-compatible
trimming, complete-pair filtering, legacy U+001F keys and delimiter collisions,
existing/imported duplicate filtering, source order, and blank-row assignment
order. The page retains first case-insensitive column lookup, per-cell
editability and unchanged-value checks, `applyChanges`, and messages.
Independent fresh x64 Debug/Ninja/MSVC 19.51/Qt 6.12 verification validated
one owner for 1,200 handwritten sources; the planner and SpeakingEvalPageSave
CTest entries passed 2/2. Page regression covers first header selection,
applied values, dirty state, and success/already-up-to-date notices.
`git diff --check` passed; no full suite ran. The planner uses the shared
Qt-compatible whitespace helper but was not exhaustively compared across all
Unicode whitespace; current model flags make both name cells editable, so a
partial-editability page scenario is not available.

F248 is selected to extract interactive duplicate-peer row lookup from
`StudentNameUtils::duplicateNameRows` into Qt-free Application shared by
RosterModel and SpeakingEvalModel. Reuse F247's trimmed UTF-16 U+001F key where
clean, preserving delimiter collisions, incomplete-pair behavior, selected-row
exclusion, and candidate order. Keep column selection and duplicate prompts,
actions, and resolution in the models/page. Add app-less policy cases, model
wrapper checks, and a focused Speaking Evaluation duplicate-resolution
regression. Phase 2 remains In Progress/Open, with Gates 1 and 2 Partial.

## Earlier continuation - 2026-10-07 (F382 accepted; previous stop point)

Phase 2 remains In Progress/Open under deployment `phase2_resume_20260929` on
the Heavy route. The user requested stopping after F382 is committed; do not
start F383 without a new instruction. Batch 12 is complete. F367-F371 are
reported by the user as completed on another device, but remain unsynced and
unaudited here; local Batch 11 evidence ends at F366. No remote commit hashes
or acceptance results are inferred. Gates 1 and 2 remain Partial.

Accepted source commits in this continuation:

- F378 `773efe39`: Schedule Testing preference suppression integration, test-only.
- F379 `1f82706c`: Calendar repeat-series page mutation projection, test-only.
- F380 `a1855996`: Sub Prep information-sheet output, test-only. Its focused
  page test verifies the generated information PDF. The roster writer stub
  reports success without writing a roster PDF, so roster rendering remains
  covered lower down.
- F381 `e4df4a40`: Classes landing route availability guard, test-only.
- F382 `8eadd8bb`: Calendar month-grid visible projection, test-only.

For F381, both focused route slots passed in implementation and independent
runs. Empty open workspaces reach Classes without selecting an editor; an
unavailable database returns before prompting to leave dirty Teacher Info.

For F382, `ClassMngrCalendarPageEventMutationParityTests` built successfully.
The `monthGridCellsMatchCalendarEventModelDateProjection` slot passed in both
implementation and independent runs (3 passed including init/cleanup). The test
compares instantiated QML cell event IDs, titles, types, and ordering with
`CalendarEventModel::eventsForDate` for November 10-12, verifies a multi-day
Workshop on all three dates, and verifies that only the November 11 Holiday
cell has `redDay` set. No separate legacy month grid was found, so this
establishes the current QML/model projection contract rather than a historical
view comparison. `git diff --check` passed; no full suite ran.

F383-F386 remain provisional discovery candidates and are not selected. The
[Phase 2 plan](../plans/qt-rewrite-heavy-route-plan/03-Phase-2-Domain-Model-and-Application-Contracts.md)
and [progress log](../plans/qt-rewrite-heavy-route-plan/03-Phase-2-Progress-Log.md)
contain the batch discovery and detailed preceding-slice evidence.


## Pause checkpoint - 2026-10-08 (F386 accepted; F387 in progress)

Deployment `phase2_resume_20261008_f386` is paused at the user's request. Resume from the uncommitted F387 work; do not treat it as accepted. F386 is committed at `b3f9105e7c9160b2d862683d324f9dfd3cffc91d` (`Phase2 - Add Staff Directory closed-session navigation parity (F386)`). The branch was `Qt-Rewrite`, ahead of origin by five commits after F386. The user asked for a commit after each accepted slice; F387 was not accepted or committed when paused.

F386 adds `tests/staff_directory_closed_session_navigation_parity_tests.cpp` and its CMake registration. Both `native_english_teachers` and `gs_team` were dispatched with a closed session and dirty TeacherInfo notes. The test verified that no prompt or warning appeared, the dirty page and notes remained unchanged, and the destination was neither created nor shown. The focused CTest passed 1/1 on current source. The direct QtTest transcript also matched byte-for-byte against the immediate pre-slice source overlay at `90e18680ebd3496cc5991dbfb9e823404e1df44a`; SHA-256 `c99738b62b11916539fd74dd8b523bb053960ac94534e0fcfd11924249d8e349`. `git diff --check` passed. No full suite ran.

F387 is selected for Calendar Preferences event-reset UI parity. Its baseline is F386 commit `b3f9105e7c9160b2d862683d324f9dfd3cffc91d`. At pause, only `cmake/tests/pages_and_output.cmake` and `tests/calendar_preferences_restore_defaults_tests.cpp` were modified; nothing was staged. No production sources changed. The test covers unavailable session, Cancel, apply-time failure, and successful deletion plus visible Calendar refresh. The focused target `ClassMngrCalendarPreferencesRestoreDefaultsTests` compiled and linked in the standard `build/windows-x64-debug` folder using MSVC x64 and Qt 6.12. Its runtime verification is incomplete: the direct-test stage log ends after `unavailable reopened`, the temporary CTest log contains only a start line, and the ordinary LastTest.log is still the F386 result. No F387 transcript, baseline comparison, independent verification, or acceptance exists. A read-only process snapshot found no active CTest/CMake/MSBuild/ClassMngr test process.

Resume by diagnosing why the F387 direct test stops after the unavailable-session case, then complete all four cases and produce a stable transcript. Verify current source and a test-only/CMake overlay on the pinned F386 source, then request an independent Tester run. Only commit after the main accepts the completed verification. Keep Phase 2 Gates 1 and 2 Partial and the overall exit gate Open.


## Resume checkpoint - 2026-10-09 (F416 committed; F417 selected)

The user resumed Phase 2 after the F416 commit and requested continuing with a
commit after each slice, then starting the next. Current deployment is
`phase2_f417_resume_20261009` on the Heavy route. F416 is `a4082f80`; Batch 19
is active with F417 selected/current and F418-F421 queued. Gates 1 and 2 remain
Partial and the Phase 2 exit gate remains Open.

F417 adds both rendered Staff Directory leaves through MainWindow's actual
Sidebar-to-NavigationController connection. The existing four open-session
cancel/discard cases remain intact. Executor and independent builds succeeded
in the standard Windows x64 Debug folder; each exact filtered CTest passed 1/1.
The two workers' first build attempts hit MSBuild FileTracker access denied at
`ZERO_CHECK`; the target later built successfully with elevated access. No
production change was needed, `git diff --check` passed, and no full suite ran.
The F417 acceptance matrix and source evidence are in the Phase 2 progress log.
F417 is committed as `d04d9bb0`. F418 Schedule Import through MainWindow apply
and Sidebar refresh is selected/current; F419-F421 remain queued. Continue with
the next acceptance matrix and implementation after F417's commit.
Preserve the pre-existing modification and untracked `%SystemDrive%/` entry;
neither is part of the slice.

## Continuation checkpoint - 2026-10-09 (F418 committed; F419 selected)

Phase 2 continues under deployment `phase2_f417_resume_20261009` on the Heavy
route. F417 is committed as `d04d9bb0`, and F418 Schedule Import through
MainWindow apply and Sidebar refresh is committed as `ea755736`. F418's
Executor and independent focused CTest runs passed 1/1 each; direct QtTest
passed 7/7 including init/cleanup. The test verifies the real Schedule Import
button and dialogs, persisted teacher/class/time data, matching Sidebar entry,
refreshed visible Schedule, and unchanged session/path. No production change
was needed. The F418 acceptance evidence is in the Phase 2 progress log.

F419 MainWindow Print/Save Current Page As action capability and enabled state
is committed as `e2ad222b`. Its acceptance matrix and evidence are recorded in
the Phase 2 progress log. F420 Class/Schedule save signal to Sidebar action-
state refresh is selected/current; F421 remains queued. Gates 1 and 2 remain
Partial and the Phase 2 exit gate remains Open.
Preserve this modified session note and the untracked `%SystemDrive%/` entry;
neither is part of the slice commit.

## F420 transition note - 2026-10-09

Batch 19 reaches F420, its second-to-last slice. Start Batch 20 discovery now,
before F420 implementation, following the heavy-route plan. Keep this session
note and `%SystemDrive%/` out of slice commits.


## F420 acceptance setup - 2026-10-09

F420 acceptance is recorded in the Phase 2 progress log before implementation.
It covers actual Classes Details and workspace Schedule Editor saves, each
proving initially disabled deleteClass/exportClasses actions become enabled
through the production MainWindow signal connection. Tests must not invoke the
controller handler, emit the signal, or substitute the standalone Schedule
page. The existing MainWindow schedule/classes handoff target is the focused
verification target; no full suite.

Two independent Batch 20 reviews are reconciled in the Phase 2 log. F421
Useful Links URL handoff remains queued. Provisional options after F421: F422
Testing Classes to Schedule refresh, F423 My Schedule display-mode handoff,
F424 Sidebar Add Class context-menu handler, F425 Upcoming Birthdays QAction,
F426 Class Transfer import QAction, and later MainWindow Schedule Save As/PDF
output and canceled database Save As behavior. No implementation has started
on F420 yet. Preserve this modified session note and %SystemDrive%/ outside
slice commits.


F421 read-only context is complete. All seven Useful Links are HTTPS URL leaves
handled in Sidebar directly by QDesktopServices::openUrl; they bypass
itemSelected/NavigationController. Qt QDesktopServices::setUrlHandler for the
https scheme can intercept the real call and unsetUrlHandler restores default
handling. The global handler is single-owner and cannot expose a previously
registered handler for restoration, so use scoped cleanup and ensure no
conflicting test registration. No existing src/tests handler registration was
found. A focused MainWindow case can click all seven rendered leaves and assert
captured URLs, no navigation, unchanged page, cleared selected items, and
current path keys. This is read-only prep only; define/record F421 acceptance
after F420 commit.


## F420 first independent run - fixture repair pending

The F420 focused target built, but independent CTest failed both new cases
before either save route. The shared teacher seed used the 24-character English
name F420 Integration Teacher, while validation limits the field to 20 chars.
The Tester confirmed both failures occur during setup; save paths and persistence
assertions were therefore not exercised. Direct QtTest reported 7 passed, 2
failed, 0 skipped; exact CTest selected 1 and failed. Qt font-directory and
offscreen propagateSizeHints notices were observed; no process remained. The
Executor is fixing the test fixture and preserving the underlying seed error;
F420 remains unaccepted, with the same Tester to recheck after repair.


## F420 accepted, ready to commit - 2026-10-09

The test-only repair changed the fixture teacher to valid Fixture Teacher and
retained the underlying seed error. The executor focused target build passed;
filtered CTest passed 1/1 and direct QtTest passed 9/9. The independent Tester
rebuilt and independently passed the same filtered CTest 1/1 and QtTest 9/9.
Both the Classes Details and workspace Schedule Editor paths reached their real
save and verified action-state transition, persistence, open-session continuity,
and empty prompt queues. First-run failure was fixture validation only. No
production code changed. Runtime had missing Qt system font-directory and
offscreen propagateSizeHints notices; repository fonts loaded and no process
remained. F420 is accepted. F421 Useful Links URL handoff is next after the
F420 commit. Keep this session note and the unrelated untracked %SystemDrive%/
entry out of slice commits.


## F420 committed; F421 selected - 2026-10-09

F420 is committed as 4c10f0d107c972ddd4e3a62869ca8d81088c6de4 with exactly the six approved slice paths. Pre/post diff-checks were clean; branch Qt-Rewrite is ahead 5. The pre-existing modified agent_docs/latest_session_work.md and unrelated untracked %SystemDrive%/ entry remain preserved and were excluded.

F421 Useful Links URL handoff is selected/current. Read-only context found seven HTTPS leaves and a Qt-supported setUrlHandler hook that intercepts QDesktopServices::openUrl. Acceptance is recorded in the Phase 2 progress log: click each rendered leaf, capture exact destinations, verify no navigation/selection, keep the current page unchanged, and unset the global handler before destroying its receiver. Implementation has not started.


## F421 accepted, ready to commit - 2026-10-09

F421's real MainWindow click path now captures all seven Useful Links HTTPS destinations through a scoped QDesktopServices handler. After two test-only corrections (bare handler slot name; exact registered CTest name), the executor and independent Tester both built and passed the focused CTest 1/1. The independent direct QtTest passed 4/4. URL capture, no navigation, unchanged page/widget, cleared selection, and selectedKeys assertions passed; the handler was unset before destruction. Qt's missing system font-directory notice remained; repo fonts loaded and no process remained. F421 is accepted and ready to commit.

F422 read-only context mapped Testing Classes edits marking both standalone and workspace Schedule pages stale, then normal activation refreshes each model. Avoid the Testing Classes Back path because it independently marks the selected Schedule page stale and could hide a missing save-signal connection. F422 is selected/current after F421's commit.


## F421 committed; F422 selected - 2026-10-09

F421 is committed as 27c064e3fd7de3b4cd8e65fd839917675b680e76 with exactly the six approved slice files. Pre/post diff-checks were clean; branch Qt-Rewrite is ahead 6. The modified session note and unrelated untracked %SystemDrive%/ entry remain preserved and uncommitted.

F422 acceptance is in the Phase 2 progress log. It covers a real Testing Classes save marking both pre-instantiated SchedulePage views stale, then uses normal PageManager/workspace tab activation to confirm each Testing-mode model refreshes to the saved name. The Back handler is excluded because it independently marks a Schedule page stale. F422 implementation has not started.

## F429 committed; F430 context discovery - 2026-10-09

F429 is committed as 19f6024d113dda41e7e7a2b41acf27961160462b with exactly the six approved slice paths. Pre/post diff checks were clean; branch Qt-Rewrite is ahead 14. The modified session handoff and unrelated untracked %SystemDrive%/ remain excluded from slice commits.

F430 Schedule Print QAction is the next Batch 21 candidate. Read-only context discovery is checking the real print dialog/service path and how to cover it without opening an uncontrolled native printer dialog. No F430 acceptance matrix or implementation has started.

Batch 21 has ten provisional candidates after F428. F429 was the first and is committed; F430 is next. See the Phase 2 progress log for the bounded review and candidate evidence.




## Resume checkpoint - F429 committed; F430 matrix recorded - 2026-10-09

F429 is committed as 19f6024d113dda41e7e7a2b41acf27961160462b with exactly the six approved slice paths; branch Qt-Rewrite is ahead 14. Pre/post diff checks passed. Preserve this modified handoff and the unrelated untracked %SystemDrive%/ entry outside slice commits.

F430 Schedule Print QAction is selected/current in active Batch 21. Its acceptance matrix was recorded before implementation in the Phase 2 progress log. Reuse the MainWindow Schedule fixture, trigger the real Print QAction, assert the Print-mode SchedulePrintDialog and schedulePrintButton, and reject before printer service/native UI. Verify stable page/widget/session/path/Sidebar, enabled action, and no file picker or prompt. Build MainWindowSaveAsExportParityTests, run the exact registered CTest, direct target QtTest, and selected case; no full suite. Implementation has not started.

F429-F430 context discovery confirmed the MainWindow action connection, workspace Schedule forwarding, and that accepting the Schedule dialog continues into printer-dependent code. This slice establishes action-to-options-dialog entry/cancel only, not a successful print job. Batch 21 remains active with F431-F438 provisional; do not start Batch 22 until F437 becomes current as the second-last candidate.



## F430 accepted; ready to commit - 2026-10-09

F430 adds only printCurrentPageActionCancellationPreservesWorkspaceState() in tests/mainwindow_save_as_export_parity_tests.cpp. The real Print QAction opened the Print-mode SchedulePrintDialog; the timer found schedulePrintButton and rejected the dialog during its nested modal event loop before printer service/native UI. The test confirms the page/widget, open database session/path, Sidebar selection, enabled action, and fake picker/prompt queues remain unchanged.

Executor and independent Tester each built MainWindowSaveAsExportParityTests; the exact Debug CTest passed 1/1, direct target QtTest passed 7/7, and the selected case passed 3/3 including setup/cleanup. The Tester rebuilt the edited source; its target object timestamp is newer. The Executor first hit ZERO_CHECK MSBuild FileTracker UnauthorizedAccess, then the target build passed with /p:TrackFileAccess=false. The independent standard build passed without that retry. Qt reported its system-font directory missing and then loaded repository fonts; the Executor saw translation notices about unfinished/untranslated strings and no C++ compiler warnings. No focused process remains; no full suite ran. No production code changed. This case does not claim a successful physical print job.

F430 is accepted and ready to commit. F431 Import Teachers QAction through MainWindow is next after the F430 commit. Preserve this modified handoff and the unrelated untracked %SystemDrive%/ entry outside the slice commit.



## F430 committed; F431 context discovery - 2026-10-09


F430 is committed as aa7fca3761143a1ee0dce403995063799343b699 (Phase2 - Cover Schedule Print QAction dialog cancellation (F430)); branch Qt-Rewrite is ahead 15. The six-path commit passed exact pre/post status and diff checks. The modified session handoff and unrelated untracked %SystemDrive%/ remain excluded.


F431 Import Teachers QAction through MainWindow, including the page-leave gate, is selected/current in Batch 21. Read-only context discovery is underway. No F431 acceptance matrix or implementation has started. After Explorer returns, record the matrix before implementation. F432-F438 remain provisional.



## F431 matrix recorded - implementation not started - 2026-10-09


F431 Import Teachers QAction through MainWindow, including the page-leave gate, is selected/current in active Batch 21. Its acceptance matrix is recorded in the Phase 2 progress log before implementation. Extend tests/mainwindow_manage_campuses_parity_tests.cpp in the existing MainWindowManageCampusesParityTests target; no CMake change.


Cover two independent cases from a dirty My Workspace Details draft. Cancel must consume exactly one UnsavedChangesChoice::Cancel prompt, leave the dirty draft/page/session/path/Sidebar intact, and never open TeacherImportDialog or a picker. Discard must consume one Discard choice, reach the real TeacherImportDialog via the QAction, then reject with a bounded timer before Browse/file selection/apply; verify saved draft restored/clean and page/widget/tab/session/path/Sidebar stable. Assert no extra picker/prompt/import effects. Build the focused target, run exact CTest ClassMngrMainWindowManageCampusesParityTests, direct target QtTest and each new case; no full suite. The existing Teacher Import UI apply suite covers apply separately.


Explorer evidence: ActionRegistry action at action_registry.cpp:715, menu at menu_builder.cpp:1324, MainWindow SidebarController connection at mainwindow.cpp:480, action handler connection at sidebar_controller.cpp:72; import handler calls page leave gate before dialog construction at sidebar_controller_teacher_import.cpp:18; gate at pagemanager.cpp:485. Existing fixture is tests/mainwindow_manage_campuses_parity_tests.cpp; standalone teacher import dialog timer helper is tests/teacher_import_ui_apply_parity_tests.cpp. F432-F438 remain provisional. Preserve this handoff and %SystemDrive%/ outside slice commits.



## F431 accepted; ready to commit - 2026-10-09


F431 adds two cases in tests/mainwindow_manage_campuses_parity_tests.cpp only. Both trigger the real MainWindow Import Teachers QAction from a dirty My Workspace Details draft. Cancel consumed one gate choice, preserved the draft and workspace state, and blocked the import dialog. Discard consumed one gate choice, restored the saved draft and clean state, then reached the real TeacherImportDialog, which the timer rejected before Browse or apply. Both cases verify session/path, page/widget/tab/identifier, Sidebar, teacher-table counts, and no picker or extra prompt.


Executor and independent Tester each built MainWindowManageCampusesParityTests and passed exact Debug CTest 1/1, direct target QtTest 6/6, and each selected case 3/3 including setup/cleanup. Tester rebuilt the edited source and target object is newer. Executor first tried a short target name that did not exist; correct target build then hit FileTracker access denied; retry with /p:TrackFileAccess=false passed. Independent standard build passed without retry. The 10 ms poll rejected the dialog and a 5-second fallback can reject an active modal QDialog; no hang occurred. Qt reported missing system font directory (repo fonts loaded) and offscreen propagateSizeHints; no C++ warnings. No focused process remains; no full suite ran. Successful import/Browse/apply are outside this slice.


F431 is accepted and ready to commit. F432 Export Classes QAction through dialog and JSON picker is next after the commit. Preserve this modified handoff and unrelated %SystemDrive%/ outside slice commits.



## F431 committed; F432 context discovery - 2026-10-09


F431 is committed as 2ac08388cf8b28258cefd03fa42de25f43c45891 (Phase2 - Cover Import Teachers QAction page-leave gate (F431)); branch Qt-Rewrite is ahead 16. The six-path commit passed pre/post status and diff checks. The modified session handoff and unrelated untracked %SystemDrive%/ remain excluded.


F432 Export Classes QAction through its selection dialog and JSON picker is selected/current in Batch 21. Read-only context discovery is underway; no F432 acceptance matrix or implementation has started. F433-F438 remain provisional.



## F432 matrix recorded - implementation not started - 2026-10-09


F432 Export Classes QAction through the selection dialog and JSON picker is selected/current in active Batch 21. The acceptance matrix is in the Phase 2 progress log and was recorded before implementation. Extend tests/mainwindow_close_file_parity_tests.cpp in existing MainWindowCloseFileParityTests; no CMake change.


Seed a teacher-assigned class before MainWindow startup; startup refresh uses assignment presence to enable export. Trigger the real Export Classes QAction, select the seeded class in ClassExportDialog using its UserRole ID and real export button, then consume an explicit std::nullopt from FakeFileDialogService at the JSON picker. Assert the ClassTransfer/JSON request metadata and unchanged page/widget/session/path/Sidebar, with no prompts or other picker requests. The timer fallback closes an active modal QDialog. No JSON file is produced or claimed; query and codec serialization are covered by existing lower-level tests. Build MainWindowCloseFileParityTests, run exact CTest ClassMngrMainWindowCloseFileParityTests, direct target QtTest and the selected case; no full suite. F433-F438 remain provisional.



## F432 accepted; ready to commit - 2026-10-09


F432 adds only exportClassesActionReachesJsonPickerAndCancellationIsSilent() in tests/mainwindow_close_file_parity_tests.cpp. The test seeds a teacher-assigned class before MainWindow startup, triggers the actual enabled QAction, selects the class in ClassExportDialog through its UserRole ID and Export button, then consumes explicit nullopt from the fake JSON picker. It verifies picker request metadata and unchanged class identity/name/assignment/grade/level/classTimes/count/row count, workspace page/session/path/Sidebar, and prompt queues. The picker is canceled; no JSON is written and no successful export is claimed.


Executor and independent Tester final runs passed MainWindowCloseFileParityTests build, exact Debug CTest 1/1, direct target QtTest 7/7, and selected case 3/3 including setup/cleanup. The Tester rebuilt after the classTimes assertions were added; object is newer than source. Executor first tried an incorrect short target name, then hit FileTracker access denied on the correct target; retry with /p:TrackFileAccess=false passed. Independent standard target build passed without retry. Qt reported missing system fonts (repository fonts loaded) and offscreen propagateSizeHints; no C++ warnings. No focused process remains; no full suite ran. The first independent review identified the missing classTimes comparison; executor repaired it and final independent recheck passed. Existing query/codec tests cover serialization, outside this slice.


F432 is accepted and ready to commit. F433 New Teacher menu QAction is next after the F432 commit. Preserve this modified handoff and unrelated %SystemDrive%/ outside slice commits.



## F432 committed; F433 context discovery - 2026-10-09


F432 is committed as 4bfe3dc27c1c3adbc2ca3824d290cffec7d805c0 (Phase2 - Cover Export Classes QAction JSON picker cancellation (F432)); branch Qt-Rewrite is ahead 17. The six-path commit passed exact pre/post status and diff checks. The modified session handoff and unrelated untracked %SystemDrive%/ remain excluded.


F433 New Teacher menu QAction is selected/current in active Batch 21. Read-only context discovery is underway; no F433 acceptance matrix or implementation has started. F434-F438 remain provisional.



## F433 characterization matrix recorded - implementation not started - 2026-10-09


F433 New Teacher menu QAction is selected/current in active Batch 21. The Phase 2 progress log records the acceptance matrix before implementation. Extend tests/mainwindow_close_file_parity_tests.cpp in the existing MainWindowCloseFileParityTests target; no CMake change.


Use a clean temporary empty database, assert the real enabled newTeacher QAction, and trigger it. FakeUserPromptService should capture one Add Teacher warning with the required-name validation detail (teacher.name.required). Verify no teacher row is created, no TeacherInfoPage/navigation occurs, and page/widget/identifier/Sidebar/session/path/action state remain stable; no unsaved prompt appears. This is a characterization of the current blank-create rejection, not successful teacher creation. F285 remains deferred until the blank-draft creation contract is clarified. Build MainWindowCloseFileParityTests, run exact CTest, direct target QtTest and selected case; no full suite. F434-F438 remain provisional.



## F433 accepted; ready to commit - 2026-10-09


F433 adds newTeacherActionShowsRequiredNameWarningWithoutNavigation() in tests/mainwindow_close_file_parity_tests.cpp only. It triggers the actual enabled QAction against an empty temporary profile and captures exactly one Add Teacher warning containing teacher.name.required. No teacher is inserted or TeacherInfoPage created/selected; current page/widget/identifier/Sidebar/session/path/action remain unchanged. This records current blank-create validation behavior and does not claim success or change the deferred F285 contract.


Executor and independent Tester each built MainWindowCloseFileParityTests and passed exact Debug CTest 1/1, direct target QtTest 8/8, selected case 3/3 including setup/cleanup. The Tester rebuilt the source; target object is newer. Executor first hit FileTracker access denied; retry with /p:TrackFileAccess=false passed. Independent standard build passed without retry. Qt reported missing system fonts (repository fonts loaded) and an offscreen propagateSizeHints notice in other target dialog cases. No C++ warnings or focused processes remain; no full suite ran. No production/CMake changes.


F433 is committed as b60c8025. F434 Delete Teacher QAction confirmation through MainWindow is current. Preserve this modified handoff and unrelated %SystemDrive%/ outside slice commits.

## F433 committed; F434 context discovery - 2026-10-09

F433 committed as b60c8025c937d8080395479b86dc30b84c75f160 (Phase2 - Cover New Teacher QAction validation warning (F433)); branch is ahead by 18. F434 Delete Teacher QAction confirmation through MainWindow is accepted and ready to commit. F435-F438 remain provisional. Preserve this modified handoff and unrelated %SystemDrive%/ outside slice commits.


## F434 acceptance matrix recorded - 2026-10-09

Explorer traced the real Delete Teacher QAction through teacher selection and confirmation. Matrix: on MyWorkspace with a target and survivor seeded, trigger the QAction, select the target in the real modal chooser via a bounded timer, then have FakeUserPromptService reject the destructive confirmation. Assert exact prompt metadata, unchanged persisted teachers/sidebar/action, stable workspace/page/widget/selection/session/path, and no extra prompt. Test file: tests/mainwindow_teacher_sidebar_navigation_parity_tests.cpp. Build target and CTest: ClassMngrMainWindowTeacherSidebarNavigationParityTests. This is cancellation-path characterization; no successful deletion claim. Existing direct-controller tests cover the lower-level branches. Matrix was recorded before implementation; implementation and focused independent verification are complete. F435-F438 remain provisional; latest_session_work.md and unrelated %SystemDrive%/ stay outside slice commits.


## F434 accepted; ready to commit - 2026-10-09

The real Delete Teacher QAction and chooser reached the destructive confirmation; cancel preserved the seeded target and survivor snapshots, sidebar entries, action state, MyWorkspace page/widget/selection, database session, and path, with no extra prompt. A five-second watchdog closes an active modal if selection automation fails. Executor and independent Tester each passed the focused build, exact Debug CTest 1/1, target QtTest 6/6, selected case 3/3. Executor used Ninja Debug after VS FileTracker errors; independent VS build passed without retry. No full suite ran; no production/CMake change. F434 is committed as 3fb5241347d14c2d9dfa94b5a25a6742d6ba28df; branch is ahead by 19. F435-F438 remain provisional. Keep this modified handoff and unrelated %SystemDrive%/ outside slice commits.


## F434 committed; F435 context discovery - 2026-10-09

F434 committed as 3fb5241347d14c2d9dfa94b5a25a6742d6ba28df (Phase2 - Cover Delete Teacher QAction cancellation (F434)); branch is ahead by 19. F435 Empty-state Open/New Profile button handoff through Banner, PageManager, and MainWindow is accepted and ready to commit. F436 Invalid UTF-8 document resource references is next; F437-F438 remain provisional. Keep latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F435 acceptance matrix recorded - 2026-10-09

Two cases in tests/mainwindow_initial_setup_empty_state_navigation_tests.cpp cover the actual no-database banner Open and New Profile buttons. Each spies on BasePage and PageManager requests, the corresponding MainWindow QAction, and file-picker metadata. Open loads a seeded temporary profile through the TeacherProfile open picker. New creates a profile at a unique nonexistent temporary path through the TeacherProfile save picker. Both verify opened session/path, MyWorkspace Schedule/sidebar state, and hidden banner; New must not launch Initial Setup. Build target and exact CTest: ClassMngrMainWindowInitialSetupEmptyStateNavigationTests. Matrix was recorded before implementation; F436-F438 remain provisional. Preserve latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F435 accepted; ready to commit - 2026-10-09

Separate real no-database banner Open/New Profile cases verify the BasePage → PageManager → MainWindow QAction handoff and matching TeacherProfile pickers. Open loads a seeded temporary profile; New creates a profile at a unique nonexistent temporary path. Both verify session/path, MyWorkspace Schedule/sidebar selection, hidden banner, and no Initial Setup request, prompt, or opposite picker. Executor and independent Tester passed the exact target build, filtered CTest 1/1, target QtTest 5/5, and each new case 3/3. No full suite or production/CMake change. F435 is committed as 998565115361bdd301f1d06ecc4beb2da7a519b9; branch is ahead by 20. Preserve this handoff and unrelated %SystemDrive%/ outside slice commits.


## F435 committed; F436 context discovery - 2026-10-09

F435 committed as 998565115361bdd301f1d06ecc4beb2da7a519b9 (Phase2 - Cover Empty-state Open/New Profile button handoff (F435)); branch is ahead by 20. F436 Invalid UTF-8 document resource references is accepted and ready to commit. F437 is next after commit; F438 remains provisional. Keep latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F436 acceptance matrix recorded - 2026-10-09

Invalid UTF-8 in raw document resource references will return InvalidInput with recoverable=false before path conversion and resource-pack acquisition, for primary and optional export references. Tests use raw std::string bytes for invalid continuation/truncated/malformed sequences, assert the pack remains unmounted, and preserve NotFound for valid missing resources plus existing NUL/scheme/traversal behavior. Build target and exact CTest: ClassMngrNextPlatformDocumentContentResourcePortTests. Matrix was recorded before implementation; implementation and independent verification are complete. F437 is next after commit; F438 remains provisional. Keep latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F436 accepted; ready to commit - 2026-10-09

The resource port uses stateless QStringDecoder to reject malformed raw UTF-8 as nonrecoverable InvalidInput before path normalization and resource-pack acquisition, for primary and export references. The test checks six malformed primary forms and one malformed export, keeps the pack unmounted at return, preserves NotFound for a valid missing path and existing scheme/NUL/traversal behavior, and retains valid resource resolution. Executor and independent Tester passed the focused target build, exact CTest 1/1, target QtTest 9/9, selected case 3/3. The Ninja Debug build ran under an initialized VS x64 environment; final runs reported no compiler warnings. No full suite ran. F436 is committed as c19e247f8066b546bfb71e9177e2413123309112; branch is ahead by 21. Preserve latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F436 committed; F437 and Batch 22 discovery - 2026-10-09

F436 committed as c19e247f8066b546bfb71e9177e2413123309112 (Phase2 - Reject invalid UTF-8 document references (F436)); branch is ahead by 21. F437 Report worker event-post failure with a zero-capacity queue is accepted and ready to commit. F438 Optional typed occurrence IDs during repeat-series creation is current; read-only context discovery is underway. Batch 21 remains active through F438; Batch 22 is discovered but inactive. Keep latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F437 acceptance matrix recorded - 2026-10-09

With a zero-capacity ReportJobEventQueue and an immediately failing work callback, the terminal Failed event post returns Conflict. Assert worker lastResult contains the post error rather than the work error, queue is empty, worker completes within timeout and joins, and coordinator remains Running because no event was pumped. Test file: tests/next_platform_qt_job_worker_tests.cpp. Build target and exact CTest: ClassMngrNextPlatformQtJobWorkerTests. F438 remains provisional; Batch 22 discovery is underway. Matrix was recorded before implementation; final implementation and independent verification passed. latest_session_work.md and unrelated %SystemDrive%/ stay outside slice commits.


## Batch 22 discovery recorded - 2026-10-09

Two independent reviews and reconciliation identified eight provisional candidates, recorded in the Phase 2 progress log. Batch 21 remains active with F438 current; Batch 22 is discovered but inactive until F438 commits. A general Open success candidate is redundant with F435; only replacement of an already-open profile is distinct. Same-path open semantics remain undefined; F285 remains deferred.


## F437 accepted; ready to commit - 2026-10-09

The zero-capacity Report worker case verifies a terminal Failed-event post returns Conflict and supersedes the callback error; worker completes/joins, queue is empty, pump consumes zero, and coordinator remains Running. Executor and independent Tester verified final source: Ninja target build passed, filtered CTest 1/1, target QtTest 12/12, selected case 3/3. The ordinary VS tree hit FileTracker errors; final Ninja build had no warnings. No production/CMake change or full-suite run. F437 is committed as f355a1aa65d63bbf18ddeda3e8cfa7ff76c985d7; branch is ahead by 22. F438 is next after commit. Batch 22 has eight provisional candidates, remains inactive until Batch 21 completes. Preserve latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F437 committed; F438 context discovery - 2026-10-09

F437 committed as f355a1aa65d63bbf18ddeda3e8cfa7ff76c985d7 (Phase2 - Cover Report worker terminal event-post failure (F437)); branch is ahead by 22. F438 Optional typed occurrence IDs during repeat-series creation is current; the create-only acceptance matrix is recorded and implementation is pending. Batch 21 remains active through F438; Batch 22 stays inactive. Keep latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F438 acceptance matrix recorded - 2026-10-09

Repeat-series creation is create-only; any present occurrence CalendarEventId is an update selector and must return nonrecoverable InvalidInput before persistence. This follows the existing planner clearing generated IDs and calendar import rejecting supplied IDs. Seed an existing row, submit its ID on one occurrence in a multi-occurrence create request, and assert failure with unchanged row fields/repeat_series_id and unchanged row count. Existing ID-less series creation remains valid. Test target/CTest: ClassMngrNextPlatformApplicationServicesCalendarEventPortTests. Matrix recorded before implementation; F437 is committed, Batch 21 remains active through F438, and Batch 22 is discovered but inactive. Keep latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F438 accepted; ready to commit - 2026-10-09

Repeat-series creation now rejects every present occurrence CalendarEventId as nonrecoverable InvalidInput during request validation, before persistence. The integration case seeds a standalone row, supplies its typed ID on the later occurrence, verifies request/adapter errors, compares the full stored row including repeatSeriesId, and confirms row count is unchanged. ID-less series creation remains covered. Executor and independent Tester passed target Ninja Debug build, exact CTest 1/1, direct target QtTest 55/55, and selected case 3/3; no compiler warnings. No full-suite run. After the F438 commit, Batch 21 completes and Batch 22 begins with F439 Accept Delete Teacher confirmation. Preserve latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F438 committed; F439 context discovery - 2026-10-09

F438 committed as 0c2ceca6136a962f41130f52975bbab7315cd465 (Phase2 - Reject existing IDs in repeat-series creation (F438)); branch is ahead by 23. Its seven-path scoped commit passed staged/worktree diff checks. Batch 21 is complete. Batch 22 is active; F439 Accept Delete Teacher confirmation success is selected/current and bounded read-only discovery is underway. F440-F446 remain provisional; same-path Open is held pending replacement/idempotence contract, and F285 successful New Teacher remains deferred. Preserve latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F439 acceptance matrix recorded - 2026-10-09

Add the Delete Teacher success path to ClassMngrMainWindowTeacherSidebarNavigationParityTests, reusing F434’s real MainWindow QAction and chooser fixture. Start on MyWorkspace with no teacher selected; use two unassigned records. Drive the actual chooser through its timer and five-second modal watchdog, then script PromptChoice::Destructive. Verify the expected single Delete Teacher confirmation was consumed without warning, the target row and sidebar item are gone, the survivor remains unchanged, and page/widget/session/path remain stable. No class-assignment cleanup or deletion from a selected TeacherInfo page. Direct-controller success coverage already exists, so this slice proves QAction+chooser integration. Exact target and CTest: ClassMngrMainWindowTeacherSidebarNavigationParityTests. Matrix recorded before implementation; implementation pending. F440-F446 remain provisional. Preserve this file and unrelated %SystemDrive%/ outside slice commits.


## F439 accepted; ready to commit - 2026-10-09

The successful MainWindow Delete Teacher case triggers the real QAction, selects the target in the actual chooser, and consumes the destructive confirmation. The target is absent from repository/sidebar; the unassigned survivor’s complete snapshot and sidebar leaf remain unchanged. No teacher row is selected; MyWorkspace, current page/widget, service, open database session, and path stay stable, with no extra warning/message prompt. Executor and independent Tester passed target Ninja Debug build, exact CTest 1/1, direct QtTest 7/7, and selected case 3/3. No compiler warnings; offscreen Qt/font notices only. No production/CMake change or full-suite run. F439 is accepted and ready to commit. F440 Complete Export Classes JSON output is next after commit; Batch 22 remains active. Preserve latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F439 committed; F440 context discovery - 2026-10-09

F439 committed as a0c50d2dd37de11a4bfa91cfea044822cba7269f (Phase2 - Cover Delete Teacher QAction confirmation success (F439)); branch is ahead by 24. The six-path scoped commit passed diff checks; only the test source changed beyond documentation. Batch 22 remains active. F440 Complete Export Classes JSON output is selected/current and bounded read-only discovery is underway. F441-F446 remain provisional. Preserve latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F440 acceptance matrix recorded - 2026-10-09

Add successful Export Classes JSON output coverage to MainWindowCloseFileParityTests, complementing F432 cancellation. Use the real QAction and ClassExportDialog observer with 10 ms polling/five-second watchdog; seed an assigned teacher plus target and unselected classes, select only the target, and script a temporary .json save path. Verify file creation and parsed envelope (format ClassMngr Classes, version 1, valid UTC exported_at_utc), exactly the selected class with class_grade/class_level and a teacher_ref linked to its exported profile, and no unselected class. Do not assert a fixed timestamp or confuse generated package keys with DB IDs. Expect one Export Classes info prompt mentioning count/path and no warning; page/session/path and persisted classes remain unchanged. Reuse assertions for observed dialog, exact selected ID, clicked Export, no timeout/fallback. Exact target/CTest: ClassMngrMainWindowCloseFileParityTests. Matrix recorded before implementation; implementation pending. Preserve latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F440 accepted; ready to commit - 2026-10-09

The real Export Classes QAction and dialog exported only the selected class from two listed classes to a temporary JSON file. The parsed package has format ClassMngr Classes, version 1, valid UTC exported_at_utc, target class info, a teacher_ref linked to its exported profile, and no unselected class. The successful info prompt reports count and path; no warning appeared. Stored class names/count/table rows/full info and MyWorkspace/page/session/path stayed unchanged. Executor and independent Tester passed Ninja Debug target build, exact CTest 1/1, direct QtTest 9/9, and selected case 3/3. No compiler warnings; Qt font/offscreen notices only. No production/CMake change or full-suite run. F440 is accepted and ready to commit. F441 Import Classes QAction apply with a create-only fixture is next after commit. Preserve latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F440 committed; F441 context discovery - 2026-10-09

F440 committed as 01d1559caae48eddcda739f4ea6f30dba8667e24 (Phase2 - Cover Export Classes JSON output (F440)); branch is ahead by 25. Its six-path scoped commit passed diff checks; only the test file changed beyond documentation. Batch 22 remains active. F441 Import Classes QAction apply with a create-only fixture is selected/current and bounded read-only discovery is underway. F442-F446 remain provisional. Preserve latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F441 acceptance matrix recorded - 2026-10-09

Add Import Classes success to MainWindowCloseFileParityTests. Use an empty destination database and valid JSON package with one unassigned class, no teachers, and empty teacher_ref. Trigger the real MainWindow QAction; script one ClassTransfer JSON openFile request; observe the real ClassImportDialog, verify Create choice, and click Import using a timer plus five-second watchdog. Assert dialog accepted without timeout/fallback, exactly one class with expected ClassInfo, no teacher rows and teacherId -1, summary Created: 1/replaced: 0/skipped: 0, and no warning. Verify the Classes page shows the imported class selected with Details active and sidebar route classes; session/path remain stable. Exact target/CTest: ClassMngrMainWindowCloseFileParityTests. Matrix recorded before implementation; implementation pending. F442-F446 remain provisional. Preserve latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F441 accepted; ready to commit - 2026-10-09

The real Import Classes QAction loaded and applied a valid one-class package with no teachers into an empty destination. The test exercised the JSON picker and ClassImportDialog, selected Create, and clicked Import with a bounded timer/watchdog. It verifies one class with the full expected ClassInfo, zero teachers and teacherId -1, exact Created: 1/replaced: 0/skipped: 0 summary, no other prompt, Classes page with imported class ID selected and Details active, sidebar route classes, and stable session/path. Executor and independent Tester passed target build, exact CTest 1/1, target QtTest 10/10, selected case 3/3. No compiler warnings; Qt font/offscreen notices only. No production/CMake change or full-suite run. F441 is accepted and ready to commit. F442 Import Teachers QAction apply follows after commit. Preserve latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F441 committed; F442 context discovery - 2026-10-09

F441 committed as 75a559ae7bad175cba106d0377bcf59c506cd247 (Phase2 - Cover Import Classes QAction apply success (F441)); branch is ahead by 26. Its six-path scoped commit passed diff checks; only the test source changed beyond documentation. Batch 22 remains active. F442 Import Teachers QAction apply is selected/current and bounded read-only discovery is underway. F443-F446 remain provisional. Preserve latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F442 acceptance matrix recorded - 2026-10-09

Add Import Teachers success through the real MainWindow QAction and TeacherImportDialog using an empty temporary database plus checked-in sectioned_review.xlsx. Browse through FakeFileDialogService and verify one ImportWorkbook openFile request with the Excel Workbooks (*.xlsx) filter. Wait for asynchronous Valid File with a bounded 15-second watchdog, set M1 candidate 0 / M2 None / H1 All, then click Import. Expected create-only result: 2 Korean (Hong/Park), 1 Native English (Alex), and 1 GS Team (Taylor), with zero updated/unchanged, exact successful category summary, no warning/confirmation, refreshed Korean sidebar, and stable workspace page/session/path. Fresh DB means no previous import-date branch. Exact target/CTest: ClassMngrMainWindowManageCampusesParityTests. Matrix recorded before implementation; F443-F446 remain provisional. Preserve latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F442 accepted; commit then pause - 2026-10-09

F442 uses the real Import Teachers QAction and Browse dialog with the checked-in sectioned_review.xlsx fixture and a fresh database. M1 candidate 0 / M2 None / H1 All created 2 Korean teachers (Hong/Park), 1 Native English (Alex), and 1 GS Team member (Taylor), with no updates/unchanged. The test verifies table counts, source date, refreshed Korean sidebar, exact success summary, no warning/date prompt, and stable MyWorkspace/session/path. Executor and independent Tester passed target build, exact CTest 1/1, target QtTest 7/7, and selected case 3/3. No compiler warnings; Qt font/offscreen notices only. No full suite or production/CMake change. F442 is accepted and ready to commit. After the commit, pause as requested. F443 Delete Class QAction is next on resume; no discovery or implementation has begun. Preserve this handoff and unrelated %SystemDrive%/ outside slice commits.


## Resumed after F442 pause; F443 discovery - 2026-10-09

F442 committed as 8cde28263d3c89cc5f3f610d031a1a536ad183d4 (Phase2 - Cover Import Teachers QAction apply success (F442)); branch is ahead by 27. The six-path scoped commit passed diff checks; only the test file changed beyond documentation. The user has resumed after the pause requested following F442. Batch 22 remains active. F443 Delete Class QAction is selected/current and bounded read-only discovery is underway; F444-F446 remain provisional. Preserve latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F443 acceptance matrix recorded - 2026-10-09

Add real MainWindow Delete Class QAction success coverage to MainWindowScheduleTestingClassesHandoffParityTests. Preseed two classes without teacher assignments; open the target in a clean Classes Details page and give it ClassInfo plus one schedule row. Use the actual sidebarRecordSelectionDialog to select the target and accept the real destructive confirmation; retain the five-second modal watchdog. Assert target/class-info/schedule removal, sibling record/info unchanged and selected in Details, PageType::Classes and sidebar key classes, stable session/path, and no warning/unsaved prompt. Direct-controller success/cancel tests already exist; no teacher or unrelated cascade behavior. Exact target/CTest: ClassMngrMainWindowScheduleTestingClassesHandoffParityTests. Matrix recorded before implementation; implementation pending. F444-F446 remain provisional. Preserve latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.


## F443 accepted; ready to commit - 2026-10-09

The MainWindow Delete Class QAction selected and deleted the target through the real chooser and confirmation. Target class/ClassInfo/schedule rows are gone; sibling data is unchanged and the sibling is active in Classes Details. The Classes page/sidebar route and session/path remain stable; no warning or unsaved prompt appeared. Executor and independent Tester passed target build, exact CTest 1/1, target QtTest 12 passes (10 cases plus setup/cleanup), and selected case 3/3. No compiler warnings; Qt font/offscreen notices only. No full suite or production/CMake change. F443 is accepted and ready to commit. F444 successful Open File QAction replacement is next. Preserve latest_session_work.md and unrelated %SystemDrive%/ outside slice commits.

## Resumed Phase 2 after F670; F672-F678 accepted and F679 selected - 2026-10-12

F671 Custom Color Palette typed persistence and caller feedback is committed
as d34ace9387199dc59c856d4edfff24da700c10a2. The product and both focused
test targets built, and the exact port and ColorUtils CTests passed 2/2. The
trigger-backed failure test confirms both the prior compact palette JSON and
an unrelated setting remain unchanged. No full suite ran. Batch 146 is
complete.

F672 Theme preference typed persistence and action rollback is committed as
`a6543994484b5b504383c95251a29997b71c3788`. The product target and all three
focused test targets built; the exact CTests
`ClassMngrNextPlatformSettingsManagerThemePreferencesPortTests`,
`ClassMngrStartupVisualSettingsTests`, and
`ClassMngrMainWindowThemeActionParityTests` passed 3/3. Failure coverage
verifies storage retry, action rollback, a single diagnostic callback, and
unchanged live theme and preference snapshot before retry. MainWindow warning
binding was reviewed in source; modal rendering was not tested. No full suite
ran. Batch 147 is complete.

F673 Personal Details current-campus correction feedback is committed as
`d9e8398d375c1e4c07e41feb0b3b3d81fe767cf6`. `ClassMngr` and the page/port
test targets built; the exact CTests
`ClassMngrMyWorkspacePageTests` and
`ClassMngrNextPlatformApplicationServicesCurrentCampusPreferencesPortTests`
passed 2/2. Independent coverage verifies stale fallback and matched-ID
normalization failures, one warning across repeated writes, stored and
displayed state, suppression reset after database clear and successful retry,
and a later warning after recovery. No full suite ran. Batch 148 is complete.

F674 Excel Import Timeout typed persistence and UI rollback is committed as
`60b0159f2c3590634a116e3deecc673c0b9ac83e`. The product and both focused test
targets built in the Windows x64 Ninja tree under the VS developer
environment. Exact CTests
`ClassMngrNextPlatformSettingsManagerExcelImportTimeoutPortTests` and
`ClassMngrMainWindowClassVisibilityPreferencesFailureTests` passed 2/2. The
Visual Studio tree was blocked before compilation by FileTracker
`E_ACCESSDENIED`; no full suite ran. Batch 149 is complete.

F675 Save Mode typed persistence and action rollback is committed as
`72cc672f22ec23c19e6c0181b6c81bb451cd6148`. `ClassMngr` and both selected test
targets built in the Windows x64 Ninja tree under the VS developer
environment. Exact CTests
`ClassMngrNextPlatformSettingsManagerSaveModePreferencesPortTests` and
`ClassMngrMainWindowSaveModeActionParityTests` passed 2/2. The port tests cover
invalid values, injected sync failures, prior and absent-key preservation,
unrelated settings, and retry. The action test verifies one diagnostic
callback, failure-time QAction/storage/effective-mode rollback, an eligible
timer preserved on failure, Manual retry, and restored Automatic parity. Its
no-database page does not reactivate the timer on Automatic restoration. No
full suite ran. Batch 150 is complete.

F676 Automatic Update preference failure feedback is committed as
`09b848e46c75f5247c4de3796c1db9f22f27d2ea`. The product and both selected test
targets built in the Windows x64 Debug Ninja tree under the VS developer
environment. Exact CTests
`ClassMngrNextPlatformSettingsManagerAutomaticUpdatePreferencesPortTests` and
`ClassMngrMainWindowAutomaticUpdatePreferenceActionParityTests` passed 2/2.
Failure coverage verifies typed diagnostic mapping, preservation of prior and
absent keys and unrelated settings, checkbox/storage rollback, one diagnostic
callback, and successful retry. The default warning title and diagnostic
binding were source-reviewed; no full suite ran. Batch 151 is complete.

F677 Font Size typed persistence and action rollback is committed as
`fd1dd763503a60deb54ffa1b00c3221b20bca264`. `ClassMngr` and both selected test
targets built in the Windows x64 Debug Ninja tree under the VS developer
environment. Exact CTests
`ClassMngrNextPlatformSettingsManagerFontSizePreferencesPortTests` and
`ClassMngrMainWindowFontSizeActionParityTests` passed 2/2. Coverage verifies
failure rollback of selected action, stored setting, FontManager offset and
QApplication font; invalid enum handling; single-write failure feedback; and
successful retry. A duplicate startup write found during verification was
fixed by attaching `onPersist` after preference hydration. No full suite ran.
Batch 152 is complete.

F678 AI Comment Voice persistence failure feedback is committed as
`c3ab5a7a4308e0c52230f2047a240e1c97d31348`. `ClassMngr` and both focused
targets built in the Windows x64 Debug Ninja tree under the VS 2026 Build
Tools developer command prompt; the exact port and MainWindow prompt-parity
CTests passed 2/2. Failure coverage verifies prior/absent-key and unrelated
setting preservation, invalid and storage-error mapping, no startup write,
one sync attempt and diagnostic on action failure, unchanged action/storage,
prompt voice after failure, and successful retry. No full suite ran. Batch 153
is complete.

F679 AI Comment Provider failure feedback is accepted in Batch 154. The
provider port, standard action, and Custom Website action tests passed 3/3.
Failure preserves the prior provider, dialog labels, and custom URL, with one
diagnostic; retry succeeds. Commit: `e907cf058618a3554d926b189b1111b1059b27d3`.

F680 Language Preference failure feedback is accepted in Batch 155. The
settings-port, controller, and MainWindow retranslation CTests built and
passed 3/3. Failure preserves the prior selection, stored setting, live locale,
font, and translated UI; retry updates them together. Commit:
`b85bfd582dde286e86413ba00c4f42c52c0a0644`.

F681 Sidebar Display checked persistence is selected/current in Batch 156.
The shortlist compared Sidebar Display with PDF Viewer Background, PDF Page
Spacing, and the Apple-only PowerPoint notice. Sidebar was selected for its
two live behaviors, existing typed preferences port, and parity tests for
overflow tooltip and marquee effects. One failed save must preserve both
preference keys, both actions, and the effective Sidebar behavior before retry.
The two existing CTests and full acceptance matrix are in the Phase 2 progress
log.

F681 Sidebar Display checked persistence and action rollback is accepted in
Batch 156. `ClassMngr` and the settings-port and MainWindow overflow-action
targets built; the exact CTests passed 2/2. Failure coverage verifies
preservation of both stored values (including absent keys), unrelated
settings, checked actions, and live Sidebar behavior, one diagnostic, and
successful retry. No full suite ran. Commit: `e644a60a604c19d6895336659b0f7a538b1a3903`.

F682 PDF Viewer Background is selected in Batch 157. Its void write cannot
report a QSettings sync failure, and OptionState commits the selection before
invoking that write, with no result to gate the viewer update. Selection must
use a typed checked write and a pre-commit gate that preserves action, state,
stored value, viewer and viewport appearance on failure; retry must update all
together. Preserve Default/White/Black mappings and the existing direct
OptionState persistence contract. The matrix is in the Phase 2 progress log.

F874 Testing Class persisted-ID validation is committed as
`3e74c455fc20f1675651ae772e8266382454b5e7`. The pre-fix real-SQLite baseline
showed persisted IDs 1 and 4294967297 both loading as 1 while SQL retained
distinct INTEGER rows. `readTestingClass()` now validates qint64 conversion,
positivity, and the `INT_MAX` bound before narrowing. Valid IDs preserve fields
and order; zero and wide IDs fail without storage changes or a partial public
result. Sequential Debug builds of `ClassMngr` and
`ClassMngrTestingClassRepositoryTests` passed, and the exact CTest passed 1/1
under independent verification. The sandbox FileTracker access denial needed
an elevated retry; successful builds had no warnings. No full suite ran.

The post-F874 audit rechecked all 13 Phase 2 Deferred entries; none became
actionable. F875 is next. Batch 289 discovery found F876, a separate
`TeacherRepository::getAllTeachers()` persisted-ID candidate, pending its
baseline after F875. The Sidebar Teacher Create/Delete ID-width deferral
remains unchanged. Gates 1/2 are Partial and the Phase 2 exit gate is Open.

F875 Class Details wide conflict fallback is committed as
`bd874b5bb111e607875cd87d5672101b0c69c530`. The live real-SQLite baseline
returned `Class 1` for a blank-name conflict persisted as ID 4294967297,
aliasing the requested class. The repository now retains the qint64 ID through
fallback formatting and returns `Class 4294967297`; ordinary fallback `Class
42` and named regular/intensive conflicts remain covered. The focused Debug
builds and exact CTest passed 1/1, with an independent target rebuild/CTest
after adding a post-call SQLite integrity assertion. No full suite ran.

All 13 Phase 2 Deferred entries were reviewed after F874; none is newly
actionable. Batch 288 is complete. F876 is selected for Batch 289, pending a
SQLite baseline of `TeacherRepository::getAllTeachers()` wide-ID handling.
Gates 1/2 remain Partial; Phase 2 remains Open.

F876 Teacher list persisted-ID validation is committed as
`cdbe51da607637286c948a44813f361fe64724de`. The baseline reproduced two
distinct-name rows stored as INTEGER IDs 1 and 4294967297 both returning with
ID 1. `getAllTeachers()` now checks conversion and the `1..INT_MAX` range before
narrowing; other reads keep the shared mapper unchanged. Tests verify all
Teacher fields and ordering for valid IDs 1 and INT_MAX, and full SQL snapshots
around wide/zero-ID failures. Independent sequential Debug builds and the exact
`ClassMngrDataServiceLifecycleTests` CTest passed 1/1. No full suite ran.

Batch 289 is complete. The post-F876 check confirmed the Sidebar
Create/Delete width path remains deferred. F877 completed Batch 290; the
acceptance evidence and current Batch292 continuation are recorded below.
Gates 1/2 remain Partial and Phase 2 remains Open.

## Phase 2 continuation — 2026-10-14 (F878 and F879 accepted; Batch 297 discovery underway)

F877 is committed as `c8178ddf52e94abb02fba1db7392f82aa2fea16f` and changed
only `src/data/database/database_file_operations.cpp` and
`tests/data_service_lifecycle_tests.cpp`. The required helper-level baseline
seeded an existing destination and copied from a missing source; before the
fix, failure deleted the destination sentinel. The test seam is the shared
copy helper: the missing-source case is not claimed through an open-session
ApplicationServices call.

The helper now streams into a same-directory `QSaveFile` and commits after the
copy succeeds. Tests cover exact sentinel preservation on source failure,
successful copy and replacement contents, source integrity, effective Qt
permission parity, parent creation, same-file alias behavior, and a failed
replacement where the destination is a directory. No NTFS ACL guarantee is
claimed. The independent Tester sequentially built `ClassMngr` and
`ClassMngrDataServiceLifecycleTests` in `build/windows-x64-debug`; exact CTest
passed 1/1. FileTracker `E_ACCESSDENIED` required an elevated retry; no
successful-build warnings and no full suite. Mid-stream I/O/permission/commit
failures and parent-creation failure are not injected directly.

F878 is committed as `12df019fa58ba87611bc9bef021346b94d6ea2d2`; its only
paths are `src/data/repositories/testing_block_repository.cpp` and
`tests/testing_block_repository_tests.cpp`. The conditional UPSERT predicate
allows writes for NULL/nonpositive assignment IDs or explicit replacement;
zero affected rows returns the existing replacement-confirmation error. The
focused method test proves a rejected save preserves room and `class_id`, then
proves explicit replacement succeeds. Existing ordinary CRUD and malformed-ID
coverage remains intact.

The independent Tester sequentially rebuilt `ClassMngr` and
`ClassMngrTestingBlockRepositoryTests` in `build/windows-x64-debug`, then exact
CTest passed 1/1. Both builds first hit Visual Studio FileTracker
`E_ACCESSDENIED` and passed after authorized elevated retries. No full suite
ran. The required pre-fix race baseline only reproduced the stale read/UPSERT
statement sequence with two file-backed connections; it did not invoke the
whole repository method or public `ApplicationServices` path.

The post-F878 audit reviewed all 13 Phase 2 Deferred entries and found none
actionable. Batch294 selected F879 after locating both persisted width
narrowing sites in `RosterRepository`: `loadRoster()` and shared
`loadFullRostersImpl()`. The latter feeds Class Transfer export and Template
Print; the former feeds the public RosterReadPort. Analytics reads only
column metadata, and `loadRosterForOutput()` synthesizes zero widths, so those
paths are excluded. The pre-fix baseline through public `RosterReadUseCase`
confirmed that SQLite INTEGER `4294967297` was returned in the snapshot as
width `1`; the temporary regression was removed after verification.

F879 is accepted at `18202c7908ce36fa85a27872257358c75d92f1b4`. Its public
pre-fix RosterReadPort baseline stored SQLite INTEGER `4294967297` and returned
width `1`; it covered `loadRoster()` only. The accepted fix checks persisted
widths in both `loadRoster()` and shared `loadFullRostersImpl()`, protecting
RosterReadPort, Class Transfer export, and Template Print. It preserves SQL
NULL-to-zero and every signed-int-representable INTEGER width, including
negative values and INT_MIN/INT_MAX, rejects only out-of-range INTEGER widths
with contextual Technical/roster-stage errors, and preserves the old
`toInt()` behavior for non-INTEGER storage. No width or column-count cap was
added.

Public tests confirm stored INTEGER behavior through all three routes, plus
NULL, integer boundaries, and nonnumeric TEXT fallback through RosterReadPort.
The independent Tester sequentially built `ClassMngr` and the three focused
targets and passed each exact CTest 1/1; after the TEXT compatibility test was
added, it rebuilt and reran the RosterReadPort target, also 1/1. Builds
required elevated retries after Visual Studio FileTracker `E_ACCESSDENIED`.
No full suite ran.

F880 is accepted at source/test commit
`b8e56c40106d35e7ce0176f404abf854c5a47d02`. Only a nonempty schedule-overlap
result carries the repository-owned `ScheduleConflict` kind; the typed port
maps that to recoverable `Conflict`. Malformed persisted schedules and all
other repository failures remain Technical, and legacy QString imports retain
their message behavior. The independent Tester sequentially built
`ClassMngr`, `ClassMngrNextPlatformApplicationServicesClassTransferApplyPortTests`,
and `ClassMngrClassTransferTests`. The typed ApplyPort CTest passed 1/1. The
legacy full-target CTest failed at
`importDialogFallsBackToIndividualTeacherProfilesAfterBatchFailure()` with
`Keep local: New Teacher` instead of `Keep local: Romanized One`; that slot
uses unchanged dialog teacher-display reads and does not call the modified
import methods. The same full-target CTest was also red at pre-F880 source
commit `18202c79`; isolated `importedClassesConflictAtomically` passed. No
full suite ran.

F882 is accepted at source/test commit
`334783d2b341125f659e03c94c94de57c713ade4`. The detailed repository read
result tags only a successful class lookup with no row; the legacy QString
result wrapper preserves the exact `class not found` diagnostic. The typed
co-teacher port maps only this tag to `NotFound`; `InvalidInput` and
unavailable-session `NotFound` remain unchanged, and all other
read/validation/conflict/write failures stay Technical. Tests verify missing-class
classification and persisted-state preservation, plus a forced regular
schedule-query SQL failure remains Technical without class/teacher mutation.
Independent Tester sequentially built `ClassMngr` and
`ClassMngrNextPlatformApplicationServicesClassCoTeacherAssignmentPortTests`;
the exact CTest passed 1/1 after elevated FileTracker retries. The initial
class-row SELECT failure was verified by code inspection; the forced later
read failure covers Technical classification. No full suite ran.

F883 is accepted at `3c3ba64a9a1a90a426477152fe97231d6c7bbe32`. The detailed
repository result explicitly tags a missing class parent, with the existence
check and notes UPSERT under an Immediate transaction. The typed port maps
only that tag to `NotFound`. Legacy `saveClassNotes()` still uses its
Status/QString API and returned the exact captured FK diagnostic on an unknown
parent. The public typed test verifies NotFound with no class or `class_info`
row, and the legacy call verifies exact message/no-row behavior. Existing
success, invalid input/session, and trigger-failure Technical rollback cases
remain. Independent Tester sequentially built `ClassMngr` and
`ClassMngrNextPlatformApplicationServicesClassNotesSavePortTests`; exact CTest
passed 1/1. No full suite ran.

Two independent post-F883 audits rechecked all 13 official Deferred entries;
none became actionable and all blockers remain unchanged. Batch 299 selects
F884 for missing-parent classification on typed Speaking Evaluation save. The
temporary pre-fix public route used valid evaluation data for unknown positive
class ID `100001`. It returned Technical with SQLite diagnostic `Creating
speaking evaluation failed for evaluation 'Missing Parent Baseline' for class
id 100001: FOREIGN KEY constraint failed Unable to fetch row (database error
787)` and left no evaluation header or matrix-data row. The focused target
built; exact CTest passed 1/1 and the slot reported 3 QtTest cases including
setup/cleanup. MSBuild emitted a non-fatal missing-dependency warning for
`teacher_import_plan_mapper.h`. The temporary slot/output were removed.
F885 is accepted at `c119c6f56099931beae32ec2c3c6c26b98b1be73`. The direct
typed Class Details port now checks the parent before its own detail/conflict
reads and maps only explicit `ParentClassMissing` to `NotFound`. The save
rechecks the parent and writes details/schedules in one Immediate transaction.
Legacy `saveClassDetails()` retains its Status/QString FK diagnostic.
Independent sequential Debug builds of `ClassMngr` and
`ClassMngrNextPlatformApplicationServicesClassDetailsSavePortTests` passed;
the exact Debug CTest passed 1/1. No full suite ran.

Two independent post-F885 audits rechecked the 13 official Deferred entries;
none became actionable and all remain unchanged. Batch 299 is complete. Batch
300 selects F886 for deleted-parent classification on direct typed Testing
Class details update. The temporary public baseline created then deleted a
real Testing Class and called the direct update use case. It returned
Technical (ErrorCode value 5), message `The testing class no longer exists.`;
the `classes`, `class_info`, and `testing_classes` rows remained absent. The
existing ordinary-class case also remains Technical. The temporary slot was
removed; exact CTest passed 1/1 and the target rebuilt after cleanup. A
nonfatal missing dependency warning for `teacher_import_plan_mapper.h` did not
recur on that rebuild. F886 acceptance: explicit repository missing-parent
provenance only when the parent `classes` row is absent; check and update in
one Immediate transaction; map only that tag to `NotFound`; preserve the
legacy diagnostic, ordinary-class Technical behavior, InvalidInput and
unavailable-session results, and Technical rollback for query/write/commit
failures. Test deleted class/no mutation, legacy diagnostic, ordinary class,
success, and trigger failure after an earlier write. Build `ClassMngr`, the
typed update-port target, and `ClassMngrTestingClassRepositoryTests`; run only
the two matching Debug CTests. No full suite ran. Existing untracked
`%SystemDrive%/`, `Testing/`, `Windows Performance Analyzer/`, `stdout`, and
`txt` artifacts remain untouched. Gates 1/2 remain Partial; the formal Phase 2
exit gate is Open.

## Current continuation - 2026-10-16 (F959 accepted; implementation pending)

F958 completed at source/test commit `305a0553` after acceptance docs commit
`8f935055`. Typed Class Details saves now recheck regular and intensive
conflicts within `BEGIN IMMEDIATE` after the parent check and before writes;
Technical classification and the existing `Class schedule conflict: ...`
format remain, and legacy saves are unchanged. The independent Tester
sequentially rebuilt `ClassMngr` and
`ClassMngrNextPlatformApplicationServicesClassDetailsSavePortTests` in
`build/windows-x64-debug` Debug with `/p:TrackFileAccess=false`. Exact CTest
#315 passed 1/1; `git diff --check` passed. The first fixture used invalid
grade/book values; the corrected fixture retained valid metadata, and the
final focused test passed. No full suite ran.

Two fresh independent post-commit audits reviewed all 13 official Deferred
entries. None became actionable, resolved, or superseded, so all remain
unchanged. Batch329 closed after its three scans. F959 is accepted to check
Korean teacher identities derived from `teacherKr` during Qt-free teacher
import plan validation, after request/review/date checks and before
persistence. The current adapter maps the same canonical key into its
validation fields; F959 adds direct-use-case contract enforcement. The
app-less regression will use two distinct mirrored validation keys for names
with the same Hangul-only identity and assert rejection before persistence.
The acceptance checkpoint is being committed before source changes. Gates 1/2
remain Partial and Phase 2 exit remains Open. Existing unrelated untracked
artifacts remain untouched.

## Current continuation - 2026-10-16 (F1014 complete; F1015 accepted)

F1011 source/test commit `7acb5c5e5da5a88f29510a6315bc722e16d765d9` adds
64-bit academic-calendar winter-continuity validation. The helper checks the
full day span and 53-week quotient before narrowing; both school profiles are
validated before mutation. Four focused selectors passed. Builds required
`/p:TrackFileAccess=false`; Preferences emitted a nonfatal MSB8064 warning for
`teacher_import_plan_mapper.h`.

F1012 source/test commit `e57a3c816ca3b88fcd31a6401ba3f9dd0649b5ae` moves
selected-day `meetingText` grouping into Qt-free Application using canonical
weekday and exact seconds-of-day facts. Raw parsing, labels, text formatting,
legacy feature behavior, and navigation remain separate. The app-less CTest
passed 1/1 after correcting a fixture that incorrectly expected equal times
on two days to remain separate; both named platform slots passed. Ownership
validation covered 1,508 sources. The app-less, application, and platform
targets built serially; FileTracker retries required elevated
`/p:TrackFileAccess=false`. Configure warned that optional Vulkan headers were
unavailable; generation succeeded. No full suite ran.

F1013 source commit `fa63e499ab87bdb15763369d46b650ed6e972d44` adds a Qt-free
policy that selects Regular, conditional Intensive, or selected-mode
navigation metadata atomically. The Platform adapter retains all reads and
formatting, selected-day meeting text, and selected-mode teacher label. Serial
Debug builds passed for `ClassMngr`, the policy test target, and the platform
target. The exact app-less CTest passed 1/1; the precedence and existing
Intensive fallback slots each passed 3/3. FileTracker required
`/p:TrackFileAccess=false`; optional missing Vulkan headers were a configure
warning. No full suite ran.

F1014 source commit `d9ea2c9ac16c306eb86676b478aacd94b1dc3f05` adds a Qt-free
class-selection policy that retains a still-visible ID or falls back to the
first ID supplied in model row order. Empty input clears selection. The page
keeps filtering and ordering. Four serial Debug builds passed, the exact
app-less CTest passed 1/1, and five named page slots each passed 3/3. FileTracker
required `/p:TrackFileAccess=false`; configure and link produced nonfatal
Vulkan, MSB8064, and duplicate-definition/LNK4088 warnings. No full suite ran.

Two post-F1014 audits found all 13 official Deferred entries unchanged.
Batch387 is closed. Batch388 selected F1015, a Qt-free reducer for the
Sub Prep navigation day/time order. The Platform adapter will continue to
recognize canonical weekdays and parse raw times, then pass resolved facts to
Application; invalid times still establish their canonical day, and the time
order is computed only within the earliest day. The next action is the F1014
closeout/F1015 acceptance-doc checkpoint; after it lands, begin F1015
implementation. Unrelated untracked artifacts remain untouched.

## Current continuation - 2026-10-17 (F1021 complete; F1022 accepted)

F1021 completed at source commit `4d13f0e04903d751168936376d65d0258c44d937`;
the range-contract comment is separately committed as
`5a86ee39d7b8b8b7f3e35b3c7968e3fff989a7a4`. Its Qt-free policy rounds finite
averages in [0,5] half-up to thousandths and computes grade from those
thousandths at fractional >=400, preserving 0/5 clamps. Exact 2.400 now
advances to grade 3/B+; feature `QLocale` formatting, aggregate calculation,
canonical grade mappings, and YTD eligibility remain in the consumers.

Independent source review confirmed both consumers call the policy and their
presentation/aggregation remain unchanged. Debug Ninja/MSVC/Qt 6.12 CTest ran
the Speaking Analytics, Application analytics query, and Class Analytics
page-parity registrations: 3/3 passed, including 2.399/2.400, 2.3995 rounding,
both B+ computation paths, partial scores, and fully-scored YTD eligibility.
Ninja reported all build targets already up to date, so the retry performed no
new compilation. No full suite ran. Two independent post-commit audits found
all 13 official Deferred entries unchanged. Preserve pre-existing untracked
`%SystemDrive%/`, `Testing/`, `Windows Performance Analyzer/`, `stdout`, and
`txt` artifacts.

F1022 is accepted next as an ordering policy over prepared teacher/class facts
that returns indexes into its original input. The feature retains validation
filters and first-occurrence duplicate handling; it prepares locale sort keys,
configured grade/level ranks, and the earliest valid selected-mode meeting
key. Policy order is teacher: English-name present, English, Korean, ID; then
class: grade rank, level rank, weekday rank, start minute, class ID. Seconds do
not affect this order. Leave schedule parsing, localized labels, exact-time
grouping, label deduplication, renderer data, colors, and pagination in the
feature layer. Focus verification on policy ordering, model integration,
mapper behavior, and PDF order/color/page-break behavior. F1022 is the final
remaining Batch389 slice. Gates 1/2 remain Partial and Phase 2 exit remains
Open.

## Current continuation - 2026-10-17 (F1022 complete; F1023 accepted)

F1022 completed at source commit
`fd793132da5860714be6801c956ea167f168c20d`. The Qt-free policy orders prepared
Sub Prep teacher/class facts. Feature filtering, schedule parsing, labels,
meeting formatting, exact-time grouping, and PDF rendering remain in place.
Five focused policy, model, mapper, PDF, and source-query CTest registrations
passed 5/5 in Debug Ninja/MSVC/Qt 6.12.0; the updated model and mapper targets
built successfully. No full suite ran. Two independent post-commit audits
found all 13 official Deferred entries unchanged, including F614's missing
owner-specific memory measurement and F707's missing live Sidebar callsite.

F1023, shared `BirthdayMonthDay` domain value, is accepted and implementation
is pending. The new Qt-free value will represent a valid month/day checked
against leap year 2000 and replace the upcoming-birthday scheduler's untyped
pair. Save and schedule parsers retain their distinct trimming and shape
rules. Keep stored, draft, and read birthday text unchanged; preserve blank
validation, invalid-date omission, sort/week buckets, and February 29's
February 28 non-leap-year occurrence. Focus on the domain-contract, upcoming
schedule, Native English save, and GS Team save tests only. Batch389 is closed;
Batch390 is active. Gates 1/2 remain Partial and Phase 2 exit remains Open.
Preserve unrelated untracked `%SystemDrive%/`, `Testing/`,
`Windows Performance Analyzer/`, `stdout`, and `txt` artifacts.

## Current continuation - 2026-10-17 (F1023 complete; F1024 accepted)

F1023 completed at source commit
`5cb82bf04591608a6f9f8db5cff88dbbbcaf1baf`. `Domain::BirthdayMonthDay` is an
immutable Qt-free recurring month/day value valid against leap year 2000. Save
validation and upcoming scheduling use it after their existing parser rules;
raw stored, read, and draft birthday strings remain unchanged. The independent
Tester built and linked `ClassMngr` and the GS Team save target; the Domain
Contract, Upcoming Birthday, Native English save, and GS Team save CTests passed
4/4 in Debug Ninja/MSVC 14.51/Qt 6.12.0. Three test targets were up to date; no
full suite ran. Two independent post-commit audits found all 13 official
Deferred entries unchanged.

F1024 is accepted: type only `UpcomingBirthdayOccurrence::date` as
`Domain::GregorianDate`; retain the raw reference-date input and its invalid
date to empty-schedule behavior. Keep schedule parsing, sorting, week buckets,
the 1..9999 boundary, and February 29 to February 28 behavior unchanged. The
feature adapter continues to generate the same `QDate` and display. Verify
only `NextApplicationUpcomingBirthdayScheduleUseCaseOrdering`,
`UpcomingBirthdaysLocaleAwareOrderingTests`, and
`UpcomingBirthdaysLeapDayFallbackBehavior`. Batch390 is
closed; Batch391 is active. Gates 1/2 remain Partial and Phase 2 exit remains
Open. Preserve unrelated untracked `%SystemDrive%/`, `Testing/`,
`Windows Performance Analyzer/`, `stdout`, and `txt` artifacts.

## Current continuation - 2026-10-17 (F1025 complete; F1026 accepted)

F1025 completed across source commits
`5dfd3b85e7e0eee64ff791cbf1cbd6954f381c5b` and
`53d516b2783f33f5e6951b80ce5067cc20c98410`. The final Qt-free ranking policy
sorts each original ranking range in place by descending integer-thousandth
score, using each consumer's existing name comparator only for score ties. It
does not promise stable order for exact score/name ties. The corrective commit
removed the temporary score-key, index, and reordered-rank vectors. Aggregation,
score production, criterion selection, labels, and presentation remain at their
existing boundaries.

The independent Tester built and linked ClassMngr and the ranking policy,
Speaking Analytics, and Next dashboard query test targets in the reused
build/windows-x64-debug Debug tree. The three focused CTests passed 3/3; after a
feature tie-test correction, its focused CTest passed 1/1. git diff --check
passed. No full suite ran. Two independent final-state reviews found all 13
official Deferred entries unchanged, including the roster-cap/sparse-data item:
the source sort no longer adds roster-sized scratch buffers, but roster
materialization and its deferred evidence remain unchanged.

F1026 is accepted in Batch393: extract the duplicate strongest/focus criterion
selection into a Qt-free Next Application policy. Preserve missing-data
filtering, all maximum/minimum ties in criterion order, and current tie
semantics. Consumers retain aggregation, rounding, criterion metadata, names,
labels, and presentation. Add app-less policy tests and Next query integration
coverage; retain feature tie, partial-criterion, and label regressions. Focused
verification targets the policy, ClassMngrNextApplicationClassAnalyticsDashboardReadQueryTests,
and ClassMngrSpeakingAnalyticsTests; no full suite. The next action is finish,
verify, and commit F1026, then select and begin the following Phase 2 slice.
Gates 1/2 remain Partial and Phase 2 exit remains Open. Preserve unrelated
untracked `%SystemDrive%/`, `Testing/`,
`Windows Performance Analyzer/`, `stdout`, and `txt` artifacts.

## Current continuation - 2026-10-17 (F1027 complete; F1028 accepted)

F1027 completed at source commit `95fd9e97409ecc78318278016bd2285cdc28ae70`.
It restores an existing `.tps` after normal New Teacher Profile creation fails,
keeps no workspace active, and reports the failure; if rollback cannot restore
the selected file, it retains and discloses a recovery copy. The focused Debug
build and `ClassMngrFileControllerWorkspaceLifecycleTests` passed 1/1. No full
suite ran.

Two independent audits found all 13 official Deferred entries unchanged.
Batch398's apparent Speaking Evaluation error-message gap was rejected under
F217's preserved no-change contract. Batch399 found no candidate. Batch400
found that Campus Dashboard can save a new or renamed campus as the reserved
`Default` identity, after which repository list/read paths omit it. F951 only
protects an occupied normalized destination. F1028 is accepted to reject the
reserved ID/name in both Create and Update before repository mutation, retain
dirty form data with error feedback, and preserve ordinary saves and F951
conflict handling. Calendar continuity hardening was rejected because the
discontinuous stored examples have no supported writer; exact transition
coverage is a test-only gap. Phase 2 remains Open; Gates 1/2 remain Partial;
F1007 remains pending policy reconciliation. Preserve unrelated
`%SystemDrive%/`, `Testing/`, `Windows Performance Analyzer/`, `stdout`, and
`txt` artifacts.

## Current continuation - 2026-10-17 (F1040 complete; Batch425 active)

Batch423's no-candidate closeout was committed at `0aaa08d8`. F1040's
pre-implementation acceptance matrix was committed at `284a490c`, then the
implementation at `6035349b`.

F1040 makes `StaffDirectoryPage::loadDirectory()` stage Native English and GS
Team snapshots before replacing the table. A technical read failure now
preserves the current row model and IDs, unsaved edits, pending deletions, and
dirty state while retaining the warning. Successful reads replace the model
and clear dirty/deletion state; NotFound/unavailable-session behavior still
clears state silently. Both existing regression targets test a reversible
read failure, enabled Manual Save, and recovery persistence of the edit and
queued deletion.

The executor and independent Tester built `ClassMngr`,
`ClassMngrStaffDirectoryNativeEnglishReadTests`, and
`ClassMngrStaffDirectoryGsTeamReadTests`; both focused CTests passed 2/2. The
initial ordinary MSBuild attempts hit FileTracker `E_ACCESSDENIED`; elevated
retries passed. `git diff --check` passed; no full suite ran.

Two independent post-F1040 audits checked the 13 official Deferred entries;
none became actionable, resolved, or superseded. F579/F598 still require an
elevated Administrator token, F629 still requires a suitable macOS universal
Phase 0 runner, and other measurement, injection-seam, or policy triggers are
unchanged. Batch424 is closed; Batch425 is active. Gates 1/2 remain Partial,
the Phase 2 exit gate remains Open, and F1007 remains pending policy
reconciliation. Preserve the unrelated user modification in
`src/app/controllers/file_controller.h` and untracked `%SystemDrive%/`,
`Testing/`, `Windows Performance Analyzer/`, `stdout`, and `txt` artifacts.

## Current continuation - 2026-10-18 (Batch461 complete; Batch462 shortfall)

Active deployment ID: `qt-rewrite-phase2-resume-20260928`. Batch461 is complete
and pushed to `origin/Qt-Rewrite` at `46851a65`; its acceptance record is
`1ddc978f`, F995 programmatic-route follow-up is `0c2165b1`, and F1065 is
`46851a65`.

F995 restores the prior Testing Classes selection/editor/update/delete target
after a programmatic `openTestingClass(B)` read failure, or clears selection
and identity together if the prior class disappeared. Independent focused
verification passed the F912 initial-load failure, prior list-click F995
failure/retry, and both new programmatic failure cases (6 passed). The wider
43-test target had three separate failures: two offscreen keyboard tests and
`outputAvailabilityFollowsRosterTabAndLoadedClass`; baseline status was not
established.

F1065 exposes the Speaking Evaluation Manual Save button when questionable
Korean-name length errors are the only validation errors and routes the click
through the existing confirmation. Independent focused tests passed short/long
acceptance and rejection, mixed-error blocking, Automatic no-write, direct
`saveChanges()`, and save parity. The wider save target still reports the
separate `outputReportsUsesProjectedRegularSchedule` output-directory
assertion; baseline status was not established. `git diff --check` passed for
both slices; no full suite ran.

Batch462 discovery used independent application-contract/class-identity and
persistence/autosave/reload/output lanes; neither found an eligible mismatch.
The shortfall and evidence are recorded in the Phase 2 progress log and were
pushed at `5af11d3b`. Batch463 discovery accepted an F403 follow-up after the navigation lane found
that canceling dirty Teacher Info navigation leaves the requested teacher
selected while the source page remains active. The existing F403 test checks
page, draft, and session but not Sidebar selection; `handleTeacher()` returns
on Cancel without using `Sidebar::restorePreviousSelection()`, unlike the
F1044 document-navigation path. The ordered Batch463 list and acceptance are
recorded in Start Here and the Phase 2 plan/log. Independent CTest also exposed
the existing duplicate-occurrence language-switch case: when the target leaf
has the same teacher ID as the displayed profile, preserve the requested
occurrence selection. Refine restoration to canceled navigation that changes
teacher identity, verify the full target including the duplicate-occurrence
case and unchanged Discard behavior, commit the slice, then close and push
Batch463. Gates 1/2 remain Partial, F1007 remains pending policy reconciliation,
and the Phase 2 exit gate remains Open.

## Current continuation - 2026-10-19 (F1099-F1100 complete; F1101 accepted)

Active deployment ID: `phase2-f1094-20261019`. Heavy remains the Phase 2 route.
Batch477 is complete and pushed to `origin/Qt-Rewrite` at
`60e7bc42b8c4034eec5102d01af7455574b55411`. F1098 source/test commit is
`fb92cddd`; its acceptance and normalization clarification commits are
`478d1799` and `6f713932`.

F1099 acceptance was committed at `2721941c`; its source/test commit is
`a942daaba186079ab17893f0b8350c2ffec77aae`. The incremental
`macos-clang-debug` build passed for `ClassMngr`, the Next Application Calendar
Event tests, the Next Platform Application Services Calendar Event Port tests,
and Calendar Page mutation parity tests. The three focused CTests passed 3/3;
`git diff --check` passed. This was local macOS arm64/Qt 6.12 evidence; no fresh
configure or full suite ran.

F1100 acceptance was committed at `a49536c4`; its source/test commit is
`820f54a2872b197001485f93d8eb91ba801ca2bb`. It keeps `ClassId` typed through
Sub Prep visible-class ordering. The incremental macOS Debug build succeeded
for `ClassMngr` and the ordering policy, class-information model, and Sub Prep
page targets. The policy CTest passed 1/1, and the model CTest passed 1/1
(QtTest 7/7). The page selector did not finish cleanly: its F1017 sorted-first
fallback regression passed, but a warning-count assertion failed and
`unavailablePreferenceLoadsPreservePageValues()` stalled. Both observations
reproduced after restoring the pre-F1100 production files, so they are
documented as existing page-target limitations. No full suite ran;
`git diff --check` passed.

F1101 is accepted before implementation, following two independent read-only
reviews and direct source reconciliation. It replaces the three feature
campus metadata `id` strings with `Domain::CampusId`. A pre-implementation
use-site scan also found Campus Dashboard consuming Calendar metadata; its
exact dirty-selection ID comparison is included in scope. Existing text
matching, display fallback, alias, ordering, and optional-code behavior stay
at their current boundaries. The repository codec supplies a nonempty ID for
blank inputs and preserves padded IDs.

Batch478 remains active with five entries: F1099 and F1100 are complete; F1101
is accepted and selected for implementation; F1102 remains discovered with
the unassigned sentinel and wide teacher IDs to preserve; F1103 is deferred
pending parity/policy reconciliation. The prior batch discovery review found
no newly actionable Deferred/Gate-derived slice.

Windows x64 evidence remains unavailable and the user cannot run Windows now.
The combined Phase 0 gate remains open, Phase 2 exit remains open, Gates 1/2
remain Partial, and F1007 awaits policy reconciliation.

## Current continuation - 2026-10-20 (F1108 complete; Batch479 closed)

Heavy remains the mandatory Phase 2 route. F1101 completed at source/test
commit `cd64b46becee89c10faec37194482615fe1876d5` and documentation commit
`35ea66b2faab67cea4adb8352240869236e776c3`. F1102 completed at source/test
commit `b5e5a1628b7e0fc7606a4b314b90e03719750171`.

F1102 types both IDs in the Class Details validation input and normalized
result, while keeping numeric parsing, invalid diagnostics, the `-1` teacher
sentinel, wide IDs, and issue ordering. The validation-context teacher stays
`std::int64_t`; F1103 fallback behavior is unchanged. Incremental macOS
arm64/Qt 6.12 verification built `ClassMngr` and four existing targets. Both
Application CTests passed 2/2, and named invalid-save, fresh-context,
wide-teacher UI-save, and context-fallback cases passed. `git diff --check`
passed; no full suite ran.

Batch478 is resolved: F1099-F1102 are complete and F1103 remains deferred.
Its closeout was pushed to `origin/Qt-Rewrite` at
`5877b296c0c9a032adeeeb9cbfb807e19765e40a`. F1104 completed at source/test
commit `ddcb8bbb4110f14e7f601be9845b159122c11fee`, following acceptance commit
`859ffef265bd640a68f81b76110e4db7f0bacc54`.

F1104 types `ScheduleTestingAssignmentReadRow.classId` as `Domain::ClassId`;
the Platform and Schedule widget boundaries convert to/from the existing int
models. The handler accepts only literal `-1` or positive int-range IDs and
rejects zero, other negative spellings, malformed/trailing text, and overflow
with the existing Validation error. Row order, display fields, metadata, read
failures, and unassigned rendering remain covered.

Independent focused verification built the Application, Platform, and Schedule
widget test targets. Application and Platform read tests passed 8/8 and 6/6;
the unassigned and assigned widget selectors passed 3/3 each.
`git diff --check` passed. The broader widget interaction run stalled in a
modal case and was interrupted; no full widget suite result is claimed.

F1105 completed at source/test commit
`1d86cc57f1884915880dce544fd453743aadf4bb`, following acceptance commit
`c4e933fd8d8f1b5e456cedbcdddadddc3190ff8c`. The request now carries
`Domain::CampusId`; the page keeps its empty-selection guard and explicit
`toUtf8()` conversion. The query retains Qt whitespace rejection, the
256-byte UTF-8 limit, exact ID matching, and current errors, without
normalization or new malformed-UTF-8 rejection.

Independent checks passed: the Application query executable exited 0, the
non-ASCII UTF-8 and empty-list page selectors passed 4 QTest cases total, and
`git diff --check` passed. No full suite ran.

F1106 completed at source/test commit
`8a6e8174233b502815f22c4ff3df55029986cc40`, following acceptance commit
`fdc95c7c1aaef206c6650150405fb5d63a09c781`. The use-case entry now accepts
`Domain::ClassId` and `Domain::TeacherId`; the page converts its legacy
numeric values at the boundary. Full decimal/range validation stays in the
use case, exact teacher `-1` maps to an absent port ID, and wide teacher IDs
remain intact. Existing Platform and persistence test callers were adapted;
there was no Platform production change.

Focused independent verification on Darwin arm64 with Ninja Debug and
Qt 6.12.0 passed the Application, Platform assignment, persistence parity,
and wide-identity page CTests 4/4. Application and exact `INT_MAX`/
`INT64_MAX` boundary cases passed; Platform integration passed 16 cases,
parity passed 3, and the wide page selector passed 3. The page's default-port
save/readback and manual-failure selectors also passed. `git diff --check`
passed; no full suite ran.

F1107 completed at source/test commit
`600c119cc912dd0c713c95e8acbd68639a4a85f5`, following acceptance commit
`dd1a650b9e3aa58266f16bee21dce6da80538a86`. The print-order facts carry
typed teacher and class IDs; the feature model constructs them from existing
positive integer values after filtering. Numeric teacher and class tie-breaks
remain numeric, with nonthrowing handling for unexpected typed text.

Focused verification on macOS arm64 passed the Application policy and
class-information model CTests 2/2. Coverage includes 2-versus-10 ordering
for both IDs, existing name/key/grouping/sentinel/input-order cases, malformed
typed IDs without throwing, and numeric model output. The incremental build
reported no work after the Executor built both targets. `git diff --check`
passed; no full suite ran.

F1107 closeout documentation was committed as
`114cc86cdc7cd2262dbb5869187cc0a6fa58ff34`. F1108 completed at source/test
commit `ef431808732e3d5e385a7a509574a70224083379`, following acceptance
commit `98b22b7fc3379d454010ac031fd4c115a3a3237b`. The Application policy
fact/result now use `Domain::ClassId`; the service and UI keep their `QList<int>`
API. The policy fully parses base-10 `int` values, keeps positive IDs,
deduplicates by numeric value, and returns canonical decimal IDs. The feature
adapter bridges the legacy integer model. Malformed, trailing, overflow,
zero, and negative values are skipped without throwing; day matching,
first-seen schedule order, and both entry kinds remain intact.

On macOS arm64, Apple Clang 21, Qt 6.12.0, and Ninja Debug, the incremental
`ClassMngrFeatures` build succeeded. The independent Tester built
`ClassMngrNextApplicationSubPrepSelectedClassIdsTests` and
`ClassMngrSubPrepPackageServiceTests`; the policy CTest and exact package
service projection selector passed 2/2. `git diff --check` passed. No full
suite, fresh configure, or clean build ran.

Batch479 closeout commit `8a2f11318b54425c58bfadc83fa1526af1d69091` was
pushed to `origin/Qt-Rewrite`; the remote matched and the worktree is clean.
F1109 is complete at source/test commit `d39a2cb1`, following acceptance
commit `1fb1ef6d`; its completion and Batch481 discovery notes are committed
at `2565f323`. Focused policy/model tests passed 2/2 on the existing macOS
Debug tree; no full suite ran. F1110 is complete at source/test commit
`0a7bb774`, following acceptance commit `4b79475d`. The Application
eligibility helpers use typed IDs with canonical positive-int validation; the
menu keeps typed snapshot IDs through the pre-read guard and subtitle batch
query while retaining integer action IDs. The focused eligibility and menu
CTests passed 2/2 on macOS; no full suite ran. Batch480 closeout was pushed
without force to `origin/Qt-Rewrite` at
`7acd5fac0646b9868c7b66659f617e5cf300926d`; the remote SHA matched, the
worktree is clean, and the branch is up to date. F1111 completed at source/test
commit `4a9dfd44`, following acceptance commit `5515158a`. The Application
`TeacherImportGroupKey` carries candidate, decision, and review keys, preserves
exact bytes/default-empty values, and leaves validation with F44. The UI and
data adapter retain their UTF-8 conversions. The focused macOS build
completed; Teacher Import, dialog, and use-case CTests passed 3/3. Coverage
includes resolver error precedence, composed/decomposed UTF-8 exact matching,
candidate order/index selection, reverse-order use-case decisions, and
non-ASCII data adapter projection. The checked-in workbook dialog test covers
supported M1/M2/H1 levels. The parser emits only fixed ASCII group markers, so
arbitrary non-ASCII cannot reach the private UI projection; no test-only
production helper was added. No full suite or Windows x64 run occurred.
Batch481 closeout commit `b79aa10d657ccfdfaa09d1458a5d1c6b2d13034d` was
pushed without force to `origin/Qt-Rewrite`; the remote SHA matched and the
worktree is clean and up to date. Batch482 is active with F1112 next for
acceptance reassessment; F1113 and F1114 remain discovered, not accepted. The
combined Phase 0 gate remains open because F629 still needs source-bound
Windows x64 layout evidence, which the user cannot run right now; the Phase 2
gate also remains open.

## Current continuation - 2026-10-20 (F1197 complete; F1198 accepted; Batch493 active)

The current deployment is `phase2-batch490-f1172-20261020`, on the Heavy route
and `Qt-Rewrite`. Batch492 is complete and pushed at
`3e6c09d9e5a82bc23281a76970683e4372dcec9d`. Batch493's ordered ten-slice list
is current in the Phase 2 plan; F1192–F1197 are complete and F1198 is accepted
as current. F1199–F1201 remain discovered. F629 still awaits source-bound
Windows x64 layout evidence; the Phase 0 and Phase 2 gates remain open.

F1195 completed at source/test commit
`6a2919a9d2786871aad40c19dbf09fb51ba9da95`. The incremental macOS Debug build
passed for `ClassMngr` and both focused targets. Independent verification
passed the Application and Wizard CTests 2/2, the changed selector (3 cases),
and the full Wizard CTest, including blank-entry bypass coverage. The
test-only wizard helper supplies a transparent 1×1 BackgroundPixmap before
showing each wizard, preventing Qt's lazy macOS system-bundle lookup; it does
not alter production behavior or weaken assertions. `git diff --check` passed.
No full suite or Windows run occurred.

F1196 completed at source/test commit
`1298c4449903c0bf7048ba844a78e248f411b055`. It reuses
`Application::ScheduleImportReviewCount` for the pre-apply schedules-cleared
projection and review-dialog preview; the post-apply legacy summary remains
unchanged. The incremental macOS Debug build covered five targets; four
focused CTests passed 4/4 and diff-check passed. No full suite or Windows run.

F1197 completed at source/test commit
`ff4625ace4f2a608c61575c10d1e51f837d64b08`. Four focused CTests passed, and
both changed page-generation selectors passed directly (3 QtTest cases each).
The full `ClassMngrSubPrepPageTests` CTest timed out after 300.51 seconds in
`unavailablePreferenceLoadsPreservePageValues`, before reaching either changed
selector. Prior Phase 2 evidence records the same timeout and a pre-F1100
reproduction. No full-suite or Windows run occurred.

F1198 is accepted to type only the Qt-free Application
`SpeakingEvaluationReportStudentContent::sourceRow` as a valid-only,
zero-based `std::size_t` value. Preserve original source positions through
blank-row filtering and order; unwrap at the Feature boundary while retaining
its `-1` lookup sentinel and edit mapping. Do not change the Application's
uncapped 33-row behavior or the separate AI batch fields. Next: implement
F1198 and run its three accepted focused CTests. Continue committing each
slice; push Batch493 only after all ten slices and the batch closeout are
committed.

## Current continuation — 2026-11-09 — Phase 8 Batch 4 Linux closeout

Deployment ID: `phase8_batch4_linux_closeout_20261109`. The user requested
completion and commit/push of Phase 8 slice 8.7.13, plus any remaining Linux
work for Batch 4 candidate 2. User clarification: QtPdf 6.14 is part of the
Qt6.12 release composition.

The executor changed only `cmake/next.cmake` and `cmake/tests/next.cmake`:
DomainArchive was added to the Legacy Runtime cyclic RESCAN/direct closure,
and seven concrete Linux test targets were linked through the existing
LegacyRuntimeClosure. Clean configure succeeded with Qt 6.12.0/GCC 16.2.1
after disabling read-only ccache. The clean all-target Linux Debug build
completed 947/947 steps; an incremental follow-up completed 2204/2204.
Independent review accepted the CMake scope and all seven newly closure-linked
targets passed.

Phase 5 CTest completed 619 tests: 602 passed, 14 failed, 3 timed out, exit 8.
The timeout cases were ClassMngrPageManagerTests,
ClassMngrClassDetailsSavePageTests, and ClassMngrSubPrepPageTests. The Linux
Batch 4 candidate-2 evidence passed: Schedule 1/1 with zero changed pixels;
Roster 4/4 with six equal pages; C53 17 pages, 750 students, 30 headers,
used-code audit pass, and zero pixel changes; Speaking Evaluation Standard and
Advanced with equal text/geometry and zero changed pixels. Focused independent
CTest for Schedule/Roster/Speaking passed 3/3. Evidence was retained under the
executor's `/tmp/classmngr-*` directories and the CTest JUnit/LastTest.log.

Before closure, remove only the C44 artifacts generated by this CTest run,
update the Phase 8 public plan/batch/parity records without claiming Windows or
macOS completion, commit the two CMake changes and documentation, and push
`Qt-Rewrite`. Phase 7.5 remains Complete. Phase 8 remains In progress because
the full baseline is non-green and cross-platform/hosted exit-gate evidence is
still pending. Preserve untracked `AGENTS.md`.


## 2026-11-13 — Latest GitHub workflow errors

Deployment github_workflow_repair_20261113 addresses only the newest Actions
run per workflow started today in Asia/Seoul. The latest baseline run was
[43380350555](https://github.com/papercutter0324/ClassMngr-cpp/actions/runs/43380350555)
on Qt-Rewrite, SHA 93e67df91b5c35addeb8d87aa85dcb57e5880803. It failed in two
jobs: Linux ClassMngrSubPrepRosterOutputParityTests::dailyUsesIntensiveMeetings()
and Windows ClassMngrStartupPerformanceTests. Latest Phase 4 layout,
Linux/Windows/macOS release, and C53 runs succeeded. The previous same-day
baseline attempt was cancelled and excluded from repair scope.

The Linux log showed generated PDF BaseFont names
pretendardvariable and pretendardvariable700wght, while the test required
pretendardvariableregular and pretendardvariablebold. Updated
tests/sub_prep_roster_output_parity_tests.cpp to accept each emitted name as
an alias for its distinct regular or bold face and preserve all other PDF
checks.

The Windows log showed CTest terminating the whole target at 240.01 seconds.
Representative startup checkpoints were under 6.3 seconds; no QtTest failure or
in-flight slot was logged. The same target passed on Linux in 60.59 seconds.
The current target contains a C53 child-process guard capped at 180 seconds,
plus preceding slots. Added a Windows-only TIMEOUT 360 for this target in
cmake/tests/platform_and_reports.cmake, leaving other targets and platform
defaults unchanged. This gives the child guard room to report; it does not
establish the stalled slot or guarantee the target will pass.

Independent static acceptance passed and git diff --check passed. The
focused Linux runtime test and full project configure could not run because Qt
6.12+ is unavailable. No hosted rerun, commit, or push occurred. Continue with a
fresh hosted baseline result before claiming runtime acceptance.


## 2026-11-14 — Phase 8/8a gate attempt

macOS candidate `f6b258f1bbb010ec0b7847f81827fd0409832888` is clean at
`/private/tmp/classmngr-phase8-8a-candidate-20261114`; its five fixes match the
shared worktree. The earlier unfiltered CTest was 613/620. Four fixed cases
(#243, #244, #259, #330) pass focused reruns; the final focused run is 4/7,
with #326, #339, and #620 still SEGFAULT. Crash reports show `EXC_BAD_ACCESS`
in Qt stylesheet/StyleChange paths; cause is unconfirmed. C53 passed all 17
pages with zero changed pixels. The final universal Release DMG passed package
and integrity checks, and the package verifier passed 13/13.

Linux and Windows workflow work remains unrun. GitHub auto-review rejected
`github_create_blob` because public source upload was not authorized. No
branch, draft PR, workflow run, or remote ref changed. Next: obtain explicit
authorization to upload `f6b258f` to public
`papercutter0324/ClassMngr-cpp` and open a draft PR against `Qt-Rewrite`; then
run and review Linux/Windows workflow results. Keep both phase gates open.

## Current continuation — 2026-11-20 — Phase 9 P9-13 accepted

Active deployment ID: `phase9_continue_20261118`; route: Heavy. P9-13 Speaking
Evaluation is accepted after independent review. The packaged Next process
opened and closed both report previews, exported the default 25-report ZIP
from a 30-row prepared evaluation, verified the 25 one-page PDFs and expected
content, released all writers, deleted temporary staging, navigated back to
My Workspace, and exited naturally with code 0. Maximum stable app working
set was 214,372,352 bytes. The separate operation peak was 368,545,792 bytes.
Focused validator tests passed 23/23 and independent evidence validation
passed. This reused the P9-12 Release package, so evidence establishes
product-source equivalence, not a fresh exact-tree build. Internal report
asset-session counters are not visible through packaged UIA and are not
claimed.

P9-14 Staff Directory refresh/re-entry and AI batch review is next. Its
discovery must make the AI batch route explicit. Batch 3 remains active
through P9-18; commit each slice and push only after Batch 3 closes. The full
Windows x64 Debug CTest gate remains open because generated
`ClassMngrNext/Resources` access was denied; no ACL changes were made. The
final packaged Release exit gate also remains open. Preserve untracked
`p9-09-integration-output.txt` and do not stage it.

## Current continuation — 2026-11-21 — Phase 9 P9-14 accepted

Active deployment ID: `phase9_continue_20261118`; route: Heavy. P9-14 passed
independent review in two packaged Next Windows x64 Release processes. The
Staff route opened the Campus Staff disclosure using a screenshot-derived
point inside the measured navigation Tree and main window, then verified both
96-row tables against the pinned fixture on activation and re-entry. It
checked exact headers, table dimensions, row identities/names, route and
lifecycle events, and screenshots. The AI route used an isolated
`maximumRosterRows=100` preference, parsed and applied 25 comments from 100
candidates, then verified only rows 0–24 in `col_9` changed. The other 75
candidate rows and all other cells were preserved.

Both processes exited naturally with code 0. Staff stable working set peaked
at 208,056,320 bytes; AI peaked at 214,089,728 bytes; focused validator tests
passed 16/16 and independent validation passed both bundles. Both routes use
the same final 2,407-entry harness inventory and reused the accepted P9-12/
P9-13 Release package. This establishes product-source equivalence, not a
fresh exact-tree build. P9-15 Schedule refresh and language/theme cycles is
next. Batch 3 remains active through P9-18; commit each slice and push only
after Batch 3 closes. The full Windows x64 Debug CTest gate remains open due
to generated `ClassMngrNext/Resources` access denial; no ACL changes were
made. The final packaged Release exit gate also remains open. Preserve
untracked `p9-09-integration-output.txt` and do not stage it.

## Current continuation — 2026-11-21 — Phase 9 P9-15 accepted

Active deployment ID: `phase9_continue_20261118`; route: Heavy. P9-15 Schedule
refresh and language/theme lifecycle passed independent review in one packaged
Next Windows x64 Release process. The isolated profile traversed English/Light
→ Korean/Light → Korean/Dark → English/Dark → English/Light, then performed
two Schedule leave/re-entry refreshes. Seven UIA snapshots and screenshots
showed a 7×8 grid; each matched all 768 schedule entries in the identified
96-class fixture. Before/after snapshots preserved all 17 user tables, with
SQLite integrity and foreign-key checks passing. The process exited naturally
with code 0; maximum stable working set was 221,945,856 bytes and separate
operation peak was 223,498,240 bytes. Focused tests passed 8/8.

The route reused the accepted P9-14 package; product-source equivalence is
established, not a fresh exact-tree build. P9-16 repeated workspace open/close
is next. Batch 3 remains active through P9-18; commit each slice and push only
after Batch 3 closes. The full Windows x64 Debug CTest gate remains open due
to generated `ClassMngrNext/Resources` access denial; no ACL changes were
made. The final packaged Release exit gate also remains open. Preserve
untracked `p9-09-integration-output.txt` and do not stage it.

## Current continuation — 2026-11-21 — Phase 9 P9-16 accepted

Active deployment ID: `phase9_continue_20261118`; route: Heavy. P9-16 passed
independent review for the Phase 9 primary Working Set metric. One packaged
Next x64 Release process performed one warm-up plus 10 measured workspace
close/reopen cycles using the same 96-class/768-schedule fixture. Twelve
dialog opens and 11 closes kept the PID/HWND constant; before/after workspace
rows and schema matched and SQLite integrity passed. The process exited
naturally with code 0. Open and closed Working Set trends were negative, and
the maximum settled Working Set was 235,921,408 bytes. Focused tests passed
25/25 and the final validator passed independently.

Private Bytes increased about 10.8 MB open and 11.2 MB closed and remains an
unresolved secondary trend. Separate Recent Files and tiny/large A/B runs
reproduced it without identifying a leak or owner; no product code changed.
P9-17 large roster editing is active and remains unaccepted. The latest
packaged route completed UIA edits, save, leave/clear, re-entry, persistence
checks, and natural exit 0 on a 100×156 fixture. Snapshot and SQLite checks
passed after the validator was narrowed to ignore only regenerated target
`roster_columns.id` surrogate keys while comparing ordered descriptors; all
other tables remained exact. Memory failed: the matched Class Details
baseline was 237,592,576 B, the post-clear median was 260,894,720 B (+23.3 MB),
and re-entry was 265,035,776 B, above the strict cap. Private Bytes rose
23.7 MB after clear and 28.5 MB on re-entry. This reused the accepted P9-16
package and established product-source equivalence only, not an exact-tree
build. A WPR heap trace could not start because Windows returned
`0xD0000061` (required privilege); no heap owner or leak is claimed. Source
review found a full-roster snapshot and copy on each cell revalidation; a
behavior-preserving move optimization is in progress.

Batch 4 discovery is complete: P9-19 Classes navigation/editor lifecycle,
conditional P9-20 larger successful Schedule Import apply, and P9-21 Private
Bytes diagnostic follow-up. Batch 3 remains active through P9-18; commit each
slice and push only after it closes.

The full Windows x64 Debug CTest gate now passes. An incremental build in the
standard Debug folder succeeded under elevated execution, nine focused visual
capture registrations passed, and full unfiltered CTest passed 620/620 with
zero failures or timeouts. The capture harnesses now use the packaged static
`Inter-Regular.ttf` instead of excluded `Inter.ttc`; the Sub Prep test fixture
keeps its diagnostic vector alive through host teardown. These were test-only
changes, with no ACL changes. See `artifacts/phase9/phase9-debug-build-final-20261121.log`,
`artifacts/phase9/phase9-debug-ctest-elevated-20261121.log`, and the focused
logs under `build/windows-x64-debug/phase9-diagnostics/`.

The final packaged Release exit gate remains open. Preserve untracked
`p9-09-integration-output.txt` and do not stage it.

## Current continuation — 2026-11-22 — P9-17 UIA memory investigation

Active deployment: `phase9_continue_20261118`; route: Heavy. Current policy is
the strict <268,435,456-byte (256 MiB) target and inclusive 367,001,600-byte
(350 MiB) ceiling. In-ceiling target misses must be reported; values above the
ceiling fail. Operation peaks are separate. The 2026-11-21 measurements below
were taken under the 300 MiB ceiling; this current policy still leaves the
later cycle breaches above the ceiling.

The fresh exact-source Windows x64 Release build and package staging succeeded
under `FELT-DESKTOP\wfelt` (`isAdministrator=false`). The route used a 100×156
roster and a 2,421-file inventory (`7066d348…`, at the time). Source/package
checks passed. Its manifest is
`artifacts/phase9/packaged-next-p9-17-large-roster/20261121T161636026Z-e4c97b8587a94fb8bbed1f7e754a01dd/manifest.json`;
the matching build receipt is under
`artifacts/phase9/p9-17-exact-release-builds/20261121T161435659Z-6e5d23d8b27a40f29eb4dcfecb011c6e/`.

Five post-priming baseline medians ranged from 286,707,712 to 287,207,424
bytes, above the target but below 350 MiB. The cold baseline median was
246,300,672 bytes (range 0); its first return was 279,855,104 bytes, exceeding
the cleanup allowance by 33,554,432 bytes. Cycle 2 post-save reached
327,331,840 bytes; under the new ceiling, cycle 4 post-save at 366,022,656
bytes is the first ceiling breach, and cycle 10 reached 480,989,184 bytes.
Returns increased from 305,729,536 bytes in cycle 1 to 460,791,808 bytes in
cycle 9. Nine cycles completed their three edited-value readbacks; cycle 10's
main window closed after Details-tab selection and before final workspace/SQLite
snapshots. The final validator did not run. This route does not pass P9-17.

The row-only action-state query did not stop packaged growth. A diagnostic
100×156 widget A/B ran five cycles each with a success-returning no-op save and
the real platform save path. Both modes preserved the intended reload/save
behavior and ended within 0.5 MiB of their starting process memory. This
offscreen test does not exercise packaged UIA and cannot identify the route's
cause. The standard user's WPR heap trace remains unavailable; no leak owner
is claimed. A UIA/accessibility review and focused diagnostic are pending.

The current P9-17 runner and validator have the revised ceiling and strict
source-delta checks. Their last focused suite passed 28/28; the full-size
diagnostic then changed a pinned test-file hash, so refresh that pin before the
next route. A fresh exact-source receipt/package and completed UIA/SQLite route
are still required. The full Debug 620/620 run predates the row-query change;
the current focused Release roster tests passed, but the full current-source
Debug gate should be rerun after the code is frozen.

Next: finish the UIA/accessibility fault investigation, refresh the test hash,
and run the exact-current-source packaged Release route under the 350 MiB
ceiling. Commit P9-17 only after its route and independent review pass. P9-18
Campus Maps remains next, with Batch 3 push due only after it closes. Preserve
`p9-09-integration-output.txt`; the final packaged Release exit gate remains
open.

## Current continuation — 2026-11-22 — P9-17 fresh observer diagnostic

Active deployment: `phase9_continue_20261118`; Heavy for implementation and
validation, Light for Git. The current Working Set target is below
268,435,456 B (256 MiB); values through 367,001,600 B (350 MiB) inclusive are
target misses, and higher values fail. Operation peaks remain separate.

Startup polling and pre-context child cleanup are in the runner. The focused
P9-17 Python suite passed 33 tests; PowerShell AST parsing and independent
static review passed. Cleanup itself has not been exercised by a runtime
timeout. The reviewer found a separate geometry issue: the full diagnostic
arm failed closed before its first measured cycle at `open-teacher-profile`;
the saved target and owner-window geometry did not intersect, and the runner
did not preserve the exact rectangles or DPI context used by the guard.
A harness-only re-acquire/stable-geometry/diagnostic repair is in progress.

An unchanged generated exact-source helper completed the Windows x64 Release
preflight and build under `FELT-DESKTOP\wfelt` (Medium integrity,
non-admin, interactive Session 1). The build receipt is
`artifacts/phase9/p9-17-exact-release-builds/20261121T200415219Z-0b472b3be96c4ee7b899d4e201879569/release-build-receipt.json`;
source inventory has 2,421 files and tree SHA-256
`df26492c8d242786a73640935dad55d510a0294398af7136dd8e28bd1a80ae99`.
The local unsigned helper required only a process-scoped `RemoteSigned`
setting because the actual user policy is `Restricted`; all persistent policy
scopes remained unchanged. No ACL/registry changes or Windows admin token were
used.

The current matched diagnostic pair is under
`artifacts/phase9/p9-17-uia-observer-diagnostic/20261121T210856196Z-c5b15bd0879a401eb3ace14d79aee5ee/`.
Independent review verified matching source, executable, package, and fixture
hashes; five measured cycles per arm; complete 31/31 memory windows; all target
readbacks and final 156-header/three-target checks; and normal process exits.
Both arms are diagnostic-only and validation was skipped by design. Full arm
Working Set return medians fluctuated from 273.71 to 274.83 MiB and peaked at
281.81 MiB. Reduced arm medians rose from 272.57 to 308.62 MiB and peaked at
314.96 MiB. Every measured cycle median missed the 256 MiB target; no sample
exceeded the 350 MiB ceiling. Both arms failed the cold-return cleanup
allowance by about 21.4 MiB. Working Set slopes were +13.18 MiB/min full and
+28.50 reduced; Private Bytes slopes were +34.30 full and +29.50 reduced.
The PowerShell client is the same process across sequential arms, so client
slopes are not independent. These mixed results do not establish observer
causality or a leak owner; WPR heap tracing still requires an unavailable
privilege.

The inherited P9-14 summary field `stableCheckpointLimitBytesExclusive` is
262,144,000 B and is now labeled as P9-14 metadata; P9-17's target and ceiling
are separately reported at 268,435,456 B and 367,001,600 B. The stable UIA
geometry repair executed successfully in both arms. Product lifecycle and
cleanup-baseline comparability are under investigation before the 10-cycle
acceptance route. Preserve unrelated untracked `p9-09-integration-output.txt`.
P9-17 remains open; P9-18 is queued, Batch 3 push waits until P9-18 closes,
and the final packaged Release exit gate is open.

## Current continuation — 2026-11-22 — P9-17 full acceptance attempt

The P9-17 field-validation change avoids constructing a cell diagnostic string
unless its normalized value exceeds the existing 10,000-unit limit. It keeps
the validation output unchanged, and the exact issue-vector test passes. Focused
Windows Debug test executable passed 17/17; the P9-17 Python source/validator
suite passed 37/37; PowerShell AST parse and `git diff --check` passed.
Independent review verified the five product and six test-only source paths
remain pinned and the allowlist was not broadened. This reduces a supported
allocation-churn candidate, but it has not yet shown a memory improvement.

Fresh current-source Release build succeeded with inventory 2,421 files,
tree hash `10ba5089c373375bba3384ec7a7b29368d877b459a45210e307c159d827743a6`.
Product source hash: `406e0a7f1f4cd55e6ba4666623af8b3cbae35adcb4531cb1cee7ac3fd3527789`;
executable: `4bcd1eb0d85ab0875f11186c6f1605b0752082787d168f10582ce64d79f279c3`;
packaged tree: `929ae44eb15ba1c007b4fe8513f7eb5fe1005cfcc54fe3ce5e608dcd3420df57`.
Receipt:
`artifacts/phase9/p9-17-exact-release-builds/20261121T220154593Z-51b9d67e6f3d460e95f2962e7de9633f/release-build-receipt.json`.

The normal non-diagnostic full-observer route is under
`artifacts/phase9/packaged-next-p9-17-large-roster/20261121T220354368Z-e141c12f9ff140cfacec16dc62afb35c/`.
It completed one priming cycle, five baseline windows, ten measured cycles, and
46 memory windows with 10/10 samples each. All 90 cycle target readbacks and
the final three values matched. Before/after workspace snapshots preserved
SQLite integrity, zero foreign-key errors, schema hash, 17 tables, and only the
three intended roster data changes. The app exited normally with code 0.

Memory acceptance failed. Cycle 6 post-save was 369,496,064 B (352.38 MiB),
2.38 MiB above the inclusive 350 MiB ceiling; 15 settled windows from cycle 6
onward exceeded it. App Working Set peak was 413.64 MiB; Working Set and
Private Bytes trends were +34.819 and +35.117 MiB/min. Cold-return cleanup also
failed: baseline 242,638,848 B versus post-suspension median 265,351,168 B,
with the allowance equal to the baseline. The route and validator exited 1.
No threshold or allowance was changed; no leak owner is claimed.

The standard Windows account was `FELT-DESKTOP\wfelt`, Medium, non-admin,
interactive Session 1. Process-scoped `RemoteSigned` was used; persistent
execution-policy scopes and ACLs remained unchanged. No P9-17 process remains.
The unrelated speaking-evaluation PID 35864 was preserved. Preserve
`p9-09-integration-output.txt`; P9-17 remains open and P9-18 remains queued.
Next: independently review this failed acceptance bundle and analyze why the
five-cycle full-observer diagnostic and ten-cycle acceptance route diverge;
then fix the measured lifecycle/allocation boundary and repeat the exact-source
normal acceptance route.
## Current continuation -- 2026-11-22 -- P9-17 DPI geometry gate

The active memory target is below 268,435,456 B (256 MiB), with values through
471,859,200 B (450 MiB) inclusive accepted as target misses. Operation peaks
remain separate; cold and plateau cleanup gates are unchanged.

A local Windows x64 Release build succeeded under the standard Medium,
non-admin token after the 450 MiB policy and validation-neutral custom-cell
fast path. Focused CTest passed 2/2 targets (27 editor cases plus save use
case); P9-17 Python tests passed 41/41; all 15 source pins matched. Release
receipt:
`artifacts/phase9/p9-17-exact-release-builds/20261122T015622000Z-independent-d7e1352175bb44de8ec5b429e8c45a32/release-build-receipt.json`.
Source tree SHA-256 `8cf6007d4f27464115a3f4999cdc46fdcdeb02b7236b3f6e05ee99741ed6ab9a`.

The normal full-observer route attempt `20261122T015800770Z-95c59e99c12d48c08652c738585e3b49`
stopped before opening the workspace. On eight geometry attempts, UIA target
rect `(5761,1921,616,41)` with HWND 0 was outside the visible measured-process
owner rect `(4600,1441,1040,759)` by 121 px; owner DPI was 96 and system DPI
120. The fail-closed guard correctly did not click. No roster cycles, memory
windows, or DB snapshots were produced, so this attempt gives no P9-17 memory
acceptance result. Geometry evidence:
`artifacts/phase9/packaged-next-p9-17-large-roster/20261122T015800770Z-95c59e99c12d48c08652c738585e3b49/uia/open-teacher-profile-click-geometry-failure.json`.

The runner coordinate mapping is being repaired; preserve fail-closed owner,
PID, visibility, stability, and containment checks. Then rebuild/receipt and
rerun the normal full-observer 10-cycle route. Keep the 256 MiB target, 450 MiB
ceiling, operation peak budget, and cold/plateau cleanup gates. P9-17 remains
open; P9-18 remains queued. The user-directed memory-policy commit `c3409dfe`
is pushed; push Batch 3 after P9-18 closes. Preserve untracked
`p9-09-integration-output.txt` and unrelated PID 35864.

## Historical continuation -- 2026-11-22 -- P9-17 named-account helper gate (superseded)

The active normal-use policy remains a strict 268,435,456 B (256 MiB) target,
an inclusive 471,859,200 B (450 MiB) ceiling, unchanged cold/plateau cleanup
gates, and the separate operation-peak budget. The previous completed route
stays below the new ceiling only by sample reclassification; its cleanup gates
fail, so P9-17 is still unaccepted.

The UIA runner repair sets/restores Per-Monitor-V2 context for UIA and Win32
bounds, hit-tests a handle-less target to correlate a visible same-process
popup host, and preserves containment, stable-read, and no-click guards.
P9-17 validator tests passed 39/39 and PowerShell AST parsing passed. The
independent Tester found no persisted artifact for the executor-reported
geometry-only probe; the synthetic/source-level tests do not establish live
popup correlation. The full route must provide current-source runtime evidence.

The standard-user exact-source Release helper refused before CMake because this
tool token is `Felt-Desktop\CodexSandboxOffline` (SID ending `-1003`), while the
helper requires `FELT-DESKTOP\wfelt` with a standard non-admin token. Refusal
evidence is under
`artifacts/phase9/p9-17-exact-release-builds/20261122T025721240Z-uia-dpi-repair/`;
the read-only source inventory there has 2,421 files and SHA-256
`a37e53106cae43bf2e09edb3a285c4ec17a78aacaf5aa1b66baa5c423ab57203`, not a
build receipt. No CMake or packaged route ran. Elevated VS Code is not a valid
workaround; use the required standard desktop identity, preserve the exact
helper, and do not substitute an undocumented receipt path.

The memory-policy commit `c3409dfe` remains pushed to `origin/Qt-Rewrite`.
Current P9-17 source, runner, tests, and docs remain uncommitted pending the
route and cleanup gates. P9-18 remains queued and Batch 3 push waits until
P9-18 closes. Preserve untracked `p9-09-integration-output.txt` and unrelated
PID 35864.

## Current continuation -- 2026-11-22 -- P9-17 generated resource access gate

The P9-17 builder now uses receipt schema v2 and measures token elevation,
Administrator role, integrity RID, interactivity, process session, active
console session, identity, and SID. The current standard token passed these
checks; the prior `FELT-DESKTOP\wfelt` name requirement is superseded. The
runner and validator bind build, observer, and measured app identity/session
facts and preserve exact source/package provenance. Focused validation passed:
49 combined Python tests were reported by the Executor; the independent
validator run passed 45/45, both PowerShell AST parses passed, and 12 extracted
route-side JSON type/count cases passed. The receipt rejects bool/string/float
exit-code coercion and binds exact integer `sourceFileCount` to the inventory.

Exact-source build attempt
`20261122T042948942Z-f752a6df2de74ea98db790e95370fc9c` passed the token/session
probe and captured 2,422 source files (tree SHA-256
`8eb69079280b8163f31571e44a140b2735475a03f6be4e2c890a48c3ff64382e`), then
stopped before CMake while recursively inventorying
`build/windows-x64-release/generated/ClassMngrNext/Resources/assets` with
Access Denied. No build receipt, package, route, or memory samples exist for
this attempt.

Read-only ACL diagnosis found the parent `ClassMngrNext` directory accessible
and granting `CodexSandboxUsers` Modify, but listing and reading the DACL of
`Resources` are denied; the `assets` descendant is also inaccessible. The
blocked DACL/owner could not be verified. `cmake/next_resources.cmake` hardcodes
the resource root below the standard Release build tree with no documented
override. No ACL, ownership, or execution-policy changes were made and no
elevated build was attempted. Continue when a standard non-admin execution
context can read the existing subtree; keep the standard build path and the
receipt's actual identity/session evidence.

P9-17 remains open, P9-18 remains queued, and Batch 3 push waits until P9-18
closes. Keep the 256 MiB target, inclusive 450 MiB ceiling, cleanup gates, and
operation budget unchanged. Preserve `p9-09-integration-output.txt` and
unrelated PID 35864.

## Current continuation -- 2026-11-23 -- P9-17 cleanup gate failure

The exact-source Release build and matched four-arm default-process-heap
diagnostic completed under the guarded standard account (SID ending `-1001`,
Medium non-admin, Session 1). Receipt:
`artifacts/phase9/p9-17-exact-release-builds/20261122T180453000Z-p9-17-ps51-indexof-fix/release-build-receipt.json`.
Source SHA-256 is
`494774b15999c3930437822f644996cb677c1a128fdb4d76a5bd586bd10e0450`, executable
SHA-256 is `c740d87cc456b3e176d168a753c1625518e44a40230777ae8c4db3ea40650ebf`.

The four-arm diagnostic at
`artifacts/p9h/20261122T180803249Z-af39be17f4094fb7ac18a6084bbb394a/comparison-manifest.json`
is diagnostic-only and all parity/heap checks passed. Full UIA adds about 16 MiB
by measured cycle 5; reduced UIA still grows about 41 MiB. Post-delete heap
allocation drops about 4.2 MiB each cycle, but these counters are not Working
Set and do not identify an owner. The P9-17 suite passed 57/57 and the updated
PowerShell 5.1 runner passed parser and ordinal-IndexOf runtime checks.

Fresh normal Release acceptance run:
`artifacts/p9a/20261122T182512489Z-ac354e0c5a4e4903a5658c033fbbbf0c/manifest.json`.
It completed 10 cycles naturally; SQLite integrity, foreign keys, and the three
target cell changes passed, as did sidecar/temp cleanup. Of 460 Working Set
samples, all passed the inclusive 450 MiB ceiling (max 382,664,704 B), while
370 missed the strict 256 MiB target. Operation peak was 388,730,880 B, below
the 512 MiB advisory limit. Cold cleanup failed by 23,060,480 B: baseline
median/range 242,814,976/0 B versus first-return median 265,875,456 B. The
fail-fast validator did not emit plateau analysis; raw-sample reproduction
shows all ten cycle-return medians above the 271,859,712 B plateau upper bound,
with fitted change 87,881,541.8 B versus a 270,336 B envelope. P9-17 remains
open; no allowance or gate was changed.

Two non-memory runner failures were preserved: the deep diagnostic output root
exceeded classic MAX_PATH, and the shallow-root retry exposed a PowerShell 5.1
`String.Contains` overload. The runner now uses ordinal `IndexOf`; the final
diagnostic uses the shallow `artifacts/p9h` root. An elevated WPR preflight was
requested, but the RunAs operation was canceled before elevation; no trace,
IFEO setting, or registry change was made.

Next source candidate: reuse the prepared `roster_data` INSERT in
`RosterRepository::writeRoster` rather than preparing per cell. Treat it as a
testable memory-churn hypothesis. Build and acceptance must be repeated against
the resulting exact source; commit only after P9-17 closes, then continue P9-18
and push Batch 3 after both slices close. Preserve untracked
`p9-09-integration-output.txt` and unrelated PID 35864.


## Current continuation — 2026-11-25 — Phase 10 through Candidate 14

Deployment ID: `qtphase10-20261125`. The user directed us to stop after the current Candidate 14 and asked that completed candidates be marked. Candidate 14 is complete for current-source Linux evidence; Phase 10 remains In Progress and is paused here. Do not start Candidate 15 until the user resumes.

### Candidate state

See the [Batch 1 tracker](../plans/qt-rewrite-heavy-route-plan/Current-Slice-Batches.md) for the concise status list. Candidates 1–3 have focused Linux verification. Candidate 4's current-source C53 pair is complete but the page-break/product disposition remains open. Candidates 5–10 have focused Linux evidence; cross-platform behavior is open. Candidate 11 is partial because the full installed Next app/runtime was not staged. Candidates 12–14 are requalified/fixed on Linux, with other supported platforms still open. Candidates 15–20 have not started; Candidate 19 remains the trigger for next-batch discovery.

### Candidate 12 — My Classes

Fresh source-bound 96-class captures used production fonts across English/Korean and light/dark. Fixed Next grade-tab elision, hid the empty status label while retaining visible empty/error messages, and aligned the combined header-content gap to the Legacy 24 px value. The selected tab top is y=129 in all four pairs; historical accepted typography, selector density, schedule text, and Korean room-label differences remain. Focused status/tab CTests passed independently. Latest evidence: [capture report](../artifacts/phase10/p10-b1-c12-linux-my-classes-20261125T104422Z-header-gap-fb5828ab/manifest.json) and [final independent review](../artifacts/phase10/p10-b1-c12-header-gap-final-independent-review-20261125T104803Z-fb5828ab/report.md). Limits: Linux offscreen only; empty-state screenshots and forced grade-tab overflow were not reviewed.

### Candidate 13 — Schedule display

Fresh Linux source-bound matrix verified toolbar geometry, three display modes, row/overflow behavior, Intensive elision/accessibility, and focused Testing assignments. Next now sizes the plain Testing assignment row from its translated wrapped text and actual width; the room label is localized through the existing full-message catalog key. Focused page/capture CTests passed independently. Extreme 256-character Regular/Testing strings clip in both routes; Next retains full text in DisplayRole/accessibility/tooltips, and this compact-row behavior is accepted. The Korean Testing label is localized in Next, and Next can reach the 96-class bottom rows while Legacy has no scroll range in the captured viewport. The prior toolbar placement, Intensive compact typography/elision, and glyph-rendering differences are accepted; only Next exposes Print/Import through Preferences. Evidence: [final row-fit/localization captures](../artifacts/phase10/p10-b1-c13-korean-room-prefix-20261125T121321Z-fb5828ab/report.md), [independent review](../artifacts/phase10/p10-b1-c13-korean-room-prefix-independent-review-20261125T123000Z-fb5828ab/report.md), and [long-label stress disposition](../artifacts/phase10/p10-b1-c13-wrap-stress-independent-review-20261125T124500Z-fb5828ab/report.md). Cross-platform rendering and extreme Regular/Testing interactive behavior remain open.

### Candidate 14 — Schedule Import preview

Fresh Legacy/Next Linux captures showed the compact Next Meeting times column clipped at the initial horizontal position. The model now supplies complete strings through DisplayRole, ToolTipRole, and AccessibleTextRole; horizontal scrolling and compact layout remain. The deterministic first typed overlap pair now passes through validation and appears in a localized status with both classes, weekdays, and time ranges. Apply remains disabled for conflicts. Updated only the five translation catalogs plus their Phase 4 inventory records. App-state validation, Legacy import dialog, and Next integration CTests each passed independently; 56 source captures were hash-validated. Evidence: [implementation report](../artifacts/phase10/p10-b1-c14-preview-access-conflict-20261125T133418Z-fb5828ab/report.md) and [final independent review](../artifacts/phase10/p10-b1-c14-preview-access-conflict-independent-review-20261125T135300Z-fb5828ab/report.md). Windows/macOS and live screen-reader/tooltip interaction remain unverified.

### Resume point and constraints

Resume at Candidate 15, Teacher Profile visual disposition. Keep all existing uncommitted worktree changes. Candidate 4's product disposition, Candidate 11's installed-runtime completion, cross-platform C1–14 evidence, Candidates 15–20, and the Phase 10 exit gate remain open. No commit, push, or remote workflow occurred in this continuation.


## Current publish continuation — 2026-11-25

After pausing Phase 10 at Candidate 14, the user authorized staging, committing, and pushing the current Phase 10 candidate changes as one commit. A read-only inventory found 49 modified tracked paths (3,258 insertions, 191 deletions), zero staged paths, and no nonignored untracked files. The branch is `Qt-Rewrite`, tracking `origin/Qt-Rewrite`; both refs were at `fb5828ab` with zero ahead/behind at inspection. Ignored `artifacts/` and `build/` trees are not part of the commit. The candidate and Phase 10 open-gate status is unchanged; see the tracker and prior Candidate 1–14 handoff above. The commit and remote result are reported in the publication handoff.

## 2026-11-27 — Phase 10 Candidate 38 Windows x64 completion

Deployment `p10_c38_finish_20261127` completed on Heavy after the user directed us to finish Candidate 38, commit, push, and stop. Branch `Qt-Rewrite` is pushed and even with `origin/Qt-Rewrite`; the index is clean.

- Source/evidence commit: `0cdfe7a0f251f037e6651f74de7234ce3164c6ef` (`Phase10 - Fix Speaking Evaluation capture fonts`). It contains the capture-fixture font correction and four C38 English/Korean light/dark screenshots with manifest, hashes, and visual review.
- Phase documentation commit: `f1ae576cc3d41037d573529bf5da2f5398f99313` (`Phase10 - Record Windows x64 Speaking Evaluation acceptance`). It marks C38 complete, leaves C39 queued for resume, and records C38 history in the Phase 10 progress log.
- Verification: standard Windows x64 Debug target build passed; CTest #332 passed exactly 11 selected page slots; CTest #261 passed separately. Independent review confirmed capture hashes/readability, 1,769-input stability, and restoration of all 29 shared C39/C40 outputs.
- Run report: `artifacts/phase10/p10-win-c38-speaking-evaluation-core-20261127/run-report.md`. C38 limits are synthetic Windows x64 offscreen evidence only; no native-window, physical-printer, or pixel-parity claim.

On resume, continue with Candidate 39. No C39 work started here. Next-batch discovery remains due at Candidate 52. Preserve remaining untracked C34–C37 captures and C33 evidence; they were not staged. Phase 10 and Phase 9 remain In Progress.

## 2026-11-27 — Phase 10 macOS requalification of Candidates 34–38

At the user's direction, requalified the completed supplemental Windows x64 Candidates 34–38 on current macOS source HEAD `ebb3950b1d45f8957a54c3d46cc955f63bd12aed`. The standard `macos-clang-debug` build completed 152 Ninja steps for 18 targets. Selected CTests and filtered slots passed: C34 registrations 6/6; C35 19 slots; C36 10 slots plus six support registrations; C37 primary plus five support registrations; C38 11 slots plus the startup boundary. C34's Calendar page CTest reported one diagnostic-only probe skip, disclosed in the report.

Independent evidence review accepted 80 synthetic offscreen PNGs across the candidates and eight C37 PDFs. Each PDF was one page with expected fixture text; each page raster exactly matched its preview crop. The 18 executables contained arm64 and x86_64 slices, but runtime evidence is arm64 only. Source hashes remained stable, no product/test source changed, and the pre-existing build outputs were restored. The audit noted that the C35/C36/C38 correct-working-directory rerun hash comparison is not independently reconstructible from the archived package because paired rerun hash lists are absent. This does not invalidate the passing tests or packaged captures.

Full report, exact commands, logs, capture manifest, and checksums are in `artifacts/phase10/p10-macos-c34-c38-followup-20261127/`. This supplements the Windows x64 slices; it does not establish x86_64 runtime, native AppKit behavior, physical printer output, cross-host pixel parity, full-suite health, or Phase 10 exit acceptance. No commit or push was requested or performed. Candidate 39 remains the next queued slice; Phase 10 and Phase 9 remain In Progress.

## 2026-11-27 — Phase 10 Candidate 39 macOS follow-up

After the user authorized publication and continuation, commit `89c9abad70253ad028fab93225cf64a8e0dd43fa` (`Phase10 - Record macOS C34-C38 verification`) was pushed to `origin/Qt-Rewrite`. C39 is the next supplemental Windows x64 slice. On the macOS host, the nine C39-related universal test executables were already up to date in `build/macos-clang-debug`; an explicit pipefail-enabled nine-target build command exited 0, with no compile/link steps. All five C39 policy CTests and three provider/voice parity CTests passed; all 11 selected Speaking Evaluation page slots passed individually. The current-source capture slot produced 16 files with expected names/dimensions. The executables contain arm64 and x86_64 slices, but actual test runtime was arm64 only. No browser, AI provider, or network call was made.

Independent review verified all CTest and QtTest results, 2,354 input hashes, all capture inventory hashes and dimensions, and restoration of all 29 prior build capture files. The captures have 0/16 hash matches to the old C39 README images; review found the current page's Reports controls (a later C40 feature) and Korean 25-candidate cap copy (consistent with the current C39 contract). The C39 README disclaims pixel parity, and independent source/history review accepted these as expected content evolution; no C39 product defect is indicated. Full report: `artifacts/phase10/p10-macos-c39-ai-comments-20261127/VERIFICATION-REPORT.md`.

The active batch still requires Windows x64 C39 evidence. The GitHub integration exposes no manual workflow-dispatch operation, and `gh` is unavailable in the host environment. No workflow was run; the only existing workflow would run the broad Refactoring Baseline matrix and does not retain C39 PNGs. On resume, continue C39 using a valid Windows x64 runtime or dispatch-capable authorized workflow surface. Phase 10 and Phase 9 remain In Progress; no C40 work started.
