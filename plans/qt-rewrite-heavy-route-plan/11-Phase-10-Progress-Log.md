# Phase 10 — Progress Log

Read the [Phase 10 plan](11-Phase-10-Visual-Behavioral-and-Cross-Platform-Parity.md)
for current status, requirements, and contracts. This file is the historical
progress record for Phase 10; do not put dated progress updates in the plan.

### 2026-12-04 - C68 and C70 live Windows workflows accepted

C68 passed on the current-source isolated Windows x64 workflow. The standard
Debug target `ClassMngrSpeakingEvalBatchReportServiceTests` built, and the
focused `windowsPowerPointScriptUsesMsoTriStateValues` QtTest passed. The
PowerPoint handoff used Office `MsoTriState` values, kept the owned app visible,
opened the report window, and retried only `RPC_E_CALL_REJECTED` during `Quit`.
The app showed “Reports created successfully”; the ZIP contains 25 non-empty
PDFs from StudentAA through StudentAY. Archive size is 6,109,759 bytes and
SHA-256 is `B3FE8C0C7E3DAEB87F103156EBCB86C732582767B4D9C43F5B797FA861EBA4E7`.
See the [C68 evidence package](../../captures/next-c68-speaking-evaluation-powerpoint-20261204/README.md).

C70 passed on the current-source Windows x64 workflow through the production
Qt URL/folder adapter. A loopback HTTP listener received the unique request
with a Firefox user-agent; the unique HTTPS URL opened in Firefox; and Explorer
showed the full path of the isolated proof folder. See the
[C70 evidence package](../../captures/next-c70-windows-default-handlers-20261204/README.md).

C68 and C70 are accepted on these scoped Windows criteria only. Phase 10
remains in progress; C71-C76 and the broader exit gate remain outstanding.

### 2026-12-03 - C74-C76 native macOS UI observation attempt blocked

The requested native macOS observations for C74-C76 remain uncollected. The
Computer Use app-state call rejected the executable path, then timed out on the
`.app` bundle path. A Computer Use inventory showed the app stopped. The
current-source app was prepared with an isolated temporary home/settings root
and a disposable eight-class workspace; a Qt 6.12 path probe confirmed its
QStandardPaths locations resolve inside that temporary root. Launching the
original bundle with `/usr/bin/open -n` returned exit code 0, but no process
remained. A temporary bundle copy with a unique ID and `LSEnvironment` passed
plist validation; its Computer Use app-state call remained pending for over 15
minutes and was interrupted. A final inventory and process check found no
ClassMngrNext process. No screenshots were returned, no UI input or preference
changes occurred, and no product/test source or build was changed.

C74-C76 remain open for native macOS observations and their Windows ARM64 and
Linux GCC rows. This is an unavailable observation, not a product failure.
See the [2026-12-03 C74-C76 attempt package](../../captures/next-p10-macos-c74-76-ui-20261203/README.md)
and isolated runtime receipt at
`/private/tmp/phase10-c74-c76-macos-ui-20261203T063644Z-51039/setup-receipt.json`.

A further user-directed retry used CUA_REPL against the isolated bundle. The
app inventory showed the original app stopped; selecting the isolated bundle
timed out with `Computer Use server error -10005: timeoutReached` after about
20.5 seconds. No app state, screenshot, or UI input was obtained. A read-only
process check at 2026-12-03 11:10:44 UTC found no `ClassMngrNext` process, so no
cleanup was required. The native observations remain outstanding; see the
same [attempt package](../../captures/next-p10-macos-c74-76-ui-20261203/README.md).

A later user-directed retry checked for existing processes, then called
Computer Use with the isolated bundle ID
`com.PaperCloud.ClassMngrNext.IsolatedP10C7476`. The app was rejected as
`Invalid app`; the inventory did not list the isolated copy. A read-only
process check found no `ClassMngrNext` process. No UI state, screenshot, or
input was obtained. C74-C76 remain open; see the same attempt package.

### 2026-12-03 - C67 live native printing accepted

C67 is accepted on the live current-source Windows x64 print workflow. The
isolated Next app opened the catalog fixture PowerPoint Shortcuts
(document_guides_powerpoint_shortcuts, printing enabled) and displayed the
Print from ClassMngr - PowerPoint Shortcuts dialog. The printer field showed
Microsoft Print to PDF; submitting the job opened the Windows Save Print
Output As dialog. Its filename field was set to the absolute isolated path
D:\Git\ClassMngr-cpp\build\computer-use-test\profiles\next\outputs\c67-powerpoint-shortcuts.pdf.
The output was absent before the print action and was created at that path
after Save.

The checkout was branch Qt-Rewrite, HEAD
d01f1a7f5e6991bcf86d91e4ef5dd7ba84381411. The staged current-source
ClassMngrNext.exe SHA-256 was
0D619E79133701E588140F9EADA547F333026659FC981AE1219A1FFB924C4AE4.
Fresh launch record profiles/next/launch-record.json records the launcher
and child PIDs, the staged executable, and settings, AppData, temp, user
profile, and home roots under the isolated test profile. Its
inputIdleObserved field was false; no UI input was sent until the exact
process-backed app window was returned and its initial setup screen was
captured.

The PDF is 3,925,172 bytes, begins with %PDF-1.7, and has SHA-256
FEEE29B0F8089CDB77C892FB2CB181CB7CF2D87C2F8282C0631E463B91D61B57.
Poppler pdfinfo reports three A4 pages and producer Microsoft: Print To
PDF. All three pages were rendered with Poppler at 90 dpi and visually
reviewed; the PowerPoint Shortcut Guide title, section headings, shortcut
tables, and page numbers are readable without clipping. The isolated PDF
itself remains in the generated runtime; the evidence package preserves its
hash/details and all three rendered page images. No physical printer was
tested. No product code changed and no tests were run.

See the [C67 evidence package](../../captures/next-c67-native-print-computer-use-20261203-r1/README.md).
C68 is next in the ordered Computer Use queue; the C67 acceptance does not
close the remaining Phase 10 UI candidates or exit gates.

### 2026-12-02 - macOS arm64 follow-up for C71 and C74-C76

The standard `build/macos-clang-debug` universal Debug configuration built
`ClassMngrNext`, Bootstrap, Calendar, and Schedule test targets at HEAD
`6cf1fca728206c5d882f7c0e696d6e6c9670de71`. The build used the checkout's
pre-existing user-owned `CMakeLists.txt` worktree edit; that edit was preserved
and excluded from the candidate commit, so this is not a clean-checkout build.

The initial macOS arm64/offscreen `preferencesMenuRouteVisualCapture` failed
`generalRosterControlsFit` in English/Korean × light/dark. The four General
images showed the Max Rows spinbox and Rows to Display combo text clipped at
680×620. Production now derives a Mac content minimum from the roster controls'
font and native-style frame metrics, applies it after translation, and includes
the optional PowerPoint data-access notice. The capture test keeps Windows at
680×620, retains the fit assertion, and checks parent containment and Mac
minimum sizing. Independent verification passed the focused Bootstrap,
Calendar, and Schedule CTests (3/3) and all four General/Appearance data rows;
the direct QtTest run was 6 passed, 0 failed. The eight final captures are
readable at content-derived heights from 647 to 666 pixels. This is Qt's
offscreen macOS arm64 evidence, not native-screen evidence.

C71 remains open: although the built app contains both `arm64` and `x86_64`
slices, `arch -x86_64 /usr/bin/true` returned `Bad CPU type`; no translated
process ran. The Computer Use inventory reached the Mac host once, but later
app-surface calls returned `bootstrapTimedOut`; no app was launched and no UI
input was sent. C74-C76 remain open pending native macOS UI observations and
the Windows ARM64/Linux matrix rows. Phase 9 and the Phase 10 exit gate remain
open. See the [macOS partial-evidence package](../../captures/next-p10-macos-c74-76-arm64-20261202/README.md).

### 2026-12-02 - C78 QSettings dialog-directory identity accepted

C78 is accepted for shared settings identity setup and isolated directory
preference persistence. Production now sets organization `PaperCloud` and
application `ClassMngr` immediately after `QApplication` creation and before
constructing `ApplicationBootstrap`. The regression test calls that same
setup, uses `IniFormat` with temporary user/system scope paths, writes
`file-dialog/directories/teacher-profile` through the default adapter, and
confirms a fresh default `QSettings` and a new default adapter read the stored
value. It restores identity, format, and paths; the retained INI contains only
the expected key/value. No registry or profile data and no Computer Use were
involved.

The focused adapter test target and production `ClassMngrNext` built, and
focused CTest passed 1/1. The independent Tester reran the builds and test
successfully; elevated access was required because sandbox FileTracker access
was denied. `git diff --check` passed. See the [C78 evidence
package](../../captures/next-c78-qsettings-dialog-directory-identity-windows-x64-20261202/README.md).
The full GUI picker was not relaunched after the change, so acceptance covers
identity and isolated persistence only.

C77 and C78 complete the currently identified local Windows x64 candidates
that do not require Computer Use; no new next local candidate is identified.
C67/C68 and the remaining C70 UI observation require Computer Use. C71-C76
remain open for the specified current-source platform/hosted runtime or
cross-platform UI evidence. Phase 9 and the Phase 10 exit gate remain open.

### 2026-12-02 - C77 Schedule header fit accepted; C78 discovered

C77 is accepted on the focused Windows x64 header-fit criteria. At header
viewports at or below 700 px, Next now sizes Day to 125 px, Time to 95 px,
Room to 68 px, Schedule Type to its contents, and lets Class / Teacher stretch.
A deferred resize handler reapplies compact sizing after the layout settles.
The focused test loads all six packaged Inter weights through `ResourceLoader`,
applies English normal 14 pt through `FontSizePresenter`, and confirms Qt
resolves Inter before asserting header fit.

Independent verification passed the incremental standard Debug build, focused
CTest 1/1, and capture harness (exit 0). Access to generated packaged resources
required elevated filesystem access because standard processes could not read
them; the verification passed under that required access. The fresh
[C77 evidence package](../../captures/next-c77-schedule-header-fit-windows-x64-20261202/README.md)
contains 21 manifest scenarios, 29 images, and 35 checksum entries. Its four
1024x720 Next captures report a 755x688 PageHost at x=269, 627 px card, 599 px
table, and 587 px header viewport, with no horizontal scroll and all headers
fitting. Legacy/Next pairs cover English and Korean light/dark. The package
reserves blank shell geometry based on C56; it does not render the production
sidebar or menu. Existing 1024x768 Schedule and Calendar evidence remains valid.
The earlier 2026-12-01 package is retained as diagnostic only.

C78 is the next non-Computer-Use candidate and has not started. C61/C62 host
captures reported a Next `QSettings AccessError` for dialog-directory
preference persistence. Discovery attributes it to `ApplicationBootstrap::run()`
setting application name `ClassMngr` without an organization name before
composition; Legacy and `SettingsManager` use `PaperCloud` / `ClassMngr`, which
the default `QSettings()` adapter depends on. The adapter checks write status.
Proposed bounded acceptance: set the production organization identity to
`PaperCloud` before composition; test the default adapter's round trip under
temporary INI paths using that identity, including a fresh adapter read,
unchanged key names, and no host registry access; then run the focused standard
build and CTest. No C78 code, tests, or builds have run.

C67/C68 and C70-C76 remain open as recorded, as do the unresolved platform and
Phase 10 exit gates. Phase 9 remains incomplete.

### 2026-12-01 - C61 isolated workflow retry passed; C62 retry next

The user requested retries of C61–C63 using the dedicated Computer Use runtime.
C61's published workflow gates passed through the isolated Next UI: Save As
created a profile that reopened successfully, Export created a byte-identical
profile output, and the app discovered and restored a seeded interrupted-
recovery candidate. C61 is accepted on these scoped workflow gates. See the
[C61 retry evidence package](../../captures/next-c61-live-computer-use-20261201-r2/README.md).

Two separate UI/persistence observations remain recorded. The Export dialog
initially labeled its action `Open` with an empty filename, then changed it to
`Save` after a filename was entered; the save succeeded, source configures
`QFileDialog::AcceptSave`, and Phase 10 does not define this button-label state
as a criterion. The app also reported `QSettings AccessError` when remembering
the file-dialog directory. The directory-preference adapter uses default
`QSettings` outside `CLASSMNGR_SETTINGS_ROOT`; a read-only post-run check found
no successful write under `HKCU\Software\PaperCloud\ClassMngr`. This remains
an unresolved preference-persistence/isolation issue, separate from C61's
published gates.

The recovery candidate was seeded and restored; the run did not generate a
recovery artifact through a live crash/interruption. The Phase 10 gate requires
exercising the recovery workflow and does not require crash-time artifact
generation. No OS-wide filesystem tracing was performed; observed app and
workflow artifacts stayed under `build/computer-use-test/profiles/next/`.
The Next launch record named the expected staged executable, and the app and
launcher were confirmed stopped after the run.

C62's user-requested retry using the dedicated runtime is next. C63 remains
unaccepted after its prior attempt and is pending. C64–C68 remain as previously
recorded; the Phase 10 exit gate remains open.

### 2026-12-01 - C62 signature-image picker retry passed; C63 retry next

C62's published workflow passed in both isolated Next and Legacy: cancel the
picker, select the dedicated signature fixture, observe its preview, save the
disposable profile, and close/reopen that profile with the preview intact. C62
is accepted on these scoped gates. See the [C62 retry evidence package](../../captures/next-c62-signature-picker-computer-use-20261201-r2/README.md).

The Legacy profile grew from 622,592 bytes (SHA-256
`DADD8DCFB7ABBBB291E5975286413CF1C489C793C8E640D33C181112DF38835F`) to
626,688 bytes (SHA-256
`131133D01E60E8B44D3E3845BE049BE2B5EAA309BBCFA61AA74B4CF4BFCD0400`) after
signature save; its source fixture remained unchanged. The final Next profile
is 626,688 bytes (SHA-256
`57C7CFFB184FC746F57FAA1D6838D759676718DA2D1F4BFAED211F777798B8DD`). Its
pre-open hash was not captured, but the pre-selection screenshot shows an empty
signature preview; the independent reviewer found no acceptance gap. Both
fixture copies are 6,338 bytes with SHA-256
`2DD91BA9A4C5622835CF3D7CFD209F6AEF82E79A9EB691A4FE31C9A6CFEB27DE`, and the
source profile remained unchanged.

Next reported a QSettings AccessError when remembering the picker directory;
Legacy showed no corresponding warning. The default QSettings preference
adapter is separate from the isolated settings root. Read-only post-run checks
found no files in either host PaperCloud AppData directory and no
`HKCU\Software\PaperCloud\ClassMngr` key. The first Legacy screenshot was
misbound to VS Code, but no profile input occurred; the confirmed child was
closed and a fresh isolated Legacy launch was targeted before input. All
launcher and app PIDs were stopped after the run. The 17-file package manifest
and both JSON files passed independent review. No automated tests were run.

At the end of C62's retry, C63 remained unaccepted after its prior blocked
attempt and the dedicated-runtime retry was next. C64–C68 remained as previously
recorded. The Phase 10 exit gate remained open.

### 2026-12-01 - C63 Windows Teacher Birthday popup placement passed

The user's requested C63 retry observed the Birthday calendar popup live in both
isolated Next and Legacy on Windows. Both popups appeared immediately below the
Birthday field with aligned left edges and no clipping. The published C63 gate
requires actual Windows popup placement; it defines no numeric placement or
style tolerance. C63 is accepted on this scoped gate. See the [C63 retry
evidence package](../../captures/next-c63-birthday-popup-computer-use-20261201-r2/README.md).

Next's popup measured 415x246 and was translucent; Legacy's measured 242x197
and was opaque. Both overlapped the Connectivity card. These visual differences
are recorded without a style-parity criterion. Legacy Escape dismissed the
popup and Birthday remained Not set. Next dismissal and discard were not
verified after the Computer Use user-input guard. A Next click hit the
clear-icon, changing the Birthday value in memory from February 2 to Not set;
December 2 was later observed during the guarded interval. No tester
date-selection input or Save was sent, the disposable workspace hash remained
unchanged, and the Next process later stopped. No verified Escape/Discard click
is claimed. This close-state limitation is separate from the accepted popup-
placement gate.

Both 622,592-byte disposable workspace copies remained at source SHA-256
`4EFC8065FE054BC5D35E79629DA7FC300E8E699306C3B57DF6A1D427F091B108`. The
host PaperCloud AppData directories contained no files, the HKCU product key
was absent, and all app/launcher processes stopped. The package contains 16
integrity-checked payloads; all five JSON files parsed successfully. No
automated tests were run. C67 remains blocked and C68 remains queued; C64–C66
remain accepted and C69 has not started. The Phase 10 exit gate remains open.

### 2026-11-30 - User-directed C61 deferral; Candidate 62 current

The user directed that C61's remaining Windows profile-dialog workflows be
deferred to the end of Phase 10 so independent candidates can proceed. C61 is
not accepted: Save As, Export, and interrupted recovery remain mandatory before
the Phase 10 exit gate can pass. Candidate 62 is now current; Candidates 63–76
remain queued in the existing active batch. Do not create a next batch before
discovery is due at C75, and do not interpret this sequencing exception as
removing C61 from Phase 10.

### 2026-11-30 - C61–C63, C67–C68 deferrals; C64–C66 accepted; C69 next on resume

The user directed that UI-dependent candidates be deferred to the end of Phase
10 while work that can be fully verified now proceeds. Candidates 61–63 remain
unaccepted and mandatory before Phase 10 exits. C64–C66 are accepted on their
scoped criteria. C67 was deferred as UI-dependent. C68 is deferred after the
failed COM activation, and the user directed a handoff and stop; C69 is next
on resume and has not started. The prior C61 and C62 build/UI attempts did not
qualify their outstanding workflows. For C63, offscreen captures can establish
popup content and layout, but not its actual Windows desktop position.

The focused C64 offscreen test passed 3/3 (exit code 0). The full SchedulePage
executable reported 17 passed and 2 failed (exit code 2):
`plainTestingAssignmentRowsFitAndResizeWithAvailableWidth` and
`qtFontFamilyAdapterComposesScheduleFallbackByPlatform`. No pre-change baseline
proves whether these failures are attributable to C64; do not label them
unrelated or environmental. The independent review accepted C64 only against
its scoped criteria. See the [C64 evidence package](../../captures/next-c64-schedule-hover-order-windows-x64-20261130/README.md).

C65 is accepted for the scoped Legacy and Next Schedule Import review
accessibility criteria. Its focused Next and Legacy tests each passed 3/3
(exit code 0), and the full Legacy executable passed 62/62 (exit code 0). The
full Next executable reported 17 passed and 2 failed (exit code 2):
`timeoutAndCanceledLateParseResultsAreDiscarded` and
`bootstrapScheduleImportUsesSessionGatewayAndRejectsUnavailableGateway`. No
pre-change baseline establishes their cause; keep both failures unresolved.
The reviewed Next cells expose accessible and tooltip text, and Tab now leaves
the grids so keyboard traversal reaches the review table. Separate delegates
fix the editor-ownership warnings. The Legacy color button was already
accessible; the candidate adds a keyboard test for it. See the [C65 evidence
package](../../captures/next-c65-schedule-import-accessibility-windows-x64-20261130/README.md).

C66 is accepted on scoped artifact-level criteria. Both Legacy
`SubPrepPackageService::generate` overloads now finalize Sub Prep text using a
named policy; Legacy roster output and print ports remain unchanged, while
Next finalizes both PDFs. The tracked Legacy Sub Prep PDF reference changed
from 82,020 bytes, SHA-256
`5AFEFED7BEB326F31968183195B398DB99360A64CDF0E693CBB3125AA42BB6C9`, to
87,044 bytes, SHA-256
`8DE7931C459508880874E880C69F1FDC16CEBA2D66678A4292DDB062E753A312`; the
roster entry is untouched. All 19 pages were pixel-equal across the old
reference, Legacy, and Next PDFs. Search found 13 `4:00` and 4 `E1 - Level 1`
hits with exact selected text. Focused tests passed 3/3 and the full package
service suite passed 17/17 (exit code 0). This artifact review does not verify
external PDF-reader behavior or native printing. See the [C66 evidence
package](../../captures/next-c66-legacy-subprep-copy-search-windows-x64-20261130/README.md).

C67 is deferred to the Phase 10 exit gate and remains unaccepted. The Windows
production path opens modal `PdfPrintDialog::exec()` and `QPrintDialog::exec()`
([single-document path](../../src/ui/shared/printing/pdf_print_service.cpp:670),
[batch path](../../src/ui/shared/printing/pdf_print_service.cpp:914)). The
read-only host inventory found no configured printer queues or ports; the
Spooler service was running. Existing print tests inject a dialog hook or
write PDF output and do not verify the native controlled-destination workflow.
No print job was submitted. Revisit C67 when both a targetable print dialog
and controlled destination are available.

C68 is deferred to the Phase 10 exit gate and remains unaccepted. Real
PowerPoint COM activation failed three times with HRESULT `0x80070520` before
an app HWND/PID or deck open. No PDFs were produced, and the pre-existing
PowerPoint PID 11792 remained unchanged. The ownership guard/test build and
focused policy test passed 3/3, but they do not qualify the real handoff. If
COM creates a process but HWND resolution fails, the script aborts without
quitting because ownership is unproven; a leftover new process is possible but
was not observed. Its earlier evidence package is not present in this checkout.
The user directed work to stop here; C69 is next on resume and is not started.

C62's 2026-11-30 current-source attempt is historical; its package is not
present in this checkout. The default `build/windows-x64-debug` Debug build
failed at `ZERO_CHECK` with MSBuild
FileTracker `E_ACCESSDENIED` (exit code 1). Its elevated retry log had no build
summary or exit record and ended during compilation. `ClassMngr.exe` and
`ClassMngrNext.exe` are present, but their timestamps and hashes do not prove
that they came from a successful build of the current source. The preflight
reported UI Automation assemblies absent; no picker screenshots or interaction
outputs were produced. Therefore the Legacy and Next cancel/select/preview and
saved-profile persistence flows remain unobserved, and C62 remains unaccepted.

### 2026-11-30 - Candidate 61 Windows x64 UIA build preflight (blocked)

C61's current-source UIA/build preflight is recorded under
`captures/next-c61-profile-file-workflows-windows-x64-20261129-final/ui/actual-app-uia-r1-20261130/`.
Its preflight records checkout HEAD `06bba4d9`; the earlier C61 evidence package
is pinned to `5ff68046`.
The default `build/windows-x64-debug` attempt failed before compilation at
`ZERO_CHECK` with FileTracker `E_ACCESSDENIED` and exit code 1
(`build/build-app.log`). The denied path and cause are unconfirmed; this failure
is consistent with an execution-context access issue. An elevated retry passed
`ZERO_CHECK` and compiled several libraries, then ended during workspace-store
compilation without a success/failure marker or exit code
(`build/build-app-escalated.log`). That log is incomplete, not a build pass.
The current Debug `ClassMngrNext.exe` was absent. No app launched,
and no UIA actions, screenshots, Save As/Export/recovery outputs, or workflow
acceptance evidence were produced. The disposable profile copy remained equal
to the fixture at SHA-256
`dadd8dcfb7abbbb291e5975286413cf1c489c793c8e640d33c181112df38835f`.

Six MSBuild node-reuse workers were observed after the interrupted elevated
attempt. Automatic review rejected their explicit termination because both
parent processes had exited and the workers could be shared; no termination
command ran. A subsequent read-only inventory found all six PIDs absent and
zero MSBuild processes. No source or test files changed in this attempt.

The earlier C61 package's focused CTests #260, #261, #321, #322, #323, #324,
and #616 passed 7/7, and Open cancel/open remain evidenced. Those results are
from the earlier package source and do not qualify the missing live flows.
Computer Use/Node REPL was not available to enable in this session. Existing
C61 package integrity issues remain: the final package README and
`build/logs/canceled-prompt-values.txt` disagree with its checksum manifest,
and the prompt log's 465 bytes differ from the 448 bytes indexed; the CUA
attempt README also disagrees with its manifest. The new UIA attempt files are
not covered by the previous manifest. A separate r2 attempt directory has six
uncovered files that were not inspected. Preserve all payloads and do not
regenerate manifests until provenance is resolved.

The user has deferred C61 until the end-of-phase exit gate so other candidates
can proceed. Before that gate, resume with a successful current-source build
and targetable interactive app. Confirm the Save As destination and resulting
profile, complete and inspect Export, and exercise interrupted recovery. See
the [partial workflow package](../../captures/next-c61-profile-file-workflows-windows-x64-20261129-final/),
[prior Computer Use attempt](../../captures/next-c61-profile-file-workflows-windows-x64-20261129-cua-attempt-r1/),
and [current UIA/build attempt](../../captures/next-c61-profile-file-workflows-windows-x64-20261129-final/ui/actual-app-uia-r1-20261130/).

### 2026-11-30 - Candidate 61 Windows x64 profile dialogs (Computer Use approval timeout)

The supported Computer Use workflow (`@oai/sky` via `node_repl`) was attempted
once for `build/windows-x64-debug/Debug/ClassMngrNext.exe` after the skill
guidance and required confirmations. The tool returned “Computer Use app
approval timed out.” After reinitializing `@oai/sky`, a read-only check found no
matching ClassMngrNext app or window. No UI input was sent; no workflow output
or evidence artifact was produced. The app-specific registry subtree remained
absent. At the time of this attempt, C61 remained blocked before C62. The
later same-day user-directed sequence exception is recorded above. Open
cancel/open and focused tests remain verified, while Save As, Export, and
interrupted recovery remain unqualified.

### 2026-11-30 - Candidate 61 Windows x64 profile dialogs (blocked follow-up)

A fresh authorized Computer Use attempt launched the Windows x64 Debug
ClassMngrNext.exe but did not expose a targetable window; a fresh listWindows
call showed no Next window. No UI actions were performed and no files were
created. Save As, Export, and interrupted recovery remain unqualified. C61
was current and blocked before C62 at this point; the later same-day
user-directed sequence exception is recorded above. The verified Open
cancel/open and focused-test results remain as recorded in the 2026-11-29
entry.

### 2026-11-29 - Candidate 61 Windows x64 profile dialogs (blocked, partial)

C61 remains unaccepted. Source review confirmed that both Next and Legacy use
Qt widget dialogs on Windows; their platform-default/native-dialog policy only
selects native dialogs on macOS. The tracker now names the actual Qt widget
backend. No native Windows dialog behavior or pixel-parity claim is made.

The standard `build/windows-x64-debug` Debug build succeeded for the Next
resource package and app, the dialog contract/presenter and Open, Save As,
Export, recovery test targets, and the Legacy app/controller test target. The
initial build attempt hit an MSBuild FileTracker access denial; the build later
passed in the same standard folder under reviewed elevated execution. The app
stage hash matched the built executable. The first `#322` run found two stale
assertions after C58 moved recovery informative text to the source-template
field. Those existing assertions were updated to check the template and path
arguments; the recovery-flow test target rebuilt and CTest #322 passed. This
test-only correction is committed separately as
`67c6d29fceecd3cf6aae677836b6c03885c32daf`. Focused CTests #260, #261, #321,
#322, #323, #324, and #616 passed 7/7 after the repair. The full suite and CTest
#630 were not run; the existing #630 fixed-output directory remained unchanged.

In the production Next app, Open cancel retained the active isolated profile,
and Open selected a disposable `.tps` copy. The app returned to My Workspace,
and recent-profile state recorded the selected copy. The source fixture and
disposable copies remained at SHA-256
`dadd8dcfb7abbbb291e5975286413cf1c489c793c8e640d33c181112df38835f`. The
app-specific registry subtree was absent before and after; the process used a
package-local `CLASSMNGR_SETTINGS_ROOT`.

Save As remains unqualified: the first observed Qt widget dialog exposed no
usable filename UIA control; screenshots omitted the filename row, and the
attempted path was not present at the unique output target. No Save action was
sent. A later Computer Use attempt returned “Computer Use app approval timed
out” before a target window, screenshot, or UI input. Export and interrupted
recovery were not attempted. The C61 partial package records the Open flows and
failed Save As attempt; the separate Computer Use attempt package records the
approval blocker. Both packages passed independent checksum review. C54's 80
files and the existing #630 output's 77 files remained unchanged. See the
[partial workflow package](../../captures/next-c61-profile-file-workflows-windows-x64-20261129-final/)
and [Computer Use blocker record](../../captures/next-c61-profile-file-workflows-windows-x64-20261129-cua-attempt-r1/).

C61 was blocked pending Windows Computer Use app access. Its then-current
resume-before-C62 instruction was superseded by the later 2026-11-30 user
direction recorded above; the three live workflow gates remain mandatory at
the end-of-phase exit gate.

### 2026-11-29 - Candidate 60 Windows x64 Classes Navigator visibility scope

Accepted C60 after independent review for focused Windows x64 visibility-scope
behavior and workspace persistence. No production source or test files changed.
The standard `build/windows-x64-debug` Debug build succeeded for
`ClassMngrNextResourcePackage`, `ClassMngrNext`, and the policy, page,
workspace-store, and class-visibility preference-port test targets. The first
two build attempts were denied access; the same standard-folder build succeeded
under reviewed elevated execution. CTests #307, #337, #349, and #609 passed
4/4 in 12.04 seconds; the independent review reran those four tests by stable
name and passed 4/4 in 10.96 seconds. CTest #345, which writes to the fixed
Classes Navigator visual-capture directory, and the full suite were not run.

On an isolated copy of the 96-class workspace, Next showed Active Schedule by
default, then persisted `all_classes` and `active_schedule` across separate
process relaunches. Four Next captures cover en_US/ko_KR and light/dark at
1298×947. The ko_KR-light visual-only run began with a workspace file hash
different from the source fixture; its non-`app_settings` table fingerprints
matched the source, so it supports language/theme and selected-scope appearance,
not a byte-identical workspace seed. Persistence is established by the
separate behavior run. See the [candidate evidence package](../../captures/next-c60-classes-navigator-windows-x64-20261129/candidate-final/).

The supplemental behavior package uses a disposable derived workspace. It
removes only class 96's eight Regular `class_times` rows, preserving all 96
classes, 760 Regular rows, and 24 Intensive rows. The source fixture stayed
unchanged; SQLite integrity passed and the foreign-key check was empty. With
Regular selected and no day filters, both Next and Legacy showed 95 classes in
Active Schedule (omitting `M2 Level 01 • No time`) and 96 in All Classes
(including it). Next persisted both scopes across relaunch. Legacy radio and
Classes-page captures verify the same scope change and persistence on this
single en_US/light fixture. The [scope-delta evidence package](../../captures/next-c60-classes-navigator-windows-x64-20261129-scope-delta/)
contains the derived-fixture record and captures. Legacy captures are maximized
at 3858×2118 and its Preferences captures are 1184×965; no whole-page or
pixel-parity claim is made. The worktree source fixture and user workspace were
not modified.

### 2026-11-29 - Candidate 59 Windows x64 Schedule page-owned Preferences

Accepted C59 after independent review for focused Windows x64 Schedule
Preferences behavior and popup visuals. No source or test files changed. The
standard `build/windows-x64-debug` Debug build succeeded for
`ClassMngrNextResourcePackage`, `ClassMngrNext`,
`ClassMngrNextSchedulePageTests`,
`ClassMngrNextScheduleWorkspaceStoreActionsTests`, and
`ClassMngrNextPlatformApplicationServicesScheduleDisplayPreferencesPortTests`.
The stale generated Resources stage was preserved while rebuilding against the
current inventory. The runtime resource audit counted 198 files, 192 SHA-256
checks, five generated QM files, and two QML catalog keys. Focused CTests #604,
#618, and #619 passed 3/3 in 14.01 seconds; #619 used the rebuilt current-source
executable. CTest #622 and the full suite were not run; its 39-file output was
left untouched.

Four isolated app processes used unique `CLASSMNGR_SETTINGS_ROOT` values and
disposable workspace copies. Child PEB roots were verified, workspace hashes
remained `DADD8DCFB7ABBBB291E5975286413CF1C489C793C8E640D33C181112DF38835F`,
and the normal registry key was absent before and after. No preference was
toggled and no file dialog was opened.

The [curated evidence package](../../captures/next-c59-schedule-preferences-windows-x64-20261129-final/)
contains four PID-verified Schedule Preferences QMenu captures made with
`PrintWindow(flags=2)`, plus the build, resource-audit, and focused-test
evidence. All five controls and Import/Print are visible. The checked controls
are English teacher names, weekends, and all intensive hours; 24-hour time and
Testing affects M1 are unchecked. UIA did not expose checkbox IDs or states,
so selected states were reviewed from pixels. The images show only the popup at
native dimensions (English 309×236/309×251; Korean 275×245/275×260), without
page context; they establish neither full-page nor pixel parity.

### 2026-11-29 - Candidate 58 Windows x64 Korean Next profile-flow prompts

Accepted C58 after independent review for the focused Windows x64 slice. The
New Teacher Profile confirmation, dirty profile-close prompt, and interrupted
recovery selection are now localized in Korean. `UserPromptRequest` carries a
toolkit-neutral source template and arguments; `QtUserPromptPresenter`
translates them with a Next-specific context. Dynamic paths and filenames stay
literal, and typed responses, roles, defaults, and Escape behavior are
preserved. Korean TS and the Phase 4 resource inventory generator, JSON, and
Markdown were updated. The inventory check passed at 232 assets and
68,665,334 bytes; stale "226-file" wording was removed in count-neutral form.
After the C58 catalog commit, the Phase 4 inventory source snapshot was
regenerated to record the committed resource tree and an empty tracked-input
worktree list.

The standard Windows x64 Debug build passed in reused
`build/windows-x64-debug`, preserving the prior generated resource stage.
Focused CTests #215, #262, and capture #630 passed after the final spacing-only
correction; #214 and #254 had passed before that correction. This was focused
verification, not a full-suite run.

The [387-file evidence package](../../captures/p10-c58-profile-prompt-localization-windows-x64-20261129/)
contains 76 images across nine states and four en_US/ko_KR x light/dark
contexts at 1024x720. Six Korean Next prompt images changed as expected. Pixel
audit attributed the other 54 raw image changes to run-specific temporary
paths; no other prompt, action, control, or layout difference was found. C54
English spacing now matches. All 77 pre-run C54 files and all 77 pre-spacing
C58 files were preserved and hash-verified. The package has 386 checksum
entries with no missing, unlisted, or mismatched files; 13 tracked paths
changed. Independent review found no product defects. This is synthetic Qt
offscreen evidence: no native-dialog or pixel-parity claim is made.

### 2026-11-29 — Candidate 57 Windows x64 My Classes narrow-width behavior

Accepted C57 after independent review for the focused Windows x64 slice. The
My Classes teacher details reflow from three columns to two at narrow widths;
field labels wrap, and the grade tab bar shrinks with scroll buttons while
retaining all six unelided supported grades. The regression covers a 530
logical-pixel page and 516-pixel scroll viewport, overflow controls, exact
labels, E4/M3 selection and content, populated teacher values and notes,
reachability of lower-page content, and Korean geometry.

The standard Debug targets `ClassMngrNext`,
`ClassMngrNextMyClassesPageTests`, and `ClassMngrNextResourcePackage` built in
`build/windows-x64-debug`. After standard MSBuild FileTracker access was
denied, the scoped `/p:TrackFileAccess=false` build succeeded. CTest #330
passed 1/1; the direct focused QtTest passed 3/3. This was not a full-suite
run.

At the supported 720-logical-pixel minimum in a real Windows x64 app window at
120 DPI, the 900×901 physical client was captured at 918×948. UIA measured a
550-pixel page viewport/content width and 450-pixel cards. The final English/
light E4 and scrolled M3 captures are
[`my-classes-e4-minimum-window.png`](../../captures/p10-c57-my-classes-narrow-windows-x64-20261128/fixed-capture-20261129/absolute-root-launch-20261129/my-classes-e4-minimum-window.png)
and
[`my-classes-m3-minimum-window.png`](../../captures/p10-c57-my-classes-narrow-windows-x64-20261128/fixed-capture-20261129/absolute-root-launch-20261129/my-classes-m3-minimum-window.png);
their hashes and dimensions are recorded in the
[capture manifest](../../captures/p10-c57-my-classes-narrow-windows-x64-20261128/fixed-capture-20261129/absolute-root-launch-20261129/final-capture-manifest.json).
The fixture copy passed SQLite `quick_check` with zero foreign-key violations
and remained unchanged after close; the original fixture and all nine prior
capture outputs are unchanged. No Legacy visual comparison or pixel-parity
claim is made. The real-window captures show English/light at the top of the
vertically scrollable page; Korean geometry and lower-content reachability are
test-covered. The class-summary row retains its separate existing horizontal
scroll buttons.

### 2026-11-28 — Candidate 56 Windows x64 Dynamic Co-Teachers sidebar

Accepted C56 for focused Windows x64 evidence. The incremental standard Debug
build of `ClassMngrNextBootstrapTests` succeeded. Focused CTests #222, #223,
and #228–#231 passed 6/6 in 5.11 s with reviewed access. An earlier
default-access attempt passed only #223 because the process could not read
generated `light.qss`; the same lifecycle/capture slots passed with reviewed
access before the final six-test selection.

The [durable package](../../captures/next-c56-co-teachers-sidebar-windows-x64-20261128/)
contains eight files, including four Next sidebar images (1024×720), one per
en_US/light, en_US/dark, ko_KR/light, and ko_KR/dark context; all seven
`SHA256SUMS` entries verify. The expanded group shows Dana and Minseo with
“Co-Teachers” / “공동 교사”. The original English/light hash
`94096FAF…987C81E` and Korean/dark hash `DC27EB51…0C9002D` are unchanged; the
C28 class-details co-teacher baseline's 18 tracked files are unchanged.

Independent review observed Schedule table-header text clipped in both
English screenshots at 1024×720. This is outside C56's sidebar scope and
remains an open Phase 10 gap for later discovery, not an accepted or fixed
result. This is offscreen evidence only; it does not establish pixel parity,
native-window behavior, or a full-suite pass.

### 2026-11-28 — Candidate 55 Legacy class-transfer fallback

Accepted C55 for focused Legacy fallback slot evidence. The incremental
standard `build/windows-x64-debug` Debug build of
`ClassMngrClassTransferTests` succeeded with reviewed access after FileTracker
`E_ACCESSDENIED`; the Qt 6.12 missing-font-directory warning was non-fatal.
Directly ran only
`ClassMngrClassTransferTests.exe importDialogFallsBackToIndividualTeacherProfilesAfterBatchFailure`.
QtTest `ClassMngrTests::importDialogFallsBackToIndividualTeacherProfilesAfterBatchFailure()`
passed init, slot, and cleanup: 3 passed, 0 failed, 0 skipped/blacklisted,
525 ms. CTest #30 registers the whole class and was not run. Independent
read-only review verified logs, hashes, and source context. No source/test
changes, capture, or full-suite claim. See the [run report](../../artifacts/phase10/p10-win-c55-class-transfer-fallback-20261128/report.md).

### 2026-11-28 — Phase 10 next-batch discovery (Candidates 57–76)

At C55 start, two complementary read-only Explorer reports were compared and
20 ordered candidates, C57–C76, selected. Their live scopes are in the
[current slice-batch tracker](Current-Slice-Batches.md). Candidates beyond the
20-item cap remain discovery targets. At C75 start, resume discovery for
possible candidates after C76 and other deferred areas: Classes/Navigation
page-owned preferences across platforms; macOS Candidate 16 signature-matrix
completion and native Cocoa behavior; Linux package/install/startup/resources;
current-source cross-platform Schedule/Roster/Speaking/Sub Prep output parity;
Document Viewer lifecycle on Linux/macOS/ARM64; and Linux/ARM64 platform
integrations. The discovery itself was read-only.

### 2026-11-28 — Candidate 54 Windows x64 profile file and recovery workflow visuals

Accepted C54 for focused Windows x64 Debug visual evidence. The incremental
standard `build/windows-x64-debug` build of target
`ClassMngrProfileFileWorkflowVisualCapture` succeeded; CTest #626 for that
target passed 1/1. C9 behavior tests were
already covered in prior evidence and were not rerun.

The durable [capture package](../../captures/next-profile-file-workflows-windows-x64-20261128/)
contains 76 unique 1024×720 PNGs: 36 Legacy/Next state pairs across en_US/light,
en_US/dark, ko_KR/light, and ko_KR/dark, plus four Next-only New Profile
confirmations. Image hashes and sizes match the manifest, and all 79
`SHA256SUMS` entries validate. Dynamic host metadata and package provenance
identify Windows 11 Version 26H2 x86_64, Qt 6.12, offscreen QPA, and Fusion.
The original Phase 7 baseline's 40 tracked files are unchanged. The README
makes no native-dialog or pixel-parity claim. C54 provenance records sourceHead
`641468359b5573b6e0d92724ff3705987282729c` after the C53 commit-subject
correction; the C53 tree remains `e1655ba78e48322a92a7d6a9cb707fa32f08a474`.

Visual review confirms that three Korean Next prompt explanatory texts (New
Profile confirmation, dirty-close prompt, and recovery selection) remain
English, a previously documented localization difference that remains an open
Phase 10 parity difference. In the recovery capture, the path editor is
scrolled to a suffix while candidate paths are above it; shell and dialog
layouts differ. This is focused offscreen evidence, not native Windows
interaction, pixel parity, or full-suite success. See the [executor report](../../artifacts/phase10/p10-win-c54-profile-file-workflows-20261128/report.md).

### 2026-11-28 — Candidate 53 Windows x64 Sub Prep PDF text and raster acceptance

Accepted C53 for focused Windows x64 Debug verification. The Next package
finalizes source-aware text mappings for the Sub Prep information sheet while
the delivered PDF keeps the original direct-render raster; Legacy and direct
print rendering remain on their existing path. The incremental build used
standard `build/windows-x64-debug` for `ClassMngrSubPrepPackageServiceTests`,
`ClassMngrNextSubPrepSqlParityCapture`, and
`ClassMngrStartupPerformanceTests`. Focused CTests #162 and #165 passed 2/2;
the direct C53 startup capture slot passed 3/3, and the fresh SQL capture passed.

The [C53 Windows package](../../captures/next-c53-subprep-sql-windows-x64-20261128/)
contains four PDFs, the SQL fixture/oracle, text and used-code audits with
contexts, 17 rendered pages per route, 17 pixel-diff images, a manifest, and
SHA256SUMS. It validates 74 payload hashes and 75 checksum entries; 11 C44
files remain unchanged. The manifest records 12 Sub Prep and 5 roster pages,
matching dimensions and font provenance, and zero changed pixels.

The Next source audit matched 30 ordered SQL schedule records, 30 ordered
class-information rows, 750 roster names, and 273 fixed-source strings. Three
representative searches returned the expected page hits and exact copied
selection text. Both Next used-code audits pass with no unmapped or mapped
control codes; the Sub Prep audit maps all 118 used CMap entries. Next
extracted Sub Prep text has no private-use or control characters. Legacy has
903 U+0009 font-map uses: Inter-Bold code
`0004` (548) and Inter-Regular code `0006` (355), distributed across pages as
221, 108, 108, 75, 25, 75, 25, 75, 25, 75, 75, and 16. These mappings are
absent from Next's map and extracted text.

Independent review passed. Its one evidence-format limitation is that
`next-subprep-extracted-text.txt` has doubled blank-line separators; its
whitespace-normalized contents agree with the 607 logical-line JSON page-text
records, and `loadPdfTextMatchesAudit` passes. Use the JSON page records when
exact line structure matters. This is focused Windows x64 evidence, not a full
suite, native-window, physical-print, or external-PDF-reader result. See the
[C53 capture package](../../captures/next-c53-subprep-sql-windows-x64-20261128/).

### 2026-11-28 — Candidate 52 Windows x64 Document Catalog live-locale acceptance

Accepted C52 for focused Windows x64 verification. The incremental
reviewed-access Debug build succeeded in standard `build/windows-x64-debug` for
six relevant targets. Independent CTests #205
(`ClassMngrNextDocumentCatalogNavigationTests`), #206
(`ClassMngrNextDocumentViewerTests`), #207
(`ClassMngrNextDocumentCatalogVisualCapture`), #208
(`ClassMngrNextDocumentViewerVisualCapture`), and #609
(`ClassMngrNextPlatformQtPdfSessionReleaseTests`) passed 5/5 (82.92 s). Direct
bootstrap slot `preferencesRouteRetranslatesActiveDocumentCatalogAndViewer`
passed 3/3. Reviewed access was required because sandbox processes could not
read generated resources.

The durable package contains three 1024×720 images and a manifest, with 29
current source/resource hashes and source revision `58c8799c`. The independent
run's fresh output directory matches the durable images and manifest
byte-for-byte. English→Korean→English preserves the selected `DocumentId`,
collapsed `document_training`, the same viewer and `QPdfDocument`, page 2/38 at
144%, and Ready/active stream state. The PDF body opened once; no extra opens or
lifecycle, selection, or PDF-status signals occurred. The PDF viewport is
blank, so this makes no PDF-canvas claim.

The 17-file Next viewer, 17-file Legacy viewer, and 13-file catalog output
trees were restored and hash-verified. P7/C6/C22/C43 packages were unchanged.
This is focused Windows x64 offscreen evidence, not a full-suite or native
runtime result. See the [C52 capture package](../../captures/next-c52-document-catalog-locale-windows-x64-20261128/).

### 2026-11-28 — Candidate 51 Windows x64 Schedule import/output acceptance

Accepted C51 for focused Windows x64/offscreen verification at source revision
`467cb42a`; no source code changed. The manifest matches HEAD and the current
workbook fixture hash. The incremental reviewed-access Debug build succeeded
in standard `build/windows-x64-debug` for six targets (#157 PrintModel, #160
ScheduleBuilder, #161 SchedulePrintPdf, #615 NextSchedulePage, #616
ScheduleOutputAdapter, #617 NormalScheduleImportIntegration). Focused CTests
passed 6/6 (30.90 s). CTest #617 used fresh isolated storage through
`CLASSMNGR_C51_SCHEDULE_OUTPUT_DIR` and applied five independent blocks
(20/20/20/20/16 candidates) to five separate workspaces, verifying persisted
and reloaded schedules.

The final package contains eight files: two one-page landscape A4 PDFs (842×595
pt), three page renders, block/output evidence JSON, and a manifest. Independent
review verified rendered-page strings; Next and Legacy Windows page images
match exactly (zero changed pixels). Fresh independent-run PDFs/workspace hashes
differ due to timestamps and UUIDs, while rasters and block evidence match.
Existing C30/C31/C32 packages were unchanged; 39 files (5,710,664 bytes) in
`schedule-visual-capture` were restored and hash-verified. C31 had no output
evidence with its output variable unset; C51 supplies it. The stale whole-file
`cmake/tests/next.cmake` fingerprint reflects roster-target changes outside the
Schedule target block; relevant Schedule sources and CTest blocks are unchanged.
C30 page captures and C32 output evidence remain current for their targets.

This is focused Windows x64 `SaveAsPdf`/Landscape evidence. No full suite,
physical printing, text-utility extraction, or broader Phase 10 parity is
claimed. See the [C51 capture package](../../captures/next-c51-schedule-import-output-windows-x64-20261128/).

### 2026-11-28 — Candidate 50 Windows x64 Classes parity/transfer boundary acceptance

Accepted C50 for focused Windows x64 after Next localization and capture-fixture
repairs and independent verification. The Next delete dialog now has explicit
translated Delete/Cancel labels in a dedicated context; Korean `NextNavigation`
adds `Speaking Evaluation` (`말하기 평가`). The capture fixture uses
`classTeacherAssignmentsReadForNavigationForTesting` to retain the intended
Classes list-read failure without the unrelated missing-table teacher-
assignment warning. Legacy-only Korean strings were left unchanged; some Legacy
English strings and the raw technical diagnostic remain documented baseline
behavior, so no complete Legacy localization is claimed. Regression tests
cover the translated delete labels and Korean navigation label.

The canonical resource inventory check
`python scripts/phase4/generate_resource_inventory.py --check` passed after the
translation edits. The reviewed-access incremental Debug build of nine targets
in standard `build/windows-x64-debug` succeeded after sandbox FileTracker and
generated-resource access failures. Focused CTests #333, #336, #340, #345, and
#424–#427 passed 8/8 (148.40 s); bootstrap slot
`shellAppearanceUsesSelectedThemeAndLanguage` passed all six rows. No full-suite
result is claimed.

The final offscreen package has 24 hash/dimension-verified 800×600 PNGs and a
manifest: empty, delete-confirmation, and list-read-error states × English/
Korean × Light/Dark × production Legacy MainWindow and Next ApplicationBootstrap
routes. Next Korean navigation/delete labels, localized error status and Retry,
and the raw English diagnostic are visible; the unrelated assignment warning
is absent. The original 25-file, 15-directory, 1,618,459-byte build output was
restored and hash-verified. C20/C25 artifacts remain preserved; C25 transfer
inputs did not change apart from a whole-file CMake hash whose diff is outside
the transfer target block, so its package was not refreshed.

This is focused Windows x64 offscreen evidence, not complete phase parity or
native-window behavior. See the [C50 capture package](../../captures/next-c50-classes-full-window-windows-x64-20261128/).

### 2026-11-28 — Candidate 49 Windows x64 Workspace Calendar acceptance

Accepted C49 for focused Windows x64 after production repair and independent
verification. `WidgetCalendarView` now clears global QPushButton padding in
both day-button stylesheet branches so fixed-size text metrics leave enough
content area for double-digit dates. The regression checks that the styled
content rectangle fits the font-metric width and height of a two-digit date.
The capture fixture uses the production Widget factory, loads
bundled QSS and hash-checked Inter/Pretendard fonts through `ResourceLoader`,
and applies production Windows `FontSizePresenter` metrics; strict geometry
checks remain and missing assets fail capture.

The incremental affected-target Debug build passed in standard
`build/windows-x64-debug` with reviewed access after sandbox MSBuild/resource
access failed with `E_ACCESSDENIED`. The reviewed command
`ctest --test-dir build/windows-x64-debug -C Debug --output-on-failure --parallel 1 -R '^(ClassMngrNextMyWorkspacePageTests|ClassMngrNextCalendarPageTests|ClassMngrNextCalendarWorkspaceStoreActionsTests|ClassMngrNextMyWorkspaceVisualCapture)$'`
passed 4/4 (52.63 s). Direct
`ClassMngrNextBootstrapTests.exe calendarRoutesFollowWorkspaceReplacementAndCloseFlows`
passed 3/3 (5.154 s).

The final offscreen package contains 16 independently hash/dimension-checked
1024×768 images: Next and Legacy top-calendar and lower-Upcoming views, each in
English/Korean and Light/Dark. Next geometry is viewport `(44,185,936×495)` and
grid `(90,239,834×840)` in every context; dates 10–21 render fully. The manifest
records QSS/font hashes and provenance. All 81 existing build capture outputs
were restored and hash-verified. This is focused Windows x64 offscreen evidence;
the full suite and native-window behavior were not tested. See the [final
capture package](../../captures/next-c49-workspace-calendar-windows-x64-20261128/).

### 2026-11-28 — Candidate 48 Windows x64 Useful Links acceptance

Accepted C48 for focused Windows x64 after independent PASS at HEAD
`2209520d67c2aaff1c5bed34162aec412522f717`. No source or test changes were
needed; the incremental `build/windows-x64-debug` Debug build rebuilt
`ClassMngrNextBootstrapTests`. Focused CTests #219–#221 and #224–#227 passed
7/7 on reviewed-access rerun. The selection behavior checks all seven exact
URLs, one opener call per selection, false opener results, cleared
selection/current item, unchanged page/history, and empty status text. The
initial sandbox run failed all seven without test output.

Independent review accepted four 1024×720 Windows captures for English/Korean
× Light/Dark, comparing all four with Phase 7 references. All seven Useful Links
rows are readable and visible; minor font rasterization and text wrapping did
not clip content. Image hashes match the corrected manifest, preserved
pre-build snapshots, and standard build outputs. The corrected manifest records
Initial Setup as selected and no Useful Links row selected; capture pixels did
not change. C45/C47/C34/C33 and Phase 7 capture baselines remained unchanged.

This evidence uses an injected fake opener only: it does not exercise
`QDesktopServices`, a real browser or URL association, network behavior, or
thrown opener exceptions. No installer behavior, broad/full suite, or broader
Phase 10 parity was tested. See the [C48 verification report](../../artifacts/phase10/p10-win-c48-useful-links-20261128/verification/verification-report.md)
and [final capture package](../../captures/next-c48-useful-links-windows-x64-20261128/).

### 2026-11-28 — Candidate 47 Windows x64 user-initiated updates acceptance

Accepted C47 for focused Windows x64 after final independent PASS. The original
Windows capture fixture bypassed production font startup, causing missing-glyph
boxes. It now registers packaged Inter/Pretendard assets directly with
`QFontDatabase` and applies production `FontSizePresenter`; refresh-error
captures use a fresh coordinator so they show Update Available with the refresh
failure and normal actions. The default 560 px width clipped the long 14 pt
action, and the old fixed minimum also allowed resizing below its required
width. Production `UpdateDialog`
now sets the active action-layout minimum to
`max(560, layout minimum)` and grows the dialog when needed. The 14 pt
`skippedUpdateActionFitsProductionFont` regression verifies the long label fits,
the dialog cannot shrink to 560 px while that action is visible, and the
up-to-date state restores the 560 px minimum.

Seven focused Windows x64 Debug CTests (#261, #310, #311, #312, #485, #624,
#625) passed 7/7 on reviewed rerun with the capture variable unset. Direct
`manualUpdateActionSharesCoordinatorBeforeStartupDispatch` and
`skippedUpdateActionFitsProductionFont` passed 3/3 each. The capture slot
generated 36 images plus a manifest for nine states × English/Korean ×
light/dark. Independent review accepted every image; hashes match the repair3
diagnostic and reviewed package. No missing glyphs, clipped or missing controls
remained. Platform differences are limited to date formatting and
checking-indicator rendering. The font fixture bypasses ResourceLoader's
catalog/hash validation. C45/C34/C33 and Phase 7 capture baselines remained
unchanged.

Initial sandbox builds/resource reads hit `E_ACCESSDENIED`; reviewed focused
reruns passed. The evidence is offscreen and uses fake ports: no live network,
installer process, native-window behavior, full #213 suite, or broad Phase 10
parity was tested. See the [repair3 verification report](../../artifacts/phase10/p10-win-c47-updates-20261128/repair3/verification/verification-report.md)
and [final capture set](../../captures/next-c47-user-initiated-updates-windows-x64-20261128-repaired/).

### 2026-11-28 — Candidate 45 Windows x64 app-wide Preferences acceptance

Accepted C45 for the focused Windows x64 Debug slice after independent PASS.
The only production change is `src/next/ui/preferences_dialog.cpp`: the dialog
height increased to 620 px and General-tab spacing tightened to prevent the
roster controls from clipping. No preference workflow or persistence semantics
changed. The bootstrap test now checks roster control sizing, range/options,
immediate readback and reopen persistence, restores both roster keys, verifies
the Windows PowerPoint notice is absent, and captures General plus Appearance.

The incremental standard `build/windows-x64-debug` Debug build passed. Focused
CTests #168, #233, #251, #261, #309, #310, #470–#479, #483, #487, #613, and #620
passed (20 total). Direct bootstrap slots for persistence/reopen, active-class
locale refresh, document-catalog/viewer locale refresh, and four visual rows
passed. Three direct fake-port dialog slots passed for untouched cancellation,
load/save failure rollback, and invalid-boundary/AI-URL rollback. These direct
slots were not the full #213 bootstrap or #205 document/dialog CTests; neither
full test was run.

Independent verification accepted the eight final 680×620 DPR 1 captures for
English/Korean × light/dark, with General and Appearance readable and hashes
matching. The initial clipped images remain at the capture-package root; only
the `post-layout-repair` set is final evidence. The first sandboxed build and
generated-resource test attempts hit access restrictions; reviewed reruns
passed. The output-tree comparison found exactly nine additions (eight PNGs
and a manifest) in the isolated final directory, with no removals or changes
elsewhere. No native-window, full-suite, or Phase 9 gate is claimed.

Preferences save as controls change. Untouched cancellation writes nothing;
this does not establish rollback after edits. Schedule, Calendar, and
Navigation preferences remain page-owned. See the [C45 run report](../../artifacts/phase10/p10-win-c45-preferences-20261128/run-report.md)
and [final captures](../../captures/next-c45-preferences-windows-x64-20261128/post-layout-repair/).
Candidate 46, Admin/permission gates, is next after the C45 commit.

### 2026-11-28 — Candidate 46 Windows x64 Admin/permission acceptance

Accepted C46 after independent Tester PASS at C45 HEAD
`38488d4a590b442375c86ec80171adc5c34d0285`; production and test sources were
unchanged. The incremental standard `build/windows-x64-debug` Debug build
passed for `ClassMngrNextCampusDirectoryTests`,
`ClassMngrNextNavigationTests`,
`ClassMngrNextApplicationCampusDashboardCampusIdentitySavePolicyTests`, and
`ClassMngrNextBootstrapTests`. Focused CTests #210, #248, and #277 passed 3/3
on same-binary out-of-sandbox reruns. The direct bootstrap slot
`dirtyPageBlocksNavigationOpenNewAndWindowClose` also passed.

The sandbox build first failed with MSBuild FileTracker `E_ACCESSDENIED`.
Sandbox runs of #210 and #248 and the bootstrap slot could not read generated
`Resources`; #277 passed in-sandbox. Reviewed out-of-sandbox reruns passed the
requested checks. The 12 existing C46 captures from C24 remain valid for the
audited scope; all 54 files in the C24 capture tree retained their hashes, and
no new captures were generated. Source review found only an unrelated CMake
roster-test registration change.

Acceptance covers the local `--enable-admin` capability, not OS/admin-token or
account-role authentication. No production defect was observed. The full #213
suite, native-window behavior, OS permission behavior, and broader parity gates
were not run. See the [C46 run report](../../artifacts/phase10/p10-win-c46-admin-permission-20261128/report.md).

### 2026-11-27 — Candidate 39 Windows x64 AI-assisted comments acceptance

Accepted Candidate 39 for the supplemental Windows x64 slice at starting
source HEAD `0cc52f9cf27d3ba85b08589ead6969ba878ebad9`; no production or test
source changed. The focused standard `build/windows-x64-debug` Debug build
passed. CTests #296, #297, #298, #301, and #302 (policy/behavior), #125, #126,
and #127 (provider/voice), and CTest #332 passed. CTest #332 ran exactly these
11 C39 slots:

- `aiPromptRetriesGradeReadAndPreservesConfiguredWebsiteFlow`
- `aiPromptDialogCopyAndOpenWritesBeforeSuccessfulOpen`
- `aiPromptActionSupportsConfiguredRowThirty`
- `aiBatchIsBoundedOrderedAndCancelDoesNotEdit`
- `aiBatchCandidateAtRowThirtyCanBeAppliedWithinOnePrompt`
- `aiBatchResponseRetryMapsCommentsToSourceRows`
- `aiBatchAcceptsOneHundredCandidatesAndCapsEachPrompt`
- `batchCheckIndicatorMouseAndKeyboardEventsToggleSelection`
- `batchIncludeIndicatorsRenderCheckedAndUncheckedForAllThemes`
- `workspaceStoreBatchApplySaveReopenPersistsComment`
- `capturesEnglishKoreanLightAndDarkPresentation`

The first sandboxed build failed in MSBuild FileTracker with `E_ACCESSDENIED`
before compilation; reviewed access allowed the build to pass. The first
sandboxed #332 attempt exited 1 without QtTest output; reviewed access allowed
the focused run to pass. The package records 17 relevant input hashes and nine
x64 executable hashes. Its 16 individually reviewed Qt offscreen captures
cover English/Korean × light/dark page, prompt, selection, and review states.
The shared-output baseline archived 29 files; restoration verified zero
path/length/hash differences across all 30 final entries, including all 13
`reports-c40` entries. Independent review passed every image, hash, provenance,
test selection, and restoration check.

This is synthetic offscreen evidence only: no native-window, physical-printer,
or pixel-parity claim. The flow hands a prompt to the user and does not call
hosted AI. Literal case-insensitive known-name matching does not cover absent
spelling variants or nicknames. No C40 test or source change occurred. See the
[run report](../../artifacts/phase10/p10-win-c39-ai-comments-20261127/run-report.md),
[visual review](../../captures/next-c39-ai-comments-20261127/visual-review.md),
and [capture package](../../captures/next-c39-ai-comments-20261127/).

### 2026-11-27 — Candidate 39 macOS AI-assisted comments follow-up

Accepted focused current-source macOS evidence at pushed HEAD
`89c9abad70253ad028fab93225cf64a8e0dd43fa`. Five C39 policy CTests
(#296, #297, #298, #301, #302), three provider/voice parity CTests
(#125, #126, #127), and 11 named page-test slots passed. Nine targets have
universal arm64 and x86_64 slices; execution was arm64 only. The final build
command succeeded with all targets already up to date, so it performed no
compile or link.

The 16 current-source captures passed name, dimension, and checksum checks.
Their hashes all differ from the historical C39 README images, which explicitly
make no pixel-parity claim. Independent review established that the Reports
row is later C40 UI and the Korean 25-candidate selection copy reflects the
current C39 cap; record both as expected content evolution and retain the README
images as historical. No AI network or browser was used. The independent report
audit verified 2,354 input hashes and restoration of all 29 shared build
outputs.

The result is synthetic offscreen macOS evidence only; x86_64 runtime and
Windows x64 acceptance remain open. The only available CI route was a full
`refactoring-baseline.yml` matrix (up to 300 minutes) that does not retain the
C39 PNG directory; GitHub MCP has no manual-dispatch operation and `gh` is not
installed. No Windows workflow was triggered. Keep C39 queued for Windows x64
and do not start C40. See the [verification report](../../artifacts/phase10/p10-macos-c39-ai-comments-20261127/VERIFICATION-REPORT.md).

### 2026-11-27 — macOS requalification of Candidates 34–38

Accepted focused current-source macOS evidence at HEAD
`ebb3950b1d45f8957a54c3d46cc955f63bd12aed`. The standard
`macos-clang-debug` build completed 152 Ninja steps for 18 targets. All built
executables contained arm64 and x86_64 slices; tests ran on arm64 only.

- C34: six registrations passed; the Calendar page test had one disclosed
  diagnostic-only probe skip.
- C35: 19 selected roster editor/model slots passed.
- C36: 10 selected import/transfer slots and six support CTests passed.
- C37: roster output CTest and five support CTests passed.
- C38: 11 selected Speaking Evaluation slots and startup-boundary CTest
  passed.

Independent review accepted 80 decoded PNGs and eight C37 PDFs. Each PDF was
one page with expected fixture text; its raster matched the corresponding
preview crop exactly. All 135 artifact checksums passed. Source hashes matched
before and after, no code changed, and pre-existing build outputs were
restored. The archived package does not contain paired rerun image hash lists
for independently reconstructing the C35/C36/C38 rerun-hash comparison; this
does not affect the test results or verified captures.

This is synthetic offscreen evidence only. It does not establish x86_64
runtime, native AppKit behavior, physical printing, cross-host pixel parity,
full-suite health, or Phase 10 exit acceptance. See the [run report](../../artifacts/phase10/p10-macos-c34-c38-followup-20261127/run-report.md),
[commands](../../artifacts/phase10/p10-macos-c34-c38-followup-20261127/commands.txt),
[capture manifest](../../artifacts/phase10/p10-macos-c34-c38-followup-20261127/capture-output-manifest.json),
and [checksums](../../artifacts/phase10/p10-macos-c34-c38-followup-20261127/SHA256SUMS).

### 2026-11-27 - Candidate 37 Windows x64 Roster templates/printing acceptance

Accepted at source commit `8c86505d83e9364afe30386d46737698eb81c246`
(`Phase10 - Verify Testing roster Extra Info output`), changing only
`tests/next/roster_output_tests.cpp`. The capture selects `FIXTURE EXTRA` in
the Testing Classes dialog, checks the output request, and verifies the saved
PDF contains `FIXTURE TEST`, `FIXTURE EXTRA`, and `FIXTURE VALUE`. Both regular
and Testing previews require one populated page whose saved screenshot crop
matches its independently rendered PDF raster.

The incremental Debug build of the five focused targets succeeded in the
standard `build/windows-x64-debug` directory after the ordinary MSBuild
FileTracker `E_ACCESSDENIED` and reviewed-access retry. Five focused registered
CTests passed: `ClassMngrNextRosterOutputTests` (#623, 20.59 s),
`ClassMngrSubPrepRosterOutputParityTests` (#164, 2.12 s),
`ClassMngrRosterTemplatePrintServiceTests` (#169, 4.71 s),
`ClassMngrNextApplicationRosterTemplatePrintSourceReadQueryTests` (#279,
0.02 s), and
`ClassMngrNextPlatformApplicationServicesRosterTemplatePrintSourceReadPortTests`
(#520, 0.33 s). The separate `NextStartupWorkspaceDependencyBoundary` check
(#261, 0.02 s) passed. The Phase 7 history does not name its original five
focused tests; this is the current C37 selection, not a reconstruction of that
historical command. This is focused Windows evidence, not a full-suite pass.

The fresh evidence set contains 16 English/Korean light/dark dialog and preview
PNGs, eight generated PDFs, and eight rendered-page PNGs. The Testing previews
show the selected Extra Info header and value; all eight screenshot page crops
match their PDF rasters. Each Testing page has 25,760 non-white pixels and each
regular page has 99,580. The independent review accepted all 16 captures.
Source-input hashes remained stable across build and tests; all 182 prior root
captures and 59 Calendar captures were unchanged, with only 33 new C37 outputs.
Prior app-directory visual and PDF/page outputs were restored. This is synthetic
Windows evidence only; no physical-printer or cross-platform screenshot-pixel
parity claim is made. See the [C37 execution report](../../artifacts/phase10/p10-win-c37-roster-templates-printing-20261127/run-report.md),
[visual review](../../artifacts/phase10/p10-win-c37-roster-templates-printing-20261127/visual-review.md),
and [capture set](../../captures/next-c37-roster-templates-printing-20261127/).

### 2026-11-27 — Candidate 36 Windows x64 Roster score import/student transfer acceptance

Accepted at source commit `f60f3b5a028088770da97f484798ef2bb215e27b`
(`Phase10 - Verify roster score import and transfer captures`), changing only
`tests/next/roster_editor_tests.cpp`. The standard incremental Debug build of
`ClassMngrNextRosterEditorTests` succeeded after the ordinary MSBuild
FileTracker `E_ACCESSDENIED` and reviewed-access retry. Registered CTest #335
passed its filtered selection (1/1, 2.34 s) with these ten slots:
`transferActionTracksCurrentRowContent`,
`scoreImportMapsTrimmedPairsAndIsIdempotent`,
`scoreImportRequiresNameColumnsAndUsesAvailableGradeColumns`,
`scoreImportReadFailureDoesNotMutateAndAutosaveFailureRetries`,
`transferCancelAndFailuresPreserveDirtySelectionAndTimer`,
`transferMenuFiltersOtherGradesAndDisablesFullTargets`,
`transferSuccessRemovesSourceOnlyAfterPairSave`,
`pathRosterWorkflowActionsStayScopedAndPairSaveIsAtomic`,
`transferTargetNamesMatchLegacyFormattingAndFallbacks`, and
`capturesImportAndTransferStatesAcrossLocalesAndThemes`.

Five supporting functional CTests also passed individually without forwarded
arguments: `ClassMngrNextApplicationSpeakingEvaluationRosterScoreImportTests`,
`ClassMngrNextApplicationSpeakingEvaluationRosterScoreRowAssignmentsTests`,
`ClassMngrNextApplicationRosterRowTransferPreparationTests`,
`ClassMngrNextApplicationRosterRowTransferUseCaseTests`, and
`ClassMngrNextApplicationRosterTransferTargetEligibilityTests`. The separate
`NextStartupWorkspaceDependencyBoundary` check passed. This is focused C36
coverage, not an unfiltered #335 run or a project-suite pass. Candidate35
editor/model slots, P9-17 diagnostics, and C37 output/printing tests were
excluded.

The capture slot produced eight readable 1024x768 English/Korean light/dark
images: four scores visible after import and four transfer states showing
Student A moved while Student B became the source roster's first row. The
manifest and pre-grab assertions cover seven packaged fonts, locale-specific
font resolution, Latin/Hangul coverage, and the 25-row/six-column model. The
viewport shows about 14 rows at once with the remaining rows available by
scrolling. Visual review found no defect; the captures make no pixel-parity
claim.

The 106-input record found no changes after the final build/test; the intended
`tests/next/roster_editor_tests.cpp` working-tree edit was the only input that
differed from the pre-build HEAD snapshot, while the other 105 inputs matched
HEAD and the pre-build hashes. The generated Korean `.qm` was unchanged. All
173 pre-existing root captures and all 59 shared Calendar captures remained
byte-identical; the nine C36 PNG/manifest files are the only new root captures.
The nine prior Debug app-directory outputs were restored, and C35 capture files
remained unchanged. See the [C36 execution report](../../artifacts/phase10/p10-win-c36-roster-score-transfer-20261127/run-report.md)
and [fresh capture set](../../captures/next-c36-roster-score-transfer-20261127/).

### 2026-11-27 — Candidate 35 Windows x64 Roster editor/student model acceptance

Accepted at source commit `0e15866f6daff47b71b7303835b47dc1c40596ef`
(`Phase10 - Load packaged fonts in roster captures`), changing only
`cmake/tests/next.cmake` and `tests/next/roster_editor_tests.cpp`. The capture
fixture registers the six packaged Inter faces and Pretendard Variable through
`ResourceLoader`, applies the production locale family order, checks resolved
application/editor/table families and Latin `A`/Hangul U+AC00 glyph coverage,
preserves the application font size, and restores font, palette, locale, and
translator state.

The standard incremental Debug build of
`ClassMngrNextRosterEditorTests` succeeded. Registered CTest #335 passed the
filtered C35 selection (1/1, 5.76 s; 19 named slots): 15 editor/model behavior
slots — `editorLoadsOnDemandAndUsesOnlyActiveCellEditors`,
`modelDisplayModeShowsExtraRowsAndExtendsOnEdit`,
`safeCustomCellEditSkipsFullValidationAndMatchesCanonicalIssues`,
`customCellLengthBoundaryCrossingsRevalidate`,
`emptyRowTransitionsAndImportedGradesRevalidate`,
`rowHasDataMatchesTrimmedCellContent`,
`emptyRosterAndReadFailureHaveDifferentStatesAndNoFailureWrite`,
`automaticManualAndFailedSaveRetryRetainLatestDraft`,
`discardReloadsVisibleWindowAndClearsDraft`,
`structuredCellIssuesLocalizeAndQuestionableKoreanRequiresConsent`,
`exactWorkspacePathsPersistWidthsAndKeepSparseTailIndexes`,
`customColumnTailDataRequiresTwoStageConfirmation`,
`normalizedHeaderTailDataRequiresCancelOrExplicitDeletion`,
`ambiguousNormalizedDuplicateHeadersFailClosed`, and
`pathActionsRejectMalformedIdsBeforeOpeningWorkspace`; three editor
diagnostics —
`defaultHeapDiagnosticEventsCoverLoadedCellSaveAndSuccessfulLeave`,
`saveStageDiagnosticsBracketSnapshotAndFollowSaveBoundaries`, and
`defaultHeapAfterDeleteCheckpointFollowsWidgetAndChildDestruction`; and
`capturesEnglishAndKoreanLightAndDarkRosterStates`. C36 score import/transfer,
P9 diagnostics, C37 output/printing, and the unfiltered CTest were excluded.
This is focused acceptance evidence, not a project-suite pass.

The four fresh 1024x768 English/Korean light/dark captures show readable text
and the expected theme states. The manifest records the 25-row, 156-column
model and locale-specific font resolution. This is presentation evidence, not
pixel-parity evidence. The 100-input source set remained unchanged during
capture and verification; of 173 root capture files, only the five C35 outputs
changed and the other 168 remained byte-identical. All 59 shared Calendar
captures were unchanged, and the prior Debug app-directory outputs were
restored.

The first pre-font captures contained square glyphs. The first run after adding
font registration opened an MSVC assertion because `QVERIFY2` eagerly evaluated
a description that called `.error()` on a successful `std::expected`; it was
manually stopped after 209.03 s, while CTest's configured timeout was 1500 s.
The error access now occurs only in failure branches. A later default-sandbox
capture could not read the generated font package; the focused capture and
final filtered run passed using reviewed access. See the [execution report](../../artifacts/phase10/p10-win-c35-roster-editor-20261127/run-report.md),
[visual review](../../artifacts/phase10/p10-win-c35-roster-editor-20261127/visual-review.md),
[nested verification report](../../artifacts/phase10/p10-win-c35-roster-editor-20261127/font-fixture-fix-20261127/verification-report.md),
[exact command](../../artifacts/phase10/p10-win-c35-roster-editor-20261127/font-fixture-fix-20261127/ctest-final-19-c35-slots-command.txt),
and [fresh capture set](../../captures/next-c35-roster-editor-20261127/).

### 2026-11-27 — Candidate 33 Windows x64 Calendar acceptance

Accepted at source commit `0ff229f52479481a66e4e624f1e88620928d7329`, which
changes only `tests/next/calendar_page_tests.cpp`. The first build and captures
used nonstandard `build/windows-x64-debug-p10-c33` and did not qualify the
slice. The later incremental `ClassMngrNextCalendarPageTests` build succeeded
in standard `build/windows-x64-debug` after ordinary MSBuild FileTracker
`E_ACCESSDENIED` and a reviewed-escalation retry; prior commit
`d9f04bc9` contains the safe generated-resource recovery and exact-manifest
no-op baker change that enabled standard-folder work. Focused CTest #621 with
explicit `-C Debug` passed independently (1/1, 32.054 s); QtTest reported 32
passed, 0 failed, 1 skipped. This is focused evidence, not a project-suite
pass.

An intermediate run showed stale parent-QWidget captures while direct QML was
current. Capture readiness now brackets QWidget grabs with fresh `QQuickWidget`
frames, synchronizes via `QQuickWidget::grab()`, and crops the actual Quick
scene rather than the taller QWidget. A native-DPR probe found QWidget
geometry 1240×535 versus the 1240×500 Quick scene. All four English/Korean
light/dark page and Preferences captures were reviewed, with Campus meeting,
Term planning, and School holiday visible and no loading overlay. At DPR 1, the
unclipped, unscaled 1240×500 scene/root/window/direct/page comparisons had
zero differing pixels out of 620,000 per context, below the unchanged 0.5%
threshold, after four attempts per context. An RAII guard restores incoming
locale and palette for subsequent grid tests. The shared
`build/windows-x64-debug/calendar-captures` tree retained all 59/59 hashes;
`git diff --check` passed. See the [execution and capture report](../../artifacts/phase10/p10-win-c33-calendar-20261126/readiness-fix-20261127/report-restore-global-state-20261127.md),
[scene-bounds evidence](../../artifacts/phase10/p10-win-c33-calendar-20261126/readiness-fix-20261127/scene-bounds-bracket-report-20261127.md),
[independent focused CTest transcript](../../artifacts/phase10/p10-win-c33-calendar-20261126/readiness-fix-20261127/independent-verification-20261127/ctest-post-palette-fix.stdout.log),
[parity review](../../artifacts/phase10/p10-win-c33-calendar-20261126/readiness-fix-20261127/independent-verification-20261127/capture-review-summary.txt),
and the [fresh capture set](../../captures/next-independent-post-palette-fix-20261127/).

### 2026-11-27 — Candidate 34 Windows x64 Calendar import acceptance

Accepted at source commit `3d4f333b798cfd979d62ed4bbdbe7f9f2713ee85`
(`Phase10 - Show full Calendar import error details`). The incremental build
in `build/windows-x64-debug` emitted five executable targets; after an
ordinary MSBuild FileTracker `E_ACCESSDENIED`, the same command succeeded on
reviewed-escalation retry. One focused Windows x64 Debug CTest run passed all
six registrations: #41 parser, #261 startup dependency boundary, #434 import
use case, #552 campus-code adapter, #621 Next Calendar page/import, and #622
WorkspaceStore actions under reviewed escalation. The independent post-layout
run exited 0 in 32.525 s (CTest total 32.22 s); #621 reported 32 passed,
0 failed, 1 skipped. This is focused evidence, not a project-suite pass.

Early page-test runs failed without a useful LastTest diagnostic and emitted
no post-change images. Pre-fix images showed the full English error but clipped
Korean text after “The downloaded spreadsheet is missing”. The status label
now sizes to `heightForWidth()`; Korean light/dark captures show the full
`xl/workbook.xml.` detail, and the regression assertion covers both themes.
Import/parser text is unchanged. C33 images were not reused because their
manifest did not cover matching Candidate34 inputs. The fresh set contains 24
PNGs plus `calendar-captures.json`; page, Preferences, and all four import
outcomes were reviewed across English/Korean light/dark. The three page chips
are present with no loading overlay. Parity is complete with zero differing
pixels per context.

The refreshed 40-input SHA-256 manifest matches the committed blobs at the
Candidate34 commit; source snapshots before and after capture match, and the
capture manifest hash is
`0fecda98b905de7d52ae8280b2baabce4f25f1b91d8b7bcdec44f3d14e2fafd9`. The
shared `build/windows-x64-debug/calendar-captures` tree remained 59/59 hashes.
See the [post-fix CTest transcript](../../artifacts/phase10/p10-win-c34-calendar-import-20261127/independent-verification-layout-fix-20261127/ctest-six-layout-fix.stdout.log),
[run context](../../artifacts/phase10/p10-win-c34-calendar-import-20261127/independent-verification-layout-fix-20261127/ctest-six-layout-fix.run.txt),
[40-input manifest](../../artifacts/phase10/p10-win-c34-calendar-import-20261127/source-inputs.sha256),
and [source refresh report](../../artifacts/phase10/p10-win-c34-calendar-import-20261127/source-refresh-summary.md).
The [capture review](../../artifacts/phase10/p10-win-c34-calendar-import-20261127/independent-verification-layout-fix-20261127/capture-review-summary.txt),
[59-file shared-tree comparison](../../artifacts/phase10/p10-win-c34-calendar-import-20261127/independent-verification-layout-fix-20261127/shared-captures-comparison.txt),
[fresh capture set](../../captures/next-independent-c34-layout-fix-20261127/),
and [capture manifest](../../captures/next-independent-c34-layout-fix-20261127/calendar-captures.json)
hold the visual and hash evidence.

### 2026-11-27 — Phase 10 next-batch discovery (Candidates 34–53)

Read-only discovery at source HEAD
`2e26e6b09d0d75e4cff46efef79903d1edbd78e2` identified 20 Phase 7 entries,
Candidates 34–53. Candidate 41 (Campus Directory) is omitted: P10 C24 has 52
captures and focused directory CTest/admin-route evidence, and all 9 source
inputs match. Candidate 42 (Document Catalog navigation) is omitted because
P10 C22 has 13 current inputs for that navigation scope; PDF viewing is
explicitly outside the scope and remains with Candidate 43. The ordered next
batch is 18 slices:

1. [Candidate 34 — Calendar import](08-Phase-7-Progress-Log.md#L950): focused
   import-use-case, campus-code query, Next Calendar import-state tests and
   captures; reuse C33 import visuals only if the manifest proves fresh,
   matching inputs.
2. [Candidate 35 — Roster editor/student model](08-Phase-7-Progress-Log.md#L992):
   `ClassMngrNextRosterEditorTests` and English/Korean light/dark captures;
   no matching Windows package.
3. [Candidate 36 — Roster score import/student transfer](08-Phase-7-Progress-Log.md#L1010):
   editor import/transfer captures and WorkspaceStore actions; P10 C25 is
   class transfer, not student transfer.
4. [Candidate 37 — Roster templates/printing](08-Phase-7-Progress-Log.md#L1034):
   Next roster output and template-print tests. P10 C5's current-source
   comparison matches 13/15 inputs and covers By Day, Daily, and Per Class
   PDFs; confirm target definitions and cover Testing Classes and Extra Info.
5. [Candidate 38 — Speaking Evaluation core](08-Phase-7-Progress-Log.md#L1067):
   Next page tests and English/Korean light/dark captures; no Windows page
   workflow evidence.
6. [Candidate 39 — AI-assisted comments/batch workflow](08-Phase-7-Progress-Log.md#L1107):
   eligibility, prompt, selection, review, and apply cases; no Windows
   AI-comment evidence.
7. [Candidate 40 — Reports/PDF/PowerPoint/export jobs](08-Phase-7-Progress-Log.md#L1133):
   report widget, batch report, widgetless PDF, and UI/export states; reuse
   applicable P10 C5/C7 outputs and add current report UI/export cases. Make
   no live Office automation claim.
8. [Candidate 43 — Document viewer lifecycle/actions](08-Phase-7-Progress-Log.md#L1354):
   P10 C6 already had 16 Next and 16 Legacy captures whose source hashes match
   current viewer inputs, but did not run the focused Next QtPdf release
   suite; C22 did not open a PDF. C43 adds fresh captures and that lifecycle
   test evidence.
9. [Candidate 44 — Sub Prep class information/output](08-Phase-7-Progress-Log.md#L1412):
   class model/page, captures, and print tests; rebuild and capture current
   source because P10 C4/C53 renderer inputs changed. C53's terminal three-card
   grouping decision was resolved; C44 later found and repaired separate
   synthetic-reference page-assignment shifts in #165.
10. [Candidate 45 — App-wide Preferences](08-Phase-7-Progress-Log.md#L1456):
    model/snapshot adapters and the production Preferences route in Next
    bootstrap; no matching Windows route package.
11. [Candidate 46 — Admin/permission gates](08-Phase-7-Progress-Log.md#L1496):
    operation-level gate tests. P10 C24 has current captures but only directory
    CTest and shell-route evidence.
12. [Candidate 47 — User-initiated updates](08-Phase-7-Progress-Log.md#L1526):
    coordinator/shared presentation/manual Help route and 36-state capture
    matrix. Existing updater package and tests match except two CMake files;
    current route/presentation registrations remain to verify.
13. [Candidate 48 — Useful Links external navigation](08-Phase-7-Progress-Log.md#L1565):
    selection behavior, locale labels, and four captures. Existing launch
    package is partial (11/13), and bootstrap tests/CMake differ; rerun focused
    tests/captures.
14. [Candidate 49 — Workspace Calendar](08-Phase-7-Progress-Log.md#L1601):
    My Workspace page/calendar tests and capture. P10 C19 has 21 captures and
    focused tests but an incomplete source inventory; recheck inputs and
    refresh if needed.
15. [Candidate 50 — Classes parity/transfer boundary](08-Phase-7-Progress-Log.md#L1630):
    navigator/full-window captures and transfer workflow. P10 C20 page source
    differs, while C25 transfer inputs match; rerun the navigator and refresh
    captures if product inputs differ. C26–29 cover adjacent sections.
16. [Candidate 51 — Schedule import/output follow-up](08-Phase-7-Progress-Log.md#L1669):
    normal schedule integration, Schedule page/output, and five-block
    comparisons. P10 C30–32 are adjacent evidence; C5's integration source
    differs. Run the current integration target and check inputs before reuse.
17. [Candidate 52 — Document Catalog live-locale behavior](08-Phase-7-Progress-Log.md#L1701):
    bootstrap live-locale switch plus catalog/viewer tests and captures; C22
    covers navigation, not PDF/viewer-session behavior.
18. [Candidate 53 — Sub Prep PDF text mapping/output parity](08-Phase-7-Progress-Log.md#L1726):
    PDF finalizer/package tests and current C53 SQL parity capture. Hosted
    Phase 7 and local P10 C4 evidence are older; renderer and test CMake inputs
    differ, so rerun focused tests/current capture and retain the prior grouping
    observation as open.

Candidates 55–56 are reserved for the next discovery point, not this batch.
No build, test, or capture ran during discovery. The live order and statuses
are in the [current slice-batch tracker](Current-Slice-Batches.md).

### 2026-11-26 - Candidate 33 Windows x64 Calendar discovery

Read-only discovery confirmed four relevant CTest registrations: the Legacy
Calendar event-mutation parity suite, the Next startup dependency boundary,
the Next Calendar page suite, and the Next Calendar WorkspaceStore actions
suite. Only the Next page executable currently exists in the shared Debug
build. The Phase 7 Candidate #33 package has 12 macOS-origin reference images;
Candidate 19's Windows Workspace Calendar captures cover a separate page.
The Next capture slot writes to a populated fixed build directory containing
59 files, so execution will use an isolated x64 Debug binary directory. No
tests or captures ran during discovery. See
`artifacts/phase10/p10-win-c33-calendar-discovery-20261126/discovery-report.md`.

### 2026-11-26 - Candidate 32 Windows x64 Schedule output/printing discovery

Read-only discovery found adjacent Windows x64 C51 PDF and output-adapter
evidence, with current PDF/adapter executable hashes matching the prior
package. It does not include Candidate32's Testing Assignment editor, output
options, and representative PDF capture states. The current Schedule capture
target provides a `--c32` path. CTest lists five print-model, PDF, and adapter
registrations; the print-model executable is absent. The bounded next slice
will build the model/PDF/adapter tests and capture target, run the five focused
tests, and capture to a fresh `--c32` directory. `ctest -N` only was used.
No build, test, or capture ran. Evidence:
`artifacts/phase10/p10-win-c32-schedule-output-discovery-20261126/`.

### 2026-11-26 - Candidate 32 Windows x64 Schedule output/printing verification

At source HEAD `2a45dd9e37dc4bc041aa9faecf010e4b23ead5f0`, the Windows x64
Debug build succeeded for the print-model, print-PDF, Next output-adapter, and
visual-capture targets. The five focused CTests passed 5/5 under the Windows
platform renderer. A separate offscreen run failed only the PDF target; its
pixel/text diagnostics are preserved, and the PDF test passed under Windows
QPA. The fresh `--c32` Windows QPA capture exited 0 and produced 12 dialog
images plus a one-page PDF preview. The manifest references eight pending-slot
manager images reused from Candidate 29. All 19 source input hashes match;
every reference resolves and the reviewed Korean labels are readable. No
pixel-parity or native interaction claim is made. See
`artifacts/phase10/p10-win-c32-schedule-output-20261126/execution-report.md`
and `visual-review.md`.

### 2026-11-26 - Candidate 31 Windows x64 Schedule Import discovery

The existing P10-WIN-34 Windows x64 package already covers Candidate #31:
three focused CTests passed, followed by Legacy and Next capture CTests; its
72 PNG files and 94 SHA-256 entries verify. Current import test sources and
all three test executables match the package. The normal-import CMake block is
unchanged, and no product `src/` path changed since the package's build
baseline. `ctest -N` confirmed all three registrations without running them.
No duplicate build, test, or capture is proposed. This discovery ran no build,
test, or capture. Report and current input hashes:
`artifacts/phase10/p10-win-c31-schedule-import-discovery-20261126/`.

### 2026-11-26 - Candidate 30 Windows x64 Schedule verification

At source HEAD `f1bba551432781ae8b98b78718de23540a8761ad`, the
`ClassMngrNextScheduleWorkspaceStoreActionsTests` Windows x64 Debug build
succeeded in 17.84 seconds and its focused CTest passed 1/1 in 11.27 seconds.
The target declares three cases for path isolation, transactional testing
assignment behavior, and errors. Combined with the source-matched page/capture
executables and 38-record Windows package, Candidate 30 now has scoped
WorkspaceStore, page, and visual-capture evidence. All 11 direct input hashes
and artifact hashes match. No new capture was needed; no product or test source
changed. Details are in
`artifacts/phase10/p10-win-c30-schedule-20261126/`.

### 2026-11-26 - Candidate 30 Windows x64 Schedule discovery

Read-only discovery at current HEAD `d11ed895a77aa652c4ac5618fb99d8de41fcb688`
found an existing Windows x64 Schedule package from source HEAD
`6208ebe92b87d04b1beaa436396e166db1c095a5`. Its focused page and capture
CTest passed 2/2 and its manifest has 38 Regular/Intensive/Testing records.
Current-source comparison found 27/28 tracked inputs identical; the only file
hash difference is global `cmake/tests/next.cmake`. Both Schedule target blocks
are unchanged and both current executables match their recorded hashes.

The registered `ClassMngrNextScheduleWorkspaceStoreActionsTests` CTest has no
current x64 executable; the existing package did not cover it. The next bounded
slice will build that target and run its single CTest. `ctest -N` confirmed the
registration without running it. No build, test, or capture ran during this
discovery. Report and input inventory:
`artifacts/phase10/p10-win-c30-schedule-discovery-20261126/`.

### 2026-11-26 - Candidate 29 Windows x64 Testing Classes requalification

At source HEAD `1cb3fa3a8fc02c3c20934240ca1cb1066c994660`, the Visual Studio 18
2026 x64 Debug build succeeded for the manager-test and capture targets. The
focused CTest run passed 2/2 in 82.11 seconds, including all 16 declared
manager slots and the capture registration. A separate direct offscreen run
produced 32 decoded 1024x768 PNGs for Details, Notes, Roster, and Pending slot
across en_US/ko_KR and light/dark. The manifest uses class 3 from the 96-class
fixture; pending-slot state is Thursday at 10:00. All 25 source-input hashes
and 46 artifact inventory hashes match.

English and Korean labels are readable with no missing glyphs. The current
four-state source output exceeds the historical three-state README/manifest
and CMake comment; this evidence records current output without changing the
historical package or making a separate Roster acceptance decision. No product
or test source changed. Logs, captures, manifest, verification, and review are
in `artifacts/phase10/p10-win-c29-testing-classes-20261126/`. The bounded
offscreen result makes no pixel-parity or native-window claim.

### 2026-11-26 - Candidate 29 Windows x64 Testing Classes discovery

Read-only discovery at source HEAD `59ffb201ca17da1812e4ff2de1cf1ef975a5b44f`
confirmed current CMake/CTest registrations for
`ClassMngrNextTestingClassesManagerTests` and
`ClassMngrNextTestingClassesVisualCapture`; no matching Phase 10 Windows x64
capture was found. The manager test contains 16 slots. Historical Phase 7
materials specify 12 paired states (24 PNGs), but current capture source
iterates Details, Notes, Roster, and Pending slot, predicting 16 pairs (32
PNGs). The CMake comment and historical materials omit Roster, so execution
will verify and report the actual manifest and file set.

The bounded next slice will build the two Windows x64 Debug targets, run only
their registered CTests, and capture to fresh artifact storage. It will
validate manifest counts, fixture/selection, image dimensions and decoding,
and representative English/light and Korean/dark images across each emitted
state. This discovery ran no build, test, or capture. Report and source hashes:
`artifacts/phase10/p10-win-c29-testing-classes-discovery-20261126/`.

### 2026-11-26 — Candidate 28 Windows x64 Classes Details/Co-Teacher requalification

At source HEAD c6797a3a4f4e3e7bc3478735034fbbc8d137d09d, the Windows x64
Debug build exited 0 for ClassMngrNextClassesNavigatorPageTests,
ClassMngrNextClassesNavigatorWorkspaceStoreTests, and
ClassMngrNextClassesDetailsCoTeacherVisualCapture. The focused page and
WorkspaceStore CTests passed 2/2 in 56.94 seconds. Five selected Details and
Co-Teacher page cases and the path-actions transaction case each exited 0.
The paired offscreen capture exited 0 and produced 16 decoded 1024x768 PNGs
across eight section/locale/theme entries. All 17 source-input hashes match.

English and Korean labels are readable. The Legacy Details selector is blank
while Next shows Level 02, confirming the known Phase 7 fixture/catalog
limitation. Details schedule content extends below the crop; Co-Teacher data
is visible. These are descriptive observations with no pixel-parity or defect
conclusion. No product or test source changed. Logs, manifest, captures,
review, and verification are in
artifacts/phase10/p10-win-c28-classes-details-coteacher-20261126/.

### 2026-11-26 — Candidate 28 Windows x64 Classes Details/Co-Teacher discovery

Read-only discovery at source HEAD b67ee6ea922ceb5b7ac840ca0576a49495c8eb83
selected the paired Details/Times and Co-Teacher capture as the next bounded
Windows x64 follow-up. CMake and CTest inventory confirmed the current capture
target plus focused Navigator page and WorkspaceStore tests. No current-source
Phase 10 Windows x64 capture was found. The historical Phase 7 package has 16
images across four locale/theme pairs but is not Windows evidence.

Proposed acceptance: build the page-test, WorkspaceStore-test, and capture
targets as Windows x64 Debug; run only the two focused CTests and five page
cases plus the path-actions transaction case; capture directly into fresh
artifact storage. Validate the eight section/locale/theme entries and 16
1024x768 images, class 1, the tracked 96-class fixture, and readable English
and Korean labels. The known Level 02 Legacy selector/catalog mismatch is a
fixture observation, not a new defect finding. The differing shells prevent a
pixel-parity conclusion. This discovery ran no build, test, or capture. Its
report and 17 source hashes are in
artifacts/phase10/p10-win-c28-classes-details-coteacher-discovery-20261126/.

### 2026-11-26 — Candidate 27 Windows x64 Classes Notes requalification

At source HEAD 602e33f2fcc2617234eee5154efcd7fad0e14bfd, the Windows x64
Debug build exited 0 for ClassMngrNextClassesNavigatorPageTests,
ClassMngrNextClassesNavigatorWorkspaceStoreTests, and
ClassMngrNextClassesNotesVisualCapture. The focused page and WorkspaceStore
CTest selection passed 2/2 in 46.85 seconds. Five Notes page cases and the
classNotesPathActionsBoundTextAndPreserveDetailsTransactionally case each
exited 0. The paired offscreen capture exited 0 and produced eight decoded
1024x768 PNGs across four locale/theme pairs. All 17 source-input hashes match.

English and Korean labels are readable. The Legacy Save widget was found but
hidden outside the viewport in all four entries: the page measured 1024x843
for English with Save at (35,816), and 1024x841 for Korean with Save at
(35,814), both 100x30. Next's Save Changes control is visible in its route.
The cropped viewport and differing shells are observations only; no
pixel-parity or defect conclusion is made. No product or test source changed.
The manifest, captures, review, logs, and verification are in
artifacts/phase10/p10-win-c27-classes-notes-20261126/.

### 2026-11-26 — Candidate 27 Windows x64 Classes Notes discovery

Read-only discovery at source HEAD c1f4cc5f24f00f090a7c3292ded3b0f26c6929e2
selected the paired Classes Notes and Time Filler capture as the next bounded
Windows x64 follow-up. The current CMake registers the Notes capture, Classes
Navigator page tests, and Navigator WorkspaceStore tests; CTest -N confirmed
their names without running them. No current-source Phase 10 Windows x64 Notes
capture was found. The existing Phase 7 package covers eight Legacy/Next
images across four locale/theme pairs, but its historical Candidate 26 result
is not Windows evidence.

Proposed acceptance: build the page-test, WorkspaceStore-test, and Notes
capture targets as Windows x64 Debug; run only the two focused CTests plus the
five Notes page cases and one path-actions transaction case; run the capture
directly into fresh artifact storage. Validate eight 1024x768 images, class 1,
the four locale/theme entries, Notes/Time Filler context, and the actual
Legacy Save-widget geometry/visibility recorded in the manifest. Review
readable English and Korean text without a pixel-parity claim. The capture
harness does not explicitly select a font. This discovery ran no build, test,
or capture. Its report and 17 source hashes are in
artifacts/phase10/p10-win-c27-classes-notes-discovery-20261126/.

### 2026-11-26 — Candidate 26 Windows x64 Classes Analytics requalification

At source HEAD 121852f289bd9c1db2c0ebd189cfdd535a0d5939, the Windows x64
Debug build exited 0 for ClassMngrNextClassesNavigatorPageTests and
ClassMngrNextClassesAnalyticsVisualCapture. The focused page CTest passed 1/1
in 9.26 seconds, and both selected Analytics QtTest cases exited 0. The final
offscreen paired capture exited 0 and produced 16 readable Legacy/Next images
at 1024x768 across four locale/theme pairs, each covering All and Winter for
selected class 1. All 16 source-input hashes match.

English and Korean labels are readable; no missing-glyph squares were seen.
The Legacy and Next shells differ, some Korean Legacy controls remain in
English, and the fixed viewport crops lower content. These are descriptive
observations only, with no pixel-parity or defect conclusion. The initial
FileTracker build attempt and default-QPA capture attempt are preserved as
environment diagnostics; the build retry passed with artifact-local temp,
and CTest/capture passed with isolated temp/profile paths and the registered
offscreen settings. No product or test source changed. Logs,
manifests, captures, review, and verification are in
artifacts/phase10/p10-win-c26-classes-analytics-20261126/.

### 2026-11-26 — Candidate 26 Windows x64 Classes Analytics discovery

Read-only discovery at source HEAD 53e5fb9f89f38ea3bb7be7ea41c650a454d60d87
selected the current paired Classes Analytics capture as the next bounded
Windows x64 follow-up. CMake registers
ClassMngrNextClassesAnalyticsVisualCapture and
ClassMngrNextClassesNavigatorPageTests. The tracked Phase 7 package covers
Legacy/Next All and Winter states for class 1 across four locale/theme pairs;
its different Legacy and Next shells do not support a pixel-parity claim. No
prior Phase 10 Windows x64 populated Analytics capture was found.

Proposed acceptance: build both targets as Windows x64 Debug, run only the
Navigator page CTest and review its two Analytics-specific cases, then run the
capture executable directly into fresh artifact storage. Validate the 16
1024x768 images, four locale/theme entries, selected class, All/Winter rows,
readable English and Korean labels, matching route context, and source hashes.
The current capture harness does not explicitly select or record an
application font, so glyph readability needs direct review. This is a
discovery only; no build, test, or capture ran. The report and 16 source hashes
are in artifacts/phase10/p10-win-c26-classes-analytics-discovery-20261126/.

### 2026-11-26 — Candidate 25 Windows x64 Class Transfer requalification

At source HEAD ad46ba419bc4b83c084ce6bdb83dcced2fabb66f, the Windows x64
Debug build exited 0 for ClassMngrNextClassTransferWorkflowTests and
ClassMngrNextClassTransferVisualCapture. The focused Next workflow CTest passed
1/1 in 46.35 seconds. The direct offscreen capture exited 0 and produced the
24 Legacy/Next images for export selection, import review, and conflict
feedback across en_US/ko_KR and light/dark. All images decode at 1024x768; all
ten source-input hashes match.

The final captures use packaged Inter at 11 pt for English and Pretendard
Variable at 11 pt for Korean. The initial missing-glyph run is preserved as a
diagnostic and superseded by the test-only font-registration correction in
ad46ba41. Review recorded readable labels, visible conflict feedback, clipped
Legacy export rows at the fixed viewport, and an elided Next Matches value.
These are observations only: no pixel-parity or native Windows UI claim is
made. The broad Legacy aggregate and full repository suite were not run; no
product source changed. Evidence is in
artifacts/phase10/p10-win-c25-class-transfer-20261126/.

### 2026-11-26 — Candidate 25 Windows x64 capture font harness correction

At source HEAD 0b4fd7c521d2bb93678970565c1cf3057dd132d1, the first Windows x64
offscreen Class Transfer capture target exited 0 and wrote 24 PNGs, but every
English and Korean label rendered as missing-glyph squares. The capture
harness had not registered the packaged fonts. This is a capture-environment
result, not a product defect; those images are preserved as diagnostics.

The test-only harness now registers packaged Inter-Regular and
PretendardVariable, selects the corresponding 11 pt application font by
locale, and records font family and size in each manifest locale/theme entry.
The capture target rebuilt successfully and a fresh validation capture exited
0. All 24 images decoded at 1024x768; visual review of English/light and
Korean/dark Legacy/Next export, review, and conflict states found readable
text. The workflow CTest passed 1/1 earlier in this run, before the capture-
only correction; its target/source was unchanged. The font-validation result
and superseded images are retained in
artifacts/phase10/p10-win-c25-class-transfer-20261126/.

This correction changes no product source and makes no pixel-parity claim.
Candidate 25 still needs a final current-source Windows x64 requalification
after the harness source is committed.

### 2026-11-26 — Candidate 25 Windows x64 next-slice discovery

Read-only discovery at source HEAD 2ad30f2cbf0aaf06d3ea325f3dd4da0489fa67c5
found no current-source Windows x64 Class Transfer capture artifact. The
historical Phase 7 package records 12 Legacy/Next state pairs (24 PNGs) for
export selection, import review, and schedule-conflict feedback across four
locale/theme pairs, but its README claims no Windows result and explicitly
makes no visual-parity claim.

The current source registers ClassMngrNextClassTransferWorkflowTests and
ClassMngrNextClassTransferVisualCapture. CTest lists both; the capture target
accepts a caller-provided output directory, so a follow-up can avoid its
registered fixed build-tree path. The capture uses the tracked 96-class
workspace fixture. The historical README also records one Legacy aggregate
failure whose origin is unknown; the proposed slice is limited to the Next
workflow test and paired capture.

Proposed bounded follow-up: build both current-source targets for Windows x64
Debug, run only the Next workflow CTest, capture into fresh artifact storage,
and review the 24 images, manifest, states, and hashes. No build, test, or
capture was run during discovery. The source inventory and discovery report
are in artifacts/phase10/p10-win-c25-class-transfer-discovery-20261126/.
Candidate 11's installed geometry/font task remains separate.

### 2026-11-26 — Candidate 24 Windows x64 Campus Directory and C46 states

At source HEAD 9c01f4e40dd37ee3579f205891bd4c852918c5ed, the three Debug x64
targets ClassMngrNextCampusDirectoryTests,
ClassMngrNextCampusDirectoryVisualCapture, and ClassMngrNextNavigationTests
built successfully. A direct confirmation build recorded exit code 0 using
Visual Studio 18 2026, MSBuild 18.12.3, CMake 4.4.2, and Qt 6.12.0 MSVC x64
Debug.

The focused ClassMngrNextCampusDirectoryTests CTest passed 1/1 with -C Debug.
The exact navigation slot
shellAdminMenuIsCapabilityGatedAndManageCampusesUsesNavigationGuard passed
with 3 passed, 0 failed, and 0 skipped. Its QtTest log includes a Qt font
directory warning from the installed Qt package.

The offscreen capture target exited 0 and produced 40 C41 route captures and
12 C46 Admin/authorized/read-only captures across en_US/ko_KR and light/dark.
All 52 PNGs decoded: 48 route images are 1024x768 and four Admin-menu strips
are 1024x49 or 1024x50. Review found the Manage Campuses menu item, the
authorized Save control, the read-only notice with editing controls hidden,
localized Korean labels, and the Bundang map/building images. These are
observations; Legacy keeps a dashboard while Next uses individual routes, so
no pixel-parity claim is made.

All nine source-input hashes match. User profile, temporary files, and
settings were isolated in the artifact directory. No installed app, native
Windows window, physical input, UIA, or native clipboard was exercised. The
first multi-config CTest invocation omitted -C Debug and was not run; the
configuration-specific rerun passed. A hidden build wrapper stayed open after
the target outputs; after confirming no active build/compiler processes, only
that wrapper was stopped, and a direct rebuild captured exit code 0. The full
report, manifests, logs, and hash inventory are in
artifacts/phase10/p10-win-c24-campus-directory-20261126/.

No product or test source changed. Candidate 24's scoped offscreen evidence is
recorded; native Windows interaction and pixel parity remain open.

### 2026-11-26 — Candidate 2 Windows x64 Edit/clipboard logic follow-up

At source HEAD `23f1976973ba899f8f9a4c4863e9f43b87d4b65f`, the Debug x64
`ClassMngrNextNavigationTests` target built successfully with Visual Studio 18
2026, MSBuild 18.12.3, CMake 4.4.2, and Qt 6.12.0. The focused
`shellEditActionsFollowFocusDispatchAndClipboard` slot passed with exit code 0
(3 QtTest phases passed, 0 failed, 0 skipped; 196 ms). The slot covers Edit
menu enabled states and shortcuts, action dispatch, copy/cut/paste, undo/redo,
and blocking cut/paste in read-only editors.

Qt loaded `qoffscreend.dll`; `qwindowsd.dll` was not loaded. The clipboard
assertions therefore used Qt's offscreen clipboard backend, and the Windows
user clipboard was not read or modified. This is focused action logic, not
native Windows clipboard, physical focus, UIA, or window evidence. The build
reconfigured its existing tree and regenerated 199 runtime resource records.
The accepted run, source hashes, toolchain, and logs are in the
[execution report](../../artifacts/phase10/p10-win-c2-edit-clipboard-offscreen-20261126/execution-report.md).
An initial wrapper attempt captured a passing QtTest transcript but not a
reliable child exit code; it is retained as diagnostic evidence, and the
accepted rerun records both exit code 0 and the passing totals. No product or
test source changed. Candidate 2 and Phase 10 remain open.

### 2026-11-26 — Windows x64 next-batch discovery

Read-only discovery at source HEAD `fe48d3484be80fbdc69ce9e299a1154192ed0fc6`
found that Candidate 6 already supplies the current-source-equivalent Windows
x64 Document Viewer state matrix: 16 Next and 16 Legacy captures, all four
locale/theme pairs, and Ready/error/closed/reopened states. Its C6 manifest
contains 35 source inputs; 34 C++/header files still match, and the sole
difference is unrelated edits elsewhere in `cmake/tests/next.cmake`. No
duplicate Candidate 23 capture run is needed for this Windows x64 scope.

The next visual candidate is Candidate 24, current-source Campus Directory
plus the C46 Admin menu, authorized, and read-only Information states. The
existing capture target writes both sets to a supplied output directory and
uses packaged Bundang data with a target-local Legacy resource alias. No
Campus Directory Windows x64 capture artifact was found. The selected follow-
up will build `ClassMngrNextCampusDirectoryTests` and
`ClassMngrNextCampusDirectoryVisualCapture`, run the focused CTest, and capture
40 C41 paired-route PNGs plus 12 C46 state PNGs into fresh artifact storage.
No builds or tests were run during discovery. Full details and source hashes
are in the [discovery report](../../artifacts/phase10/p10-win-next-batch-discovery-20261126/discovery-report.md).

Candidate 11's installed geometry/font comparison remains a separate open
Windows x64 task. Native interaction, Windows ARM64, macOS, and cross-host
Phase 10 requirements remain open.

### 2026-11-25 — Phase 10 start precheck passed

At the user's request, an independent local Tester reviewed the fresh
Windows x64 Release precheck at
artifacts/phase9/p9-19-exact-release-builds/p10-release-precheck-20261125-115431-f8d41043.
The receipt SHA-256 is
977cd992aeff4f85fb4226275fa61358823d2f449cd1d5873f314cf7a1254192.
Its 2,377-file source inventory SHA-256 is
4f792604d5d0cfdcf7581cf1e875291a60c810b232c7d2d083243aeaddb83f25, and
the current source matched. The verified toolchain was VS2022 x64/v143
14.44.35207 with Windows SDK 10.0.26100.0. Four focused CTests passed:
ClassMngrNextBootstrapTests, ClassMngrNextPageHostTests,
ClassMngrNextClassesNavigatorPageTests, and
ClassMngrNextClassesNavigatorVisualCapture. The executable SHA-256 is
669ee067ff9efe2995cd5f81f8071e169323b1da931742cb3ccda8e5ad7f257d; the
CTest log SHA-256 is
6a1110f231c803532b466a31de8c21360cd678e2aa605098ab53f063e95e4347.

This passing focused precheck authorizes Phase 10 to start. It is not Phase 9
final packaged Release evidence and does not complete Phase 9 or satisfy its
full Windows x64 Debug CTest. Those remaining Phase 9 items are deferred to
Phase 14 after Phase 13. Phase 10 parity work and exit requirements remain
unchanged. The repository-root build directory remains empty by user request.

The active Batch 1 discovery is in the [current slice-batch tracker](Current-Slice-Batches.md).
Its visual candidates are discovery targets, not verified current-source
defects; requalify with source-bound captures and record source, toolchain,
fixture, and raw artifacts.

### 2026-11-25 — Phase 10 paused for Linux switch

The user paused this session to switch to Linux. Phase 10 remains In Progress.
Batch 1 candidate 1, focused Linux verification of migrated Phase 7 behavior,
has not run. Resume on Linux with the standard `linux-gcc-debug` preset and
the 19 selected CTest executables listed in the canonical
[session handoff](../../agent_docs/latest_session_work.md). Do not rerun the
full Phase 7 suite. The current Windows environment had no local Linux runtime;
the temporary hosted-workflow fallback was removed, and no GitHub workflow
was triggered.

The focused Windows x64 Release precheck passed and authorizes Phase 10 start
only; it does not satisfy Phase 9's final Release gate. The Phase 9 transition
commit `95c2d4abf3ab03ff69e6871a7b10b6a93c0efd87` is pushed to
`origin/Qt-Rewrite`. Phase 9 remains In Progress and incomplete with all
remaining work deferred to Phase 14 after Phase 13 under the unchanged gates.

### 2026-11-25 — Linux continuation paused after Candidate 14

The user directed work to stop after the current candidate and asked for
candidate completion states. The [Batch 1 tracker](Current-Slice-Batches.md)
now marks Candidates 1–14 as having bounded Linux evidence, with Candidate 4
disposition still open and Candidate 11 partial; Candidates 15–20 are not
started. Phase 10 remains In Progress and its cross-platform exit gate remains
open. Candidate 15 is the next entry point on resume. No commit, push, or
remote workflow occurred.

- **Candidate 12 — My Classes:** Fresh source-bound Linux captures used the
  production fonts in four locale/theme pairs. Next grade tabs no longer elide
  Korean `E4`; the empty status label is hidden while empty and error messages
  remain visible; the combined header/content gap matches Legacy at 24 px. The
  selected tab begins at y=129 in all pairs. Focused page/capture checks passed
  and the independent review verified the captures. Existing typography,
  selector-density, schedule-text, and Korean room-label differences remain
  accepted; empty-state captures, forced tab overflow, and other hosts remain
  open. See the [capture report](../../artifacts/phase10/p10-b1-c12-linux-my-classes-20261125T104422Z-header-gap-fb5828ab/manifest.json)
  and [independent review](../../artifacts/phase10/p10-b1-c12-header-gap-final-independent-review-20261125T104803Z-fb5828ab/report.md).
- **Candidate 13 — Schedule display:** Fresh Linux captures and independent
  review covered the toolbar, all display modes, overflow, and Intensive text.
  Next now sizes the plain Testing assignment row from translated wrapped text
  and available width, and uses the catalog's translated Korean room prefix.
  Focused page/capture CTests passed 2/2. Extreme 256-character Regular and
  Testing labels clip in both routes; Next exposes their full text through
  display, accessibility, and tooltip data, and the compact-row behavior is
  accepted. Other hosts remain unreviewed. See the [final capture report](../../artifacts/phase10/p10-b1-c13-korean-room-prefix-20261125T121321Z-fb5828ab/report.md),
  [independent review](../../artifacts/phase10/p10-b1-c13-korean-room-prefix-independent-review-20261125T123000Z-fb5828ab/report.md),
  and [long-label review](../../artifacts/phase10/p10-b1-c13-wrap-stress-independent-review-20261125T124500Z-fb5828ab/report.md).
- **Candidate 14 — Schedule Import preview:** Fresh Linux Legacy/Next captures
  verified the compact Next preview still clips Meeting times at the initial
  horizontal position; full strings are now exposed through tooltip and
  accessibility roles. The deterministic first typed overlap now appears in
  localized status with both classes and time ranges; Apply remains disabled.
  The five locale catalogs and their Phase 4 inventory records were updated.
  App-state validation, Legacy import dialog, and Next integration CTests each
  passed 1/1, and an independent review verified the captures and inventory
  delta. Windows/macOS and live screen-reader/tooltip interaction remain open.
  See the [implementation report](../../artifacts/phase10/p10-b1-c14-preview-access-conflict-20261125T133418Z-fb5828ab/report.md)
  and [independent review](../../artifacts/phase10/p10-b1-c14-preview-access-conflict-independent-review-20261125T135300Z-fb5828ab/report.md).

Candidates 5–10 also have focused Linux evidence, with their platform-specific
follow-ups still open; Candidate 11 remains partial because a full installed
Next runtime was not staged. Candidate 4's page-break/product disposition was
unresolved at that point; its later user decision and Windows x64 evidence are
recorded below. At the time of that pause, Candidate 15 was the resume point;
Candidate 19 still triggers next-batch discovery.

### 2026-11-26 — Windows x64 follow-up through Candidate 5

Phase 10 remains In Progress. Candidates 1–5 now have Windows x64 evidence;
resume with Candidate 6 Windows x64. Candidates 6–10 and 12–14 have no
Windows x64 follow-up yet; Candidate 11 remains partial Linux evidence.

- **Candidate 1:** The exact selected 19 migrated-feature CTests passed 19/19
  in Windows x64 Debug (265.79s). Toolchain: VS18 2026, MSVC 19.52.37029,
  SDK 10.0.28000, Qt 6.12.0. A one-line `ClassMngrAboutPresentation` test link dependency was added at
  `cmake/tests/next.cmake:782`; no C2/C3 product implementation changed. See
  [CTest log](../../artifacts/phase10/p10-win-c1-c3-filetracker-20261125T153339Z-8dadae2b/ctest-c1-exact19-followup5.log)
  and [commands](../../artifacts/phase10/p10-win-c1-c3-filetracker-20261125T153339Z-8dadae2b/p10-win-c1-c3-commands-followup5.txt).
- **Candidates 2–3:** Windows x64 offscreen `ClassMngrNextNavigationTests`
  and `ClassMngrNextSpeakingEvaluationPageTests` passed 1/1 each and were
  independently accepted for tested behavior. Native interactive Windows
  focus, clipboard, and window behavior remain open. See the
  [Candidate 2 log](../../artifacts/phase10/p10-win-c1-c3-filetracker-20261125T153339Z-8dadae2b/ctest-c2-navigation-followup5.log)
  and [Candidate 3 log](../../artifacts/phase10/p10-win-c1-c3-filetracker-20261125T153339Z-8dadae2b/ctest-c3-speaking-redo-followup5.log).
- **Candidate 4:** The user selected the historical grouping as the product
  contract: Teachers 22–24 stay together on page 11 and Sub Notes starts on
  page 12. The shared pagination renderer and focused test were updated;
  `ClassMngrSubPrepPrintPdfTests` passed 1/1, and independent review accepted
  Windows x64. Refreshed C53 has 12 Sub Prep and 5 roster pages; all 17
  Legacy/Next rasters match at 150 DPI, the SQL oracle reports 750 students,
  30 class headers, and 0 bullets, and extracted Legacy/Next text matches
  (11,119 chars) with 30 class notes and 24 teacher notes. The older historical
  reference is `sourceBound=false`. The strict Next Sub Prep PDF diagnostic
  found 903 U+0009 TAB mappings and zero unmapped; that diagnostic is not a
  pass. The formal strict C53 audit passes for the Next roster PDF. Windows
  ARM64 and macOS remain open. See the [independent report](../../artifacts/phase10/p10-win-13-subprep-c53-repair-20261126T023203/report.md)
  and [test log](../../artifacts/phase10/p10-win-13-subprep-c53-repair-20261126T023203/subprep-test-final.log).
- **Candidate 5:** Schedule, Roster, and Speaking targets passed 7/7 with
  page, text, geometry, and raster checks; independent review accepted this
  Windows x64 matrix. Candidate 4's refreshed C53 is the Sub Prep row. Windows
  ARM64/macOS remain open. Cross-host comparison values and an LNK4075 warning
  are documented; two capture environment assignments were not fully
  recorded. See the [matrix report](../../artifacts/phase10/p10-win-c5-output-parity-20261125T170351Z/report.md).

For the Windows run, resource input byte drift was corrected only for guarded
HEAD/inventory-identical CRLF variants; all 238 Phase 4 inventory records pass.
A process-only TEMP/TMP override avoided MSBuild FileTracker denial; the Phase
4 verification evidence is [here](../../artifacts/phase10/p10-win-c1-c3-filetracker-20261125T153339Z-8dadae2b/phase4-verify-238-followup5.json).

### 2026-11-26 — Windows x64 follow-up through Candidate 18; Candidate 19 started

Phase 10 remains In Progress. Candidates 6–10 and 12–18 now have bounded
Windows x64 follow-up evidence; Candidate 11 remains partial because a full
installed Next runtime was not staged. These Windows captures and tests do not
close native interactive, Windows ARM64, or macOS requirements unless stated.

- **Candidate 6 — Native printing:** Independent review accepted bounded
  Windows x64 headless viewer and print-route evidence: two capture CTests and
  focused injected print slots passed. No native dialog, printer, print job,
  or physical output was exercised. See the [report](../../artifacts/phase10/p10-win-36-c6-headless-print-20261126/report.md).
- **Candidates 7–10 — PowerPoint, updater, file workflows, external launches:**
  Focused Windows x64 service/fallback tests passed 2/2 for Candidate 7, updater
  tests passed 2/2 for Candidate 8, and file-workflow tests passed 10/10 for
  Candidate 9. Candidate 10 verified injected URL/folder routes and a fake
  local-file opener; registered OS handlers, Office COM/PowerPoint rendering,
  native installer/folder UI, native pickers, and real browser/Explorer launches
  remain open. Evidence: [C7](../../artifacts/phase10/p10-win-c7-windows-x64-debug/report.md),
  [C8](../../artifacts/phase10/p10-win-22-updater-windows-x64-debug/report.md),
  [C9](../../artifacts/phase10/p10-win-25-file-workflow-followup/report.md),
  [C10](../../artifacts/phase10/p10-win-27-external-launch-windows-x64-debug/report.md)
  and its [local-file follow-up](../../artifacts/phase10/p10-win-27-external-launch-windows-x64-debug/follow-up.md).
- **Candidate 12 — My Classes:** Windows x64 populated, empty, and summary-read
  error capture CTests passed 3/3; the accepted populated captures stayed
  byte-identical to the prior Windows run. Forced grade-tab overflow remains
  open because unsupported grade labels collapse to “Other.” See the
  [state follow-up](../../artifacts/phase10/p10-win-29-my-classes-state-followup-20261126/report.md)
  and [populated capture report](../../artifacts/phase10/p10-win-29-my-classes-visual-20261126/report.md).
- **Candidate 13 — Schedule display:** A test-only precision correction to
  `plainTextEvidence` preserved all fit and containment assertions. The focused
  page and capture CTests passed 2/2; 38 Legacy/Next records were captured.
  Testing rows grow in Next to fit wrapped room text, while long Intensive text
  remains available to accessibility/tooltip roles. Pixel parity is not
  claimed. Independent review found the manifest's same-data field is
  hard-coded and a screenshot-order concern inconclusive; current source order
  did not establish a product defect. See the [report](../../artifacts/phase10/p10-win-13-schedule-harness-fix-20261126T065642/report.md).
- **Candidate 14 — Schedule Import preview:** Focused model/dialog/integration
  checks and both Legacy/Next capture CTests passed. The artifact set has 72
  PNGs across four locale/theme pairs; live tooltip and screen-reader behavior
  remain open. See the [report](../../artifacts/phase10/p10-b1-c14-preview-access-conflict-windows-x64-20261126T065044/report.md).
- **Candidate 15 — Teacher Profile:** The capture CTest and focused birthday
  clear/save/reopen slot passed; four page images were readable. Native popup,
  pointer, keyboard/IME, and accessibility behavior remain open. See the
  [report](../../artifacts/phase10/p10-win-15-teacher-profile-followup-20261126/report.md).
- **Candidate 16 — My Details and Signature:** The four-locale/theme capture
  CTest and three focused signature slots passed; all 16 images were reviewed
  and readable. Native picker, keyboard/IME, and screen-reader behavior remain
  open. See the [report](../../artifacts/phase10/p10-win-16-my-details-signature-20261126/report.md).
- **Candidate 17 — Staff Directory:** Independent review accepted the Windows
  x64 offscreen evidence: the unit CTest passed 1/1, four registered capture
  CTests passed, and four direct cases exited 0. All 16 PNGs were readable and
  all 67 hashes verified. Eight page-relative manifests measure Legacy table
  bottom Y=670 and Next Y=676 (+6 px), matching the historical direction; no
  pixel-parity threshold was applied. Native DPI/window behavior, ARM64, and
  macOS remain open. See the [review summary](../../artifacts/phase10/p10-win-37-staff-directory-20261126/review-summary.json)
  and [hash inventory](../../artifacts/phase10/p10-win-37-staff-directory-20261126/SHA256SUMS.json).
- **Candidate 18 — Upcoming Birthdays:** Independent review accepted the final
  focused CTest run (7/7), 16 readable populated/empty captures, four manifests,
  and 20 matching hashes. Legacy and Next PNGs are byte-identical per pair;
  Inter/Pretendard Variable resolution and Hangul support are recorded. Native
  display behavior, ARM64, and macOS remain open. See the [report](../../artifacts/phase10/p10-win-18-upcoming-birthdays-20261126T0852KST/report.md).

Candidate 19's next-batch discovery is complete, and its Windows x64 visual
follow-up is now in progress. The current harness
(`tests/next/my_workspace_visual_capture.cpp`) covers the initial embedded
Calendar view in all four locale/theme pairs but does not scroll to the lower
Upcoming section. Requalification will capture upper and lower Legacy/Next
views and record actual shell labels, including the reported Korean difference.
The focused CTests are `ClassMngrNextMyWorkspaceVisualCapture`,
`ClassMngrNextMyWorkspacePageTests`, and `ClassMngrNextCalendarPageTests`; no
Candidate 19 result is available yet.
Candidate 20's source mapping has also begun as read-only exploration; no
Windows Candidate 20 implementation or verification has started.

The beyond-20 scan found two further discovery targets, not confirmed defects:
the historical Initial Setup Wizard package has 14 Legacy/Next stage pairs but
omits English/dark and Korean/light ([README](../../docs/qt-rewrite/visual-baseline/next/phase-7/initial-setup-wizard/README.md));
the historical Document Catalog package contains Next states without a Legacy
pair ([README](../../docs/qt-rewrite/visual-baseline/next/phase-7/document-catalog-c42/README.md)).
Document Viewer and Campus Directory already have historical four-pair
Legacy/Next packages. Requalify all historical findings against current source.

### 2026-11-26 — Windows x64 follow-up through Candidate 21; Candidate 22 started

Phase 10 remains In Progress. Candidates 19–21 now have bounded, independently
accepted Windows x64 evidence. Candidate 22 is the next entry point. These
offscreen runs do not close Windows ARM64, macOS, or native-interaction gates.

- **Candidate 19 — My Workspace Calendar:** The focused page and Calendar page
  CTests passed in an earlier valid run; the capture CTest then failed because
  the Legacy scrollbar range changed during layout. After bounded settling and
  an 18 px heading alignment, the focused capture CTest passed 1/1. Independent
  review accepted all 21 PNGs and 134 hashes. The lower Upcoming heading and an
  event row are visible in all eight Legacy/Next locale/theme captures. Korean
  Legacy shell labels remain English while Next uses Korean labels; actual
  strings are recorded without a defect conclusion. See the
  [report](../../artifacts/phase10/p10-win-c19-calendar-20261126/report.md).
- **Candidate 20 — Classes states/localization:** Independent review accepted
  all 24 PNGs, 12 manifest entries across four locale/theme pairs, 37 hashes,
  and both focused CTests. The initial build failed in MSBuild FileTracker
  with E_ACCESSDENIED when TEMP/TMP pointed to the user temp directory; the
  artifact-local retry built both targets and passed both tests. The Next
  read-error diagnostic continues below the 800×600 capture edge while the
  localized status and Retry control remain visible. See the
  [review notes](../../artifacts/phase10/p10-win-c20-classes-20261126/review-notes.md).
- **Candidate 21 — Initial Setup Wizard locale/theme coverage:** Independent
  review accepted 60 final PNGs (28 Legacy/Next stage pairs and four extra Next
  personal-details captures), eight font records, 325 hashes, and five focused
  capture CTests. Review found the first Legacy captures had missing glyphs
  because the test bypassed production FontManager initialization. The
  capture-only harness now links, loads, and applies bundled Inter/Pretendard
  fonts per locale, asserts a resolved family and U+AC00 support, and restores
  the QApplication font. The final Korean text renders; pre-fix tofu images
  remain preserved as diagnostics, not accepted captures. See the
  [visual review](../../artifacts/phase10/p10-win-c21-initial-setup-wizard-20261126/visual-review.md).
- **Candidate 22 — Document Catalog paired visual review:** Current-source
  Windows follow-up is underway. The Legacy `Sidebar` accepts the same typed
  `DocumentCatalogProjection` used by Next; a sidebar-region pair is feasible.
  The historical package contains Next shell captures without a Legacy pair.
  Full-window Legacy parity is outside this mapped scope, and no result or
  product-defect conclusion is available yet. See the
  [historical package](../../docs/qt-rewrite/visual-baseline/next/phase-7/document-catalog-c42/README.md).

### 2026-11-26 — Candidate 22 accepted; supplemental Windows follow-ups closed

Candidate 22's current-source Windows x64 sidebar-region review was independently
accepted. Two focused CTests passed. The artifact set contains 12 PNGs and 24
verified hashes: four Next full-shell captures plus eight matched Legacy/Next
sidebar-tree images, 254×630, across en_US/ko_KR and light/dark. The manifest
records 7 folders and 30 documents, the same selected stable ID
`document_guides_lesson_planning`, and no loaded PDF body; the capture target
records zero `QPdfDocument` instances and zero document-body diagnostics.
Korean labels and the selected row are visible in both trees. At the fixed
254-pixel Next tree width, some long sibling labels elide, while the selected
label remains readable. This is a sidebar-region comparison and makes no
full-window Legacy parity claim. See the
[review notes](../../artifacts/phase10/p10-win-c22-document-catalog-20261126/review-notes.md).

With Candidate 22 accepted, the supplemental Windows x64 follow-ups for
Candidates 19–22 are closed. Phase 10 remains In Progress: Candidate 11 is
partial Linux evidence, and Windows ARM64, macOS, native-interaction, and
cross-host requirements remain open.

### 2026-11-26 — Candidate 11 Windows x64 installed-runtime follow-up started

Candidate 11's existing Linux evidence remains partial; its Windows x64
installed-runtime follow-up has started, and no runtime result is available
yet. The bounded plan uses a separate Release build tree, an artifact-local
install prefix, explicit components, and isolated settings. It excludes
Program Files installs and the installer target. Candidates 19–22 remain
independently accepted. Phase 10 stays In Progress with Windows ARM64, macOS,
native-interaction, and cross-host requirements open.

### 2026-11-26 — Candidate 11 Windows x64 limited pass; ARM64 cross-build started

Independent review accepted the bounded Windows x64 Release staging result.
The package manifest covered 406 paths; 338 package hashes and 192 direct
resource hashes were verified, and the catalog matched its fixture.
`ClassMngrNextResourceRootResolverTests` and
`ClassMngrNextPlatformSettingsManagerWindowGeometryPortTests` passed, and the
layout probe resolved the staged `resources` directory.
An isolated 15-second offscreen startup recorded a flushed
`application.exec.enter` event before the harness stopped that exact PID. The
368-entry artifact inventory is at
[report](../../artifacts/phase10/p10-win-c11-installed-runtime-20261126/report.md).

This is not full installed-runtime acceptance: the geometry CTest covers only
the settings adapter/key round trip; installed-app geometry across relaunches
and visual font/translation rendering were not tested. No native GUI, installer,
Program Files install, ARM64 runtime, or macOS was exercised. Candidate 11
remains partial overall because Linux evidence is partial. Its separate Windows
ARM64 Debug cross-build follow-up is now in progress; no build result is
available yet. Phase 10 remains In Progress with cross-host and native gates
open.

### 2026-11-26 — Candidate 11 ARM64 cross-build accepted; supplemental checks started

Independent review accepted Candidate 11's Windows ARM64 Debug cross-build as
cross-build-only. The standard `build/windows-arm64-debug` tree configured and
built `ClassMngrNext`, `ClassMngrNextResourceRootResolverTests`, and
`ClassMngrNextPlatformSettingsManagerWindowGeometryPortTests`. The x64 `dumpbin`
verifier confirmed all three executable headers as AA64/ARM64, and all 10
artifact checksums matched. No ARM64 CTests, application launch, or install was
performed. The qmake metadata probe was rejected by Windows before execution;
this was a host/tool execution rejection, not a source or test failure. See the
[cross-build report](../../artifacts/phase10/p10-win-arm64-crossbuild-20261126/report.md).

Candidate 9's supplemental Windows-QPA presenter cancellation test is now in
progress, with no result. Candidate 6's safe print-dialog feasibility map is
also in progress, with no result. The user confirmed that no native ARM64 or
macOS host is currently available. Candidate 11 remains partial overall, and
Phase 10's runtime, native-interaction, macOS, and cross-host gates remain open.

### 2026-11-26 — Candidate 9 Windows-QPA cancellation and Candidate 6 print feasibility

The selected existing Candidate 9 presenter cancellation slot passed under
`QT_QPA_PLATFORM=windows`: PID 6632 exited 0 in 307 ms, and the test asserted
cancellation with no selected path and no preference write; all 46 artifact
checksum entries were verified. Its focused build
attempt failed in ZERO_CHECK with MSB4018/FileTracker access denied before
compilation, so the pre-existing x64 Debug executable was used. This verifies
in-process Escape cancellation for the Qt widget dialog only; it does not cover
UI Automation, navigation, visual parity, or the Windows common-dialog backend.
See the [supplemental report](../../artifacts/phase10/p10-win-qt-dialog-qpa-20261126/report.md).

Read-only Candidate 6 mapping found that the existing cancellation slot returns
`QDialog::Rejected` directly and never opens `QPrintDialog`. The product
Windows “Use Windows Print Dialog” route enumerates/uses the system default
printer before showing `QPrintDialog`. No dialog or printer was touched. Actual
print dialogs, printers, jobs, and physical output remain unverified.

Candidate 11 remains partial overall: its Windows x64 installed-runtime result
is limited and its ARM64 result is cross-build-only. No native ARM64/macOS host
is currently available; runtime, native-interaction, macOS, and cross-host
Phase 10 gates remain open. Continue with remaining Windows-native interaction
and cross-host requirements.

### 2026-11-26 — Windows native follow-up handoff

Candidate 2's isolated `shellExitActionUsesCloseApprovalAndGeometryPersistence`
slot built and passed under `QT_QPA_PLATFORM=windows`. Independent review
confirmed `qwindowsd.dll`, the exact PID and slot, 12 matching compilation-unit
hashes, and the artifact inventory. The window sample came from a different
process, so it is not shell-HWND or UIA evidence; the clipboard slot was not
run. This is limited platform-backend evidence. See the
[report](../../artifacts/phase10/p10-win-c2-shell-exit-native-20261126/execution-report.md).

Candidate 11's staged Windows x64 Release package and ARM64 cross-build retain
their limited acceptance. Three artifact-isolated Windows UI attempts did not
complete the app-level geometry/font/translation checks. The first rejected
the provider-prefixed root AutomationId; source and the existing P9 helper
confirm the exact identity is `QApplication.classMngrNextApplicationShell`.
The corrected attempt confirmed that root and moved the window, but foreground
activation failed, so it produced no screenshot, UIA close, or saved geometry.
The final retry stopped before UIA enumeration when PowerShell rejected a
`pid` parameter due to its case-insensitive collision with automatic `$PID`.
It terminated only the exact launch PID. No geometry persistence or Korean
visual result is accepted. Evidence is under
`artifacts/phase10/p10-win-c11-installed-runtime-20261126/interactive-followup-20261126/`,
`interactive-followup-retry1-20261126/`, and
`interactive-followup-retry2-20261126/`.

Read-only maps found no safe current-host real OS action for Candidates 6–8
and 10: the Windows print route enumerates the user's printer, Office COM
activation does not isolate the Office profile, the Windows updater starts
the selected package detached, and external URL/folder routes lack exact
process identity for cleanup. Candidate 9's Windows product dialog policy
uses Qt widgets; its forced Native test backend is not the normal Windows
product route. No printer, Office app, installer, browser, or Explorer action
was performed. At the time of this Windows follow-up, the user had no native
ARM64 or macOS host available. Phase 10
remains In Progress; this Windows follow-up is handed off paused, with the
native-interaction and cross-host gates open.

### 2026-11-26 — Candidate 1 macOS focused subset verified

Independent verification accepted bounded macOS evidence for the exact
selected 19 CTests: 19/19 passed in 22.74 seconds on macOS 27.2.1 arm64 using
the standard universal `macos-clang-debug` preset (`arm64;x86_64`, Debug,
`BUILD_TESTING=ON`). CTest ran with the offscreen Qt platform. The test
executables and app were universal; x86_64 was compile-time verified only, and
the runtime execution was arm64. Full Phase 7 was not run. Non-fatal linker
warnings and CTest `QWARN` output remain.

The first build attempt stopped at the generated-resource manifest guard
because the existing generated tree was stale. Before retrying, the prior
190-file tree was preserved and all its hashes verified; the retry rebuilt
resources successfully and the selected tests passed. See the [macOS report](../../artifacts/phase10/p10-macos-c1-exact19-20261126T061233Z-6981b584/report.md).

This gives Candidate 1 bounded macOS evidence, not Phase 10 acceptance. Phase
10 remains In Progress and its cross-platform and native-interaction gates
remain open.

### 2026-11-26 — Candidate 2 macOS shell-command follow-up

A subsequent independent verification confirmed bounded current-source
offscreen evidence at `363f595cbb983abb2e4c05920fdd1aec7508808e`. Four
focused CTests passed:
Navigation 21/21, legacy About 3/3, legacy Exit 5/5, and legacy Edit 6/6.
The separate Next About modal/parent/nested-license slot passed 3/3. The
existing standard `macos-clang-debug` tree and universal (`arm64;x86_64`)
binaries were used (Debug, `BUILD_TESTING=ON`); runtime execution was arm64
only. No code or tests changed.

The isolated Cocoa Exit/geometry slot exited 134 (SIGABRT) before its
assertions because Qt reported “no screens available.” Independent review
classified this as an environment observation; it establishes no product
defect, and native Cocoa behavior remains open. See the [macOS artifact report](../../artifacts/phase10/p10-macos-c2-shell-commands-20261126T065213Z-363f595c/report.md).

Candidate 2 remains unaccepted, and Phase 10's cross-platform and
native-interaction gates remain open.

### 2026-11-26 — Candidate 3 macOS Speaking Evaluation redo

Independent verification accepted bounded current-source evidence at
`6d4e3c15c5f5580324afa83fdb93b91de691a153`. The standard
`macos-clang-debug` universal tree and executable (`arm64;x86_64`) were reused.
The incremental build regenerated resources but needed no compile or link
steps. The single offscreen `ClassMngrNextSpeakingEvaluationPageTests` CTest
passed all 41 QtTest slots, including
`matrixIsFixedSizeTracksExactDeltaValidationAndUndo`; QtTest simulated
`QKeySequence::Redo` and `Undo` dispatch and page-level undo/redo. Runtime was
arm64 only. Physical keyboard delivery, native Cocoa focus, and x86_64 runtime
remain unverified. Font/offscreen warnings remain; no production or test code
changed. See the [macOS report](../../artifacts/phase10/p10-macos-c3-speaking-redo-20261126T072332Z-6d4e3c15/report.md).

This is bounded offscreen evidence, not native parity or Phase 10 acceptance.
Phase 10 remains In Progress with cross-platform and native-interaction gates
open.

### 2026-11-26 — Candidate 4 macOS C53 current-source review

Subsequent independent review and source analysis accepted the macOS result
for the user-selected page grouping, visible 17-page parity, and SQL-backed
roster content at source HEAD
`9dcba15b414ad4ee22d8fc09678f04f0c6c68f1b`. The standard
`macos-clang-debug` tree was reused; all four built executables were universal
(`arm64;x86_64`), but runtime was arm64 only. No code or tests changed; no
printer, dialog, job, or physical output was used.

- **Tests and visible output:** `ClassMngrSubPrepPrintPdfTests` passed 25/25
  QtTest slots; the C53 startup capture passed 3/3. All 12 Sub Prep and 5
  roster Legacy/Next pages matched at 150 DPI with zero changed pixels.
  Page 11 keeps Teachers 22–24 and their class/teacher notes together; page 12
  starts Sub Notes. PDFKit text for those selected pages matches. This
  supports the selected grouping and visible 17-page result.
- **Roster data:** The SQL oracle reports 750 student names, 30 class headers,
  and 0 bullets. The Next roster strict used-code audit passes with no
  unmapped codes or control-code uses; generation left the prepared database
  unchanged.
- **Text-layer limits:** The checked-in runner sets
  `pdfToPdfTextComparison=false`; it does not assert full PDF text equality.
  Raw roster extraction differs: Legacy emits PUA punctuation while Next emits
  ASCII. A supplemental three-codepoint mapping outside the runner makes those
  full extracts match. Source analysis attributes the punctuation map to the
  Legacy roster finalizer, corrected by Next; the Sub Prep page 11 opening `(`
  remains U+E081 in both because the Next sheet path does not use that
  finalizer. The selected-page PDFKit match does not establish full text-layer
  or copy fidelity. Legacy audits include mapped tabs (903 Sub Prep, 1,640
  roster), so they are not strict non-control passes; this bundle has no
  strict Next Sub Prep audit. Candidate 5 did not close this text/copy gap; a
  source-aware text-layer follow-up remains needed before Phase 10 exit.

This is bounded macOS evidence, not full Candidate 5 output-matrix closure or
Phase 10 acceptance. Windows ARM64, x86_64 runtime, physical output, and the
broader cross-platform gates remain open. See the [macOS C53 report](../../artifacts/phase10/p10-macos-c4-c53-20261126T073111Z-9dcba15b/report.md).

### 2026-11-26 — Candidate 5 macOS output matrix

Independent verification accepted the scoped macOS output evidence at source
HEAD `75fd7d20739fad823bec7772abf72d0c81e0af59`. The standard universal
`macos-clang-debug` tree was reused; built binaries include `arm64;x86_64`,
but captured runtime evidence is arm64 only. No source or test changes were
made. No print dialog, printer, job, or physical output was used; Office and
automation were not launched.

- **Schedule C51:** `ClassMngrNextNormalScheduleImportIntegrationTests` passed
  18/18 QtTest slots. Legacy and Next each produced one landscape A4 page with
  profile `Alice` and courses E6-Helios, E6-Poseidon, E6-Gaia, and E6-Hera.
  At 150 DPI the same-host pair had zero changed pixels, within the existing
  tolerance. The archived Phase 7 Schedule image differs and requests an
  unavailable font;
  it is not a cross-host gate.
- **Roster:** `ClassMngrNextRosterOutputTests` passed 20/20 slots. By Day and
  Daily each produced one page; Per Class produced two portrait and two
  landscape pages. All six Legacy/Next page pairs matched in text, geometry,
  orientation, synthetic content, and raster.
- **Speaking:** The focused
  `legacyAndNextOutputPathsMatchForStandardAndAdvanced` slot passed 3/3,
  including setup/cleanup. Standard and Advanced each produced one 540×780 pt
  page with expected synthetic content, matching extracted text, and zero
  changed pixels at 150 DPI. Both adapter paths use a shared renderer, so this
  is not independent-renderer parity.

Candidate 4's C53 row was carried forward, not rerun: the selected grouping,
17-page raster, and SQL result remain accepted, while raw PDF text-layer/copy
fidelity remains open. Candidate 5 does not normalize that output or close the
full text matrix; see the [Candidate 4 review](../../artifacts/phase10/p10-macos-c4-c53-20261126T073111Z-9dcba15b/report.md).

This scoped macOS evidence is accepted; the full output matrix, Windows ARM64,
x86_64 runtime, and Phase 10 cross-host gates remain open. See the [macOS
report](../../artifacts/phase10/p10-macos-c5-output-matrix-20261126T075719Z-75fd7d20/report.md).

### 2026-11-26 — Candidate 6 macOS safe print-route checks

Independent verification accepted three bounded individual offscreen slots on
the standard `macos-clang-debug` tree at source HEAD
`eaf3b1415e27fdd578a232b9ab4d4c27cc8757b0`. The incremental build regenerated
resources but had no C++ compile or link steps. The executable is universal
(`arm64;x86_64`); runtime was arm64 only. The full registered CTest target was
inventoried but not run.

- `batchPrintValidatesBeforeDialogAndReleasesOnCancellation`
- `selectedDocumentPrintUsesInjectedBorrowedOperation`
- `zoomEntryButtonsAndFitModesUpdateThePdfView`

Each selected slot passed with zero failures, errors, or skips. The first
checks invalid-input rejection before the injected dialog hook and release
before cancellation; the second uses a recording fake print operation; the
third checks PDF-view zoom, fit, navigation, close, and reopen offscreen.

This does not verify the native print panel. The cancellation route constructs
`QPrinter::NativeFormat` and `QPrintDialog`, but the injected hook returns
`Rejected` without calling `exec()`. No explicit printer enumeration, panel
display, selection, or job submission was triggered; lower-level Qt
printer-service initialization or queries are not ruled out. Native dialog
geometry persistence after return, including cancel, printer selection,
system preview, real jobs, and physical output remain unverified. A prior
Cocoa window attempt stopped before window creation because no screen was
available; this run did not retry it. The preliminary `-help` probe without
offscreen QPA logged PasteBoard errors, while the three test processes used
offscreen QPA and had clean console output. No source, test, or documentation
changes were made.

Candidate 6 and Phase 10 remain open. See the [corrected macOS report](../../artifacts/phase10/p10-macos-c6-safe-print-route-20261126T081814Z-eaf3b141/report.md);
the bundle manifest SHA-256 is
`2835f16729ad93085dc1c225dfc61495310a5588e9d4ab42065b0b756d0932d4`.

### 2026-11-26 — Candidate 7 macOS safe PowerPoint fallback checks

Independent verification accepted bounded fake-only macOS evidence at source
HEAD `c8350ef74ac3a0bc3ac48513daf45ba6e9b4d994`, using the standard universal
`macos-clang-debug` tree. Built test binaries include `arm64;x86_64`; runtime
was arm64 only. The two registered protected-data notice CTests passed:
`ClassMngrPowerPointDataAccessNoticeTests` and
`ClassMngrNextPlatformSettingsManagerPowerPointDataAccessNoticePortTests`.
Three direct offscreen slots passed 13 synthetic data cases with
`CLASSMNGR_ENABLE_POWERPOINT_INTEGRATION_TESTS` unset:

- `SpeakingEvaluationPageTests::nextPowerPointUsesInjectedAutomationAndApplicationActions` (6 cases)
- `SpeakingEvaluationPageTests::nextPowerPointRequestFailsWhenAutomationPortIsMissing` (1 case)
- `SpeakingEvalBatchReportServiceTests::powerPointPortRejectsUnavailableAndIncompleteOutput` (6 cases)

The full Speaking Evaluation CTest target was not run. The real availability
slot was excluded because it checks `/Applications/Microsoft PowerPoint.app`
and locates `osascript`; neither path nor executable availability was
queried. No Office app, AppleScript, template, user Office state, or Automation
permission was touched. Fake cases use synthetic data and temporary paths;
`ClassMngrPowerPointProcessFixture` was built as a dependency but not executed.
Real PowerPoint installation/availability, activation, rendering, export, and
fallback against an actual unavailable installation remain open. No source,
test, or documentation files changed.

This does not establish Candidate 7 or Phase 10 acceptance. See the [macOS
report](../../artifacts/phase10/p10-macos-c7-powerpoint-safe-fallback-20261126T083606Z-c8350ef7/report.md);
the bundle manifest SHA-256 is
`7c3c6563500b5f04fa227c30b422f727dfe35ad30731a3e79cf5a09d085800ad`.

### 2026-11-26 — Candidate 8 macOS updater/coordinator checks

Independent review accepted bounded macOS evidence at source HEAD
`71f97551e792447349235ec7548501b18c0597b2`, using the standard universal
`macos-clang-debug` tree. Both test binaries have `arm64;x86_64` slices; all
runtime execution was arm64. In the initial restricted run,
`ClassMngrNextUpdateCoordinatorTests` passed but `ClassMngrUpdaterTests` failed
16 assertions when local `QTcpServer::listen()` returned false. The original
bundle preserves this result. The same two CTests were rerun with approved
escalation and unchanged binaries, without rebuilding; both passed in 0.94
seconds.

Independent comparison strongly resolves the first failure as
environment-limited. The artifacts do not prove a kernel-level privilege
boundary restricted to loopback. No package, Finder folder, external URL, or
macOS `open` action was invoked. Real macOS `open` and Finder reveal behavior
remain unverified. No x86_64 runtime was run; no source or test changes were
made.

This is bounded updater/coordinator evidence, not Candidate 8 or Phase 10
acceptance. See the [initial restricted run](../../artifacts/phase10/p10-macos-c8-updater-fake-actions-20261126T085306Z-71f97551/report.md)
and [approved retry](../../artifacts/phase10/p10-macos-c8-updater-loopback-retry-20261126T090057Z-71f97551/report.md).

### 2026-11-26 — Candidate 9 macOS file-dialog contract checks

Independent review accepted the hashes and provenance and verified the bounded
macOS policy inspection at source HEAD
`4a8c0ccf9d449cd9202b509add58de2aa78cf0dd`. Both targets were built
incrementally in the standard `macos-clang-debug` tree. The focused
`ClassMngrNextFileDialogContractTests` CTest passed 1/1; only
`forcedQtAndPlatformDefaultPolicyAreExplicit` and
`openOneUsesEscapeForCancellationWithoutWritingPreferences` were run, each
with zero failures. The two universal executables ran on arm64 only.

The policy inspection confirms the macOS default maps to the native-dialog
policy, but the selected presenter runs forced Qt mode; no native Cocoa panel
or user path was opened. This does not verify platform-native picker behavior.
The full presenter CTest and `ProfileFileWorkflowVisualCapture`, native
Cocoa behavior, x86_64 runtime, interactive navigation, and visual parity
remain open. No source, test, or documentation files changed. See the
[macOS report](../../artifacts/phase10/p10-macos-c9-file-dialog-20261126T090735Z-4a8c0ccf/report.md).

This is bounded current-source evidence, not Candidate 9 or Phase 10
acceptance.

### 2026-11-26 — Candidate 10 macOS injected external-launch checks

Independent review accepted the hashes, provenance, and exact test scope at
source HEAD `3b7d3446619f75619c021ddac6148a507d10bd70`. Five targets were built
incrementally in the standard universal `macos-clang-debug` tree. The
`ClassMngrNextUsefulLinksSelectionBehavior` CTest passed 1/1; it checks a
completed shell-startup stage, not external URL dispatch. Five selected
offscreen direct slots also passed with zero failures, errors, and skips:

- Bootstrap AI composition used a capturing HTTPS handler.
- Campus map links used an injected URL launcher.
- Document print used an injected borrowed operation.
- Speaking reports used a synthetic unsaved projection and batch-output paths.
- Sub Prep folder open used an injected callback.

Settings, home/XDG paths, temporary paths, workspaces, and generated files
were isolated. All five test executables are universal (`arm64;x86_64`), but
runtime was arm64 only. No default `QDesktopServices` dispatch, browser/Finder
process, folder reveal, native file/print panel, real user path, or persistent
product output was used. Actual macOS LaunchServices/browser/Finder behavior,
x86_64 runtime, full suites, and visual captures remain open. No source, test,
or tracked documentation changed.

This is bounded launch-seam evidence, not Candidate 10 or Phase 10 acceptance.
See the [macOS report](../../artifacts/phase10/p10-macos-c10-external-launches-20261126T092129Z-3b7d3446/report.md).

### 2026-11-26 — Candidate 11 macOS staged Release follow-up

Independent review accepted the focused checks and staged-package evidence at
source HEAD `4f4a3ee07c46e090970a1cc4f2f91832a763d763`. The two selected Debug
CTests, `ClassMngrNextResourceRootResolverTests` and
`ClassMngrNextPlatformSettingsManagerWindowGeometryPortTests`, passed, as did
the Bootstrap slot
`loadsOnlySelectedLanguageThemeAndRequiredFontsBeforeShell`.

The supported Release script produced a fresh staged, universal app and the
package verifier accepted 919 paths: 498 SHA-256 files, 192 direct resource
hashes, and 22 license/SBOM files. Strict deep code-signature verification
passed; minimum deployment target is 14.4. Historical
`build/macos-clang-release` and `dist/ClassMngr-macos` were preserved. The
release script then failed DMG creation with `hdiutil: Device not configured`;
no DMG or checksum was produced.

Direct staged-app smoke was attempted with offscreen QPA but aborted before
startup because the packaged Release app has Cocoa and no offscreen plugin.
No startup trace or runtime metrics were produced; the controller sent no
signal and did not force termination. This host/plugin limitation establishes
no product defect. The staged package was not installed into `/Applications`
or opened with Finder/open. No x86_64 runtime was executed. Candidate 11
remains open for DMG creation, successful app runtime, close/relaunch geometry,
window persistence, and native rendering; no geometry persistence or visual
result is accepted.

See the [macOS report](../../artifacts/phase10/p10-macos-c11-installed-runtime-20261126T095442Z-4f4a3ee0/report.md); its SHA-256 is
`bec76603fbcf52ed8f61e10510713b9bb2a0931b8373bbc387b26d7cfc2b0625`.

### 2026-11-26 — Candidate 12 macOS My Classes captures

Independent Tester verified the current-source evidence at source HEAD
`d27bfd043acc96a12ad4f28d2472ed322ec3a123`: all 53 hashes and provenance,
five selected page slots, three direct offscreen capture invocations, and 28
PNGs. The standard universal Debug targets were rebuilt/current; executables
contain `arm64;x86_64`, but runtime was arm64 only. The page slots and capture
commands all passed. The existing fixed capture directory was preserved with
its nine files and hashes unchanged.

The 28 images cover populated (8), empty (8), and summary-error (12) states
across four English/Korean and light/dark pairs; all are 1024×768 except the
Legacy warning-dialog captures. Observations include Next navigation buttons
in empty/error images where the corresponding Legacy page images lack them,
and Legacy modal warning versus Next inline error presentation. There is no
image comparator, so these observations establish neither parity nor a defect
or acceptance conclusion. Full details are in the [visual observations](../../artifacts/phase10/p10-macos-c12-my-classes-20261126T102031Z-d27bfd04/visual-observations.md).

Forced grade-tab overflow remains open; this run used four supported grades.
Native Cocoa rendering and x86_64 runtime remain open. No source or test files
changed. See the [macOS report](../../artifacts/phase10/p10-macos-c12-my-classes-20261126T102031Z-d27bfd04/report.md).

### 2026-11-26 — Candidate 13 macOS Schedule Display captures

Independent Tester verified the evidence, hashes, and provenance at source
HEAD `e670bdc0f509f6210f6071a55037e26ebe70ca30`. The standard universal Debug
page/capture targets built successfully; two focused page slots passed. Direct
offscreen capture produced 19 default Legacy/Next pairs and two stress pairs.
The existing fixed capture directory's 33 files and hashes were unchanged.
Built executables contain `arm64;x86_64`; runtime was arm64 only.

No pixel or content parity is claimed. The manifest's
`sameModeAndWorkspaceData=true` field is hard-coded, not a data comparator. Four
256-character Regular/Testing stress entries report
`documentFitsCellContent=false` in 60 px cells, with no fit assertion. This is
an unresolved overflow finding, not a passing fit check or product-defect
conclusion. The Windows screenshot-order question remains open; this macOS
bundle contains no Windows evidence. Native Cocoa/interactive behavior and
x86_64 runtime remain open. No source or test files changed. See the [report](../../artifacts/phase10/p10-macos-c13-schedule-display-20261126T103458Z-e670bdc0/report.md)
and [visual observations](../../artifacts/phase10/p10-macos-c13-schedule-display-20261126T103458Z-e670bdc0/visual-observations.md).

This is bounded macOS capture and focused-page evidence, not a Candidate 13
or Phase 10 acceptance conclusion.

### 2026-11-26 — Candidate 14 macOS Schedule Import preview

Independent Tester verified the current-source evidence at HEAD
`07d78ccc43fb7750bdb78e2188b7d2e6fa9b72c3` and tree
`8df141480d428490a44f45bd2ddf972eb11aa379`, including isolated inputs and all
captured hashes. Two targets built; the conflict slot and both Legacy/Next
capture slots passed offscreen. Captures contain 16 Legacy and 40 Next scenes
across English/Korean and light/dark. Universal binaries ran on arm64 only.

In the English/light Next small-review preview, the Meeting-times cell is
553 px wide but only 48 px intersects the 254 px viewport; 40 px remains for
text after padding. `DisplayRole`, `AccessibleTextRole`, and `ToolTipRole` hold
the full meeting-time strings. This is a geometry/model-role measurement, not
a fit assertion, parity result, defect finding, or acceptance conclusion.
There is no native picker, real hover, VoiceOver traversal, or user path in
this evidence. The two tracked large XLSX fixture hashes were omitted from
`source-fixtures.sha256`; HEAD, tree, and clean status are recorded. Live
tooltip/accessibility and native Cocoa behavior remain open. See the [report](../../artifacts/phase10/p10-macos-c14-schedule-import-20261126T105423Z-07d78ccc/report.md)
and [preview measurements](../../artifacts/phase10/p10-macos-c14-schedule-import-20261126T105423Z-07d78ccc/preview-measurements.md).

This remains bounded offscreen state/content evidence, not Candidate 14 or
Phase 10 acceptance. x86_64 runtime and native accessibility behavior remain
open.

### 2026-11-26 — Candidate 15 macOS Teacher Profile evidence

At source HEAD `3f3faf6af00bb9665ce80e6d11951f2381561aac`, the selected
`teacherProfileUsesTypedOpenAndStaticPageHistory` Bootstrap slot passed. The
capture target and dependencies built; `ClassMngrNextBootstrapTests` was
already current and was not recompiled. Both universal executables contain
`arm64;x86_64`; tests ran on arm64 only. The standalone capture produced four
1024×768 English/light and Korean/dark Legacy/Next images with a verified
manifest. The pre-existing fixed capture directory's hashes were unchanged.

The fixture shows March 14. Next displays a clear glyph; it is not
distinguishable in Legacy English/light and is subtle in Legacy Korean/dark.
This is a visual observation, not a parity or defect conclusion. The selected
test simulated Qt calendar selection and a clear-button click, then verified
save/reopen. The static capture did not open the birthday popup. Native Cocoa
popup placement, physical input, IME, accessibility, and Windows ARM64 remain
open. The fixed-path capture CTest was not run. No source, test, or tracked
documentation changed during the evidence run. See the [macOS report](../../artifacts/phase10/p10-macos-c15-teacher-profile-20261126T111138Z-3f3faf6a/report.md).

This is bounded macOS test/capture evidence, not a Candidate 15 or Phase 10
acceptance conclusion.

### 2026-11-26 — Candidate 16 macOS focused tests; capture matrix open

At source HEAD `5c79c863319ec3f53ae8016da5ab6fc97d8ee3c1`, three focused
signature slots passed on the universal macOS Debug executable under arm64:
`typedAndImageSignaturesPersistAndCanBeRemoved`,
`typedSignaturePreviewRendersTheSelectedTextAndFont`, and
`signaturePreviewIsReleasedOnSuspendAndReloadedOnActivation`. The standalone
capture target built, but two normal runs exited 139 after producing only the
four en_US/light images; neither wrote a manifest. The requested 16-image
matrix is incomplete. The fixed CTest output directory and hashes remained
unchanged.

Diagnostic crash reports localize the faulting caller to
`QApplication::setStyleSheet` at line 641 during the transition to en_US/dark;
they show arm64 `EXC_BAD_ACCESS` at `0x30`. The underlying cause is unknown
(the relevant Qt framework frames lack symbols). An escalated LLDB attempt
produced no backtrace and was stopped; no repair or source change was made, and
the crash is not a product-defect conclusion. A Rosetta probe returned “Bad
CPU type” before app launch, so no x86_64 runtime was obtained.

Candidate 16 and the visual matrix remain open. See the [main report](../../artifacts/phase10/p10-macos-c16-my-details-signature-20261126T112448Z-5c79c863/report.md),
[crash diagnostic](../../artifacts/phase10/p10-macos-c16-crash-diagnostic-20261126T114253Z-5c79c863/report.md),
and [Rosetta probe](../../artifacts/phase10/p10-macos-c16-rosetta-20261126T115517Z-5c79c863/report.md).
Their bundle manifest SHA-256 values are respectively
`4a3dc6e2d900ff1174df267df229b64a4d1da17fac6a4eaf03e458f9cdb64a06`,
`71579bf376628937bab50cca746962a17ed9750845166d41198ed92af21e9178`, and
`48394b106b7714cc3e4c9afa896fd63a50f6581de4791fbca224212d9f5b0e67`.

### 2026-11-26 — Candidate 17 macOS Shared Staff Directory captures

At source HEAD `870f2356f117b82f1c3a32eae44190d8151c4892`, the focused
`ClassMngrNextSharedStaffDirectoryTests` CTest passed 1/1. Four offscreen
Native-teacher/GS-team captures across English/light and Korean/dark produced
eight 1024×768 PNGs and four manifests. Each manifest records 120 fixture rows
and matched repository order. The standard universal executables contain
`arm64;x86_64`; build and captures ran on arm64 only.

All four scenes record a Legacy page-relative table bottom of 670 and Next
bottom of 676, with 38 px headers and representative 42 px rows; viewport and
scroll states are also recorded. These are descriptive measurements only:
there is no geometry or pixel threshold and no parity claim. Native DPI and
window behavior remain open. The existing fixed capture output was not
targeted, but no before/after hash inventory was made, so no byte-hash
preservation claim is recorded. No x86_64 runtime or Windows ARM64 result is
included; Candidate 17 and broader Phase 10 acceptance remain open. No source,
test, or tracked documentation changed. See the [macOS report](../../artifacts/phase10/p10-macos-c17-shared-staff-directory-20261126T115929Z-870f2356/report.md).

### 2026-11-26 — Candidate 18 macOS Upcoming Birthdays

At source HEAD `ded5b8e8c9fc9c1765f0eb0189a48df6a87e3b04`, the focused
`ClassMngrNextUpcomingBirthdaysFlowTests` CTest passed all seven flow slots.
The visual-capture target was rebuilt; the test target was already current.
Fresh offscreen en_US/dark and ko_KR/light runs produced eight 520×560 PNGs
and two manifests. Both executables are universal (`arm64;x86_64`); runtime
was arm64 only.

Populated manifests record one birthday today, one this week, and two next
week. Empty captures show localized messages, an unchecked dismissal checkbox,
and Close. Independent review accepted this scoped evidence and found all four
Legacy/Next image pairs byte-identical for these cases. It supplies no general
pixel comparator or parity claim. The existing fixed output and history were not
targeted, and no before/after hash inventory was made. No native Cocoa window
or popup was used; native DPI/window behavior remains open. No source or test
files changed.

This evidence does not accept Candidate 18 or Phase 10. See the [macOS
report](../../artifacts/phase10/p10-macos-c18-upcoming-birthdays-20261126T121421Z-ded5b8e8/report.md).

### 2026-11-26 — Candidate 19 macOS My Workspace Calendar

Independent review accepted the bounded current-source evidence at HEAD
`15c60e12aae50a4156a0e9a86153b13d9205a38e`. The focused
`ClassMngrNextMyWorkspacePageTests` CTest passed 1/1. The direct offscreen
capture produced 21 images across 13 scenarios; in all eight lower-Upcoming
records the heading and a representative event row are visible. The universal
executables ran on arm64 only.

Before/after hashes matched across 81 preserved build-output and historical
baseline files. In the Korean captures, Next shell labels are localized while
Legacy shell labels remain English; both routes show the heading
`예정된 일정`. These are captured strings only, with no fixed-localization,
defect, or acceptance conclusion. No native Cocoa window, pointer, or popup
was used. Native window/DPI behavior and x86_64 runtime remain open. No source,
test, or tracked documentation changed. See the [macOS report](../../artifacts/phase10/p10-macos-c19-my-workspace-calendar-20261126T122757Z-15c60e12/report.md).

### 2026-11-26 — Candidate 20 macOS Classes full-window states

At source HEAD `b77be502ee5f009e603465a6109fa2e30f1ce660`, the focused
`ClassMngrNextClassesNavigatorPageTests` CTest passed 1/1. A direct offscreen
capture produced 24 verified 800×600 PNGs in 12 Legacy/Next pairs across
empty, delete-confirmation, and list-read-error states, two locales, and two
themes. The independent review observed the Next Retry control and trailing
diagnostic clipped at the right edge; Legacy shows a read warning over My
Workspace/Schedule, while Next shows the Classes backdrop. These are
observations only: no pixel-parity, Retry-functionality, native AppKit,
defect, or acceptance conclusion.

Fixtures were temporary. Translation destination files were absent before
and after capture, with source catalog hashes preserved. The existing fixed
13-file CTest output inventory matched before and after. Universal binaries
ran on arm64 only. Native AppKit and runtime behavior remain unverified. No
source, test, or tracked documentation changed. See the [macOS report](../../artifacts/phase10/p10-macos-c20-classes-full-window-state-20261126T124035Z-b77be502/report.md)
and [capture images/manifest](../../artifacts/phase10/p10-macos-c20-classes-full-window-state-20261126T124035Z-b77be502/captures/matched-full-window-state-captures.json).

### 2026-11-27 — Candidate 38 Windows x64 Speaking Evaluation core

Candidate 38 is accepted for the bounded supplemental Windows x64 slice at
source commit `0cdfe7a0f251f037e6651f74de7234ce3164c6ef`. The standard
`build/windows-x64-debug` Debug target build succeeded. Registered CTest #332
`ClassMngrNextSpeakingEvaluationPageTests` passed these 11 selected slots, and
CTest #261 `NextStartupWorkspaceDependencyBoundary` passed separately:

- `matrixIsFixedSizeTracksExactDeltaValidationAndUndo`
- `rowPreferencesDisplayExtrasExtendAndRetainTailRows`
- `saveReopenPersistsUnicodeAndOnlyChangedCells`
- `largeNavigationUsesOneMatrixAndReleasesItOnSuspension`
- `splitterStateSavesOnSuspensionWithoutResettingRetainedPage`
- `selectionSaveDiscardAndFailureRetryPreserveDrafts`
- `saveOnSwitchPersistsBeforeLoadingAndFailureKeepsDraft`
- `automaticModeDebouncesAndSavesOnce`
- `rosterImportNotesAndValidationUseTypedRules`
- `rosterNameImportUsesMaximumBeyondExtraDisplayRows`
- `capturesEnglishKoreanLightAndDarkPresentation`

This was focused verification, not a full-suite run.

The capture fixture now registers packaged Inter and Pretendard fonts, applies
the production locale-specific font family ordering through
`FontSizePresenter`, checks Latin and Hangul glyph coverage, and restores
application font, locale, palette, stylesheet, and translator state. This was
a fixture-only correction; production code did not change. The first default
sandbox run could not access packaged generated font resources (`E_ACCESSDENIED`);
the reviewed-access build and tests passed after removing temporary tracing.
The final 1,769-input source/test hash bracket had no changes.

Independent review verified the four English/Korean light/dark PNG hashes and
legibility. They are synthetic Windows x64 offscreen presentation evidence,
not native-window, physical-printer, or pixel-parity evidence. All 29 shared
C39/C40 output files matched their saved baseline hashes after the capture.
See the [committed C38 captures](../../captures/next-c38-speaking-evaluation-core-20261127/visual-review.md)
and [run report](../../artifacts/phase10/p10-win-c38-speaking-evaluation-core-20261127/run-report.md)
for the selected slot names, commands, and detailed inventories. By user
direction, stop after Candidate 38; Candidate 39 is next when work resumes.

### 2026-11-28 — Candidate 40 Windows x64 Speaking Evaluation reports/output

Candidate 40 is accepted for the supplemental Windows x64 slice from base
commit `63e19ad8d807a0143df1c3f983ec82c0535d4c45`. The output commit path now
checks backup restoration and reports the path of any backup that could not be
restored; regression tests cover preparation, staged-copy, finalization, and
existing-backup cases. The Standard template map lowers the native and Korean
teacher fields' minimum scale to 0.7. Widget and PDF evidence shows the complete
`Teacher North` and `교사 북` values, while preserving the existing 26-point
signature bounds.

The standard Windows x64 Debug build, CTests #189–191, #195–201, #213, #265,
#297, and #486 passed. The ten assigned C40 slots passed directly; CTest #332
was not run as a whole. The isolated capture package contains ten PNGs and a
synthetic one-page PDF, and all 12 package files match their recorded hashes.
The full shared C39/C40 capture tree was restored with zero path, length, or
SHA-256 differences. This is focused offscreen evidence: it does not establish
full-suite or native-window parity. PowerPoint used injected/fake automation;
no live Office/COM integration ran. The Advanced manifest change is
serialization-only, and the Phase 4 inventory was regenerated and checked.
See the [C40 run report](../../artifacts/phase10/p10-win-c40-speaking-evaluation-reports-20261127/run-report.md)
for selected slots, commands, hashes, and verification details. Candidate 43,
Document viewer lifecycle/actions, is next.

### 2026-11-28 — Candidate 43 Windows x64 document viewer lifecycle acceptance

Accepted Candidate 43 for the focused supplemental Windows x64 Debug slice at
the C40 source commit `595ed356`; no production or test source changed. The
incremental target build succeeded in the standard `build/windows-x64-debug`
folder. `ClassMngrNextDocumentViewerTests`,
`ClassMngrNextApplicationDocumentContentTests`, and
`ClassMngrNextPlatformQtPdfSessionReleaseTests` passed. Four selected Legacy
`ClassMngrPageManagerTests` slots also passed:
`leavingPdfViewerReleasesTheDocument`, `referencedPdfLoadTracksReadyAndRelease`,
`referencedPdfFailureCanStartANewGeneration`, and
`referencedPdfReplacementUsesTheCurrentGeneration`.

The fresh isolated capture package contains 32 PNGs and two manifests: 16 each
for Next and Legacy, across en_US/ko_KR, light/dark, and ready/error/closed/
reopened states at 1024×720. Independent hash, length, dimension, and manifest
checks passed, and both contact sheets were reviewed. The Next error image is
a missing `DocumentId` selection, not a failed PDF load; the Legacy error image
is an actual missing-file load. A real Next QtPdf failed-path error and
recovery are covered by release/PageManager tests. Application-content tests
verify the Loading phase, but no deterministic Loading screenshot is claimed.

All six shared C6/C39/C40 output trees had zero path, length, or hash changes.
This is focused offscreen/Fusion evidence only: it does not establish native
window behavior, full Legacy MainWindow behavior, pixel parity, a full-suite
pass, or broader platform coverage. See the [C43 run report](../../artifacts/phase10/p10-win-c43-document-viewer-lifecycle-20261128/run-report.md),
[visual review](../../artifacts/phase10/p10-win-c43-document-viewer-lifecycle-20261128/visual-review.md),
and [fresh captures](../../captures/next-c43-document-viewer-lifecycle-20261128/).

### 2026-11-28 — Candidate 44 Windows x64 Sub Prep class information/output

Accepted C44 for the focused supplemental Windows x64 Debug slice after the
C43 commit `0f0530d`. The only production source change is
`src/features/sub_prep/services/sub_prep_pdf_renderer.cpp`; no test or static
reference file changed. The initial #165 run exposed five moved teacher blocks
in the checked-in synthetic Windows reference. The generic internal-run
grouping introduced by `6208ebe9` caused those shifts. The authorized repair
keeps a fitting terminal teacher-card run together only when it has at least
three cards; smaller terminal runs and nonterminal runs retain per-card page
breaks. No teacher or fixture identifiers are special-cased. Independent
review accepted the repaired result: all 19 pages match the accepted reference
in geometry, text, and raster, with all block assignments restored. The
reference remains the accepted #165 oracle despite weak provenance; no
comparison to the unavailable historical PDF is claimed.

The incremental standard `build/windows-x64-debug` Debug build passed. Focused
CTests #47, #49, #152, #330, #388, #422, #423, #494, #495, #163, and #165 all
passed on final source. The selected
`subPrepRouteUsesTheActiveGatewayAndReleasesAcrossLifecycle` bootstrap slot
passed 3/3 with reviewed access. Its normal-sandbox retry failed while staging
the generated `light.qss` resource (`E_ACCESSDENIED`); the exact retry with
reviewed access passed. This is focused verification, not a full-suite pass.

The fresh C44 package has ten 800×600 offscreen PNGs and a refreshed manifest
for selected/empty English/Korean light/dark, changed-selection, and
output-conflict states. All ten PNGs are byte-identical to the pre-repair
captures. The representative PDFs were temporary and deleted; the manifest
records sizes of 24,846 and 26,384 bytes. A fresh C53 SQL capture has 12 Sub
Prep and five roster pages; all 17 Legacy/Next raster pairs match. Teachers
22–24 remain together on page 11 and Sub Notes alone on page 12. Native-window,
physical-print, full-suite, and Phase 9 memory-gate evidence are not included.
The C53 used-code diagnostic still reports 903 U+0009/TAB mappings, so strict
Sub Prep copy/search correctness remains open. Shared C53/C39/C40/C6/C43/C33/
C34 outputs were unchanged; the fixed #331 output path remained absent and
#331 was not run. See the [C44 run report](../../artifacts/phase10/p10-win-c44-subprep-information-output-20261128/run-report.md),
[renderer repair evidence](../../artifacts/phase10/p10-win-c44-subprep-information-output-20261128/repair-evidence-20261128/),
and [bootstrap resource-access diagnosis](../../artifacts/phase10/p10-win-c44-subprep-information-output-20261128/bootstrap-slot-diagnosis-20261128/).

### 2026-12-01 - C61 live workflow attempt blocked; C62 next

At source HEAD `7748212c4742dd4a0244483d8ed30895847e18f7`, the original
Computer Use attempt staged and launched the isolated app. Independent
integrity review matched all 12 listed-file hashes and all 198 staged resource
hashes. The staged app and Next build executable both hash to
`58fe7ecf73f0066be8dfd8b227ef58395de2c76331ec7aca99b3a7283a39f01c`.
Review noted two metadata caveats: `launchTimeUtc` is 5.05 seconds after
`processStartTime`, and `final-isolation-check.json` has no `taskId`.

The first isolated process had a nonzero HWND, but `sky.list_apps` and
`list_windows` exposed no targetable Next window, so no workflow input was sent.
The retry's `sky.launch_app` targeted a temporary launcher that would set the
isolated environment; app approval timed out and no child was spawned. A
replacement Tester in a fresh agent also found no targetable Next window and
stopped before direct launch because `LaunchAppInput` cannot pass the
isolation environment; launching without it could use ordinary user settings.
The original user-profile copy
remained unchanged and the package registry subtree remained absent. The
replacement package includes a `SHA256SUMS.txt` manifest for its three listed
files, verified by its Tester. No UI action or screenshot was produced. This is
a Computer Use/session limitation; no product behavior was observed. Save As,
Export, and interrupted recovery
remain unattempted, so C61 is unaccepted. See the [original r2 attempt
package](../../captures/next-c61-live-computer-use-20261130-r2/README.md) and
[replacement attempt package](../../captures/next-c61-live-computer-use-20261201-r1/README.md).

At the latest user direction, C62 is next after this blocked attempt; C63 and
C67–C68 are also reopened/queued for attempts. C64–C66 remain accepted on their
scoped criteria. C69 has not started.

### 2026-12-01 - C62 signature-image picker attempt blocked before launch

At repository HEAD `ccf00d748fe5a34b9e8c7ec1066699cc5dd2fcdd`, the current-source
Legacy Ninja Debug build initially failed with exit 2 because the shell did not
have the MSVC standard-header environment. Retrying after initializing the VS
x64 developer environment with `vcvars64.bat` passed (exit 0), linking at
Ninja step 236/237. The resulting `build/windows-x64-ninja-debug/ClassMngr.exe`
SHA-256 is
`3bf452ed9faa3cfb0191a57f1560f0ac1db458954297ce5c4981339a9fd1562f`. The
staged Next Debug executable remains tied to application source HEAD
`7748212c4742dd4a0244483d8ed30895847e18f7`, with SHA-256
`58fe7ecf73f0066be8dfd8b227ef58395de2c76331ec7aca99b3a7283a39f01c`.

The Computer Use inventory exposed no targetable Next or Legacy window. Its
`LaunchApp` input accepts only an app id/path and cannot supply
`CLASSMNGR_SETTINGS_ROOT` or the isolated Next app-data root. To avoid using the
ordinary user settings/data, the Tester stopped before launching either app.
No UI input, screenshot, cancel/select/preview interaction, or saved-profile
persistence workflow was produced. The package contains the two Legacy build
attempts, executable provenance, and targetability result; its nine hashes and
both JSON files passed independent review. C62 remains blocked and unaccepted.
See the [C62 attempt package](../../captures/next-c62-signature-picker-computer-use-20261201-r1/README.md).

At this point C63 is next; C67–C68 are queued for attempts. C64–C66 remain
accepted on their scoped criteria. C69 has not started.

### 2026-12-01 - C63 Teacher Birthday popup placement blocked before launch

The fresh Computer Use `sky.list_apps()` and `sky.list_windows()` inventory
showed the installed Legacy ClassMngr entry was not running and had no windows;
no Next app entry or window was present. The launch API cannot supply the
isolated settings/data roots required to avoid the ordinary user profile, so
the Tester stopped before launching either app. No popup, UI input, or
screenshot was produced. Desktop coordinates are read-only host geometry and
do not establish popup placement. C63 remains blocked and unaccepted. See the
[C63 attempt package](../../captures/next-c63-birthday-popup-computer-use-20261201-r1/README.md).

The package records the existing birthday `QMenu` code paths and display
geometry. It used the C62 current-source Legacy and Next build provenance; no
build was run for C63. C67 is next and C68 remains queued. C64–C66 remain
accepted on their scoped criteria; C69 has not started.

### 2026-12-01 - C67 native printing blocked before dialog

The fresh Computer Use inventory showed the installed Legacy `ClassMngr` entry
was not running and had no windows; no Next app entry or window was present.
Neither app was launched because the launch API cannot supply the isolated
settings/data environment needed to avoid the ordinary user profile. No native
print dialog, UI input, screenshot, or print job was produced. C67 remains
blocked and unaccepted. The registry lists Microsoft Print to PDF on
`PORTPROMPT:` and OneNote on `nul:` with the Spooler running; `Get-Printer` and
`Win32_Printer` queries returned access denied. Queue usability is therefore
unverified, no physical printer is known, and the controlled PDF destination
was not exercised. See the [C67 attempt package](../../captures/next-c67-native-print-computer-use-20261201-r1/README.md).

C68 is next; C64–C66 remain accepted on their scoped criteria. C69 has not
started.

### 2026-12-01 - C67 native printing retry blocked by Computer Use pipe

The Tester invoked `@oai/sky` through `mcp__node_repl__js`; `sky.list_apps()`
failed twice with `Computer Use native pipe is unavailable: failed to connect
native pipe: The system cannot find the file specified. (os error 2)`. After
resetting and reinitializing the node_repl kernel, the single fresh-session
`sky.list_apps()` call failed with the same error. No app was launched, no UI
input was sent, and no print dialog, queue, or destination was reached; no
output was generated. This attempt observed no product behavior, so C67 remains
open, blocked, and unaccepted.

`build/computer-use-test/runtime-verification.json` reports
`launched:false` and `launchRecordPresent:false`.
`build/computer-use-test/profiles/next/launch-record.json` lists PIDs 44180 and
8284 without a timestamp; this stale/unproven record cannot establish a launch.
The previously established bundled fixture is `PowerPoint Shortcuts`; the
reflection PDF has printing disabled. Re-enter only when Computer Use
`list_apps` returns normally, then verify a fresh isolated launch record and
profile before sending any app input. No product failure or success is claimed.

### 2026-12-01 01:26:27 UTC - C68 Speaking Evaluation PowerPoint handoff retry stopped at availability gate

In a fresh `node_repl`, after importing `@oai/sky`, the single
`sky.list_apps()` call failed with `Computer Use native pipe is unavailable:
failed to connect native pipe: The system cannot find the file specified.
(os error 2)`. No ClassMngr or PowerPoint app/window inventory was available;
no app was launched, no UI input was sent, and the exporter or COM behavior was
not exercised. C68 remains blocked and unaccepted; no product failure or
success is claimed.

Read-only `Get-Process -Name POWERPNT` and `Get-Process -Id 28124` found no
process. `tasklist.exe` and `Get-CimInstance Win32_Process` were access denied,
so process observation is limited; earlier Office/PID details are historical,
not current. On re-entry, the actual handoff must use the ClassMngr exporter
and prove it owns any newly created PowerPoint process.

### 2026-12-01 - Candidate 69 Windows updater installer process accepted

Accepted C69 on focused Windows x64 process evidence at source HEAD
63855b0c33c938d5a84e75030d503fb62b6c7b77. A disposable no-window helper was
launched through the current UpdateInstaller::launch implementation, compiled
directly from src/core/updater/update_installer.cpp with Qt 6.12.0, MSVC
19.52.37029.0, CMake 4.4.2, and Ninja. The helper wrote marker PID 14232. The
harness observed that same process active, released its gate, then observed it
exit with code 0. A missing path returned "Update installer file was not
found."; an existing invalid executable returned "Unable to launch the update
installer."

The standard ClassMngrUpdateOperations target passed in the existing
build/windows-x64-debug folder with
cmake --build build/windows-x64-debug --target ClassMngrUpdateOperations --config Debug -- /m:2.
The initial non-elevated build failed during MSBuild FileTracker initialization
with UnauthorizedAccessException (E_ACCESSDENIED) before compilation; the
single reviewed retry passed. This is focused Windows x64 Debug evidence, not
a full-suite or cross-platform pass. No production or test source changed.
The [C69 evidence package](../../captures/next-c69-updater-installer-process-windows-x64-20261201/)
contains the harness, helper, CMake setup, runtime log, and SHA256SUMS.txt.
At C69 acceptance, C68 remained open and C70 was next.

### 2026-12-01 - Candidate 70 Windows browser and folder handlers inconclusive

C70 remains open and unaccepted. A disposable harness compiled the current
QtExternalUrlLaunchAdapter source against Qt 6.12.0. Read-only association
queries resolved HTTP and HTTPS to msedge.exe and folder opens to Explorer.exe.
In the initial unelevated run, the adapter returned false for a unique loopback
HTTP URL and a unique temporary folder; no browser request or matching Explorer
view was observed. No product failure is established from that run.

In one reviewed elevated retry, the adapter returned true for a unique
loopback HTTP URL and the listener bound to 127.0.0.1 received its exact GET.
The User-Agent and visible browser windows did not identify Edge, so receipt by
the default browser was not proven. The folder call returned true and native
window-title inspection found the unique test-folder leaf, but UI Automation
and shell inspection did not confirm the full path. A final HTTPS call returned
true for a unique example.org URL, but no address-bar nonce or request evidence
established Edge navigation. HTTPS was not verified.

The test folder remains in the temporary directory because its exact open
window could not be identified safely; no windows were closed and no processes
were terminated. This is focused Windows x64 evidence only. No production or
tracked test source changed. See the [C70 HTTP/folder evidence](../../captures/next-c70-windows-default-handlers-windows-x64-20261201-r1/)
and [HTTPS follow-up](../../captures/next-c70-windows-default-handlers-windows-x64-20261201-r2/).
C71, macOS universal x86_64 runtime, is next; current runtime evidence is
ARM64-only.

### 2026-12-01 - Candidate 71 macOS x86_64 runtime blocked by evidence availability

C71 remains open and unaccepted. A read-only review of current-source workflow
runs found no macOS runtime run at source HEAD `63855b0c`. The latest macOS
universal package run found was run `46425090094` at source `7748212c`; it
builds a universal package and checks slices, while its package verifier tests
do not launch the application or a test binary. The last documented universal
runtime at `89c9abad` executed arm64 only, and predates changes across 43
source/test files. The workflow definition's Intel runner and universal output
do not establish that a binary executed as x86_64. Acceptance requires
current-source execution on Intel macOS or proof of x86_64 execution under
Rosetta. The current Windows x64 host cannot provide that runtime. No push or
workflow dispatch was initiated, and no product or test source changed. C72
Linux Phase 7 feature intake is next, subject to existing-host readiness.

### 2026-12-01 - Candidate 72 Linux Phase 7 intake blocked by host availability

C72 remains open and unaccepted. The planned focused intake requires the Linux
GCC parity environment; the older 8.7.13 result is not this intake. Read-only
checks found WSL is not installed. Windows CMake 4.4.2 and Ninja 1.13.2 are
available, but `gcc`, `g++`, `clang`, and `pkg-config` are absent from PATH; the
available Qt 6.12 kits target Windows or WebAssembly, and `build/linux-gcc-debug`
is absent. Docker, Podman, VirtualBox, and VMware command-line tools were not
found. No builds, tests, installs, or source changes were made. C73 Windows
ARM64 native runtime is next to assess; this host reports AMD64/X64.

### 2026-12-01 - Candidate 73 Windows ARM64 native runtime blocked by host and workflow evidence

C73 remains open and unaccepted. The current Windows host reports AMD64/X64.
A read-only GitHub Actions query for source
`63855b0c33c938d5a84e75030d503fb62b6c7b77` returned one run: [Phase 4 Resource
Install Layout](https://github.com/papercutter0324/ClassMngr-cpp/actions/runs/46572059743),
which provides no C73 runtime evidence. The local [Windows ARM64 baseline
workflow](../../.github/workflows/refactoring-baseline.yml) and [Windows
release workflow](../../.github/workflows/windows-release.yml) use
`windows-2022`, install/cross-build the ARM64 Qt target, and do not execute the
result. C73 requires current-source native ARM64 execution on Windows ARM64.
No workflow was dispatched; no push, build, test, install, or source change
was made. C74 App-wide Preferences cross-platform matrix is next to assess.

### 2026-12-01 - Candidate 74 app-wide Preferences cross-platform matrix blocked

C74 remains open and unaccepted. C45 supplies the accepted Windows x64 Debug
row: its capture manifest records General and Appearance for English/Korean
and light/dark, and the progress log records focused persistence and visual
checks. The Phase 10 platform matrix also requires Windows ARM64, macOS
universal, and Linux GCC, with visual and behavioral comparisons. A read-only
current-source Actions query returned only the unrelated Phase 4 Resource
Install Layout run. The macOS/Linux release workflows do not provide the
Preferences UI matrix. The available host cannot supply those three runtime
rows. No workflow was dispatched, and no build or test was run. C75 Calendar
page-owned Preferences is next to assess.

### 2026-12-01 - C75 Calendar Preferences blocked; post-C76 discovery complete

C75 remains open and unaccepted. C33/C34 provide Windows x64 Calendar and
Preferences evidence, but the Phase 10 platform matrix still requires Windows
ARM64, macOS universal, and Linux GCC runtime rows. These environments are not
available here. No current-source remote Preferences UI matrix was found; the
available release workflows do not establish this UI behavior on the missing
platforms. No workflow was dispatched, and no build or test was run.

The C75-start Heavy-route discovery compared three independent read-only
reports. The strongest distinct Windows x64 candidate after C76 is the Schedule
table-header clipping visible in both C56 English screenshots at 1024x720,
`en_US`, light and dark in the [C56 capture package](../../captures/next-c56-co-teachers-sidebar-windows-x64-20261128/). The clipped headers read “Class / Teacher” and
“Schedule Type.” No later fix or capture was found; current sizing is in
[`my_workspace_page.cpp`](../../src/next/ui/my_workspace_page.cpp), and existing
C56 tests do not assert header fit. A bounded requalification should capture
My Workspace > My Schedule at 1024x720 in English light/dark and Korean contexts,
add a focused geometry assertion, and review fresh screenshots. This does not
claim the full platform matrix.

Other distinct leads are the English explanatory strings in three Korean Next
profile prompts (New Profile confirmation, dirty-close, recovery selection)
reported in C54, and Classes/Navigation page-owned Preferences, which needs
bounded behavior discovery. Defer broad Schedule/Roster/Speaking/Sub Prep output
parity until a specific uncovered difference is identified because C53 and
C64-C66 already cover bounded output slices. C76 Schedule page-owned Preferences
is next to assess; the Schedule header candidate follows C76.

### 2026-12-01 - Candidate 76 Schedule Preferences matrix blocked

C76 remains open and unaccepted. C59 supplies focused Windows x64 Schedule
Preferences behavior and popup visuals; the Phase 10 platform matrix still
requires Windows ARM64, macOS universal, and Linux GCC runtime rows. Those hosts
are unavailable here. No current-source remote Preferences UI matrix was
found. No workflow was dispatched, and no build or test was run. C77 Schedule
table-header fit is the next bounded Windows x64 candidate.
### 2026-12-01 - C77 handoff; implementation not started

C77 remains queued. Review of the C56 English light/dark screenshots at
1024x720 confirms that the `Class / Teacher` header is clipped at the left and
`Schedule Type` is clipped at the right in Next My Workspace > My Schedule.
Current Next table sizing is in
[`my_workspace_page.cpp`](../../src/next/ui/my_workspace_page.cpp); section 2
stretches, sections 0, 1, 3, and 4 resize to contents, and the last section also
stretches. Existing coverage is in
[`my_workspace_page_tests.cpp`](../../tests/next/my_workspace_page_tests.cpp),
without a header-fit assertion. No C77 source or test changes, builds, tests,
or fresh captures were made.

Resume with a focused C77 acceptance: reproduce at 1024x720; compare Legacy and
Next; verify English light/dark and Korean contexts; add a focused header-fit
assertion; and review fresh screenshots. C75-start discovery found C54 Korean
profile prompts and Classes/Navigation Preferences as secondary leads, while
broad output parity should wait for a specific uncovered difference. Phase 9
remains incomplete; Phase 10 remains In Progress.

### 2026-12-03 - Candidates 12 and 16 macOS offscreen follow-up

Current-source macOS arm64/offscreen work completed the C12 forced grade-tab
overflow matrix and the C16 My Details and Signature capture matrix. Source
HEAD is `0aa014d3ca533b704a47a06c0300682d741c6548`; the capture-only worktree
changes are identified by SHA-256
`fdc583cb48aebde3df9714f743457c9419fec85888ce036fb1e9bb98d9487343` for
[`my_classes_visual_capture.cpp`](../../tests/next/my_classes_visual_capture.cpp)
and `d30fadb39f82dfaa15aac13bdacc0e78b4d537472316049dd37d8490f80e5f7d` for
[`my_details_signature_visual_capture.cpp`](../../tests/next/my_details_signature_visual_capture.cpp).
No production files changed.

For C12, the capture target built successfully and `--overflow` produced 16
320x768 PNGs: Legacy and Next start/final views across English/Korean and
light/dark. The isolated fixture contains six ordered grades, E4 through M3.
All eight per-pair variant records mark the final grade reachable. The Legacy
page scrollbar reveals M3 at offsets 126-132 within a maximum range of 423-425;
Next records final-tab offsets of 123-130 and M3 as the final grade. The
manifest includes each image hash, and independent hash/dimension sidecars
were checked. The five scoped C12 page slots passed in the initial current-source
run; see the [baseline report](../../artifacts/phase10/p10-macos-current-source-c12-c16-20261203T114153Z-0aa014d3/report.md).
The fresh overflow artifacts are in the [C12 package](../../artifacts/phase10/p10-c12-overflow-verification-20261203-05/).

For C16, both focused build targets succeeded, all three signature slots passed,
and the process-isolated capture completed the 16-image 1024x768 matrix across
both variants, signature modes, locales, and themes. The combined manifest
records visibility and lifecycle checks; the 16 image hashes and dimensions
were independently recorded. The capture coordinator launches one process per
locale/theme pair, avoiding the prior stylesheet-transition crash in the
single-process matrix run. Details and logs are in the [combined evidence
package](../../artifacts/phase10/p10-c12-c16-harness-verification-20261203-01/).

The run used Qt 6.12.0 on macOS 27.2.1 arm64 with the universal Debug build;
runtime evidence is arm64 only. No Computer Use, native Cocoa interaction,
x86_64 runtime, CTest capture case, or full suite was run. The fixed CTest
capture paths remain absent. C12 and C16 remain open; this work adds no native
Cocoa or x86_64 runtime evidence. C71 remains open for x86_64 runtime proof, while
C74-C76 still need native Mac UI and their Windows ARM64/Linux GCC rows. Phase
10 remains In Progress.
