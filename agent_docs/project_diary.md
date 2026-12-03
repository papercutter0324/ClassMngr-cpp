# Project Diary

### Phase 10 C67 live native-print acceptance - 2026-12-03

C67 passed its scoped live Windows x64 workflow using the isolated PowerPoint
Shortcuts catalog fixture and Microsoft Print to PDF. Reviewing the generated
three-page PDF completed the artifact check; this does not establish physical
printer behavior. The [C67 evidence package](../captures/next-c67-native-print-computer-use-20261203-r1/README.md)
contains the output and observations.

### Phase 10 C77/C78 completion - 2026-12-02

C77's constrained Schedule table needed a focused geometry check using the
packaged production font. The first test attempt used Qt's fallback font and
failed its header width assertion even though the capture harness had loaded
Inter. Keep focused UI tests and screenshot harnesses on the same typography
setup; do not weaken clipping assertions to accommodate a mismatched fixture.
The accepted 1024x720 captures used a source-grounded shell-width reservation
based on C56 and documented that the navigation/menu controls were not drawn.

Qt default `QSettings()` depends on the organization and application identity
being set before settings-backed services are composed. The file-dialog
adapter's regression test can exercise the production identity and default
adapter without touching the host registry by forcing INI format, redirecting
both UserScope/SystemScope paths to a temporary directory, and restoring all
global settings afterward.

C77 and C78 are independently accepted in local commits `d4c80746` and
`89f669cf`. C78's scope is isolated persistence; its live GUI picker was not
retested. Phase 9 and the cross-platform Phase 10 exit gate remain open.

### Phase 10 Candidate 76 Schedule Preferences matrix gap - 2026-12-01

C76 remains open and unaccepted. C59 supplies focused Windows x64 Schedule
Preferences behavior and popup visuals; the Phase 10 platform matrix still
needs Windows ARM64, macOS universal, and Linux GCC runtime rows. Those hosts
are unavailable here, and no current-source remote Preferences UI matrix was
found. No workflow was dispatched and no build or test was run. C77, Schedule
table-header fit in My Workspace, is the next bounded Windows x64 candidate.

### Phase 10 Candidate 75 Calendar Preferences matrix gap and post-C76 discovery - 2026-12-01

C75 remains open and unaccepted. Windows x64 Calendar evidence exists in C33/C34,
but the Phase 10 matrix still needs Windows ARM64, macOS universal, and Linux
GCC runtime rows. Those hosts are unavailable here. Three independent Heavy-route
reviews completed the C75-start discovery required by the tracker. The Schedule
table-header clipping from C56 is the clearest locally actionable post-C76 lead;
C54 Korean profile prompts and Classes/Navigation Preferences are secondary
leads. Broad output parity should wait for a specific uncovered difference.
No build or test was run. C76 Schedule page-owned Preferences is next to assess.

### Phase 10 Candidate 74 app-wide Preferences cross-platform matrix gap - 2026-12-01

C74 remains open and unaccepted. C45 covers Windows x64 Debug: the capture
manifest records General and Appearance in English/Korean and light/dark, and
the progress log records focused persistence and visual checks. Phase 10 also
requires Windows ARM64, macOS universal, and Linux GCC runtime rows. A read-only
current-source Actions query returned only the unrelated Phase 4 Resource
Install Layout run; the macOS/Linux release workflows do not provide the missing
Preferences UI matrix. The available host cannot supply those three runtime
rows. No workflow was dispatched and no build or test was run. C75 Calendar
page-owned Preferences is next to assess.

### Phase 10 Candidate 73 Windows ARM64 native runtime gap - 2026-12-01

C73 remains open and unaccepted. The current Windows host reports AMD64/X64.
A read-only Actions query at source `63855b0c33c938d5a84e75030d503fb62b6c7b77`
returned one run, Phase 4 Resource Install Layout, with no native ARM64 runtime
evidence. The local Windows baseline and release workflows both use
`windows-2022` and cross-build ARM64 targets without executing them. C73 needs
current-source native execution on Windows ARM64. No workflow was dispatched;
no push, build, test, install, or source change was made. C74 App-wide
Preferences cross-platform matrix is next to assess.

### Phase 10 Candidate 72 Linux Phase 7 intake host gap - 2026-12-01

C72 remains open and unaccepted. The Phase 10 intake needs the Linux GCC
parity environment; the older 8.7.13 result is not this intake. Read-only host
checks found that WSL is not installed, `gcc`/`g++` are absent from PATH, the
available Qt 6.12 kits target Windows or WebAssembly, and `build/linux-gcc-debug`
is absent. Docker, Podman, VirtualBox, and VMware command-line tools were not
found. No build, tests, installation, or source changes were made. C73 Windows
ARM64 native runtime is next to assess on this AMD64 host.

### Phase 10 Candidate 71 macOS x86_64 runtime evidence gap - 2026-12-01

C71 remains open and unaccepted. The current source HEAD `63855b0c` has no
qualifying macOS x86_64 runtime evidence in the read-only workflow review. The
latest macOS universal package run found was run `46425090094` at source
`7748212c`; it builds a universal package and verifies slices, but does not
launch the app or a test binary. The last documented universal runtime at
`89c9abad` executed arm64 only and predates changes across 43 source/test files.
Acceptance needs a current-source execution on Intel macOS or a run that proves
x86_64 execution under Rosetta. No workflow was dispatched, no push was made,
and no product or test files were changed for this candidate. C72 Linux Phase 7
intake is next, subject to existing-host readiness.

### Phase 10 Candidate 70 Windows shell handlers - 2026-12-01

C70 remains open and unaccepted. QDesktopServices::openUrl returned true in a
reviewed elevated retry, and a loopback listener received the unique HTTP
request, but the browser identity was not observed. The folder window title
showed the unique leaf but not the full path; HTTPS navigation was also
unverified. Keep handler success distinct from a launched-process or
destination observation, and do not claim a product defect from the initial
unelevated false returns. See the C70 attempt packages and Phase 10 progress
log.

### Phase 10 Candidate 69 updater installer process - 2026-12-01

C69 is accepted on focused Windows x64 evidence. UpdateInstaller::launch
reports successful process start; it does not report later completion. A
disposable helper wrote its PID, and the harness observed that same process
exit with code 0. Missing-path and invalid-executable failures also passed.
No production or committed test source changed. See
captures/next-c69-updater-installer-process-windows-x64-20261201/ and the
Phase 10 progress log.

### Phase 10 Candidate 68 PowerPoint COM deferral — 2026-11-30

C68 remains unaccepted and deferred to the Phase 10 exit gate. The ownership guard and its policy test built; the focused test passed 3/3. Three real Office handoff attempts failed at COM activation with HRESULT `0x80070520`, before an application PID/HWND or deck was available. No PDFs were created; pre-existing PowerPoint PID 11792 remained unchanged. The script only hides/quits a verified new PID, but if COM creates a process whose HWND cannot be resolved, it aborts without quitting it and could leave that new process running. The real success/cleanup path is unverified. See `captures/next-c68-powerpoint-com-handoff-windows-x64-20261130/README.md`. A 2026-12-01 retry also stopped at Computer Use pipe availability before exporter or COM behavior; C68 remains unaccepted. C69 is accepted; C70 is next.

### Phase 10 Candidate 67 native printing deferral — 2026-11-30

C67 is deferred to the Phase 10 exit gate and remains unaccepted. The production Windows print path opens modal `PdfPrintDialog::exec()` / `QPrintDialog::exec()`, and the host has no configured printer queue or port. Existing test hooks and PDF-output tests bypass the native dialog and do not establish the controlled-destination workflow. The Spooler is running, but no print job was submitted. Revisit when a targetable dialog and controlled destination are available.

### Phase 10 Candidate 66 Legacy Sub Prep text — 2026-11-30

C66 is accepted after fixing the Legacy Sub Prep text map in the production package path used by `SubPrepPage`. Legacy Sub Prep now uses the existing source-aware finalizer; Legacy roster text and print/folder ports remain on their Legacy behavior, while Next finalizes both PDFs. The tracked Legacy Sub Prep reference changed only in text mapping, from 82,020 bytes to 87,044 bytes; all 19 rendered pages match the old reference and Next output. The focused artifact test passed 3/3 and verifies readable extracted text, zero private-use/tab characters, 13 `4:00` and 4 `E1 - Level 1` search hits, and exact selected text. Full package-service tests passed 17/17. See `captures/next-c66-legacy-subprep-copy-search-windows-x64-20261130/`.

### Phase 10 Candidate 65 Schedule Import review accessibility — 2026-11-30

C65 is accepted on scoped Legacy and Next accessibility evidence. Next review cells now expose displayed content through tooltip and accessible-text roles. Keyboard traversal exposed a Tab focus trap in the review grids; disabling grid Tab-key navigation makes the class review table reachable, and separate class/teacher delegates remove editor-ownership warnings. The focused Next and Legacy tests passed 3/3 each; full Legacy passed 62/62. Full Next ended 17/2 with failures in `timeoutAndCanceledLateParseResultsAreDiscarded` and `bootstrapScheduleImportUsesSessionGatewayAndRejectsUnavailableGateway`; no pre-change baseline establishes their cause. See `captures/next-c65-schedule-import-accessibility-windows-x64-20261130/`.

### Phase 10 Candidate 64 Schedule hover and order — 2026-11-30

C64 is accepted for its scoped offscreen Qt behavior. The focused test confirms ascending schedule rows, deterministic same-slot entry order, complete tooltip/accessibility text, and tooltip disclosure after a synthesized mouse move and `QHelpEvent`; see `captures/next-c64-schedule-hover-order-windows-x64-20261130/`. The full SchedulePage target exited 2 with 17 passed and 2 failed: the existing row-resize assertion and the platform font-family assertion. The C64 case passed in that run; no pre-change baseline proves the cause of the other failures, so retain them as open suite failures rather than attributing them as a fact.

### Phase 10 UI-dependent candidate deferral — 2026-11-30

At the user's direction, defer UI-dependent Candidates 61–63 to the Phase 10 exit gate while continuing with verifiable work. C61's Save As, Export, and interrupted-recovery flows and C62's Legacy/Next signature-image picker and persistence flows still need live production-app evidence. For C63, offscreen captures can establish dialog content and layout, but actual Windows screen placement remains open. Keep all three explicitly unaccepted and revisit them before the phase exits. Focused CTests are contract evidence only. A default `ZERO_CHECK` FileTracker access-denied error can be execution-context related; it is not proof of a product defect or stale tracking state without the denied path. An elevated retry that clears `ZERO_CHECK` but has no build exit remains incomplete. Keep raw evidence immutable when checksum or index metadata disagrees, and resolve provenance before relying on those manifests.

### Phase 10 Candidate 39 macOS follow-up — 2026-11-27

Keep the current-source C39 captures separate from the older Phase 7 reference package. The current Speaking Evaluation page includes report controls added by C40, while the Korean batch-selection text now accurately describes the 25-candidate cap introduced after C39's original capture set. The C39 README disclaims pixel parity; document these expected content changes instead of treating PNG hash differences as a product failure. A macOS run validates only the macOS arm64 runtime leg even when its executables contain both universal slices. The C39 Windows x64 slice remains queued until a valid Windows runner can be dispatched.

### Phase 10 macOS requalification of supplemental Candidates 34–38 — 2026-11-27

For a universal macOS build, report the architecture slices in the built binaries separately from the architecture that actually ran. The C34–C38 follow-up produced current-source arm64-runtime evidence from universal executables; it did not establish x86_64 runtime, native AppKit behavior, or cross-host pixel parity. Preserve CTest's diagnostic-only skip and explicitly exclude incidental C33 captures from C34 acceptance. For output review, verify each PDF's page/text content and compare its raster to the matching preview crop. Keep the rerun-hash auditability caveat visible when the run archive lacks paired hash lists.

### Phase 10 macOS Batch 1 paused after Candidate 20 — 2026-11-26

The user directed the macOS sequence to stop after Candidate 20, with one
local documentation commit per candidate and no push. Phase 10 remains open;
Candidate 21 and later work waits for the user to resume. Current candidate
status and artifact links are in the Batch 1 tracker and Phase 10 progress log.

Offscreen Qt evidence on this host does not establish AppKit behavior. The
Cocoa platform could not create a window because no screen was available, and
Rosetta was unavailable. Preserve that limit rather than treating it as a
product defect. Use fresh capture output paths: several registered capture
tests write fixed paths, and the Candidate 20 harness temporarily stages
translation catalogs in the build tree, which were restored and hash-checked.

Candidate 11 produced a verified staged app but no DMG (`hdiutil` returned
“Device not configured”); the packaged Cocoa-only app could not use the missing
offscreen plugin. Candidate 16's two arm64 crashes are localized to the
English/dark `QApplication::setStyleSheet` call, but no Qt stack or underlying
cause was obtained. Keep both gates open. Other visual clipping/localization
differences remain observations pending product disposition.

### Phase 10 Windows x64 follow-up through Candidate 22 — 2026-11-26

Candidates 19–21 now have independently accepted Windows x64 evidence.
Candidate 19 added lower Upcoming captures and measured the Legacy/Next scroll
state; its Calendar capture CTest passed after correcting layout-sensitive
scroll settling, while the My Workspace and Calendar page tests passed in an
earlier valid run. Candidate 20 expanded Classes empty/delete/read-error
captures to all four locale/theme pairs. The Next read-error text continues
past the 800×600 capture edge, although its status and Retry control remain
visible.

Candidate 21 expanded both wizard routes to four locale/theme pairs and exposed
a capture-harness setup gap: the Legacy wizard test constructed its widgets
without loading the production bundled fonts. The test target now links
`ClassMngrFontManager`, applies Inter or Pretendard Variable per locale, asserts
font resolution and Hangul support only in capture mode, and restores the
application font with scoped RAII. The final 60 images have readable Korean
glyphs; the original tofu captures remain preserved as pre-fix diagnostics.

Candidate 22 completed current-source Windows x64 captures of the Legacy and
Next catalog navigation regions across English/Korean and light/dark while
retaining the existing Next full-shell captures. Independent review
accepted 12 PNGs, 24 hashes, and both focused CTests. The four equal-size
254×630 tree pairs show the same selected Lesson Planning item and 7 folder/30
document rows; the eight sidebar font records report Hangul support and no PDF
body was loaded. Long labels elide in the narrower Next tree. The scope is the
sidebar region and makes no full-window Legacy parity claim. Phase 10 remains
In Progress; ARM64, macOS, and native interactive behavior remain open.

Candidate 11's Windows x64 installed-runtime follow-up passed independent,
bounded review. The separate Release build staged under an artifact-local
prefix; package verification accepted 406 manifest paths and 338 hashes, the
installed resource-root probe resolved the staged `resources` directory, and
both focused CTests passed. An isolated offscreen startup trace recorded
`application.exec.enter` before the harness stopped the exact process. The
geometry test covers only the settings adapter round trip; installed geometry
persistence across relaunches and visual font/translation rendering were not
tested. See `artifacts/phase10/p10-win-c11-installed-runtime-20261126/report.md`.

A Windows ARM64 Debug cross-build in the standard
`build/windows-arm64-debug` directory passed independent review. The Next app
and the ResourceRootResolver and WindowGeometryPort test executables are
AA64/ARM64; CTests, installation, app launch, and runtime behavior remain
unrun because this host is x64. This is cross-build evidence, not native
ARM64 parity. Candidate 9's selected cancellation slot passed under Windows
QPA using the existing Debug executable in 307 ms. The fresh target build failed
at ZERO_CHECK with FileTracker access denied, so this result verifies the
pre-existing binary; the artifact records its source and executable hashes.
The slot created a Qt widget dialog and sent Escape in-process, confirming
cancellation with no selection or preference write. It does not establish
external UI Automation, navigation, visual parity, or Windows common-dialog
behavior. Candidate 6's safe-dialog map found its existing cancellation test
bypasses QPrintDialog, while the real Windows route enumerates system printers;
no print dialog or printer was touched. Native UI, macOS, and cross-host
requirements remain open; Phase 10 stays In Progress.

### Phase 10 paused for Linux switch — 2026-11-25

The Phase 9 transition commit `95c2d4abf3ab03ff69e6871a7b10b6a93c0efd87`
was pushed to `origin/Qt-Rewrite`; the remote tip matches. This pause handoff is recorded locally; push it with Phase 10 Batch 1 closure.

P9-19 remains unaccepted because plateau cleanup failed and its report
mis-propagated the nested failure. The user deferred all remaining Phase 9 work
to Phase 14 after Phase 13. Preserve the Maps page and original memory gates.

The local Windows x64 Release precheck passed and authorized Phase 10 to start.
The first Phase 10 slice is focused Linux verification of migrated Phase 7
behavior. This Windows session had no Linux runtime, so no Linux tests were
run. The user is switching to Linux; resume with the `linux-gcc-debug` preset
and 19 selected migrated-feature CTests, not the full Phase 7 suite. A temporary
Linux-only hosted workflow was removed; no GitHub workflow was triggered.

Read-only discovery for the next shell-command slice found that Next lacks the
legacy Exit, Edit, and About menu actions. Legacy edit commands route to the
focused widget; preserve page-owned undo history rather than adding a global
undo stack. No source changes for that slice have begun.

### P9-19 deferred; Phase 10 started — 2026-11-25

P9-19 met its UIA, lifecycle, database, normal-exit, and Working Set limits,
but its required plateau cleanup failed: five baseline medians were
158,613,504 B, cycle 10 returned at 163,328,000 B, and the fitted return rise
was 57,427,186 B against a zero-byte envelope. The generated validation report
said pass even though nested plateau fields were false; Phase 14 must fix the
validator propagation before revalidation. The user deferred all remaining
Phase 9 work to Phase 14 after Phase 13. Phase 9 remains incomplete, and the
Maps page remains retained.

The focused local Windows x64 Release precheck passed and independently
verified four CTests. It authorizes Phase 10 start only. Phase 10 Batch 1
candidate 1 is the transferred, focused Linux verification of migrated Phase
7 behavior; full Phase 7 must not be rerun. Phase 9 thresholds and cleanup
formulas are unchanged.

### User-directed P9-17 and P9-18 deferrals -- 2026-11-24

By user direction, Phase 9 may close after its remaining slices and final gates
pass with the P9-17 plateau-cleanup and P9-18 cold-cleanup gates explicitly
deferred and unaccepted for Phase 14. Preserve the suspended Maps page; the
retained-versus-released diagnostic showed no consistent memory reduction.
Keep the existing 256/450/512 MiB policy and cleanup formulas unchanged.

The targeted UIA route removed repeated full-descendant observation overhead
enough for its plateau gate to pass, but its first Maps-use cold cleanup still
failed by 10.8 MB. The uplift appears during first image activation and is
still present after suspension; the image payload size is suggestive but does
not identify a Qt, pixmap, allocator, or application owner. Resume attribution
after Phase 13, then revalidate both deferred gates under their unchanged
contracts.

### P9-17 corrected v143 route and plateau failure -- 2026-11-24

The timestamp-corrected exact-source v143 route passed UI, database/readback,
natural-exit, file cleanup, target, ceiling, operation peak, and cold cleanup.
It failed only the required post-priming plateau gate. All 460 settled WS
samples stayed below 268,435,456 B; max was 227,966,976 B. Cycle 1 return was
14,618,624 B above the 143,765,504 B allowance; cycles 2–10 were below. Five
baseline windows drifted −2,598,502.4 B against a 2,039,808 B envelope. The
run’s diagnostic PrivateUsage rose from 198,451,200 B at cycle 1 return to
348,467,200 B at cycle 10 and 352,763,904 B at final re-entry while WS fell.
That shows retained commitment, not its live owner; no leak is established.

Font registrations and resource requests occurred at startup, with no
per-cycle resource loads. A prior full/reduced UIA comparison showed similar
growth. Model-to-snapshot copies, custom payload, Qt accessibility-provider
allocations, and allocator retention remain hypotheses. The next diagnostic
compares a filled roster with an in-place sparse payload while preserving the
100x156 geometry, row counts, names, three probe cells, and identical UIA
actions. Keep cleanup gates unchanged; this is diagnostic, not acceptance.

### Earlier P9-17 v143 build and chronology handoff -- 2026-11-24

The missing VS2022 C++ tools registration is repaired. The exact-source
VS17 2022/x64/v143 Release build completed in the active standard console
session at Medium integrity without elevation. Its receipt is
`artifacts/phase9/p9-17-exact-release-builds/20261123T161233365Z-vs17-v143-current-source-release-retry01/release-build-receipt.json`;
the independent Tester accepted the source inventory, compiler, SDK, and
executable. The v3 receipt binds 2,422 files with SHA-256
`78a38f908b8b45a9b52a7ab0cf1f66f30af628eacfbdb05bd99bfc1bc6217077`.

The chronology validator requires screenshot-aware checkpoint bounds, exact
memory-window start/sample equality, ordered non-overlapping actions, and the
cycle-10 return before final re-entry. Its 63 tests and independent review
passed. The fresh v143 route completed ten cycles, but validation stopped at
the final close action because it lacked `completedAtUtc`; it contains
`closeReturnedAtUtc` and natural process-exit evidence. The measured workflow
completion is intentionally earlier than process close. Independent raw-sample
analysis confirms cold and plateau cleanup both fail. The route helper and
dependency inventory are being corrected before a fresh exact-source build and
rerun. Keep all memory limits/gates unchanged; no allocation owner is known.

The independent resource/observer review found font registrations at startup
and no repeated resource loads during the cycles; an earlier full/reduced UIA
comparison had similar return-growth slopes. Roster model-to-snapshot copies
and text payload remain plausible contributors, while accessibility-provider
allocations, allocator retention, and a leak are unproven. If the corrected
normal route still fails cleanup, compare filled and sparse payloads at
identical 100x156 geometry and UIA actions before claiming a cause.

### Superseded P9-17 row-stream and UIA diagnostic handoff -- 2026-11-23

Row-wise snapshot-to-repository streaming is implemented through
`RosterRepository::WindowSaveRowSource`. Current-source focused checks passed
5/5 CTest targets, the renamed Qt save test, the 58-test P9-17 Python suite,
and PowerShell 5.1 parsing. The exact-source VS18/v145 Release receipt is
supplemental; it does not satisfy the Phase 1 VS2022/v143 shipping-toolchain
contract. VS2022 Build Tools 17.14.37906.3 is now installed with v143 toolset
14.44.35207, x64 compiler 19.44.35230, and SDK 10.0.26100. The previous
wrapper session returned 5002 even though Visual Studio setup logs report
successful installation.

Before building, an acceptance-integrity audit found that the P9-17 builder,
runner, and validator accepted a generic Visual Studio generator and did not
record the toolset. The current source inventory is 2,422 files with SHA
`fb4391a04bcbf6ac2f18c453ac6eb6a5f764e43a14131d07597d46e4224405fa` before
this contract repair. Update all receipt consumers and tests to require exact
VS17 2022/v143; do not treat v145 or ambiguous receipts as acceptance.

Two v145 route attempts stopped before roster cycles at `Open Teacher Profile`.
Independent diagnosis found the native hit test returned a foreign-process
window and the runner discarded its HWND/PID before failing closed. The harness
now records raw HWND, PID, visibility, bounds, screen point, and root geometry
before the unchanged guards, and attempts a failure-time screenshot. Its
focused suite passed 55/55; PowerShell parsing and C# geometry compilation
passed. Independent review confirmed the current PID, visibility, containment,
stability, and click guards remain. Actual screenshot capture on a live failure
is still unverified.

The previous normal ten-cycle route remains the latest memory result: maximum
Working Set 380,026,880 B and operation peak 380,030,976 B, within the 450/512
MiB limits; 380/460 samples missed the strict 256 MiB target. Cold cleanup
failed by 23,412,736 B and all ten cycle returns exceeded the plateau bound.
No root cause or leak is established. Keep all memory and cleanup gates
unchanged. The user authorized an elevation request; the VS2022/v143 installer
is waiting on the Windows consent prompt. P9-17 stays open until an eligible
exact-source Windows acceptance route passes.

### Prior P9-17 current-source acceptance and heap comparison -- 2026-11-23

The exact-source Windows x64 Release build and four-arm heap diagnostic are
valid for source SHA `494774b15999c3930437822f644996cb677c1a128fdb4d76a5` and
Release executable SHA `c740d87cc456b3e176d168a753c1625518e44a40230777ae8c4db3ea40650ebf`.
The successful diagnostic is counterbalanced and exact-parity checked. At
measured cycle 5, full UIA observation leaves about 16 MiB more default-heap
allocation than reduced observation in both arm orders. Reduced observation
still grows about 41 MiB. Each post-delete checkpoint returns about 4.2 MiB,
while committed/reserved values stay high. This separates some observer cost
but does not identify a retained allocation owner or equate heap bytes with
Working Set.

The new normal ten-cycle Release acceptance route completed naturally on the
100x156 fixture, verified SQLite integrity and all three edited cells, and left
no workspace sidecars or isolated temporary files. The inclusive 450 MiB
ceiling and 512 MiB operation budget passed; the strict 256 MiB target was
missed in 370/460 samples. Cold cleanup failed by 23,060,480 B. The validator
short-circuited before plateau analysis; reproducing the unchanged formula from
the raw windows shows all ten returns above the plateau envelope and an
87,881,541.8 B fitted increase. Both cleanup gates remain unsatisfied, so P9-17
stays open.

The next implementation hypothesis is repeated SQL preparation: each non-empty
roster cell currently prepares its own `roster_data` INSERT. Reuse one prepared
query and bind each cell, then measure with a new exact-source Release route.
The proposed change is only a hypothesis until Working Set and cleanup gates
are reverified. WPR stack capture was not available: the visible RunAs
preflight was canceled before elevation, and no trace or registry change was
made.

### Phase 9 large roster memory gate -- 2026-11-22

P9-16's 235,921,408-byte maximum came from repeated workspace open/close on a
96-class, 768-schedule fixture. P9-17 is a different, much larger workload: a
100x156 roster (15,600 cells), three edits and a save per cycle, clear, and
re-entry. Do not treat the P9-16 and P9-17 values as a regression comparison.

The user accepted a strict 256 MiB Working Set target with an inclusive
450 MiB (471,859,200 B) ceiling; cleanup and operation budgets remain separate.
The latest complete ten-cycle P9-17 route peaked at 435,896,320 B settled
Working Set and 435,953,664 B operation peak. It missed the strict target in
370/460 samples, failed cold cleanup by 22,261,760 B, and all ten cycle returns
exceeded the post-primer envelope. The measured maximum is under the current
ceiling by reclassification only; it does not pass P9-17.

A current-source, counterbalanced five-cycle UIA observer diagnostic now
provides a stronger comparison. Both full/reduced orderings used identical
product, package, and fixture hashes. Each arm stayed below 450 MiB and the
512 MiB operation budget, but all four missed the target in 25/31 windows and
failed cold and repeated-return cleanup. Full-observer arms had about 13.4–15.3
MiB more fitted Private Bytes growth than reduced arms over five cycles; reduced
arms still grew about 52 MiB. Working Set contrast reversed with arm order, so
that comparison is inconclusive. The observer may contribute to Private Bytes
growth, but neither the comparison nor sampled process counters prove a leak or
allocation owner.

The cold baseline predates the first Roster visit and lacks the later cleared-
model checkpoint and two-second settle. Preserve the cold gate while making
future checkpoints comparable; do not invent a new allowance. Plateau-baseline
drift was within its noise envelope in the diagnostic, but every cycle return
exceeded the center-plus-envelope check and fitted-growth bound. Keep operation
peaks separate.

The exact-source build succeeded in the standard Release folder under the
active-console identity `FELT-DESKTOP\wf...`, Medium integrity, non-admin,
interactive Session 1. The default `CodexSandboxOffline` standard token could
not list the protected generated Resources subtree, but a read-only tool-level
workspace route under the logged-in standard identity could; no Windows
elevation or ACL change was used. Preserve the helper's token/session checks.

The request move removes one full copy; source review shows the save path still
holds the model, prepared UTF-16 snapshot, and converted legacy Qt roster during
save. A guarded model-edit fast path is implemented, but its packaged impact is
not measured. The latest source-bound client-GC comparison found that forced
PowerShell collection releases client-managed memory but leaves the app’s
cycle-return Working Set and Private Bytes growth unchanged (paired differences
under 0.7 MiB). Retained client UIA handles are therefore unlikely to explain
the app’s repeated growth. Qt 6.12’s table accessibility code caches queried
cell/header interfaces and expects to clear the cache on model reset or view
destruction; the full-observer Private Bytes difference suggests it may
contribute, but does not prove a leak or owner.

The fixture’s raw cell/header text is about 0.717 MiB per copy and three
simultaneous raw representations are about 2.15 MiB. The four-arm
`GetProcessHeap`/`HeapSummary` diagnostic recorded 40 app events per arm;
cycles 1–5 allocated bytes rose about 41.5 MiB with reduced UIA observation and
54.7–54.9 MiB with full observation. Reserved and committed values rose too.
This distinguishes heap allocation growth from Working Set alone, but does not
identify whether Qt, CRT, app objects, or another component owns the blocks.
The old release checkpoint ran before the widget's child destruction completed.
The new opt-in checkpoint after owner `delete` returns has a QPointer ordering
test and fail-closed runner checks. The full P9-17 Python suite passed 56/56;
focused Debug build and CTest passed 2/2 under the expected Medium, non-admin
SID. An independent Tester audited the saved build and CTest logs and verified
the widget/child QPointer assertions. A new exact-source Release build and
matched after-delete heap diagnostic are underway; no result or memory
acceptance is yet available. Keep the 256 MiB target, 450 MiB ceiling,
operation budgets, and both cleanup gates unchanged.

The user reports lower memory on Linux/macOS than Windows, but there is no
matched numeric cross-platform comparison yet. Platform private-memory fields
are not directly comparable (Windows PrivateUsage, macOS phys_footprint, Linux
PSS). Treat that report as a reason to prioritize Windows-specific Qt
accessibility/platform behavior, not as proof that Windows is the cause. Core
fonts are loaded once at startup; static resources fit a baseline/first-use
cost better than repeated per-cycle growth. Keep UIA physical-DPI
reconciliation, host correlation, complete rectangle containment, and
no-click-on-invalid guards.
### Phase 9 local Debug CTest recovery — 2026-11-21

The nine visual captures requested `Inter.ttc`, which the current resource
inventory excludes; use packaged `Inter-Regular.ttf` for the test's existing
Inter family and preserve the visual checks. The Sub Prep teardown callback
must not outlive its captured diagnostic vector; declare the vector before its
host so reverse destruction keeps it alive through suspension. After these
test-only corrections, focused captures passed 9/9 and the full local Debug
suite passed 620/620. Ordinary access to generated Resources remains denied,
so the incremental build and CTest needed elevated execution; no ACL change
was made.

### Phase 9 workspace open/close memory lifecycle — 2026-11-21

For P9-16, compare repeated cycles using the Phase 9 primary metric, Windows
Working Set, with same-state baseline windows and a one-sided cumulative
growth check. A substantial drop in Working Set is not a growth failure even
if early cycle windows rise temporarily; retain those values and apply the
strict cap to every settled checkpoint. Private Bytes remains a secondary
diagnostic and can show a positive trend independently; report it without
claiming a leak or zero growth. A File-dialog run and a Recent Files run both
showed Private Bytes increases, so dialog construction alone does not explain
that trend. A tiny/large fixture A/B showed growth on the empty profile too,
but did not identify its owner. Workspace/table equality and lifecycle counts
do not prove allocator or hidden-object release.

### Phase 9 Schedule locale/theme and refresh lifecycle — 2026-11-21

The packaged Schedule page reloads when activated; suspension clears retained
schedule state while the cached page instance remains. Measure a real refresh
by navigating away and back, not by treating suspension as destruction.
Language and theme changes through Preferences retranslate and restyle the
existing page but do not themselves reload the schedule model. Use an isolated
settings root with explicit English/Light defaults, then exercise the supported
English/Korean × Light/Dark states and verify each rendered grid against the
same fixture projection. The packaged lifecycle recorder exposes generic
widget/model counts, not the page's full Schedule metrics; verify visible data
and the exact workspace snapshots instead, without inferring entries from
generic root-row counts.

### Phase 9 Staff and AI batch lifecycle — 2026-11-21

The Next Staff page reused one `SharedStaffDirectoryPage` for Native English
and GS Team. Verify the entire 96-row table against the identified fixture on
activation and re-entry, including column counts, headers, and displayed
names; model lifecycle counts alone do not prove visible content. Qt's UIA
TreeItem bounds excluded the disclosure glyph, so a row-center click was
ineffective. A fresh PrintWindow capture plus the parent navigation Tree's
measured bounds supported a bounded click on the visible glyph, followed by
checks for the Expanded state and both child pages. Treat concatenated
widget-path strings as one exact AutomationId unless the runtime UIA tree
proves otherwise; the `pageTitle` leaf name and route-specific table names
provided the stable selectors.

The AI batch route reads its row maximum from the isolated preference profile.
Set that preference to 100 for a 100-candidate fixture while preserving the
default, then check the exact 25 selected and parsed comments through review,
apply, save, and reopen. Verify the persisted changed cells and preservation of
all remaining rows and cells. The deterministic local response proves the
review/apply workflow, not live provider connectivity. Reused Release binaries
establish product-source equivalence only, not a new exact-tree build.

### Phase 9 Speaking report lifecycle — 2026-11-20

The packaged Next Speaking Evaluation export used the default `All Students
(25)` scope even though the prepared evaluation retained 30 rows. Validate
each ZIP member for page count and expected text, and verify each report writer
releases before and after use plus deletion of the temporary staging directory.
The direct and batch report previews are custom widgets, separate from QtPdf;
record them as their own open/close lifecycle. Packaged UI does not expose the
internal report asset-session counters, so do not claim those counters were
measured.

The accepted route used PID-bound `PrintWindow` captures after an earlier
`CopyFromScreen` attempt was quarantined. The successful rerun does not prove
the earlier detection was a false positive or independently establish
Defender runtime state. As with P9-11 and P9-12, reused Release binaries prove
product-source equivalence only, not a fresh exact-tree build. Keep stable
working-set checkpoints separate from operation peak; the latter can exceed
the normal-use cap without changing the acceptance rule.

### Phase 9 packaged QtPdf lifecycle — 2026-11-20

The packaged Next viewer starts with catalog metadata but no PDF body. A normal
close replaces the active `QPdfDocument` with an empty wrapper and retains the
`QPdfView` with the page; suspension releases the stream and hides the cached
page while the same session can reopen the document. Record body/stream state
separately from wrapper and page counts. The Next offscreen visual harness and
Legacy `visual-pdf-viewer` are references, not packaged acceptance.

Keep the accepted evidence claim tied to the preserved executable and resource
fingerprints: this run is product-source-equivalent, not a fresh exact-tree
build. The normal Release route passed, but the separate Debug test rebuild
could not access the generated Resources subtree. Do not treat failed cached
binaries or the inaccessible build output as passing Debug CTest evidence.

### Phase 9 Class Transfer validation and lifecycle evidence — 2026-11-20

Large synthetic workspaces may contain profile values that are storage-valid
but fail current package validation. Normalize only the prepared fixture clone,
derive the values from current validators/catalogs, and assert that identities,
relationships, schedules, rosters, evaluations, and unrelated fields remain
unchanged. Compare imported values after documented validator normalization;
the preferred romanization is case-normalized on apply.

Review cancellation is a separate lifecycle route: begin with the package in
review and Apply enabled, explicitly cancel, then verify full workspace
equality and cleared package/review models. A shutdown timeout without a trace
does not establish a product defect; add the existing shutdown trace and keep
natural process exit as a hard gate. When only harness scripts change after a
verified Release package, preserve the distinction between product-source
equivalence and an exact-current-tree build.

### Phase 9 Calendar Import and shutdown lifecycle — 2026-11-19

For packaged streaming imports, a loopback server's sent-byte count does not
prove the app received bytes or made partial `QTemporaryFile` contents visible
to an external observer. Use service byte/terminal metrics plus exact persisted
rows and terminal staging cleanup; keep partial-file visibility as a separate
diagnostic. During application shutdown, restoring the application stylesheet
can repolish live widgets. Release the shell and its widget tree before
resetting ThemePresenter, while its resource dependencies remain alive. Keep
the strict normal-exit check; a successful import and memory sample do not
make a forced process termination acceptable.

### Phase 9 packaged Schedule Import evidence — 2026-11-19

P9-09 required separate packaged Next routes for conflict cancellation and
applicable import. A UIA Cancel plus classes==0 was not enough; all workspace
table contents had to match before/after. Successful apply was checked against
the exact class, teacher, day, and time associations, not just row totals. The
manifest must preserve Unicode from the raw UTF-8 trace. A Schedule screenshot
must show the measured app window and imported data; a wallpaper capture cannot
be inferred from a success message or API return. Keep the 20-candidate apply
claim distinct from the 96-candidate conflict-review fixture.
### Phase 9 Sub Prep lifecycle and diagnostic integrity — 2026-11-19

The packaged Next Sub Prep route passed its strict working-set gate across
three fresh 96-class Release processes. Repeated-cycle private bytes still
increase, so keep return allowances advisory and do not infer a leak or
plateau. Page suspension reuses the cached PageHost instance; its delayed
post-suspension sample is not page destruction. Treat output files, generated
PDF object release, and the catalog's loaded-PDF-body state as separate claims.

Keep diagnostic validators fail-closed. A fixture comparison must distinguish
the master input, transformed pre-launch snapshot, and app-persisted post-exit
copy; comparing the post-exit file with its pre-launch hash produced a false
failure. A later “valid” sidecar that bypassed source inventory checks was
rejected and replaced with a derived report that reports validator source drift
and leaves the formal gate unevaluated. Raw-trace consistency can support a
diagnostic discussion, but cannot repair a mismatched measurement-time
validator fingerprint.

### Phase 9 Calendar navigation and visual capture findings — 2026-11-18

The first valid P9-07 navigation route exceeded the normal-use limit, with the
largest step during Calendar activation. A controlled view-factory A/B found
lower working-set and private-byte use for a product-equivalent QWidget grid
than the QML grid, so production moved to QWidget while preserving the route's
calendar behavior. The final ten-cycle packaged Release gate passed below
262,144,000 bytes with zero loaded PDF bodies. Thirty-cycle diagnostic returns
still showed a smaller positive memory trend, with page-owned Calendar view,
root, session, and cache counts returning to zero; the allocator cause and
long-term plateau remain unproven.

Visual capture fixtures must use the app's real font registration path. A
family-name, label-text, tooltip, or width check alone does not establish that
the full title was painted. The accepted capture test uses packaged Inter and
Pretendard, independent full-width localized title references, pixel suffix
checks, and negative controls that remove the expected suffix. The final
English/Korean capture pairs show complete titles and event content.

### Phase 9 packaged memory gate passed with static Inter faces — 2026-11-18

P9-06V replaced the bundled Inter TTC with the six parity-verified v4.1
static faces and added their OFL license to the generated Windows package.
The unchanged, source-bound Release gate passed for empty and 96-class
workspaces with 301 samples each. All six startup-ready/external-startup/
five-minute working-set checkpoints were below 262,144,000 bytes; maximum idle
working set was 207,187,968 bytes. The full Phase 9 exit gate remains open for
normal navigation, Sub Prep lifecycle/cleanup, and final full Debug CTest.

### Phase 9 exact-version Inter face verification — 2026-11-18

The six official Inter v4.1 static faces match the bundled TTC's 4.001
version and were independently checked for the required family/styles,
Unicode coverage, glyph outlines, and horizontal metrics. In fresh optimized
Windows x64 processes using Qt 6.12 DirectWrite, their cumulative registration
delta was about 6.3 MB WS / 6.2 MB private, compared with about 489.9 MB WS /
493.8 MB private for the same faces registered from the TTC. Keep this as
diagnostic evidence until the production package and unchanged 301-sample
P9-06 gate verify the result in the full application.

### Phase 9 Release memory measurement lessons — 2026-11-18

Do not treat a CMake Release configuration name as proof of optimized MSVC
code: verify generated project settings and actual compiler commands before
accepting a memory baseline. A process sample taken when an asynchronous log
line is received may include work from later startup stages; use synchronous
in-process checkpoints for causal boundaries. On the verified Qt 6.12 Windows
Release candidate, QFontDatabase::addApplicationFont(file) for the bundled
Inter TTC added about 490 MB WS / 494 MB private in fresh processes in either
font order; file-backed registration did not reduce the full-app measurements.
This localizes the spike to the registration operation but does not identify
Qt's internal allocator or explain its cause. Six original Inter v4.0 static
faces and the original TTC under Qt GDI both measured far below the DirectWrite
TTC, but the static font version differs and GDI changes rendering broadly.
Test the exact v4.1 static files before adopting either candidate. Keep the
strict 250 MiB gate until a source-bound packaged app run passes it.

### Phase 9 QtPdf error-state lifecycle — 2026-11-18

When malformed PDF bytes make the installed QtPdf 6.14 parser reach
`Q_UNREACHABLE` inside `QPdfDocument::load()` before the session's `open()`
returns, a queued session error handler cannot validate cleanup. Keep that
parser boundary visible and test the reachable error-state contract separately:
use a deterministic `FileNotFound` load while the session's real resource
stream is held, then assert deferred notification, document destruction before
stream release, replacement, and final Null state. The malformed-input case is
not thereby fixed or covered. The fresh local Windows x64 Debug suite passed
620/620 after this repair; the previous hosted run did not identify its failing
subtest, so its cause remains unconfirmed.

### Phase 9 handoff lesson — 2026-11-17

A Windows process exit such as `0xc0000409` without a stack, assertion, or
identified test case is not enough to claim a root cause. Keep the cause
unconfirmed, isolate stress coverage from native platform sampling where the
contract allows it, and rerun the full hosted Windows test before accepting the
repair. A local macOS pass validates the portable test behavior but cannot
validate Windows-only native runtime behavior.

### Phase 8/8a exit-gate closeout — 2026-11-17

The source-boundary review found the font-registration, Calendar archive-read,
and PDF-generation ports already implemented; those open tracker entries were
stale. Roster preview render failure was the remaining untested adapter path,
so a fake session now returns no rendered page after a successful PDF load.
The focused Windows Ninja build completed 580 steps, CTest passed 1/1, and the
direct case confirmed the visible error, no modal preview, and temporary-file
cleanup. Linux's full hosted run passed the same test target.

Hosted current-candidate workflow `44001123251` passed Windows 618/618 and
Linux 621/621, required output captures, and 17-page C53 pixel parity on both
hosts. The Windows ARM64 Debug cross-build and three-host resource-layout
workflow `44001123277` passed. Existing macOS, Windows, and Linux Release
package evidence remains valid because `744e7ef1` changes only a test file.
Phase 8 and 8a are Complete. The local Windows startup timeout remains
unexplained and is a Phase 11 handoff if it recurs; no fix is claimed. No
warnings were suppressed, and retained visual/font warning ownership remains
with Phase 10.

### Phase 8 baseline warning accounting — 2026-11-17

Keep QtTest-tagged `QWARN` events distinct from raw stderr warning bodies and
from warnings emitted by repeated focused diagnostics. In this Windows run,
JUnit truncation required focused rechecks to reconstruct five tagged Analytics
warnings; 11 raw stderr lines from the SubPrep visual-capture target were a
separate target-level set. Count repeated QProcess timeout diagnostics outside
the full-suite warning total.

### Phase 8 hosted Windows confirmation — 2026-11-17

The local current-tree Windows startup subprocess timeout did not recur in the
clean Windows 2022 hosted baseline at the same source/package inputs. Record
both outcomes, and do not describe the discrepancy as a fixed product defect
without a root cause. The hosted full suite and package verifier provide the
candidate acceptance evidence; keep the local failure as an environment
diagnostic.

### Windows x64 Release package result — 2026-11-12

The local VS 18 attempt could only produce an intermediate installer with a
v145 redistributable and did not have the pinned innoextract verifier; that
installer was not valid release evidence. The official Windows Release
workflow at commit `1d4cb7d1` supplied the signed VS 2022 v143 runtime and
passed staged-package checks, installer extraction, silent install, and the
installed app's `startup-ready` gate. Reusable lesson: use the complete
installer verifier and the required toolset runtime; a successful build or
staged package check alone does not validate the final installer.

### Linux Phase 8a closeout evidence — 2026-11-12

The current Linux candidate is clean and source-stable: 619/619 CTest targets,
Schedule, four Roster layouts, Speaking with Korean `홍길동`, and 17-page C53
all pass. The direct Linux Phase 8a targets pass without source changes. The
real PDF/print and updater adapters were exercised with safe offscreen probes;
their status and URL-routing behavior passed. The full-suite JUnit records 167
QWARN occurrences; a separate focused Speaking run records 19 offscreen
`propagateSizeHints()` warnings, all in passing dialog cases. Keep them visible.
Dedicated Linux-only QtTest coverage now passes for both adapters (3/3 print,
4/4 update), with the print warning retained and no suppression.
macOS is explicitly deferred by the user and remains the only platform gate
not exercised in this deployment.

For cross-platform package verification, different HEADs form a valid matrix
when source and packaged inputs are unchanged and the package workflow/verifier
contract is unchanged. Documentation-only commits do not invalidate the matrix.

## Decisions and Lessons

### Keep cross-platform baseline evidence source-stable — 2026-11-09

Do not treat a successful upload or unchanged commit SHA as proof that a hosted
baseline captured a stable checkout. Run `42580405908` reports dirty starts
and ends and changing fingerprints on macOS, Windows, and Linux. The recorder
hashes nonignored untracked content as well as tracked files; Qt installed
under the checkout explains the Linux/macOS dirty state, while Windows still
needs a path-level explanation. Retain file-level status and source-only
fingerprints at both boundaries. Keep the C53 output capture independently
gated on a successful build, not on unrelated full-suite CTest success, and
preserve separate results for build, CTest, provenance, and capture.

Treat `LastTest.log` as the warning-count source; JUnit repeats or subsets its
warnings. Keep exact warning bodies and test contexts, and accept a warning
as expected only when its test assertion confirms that disposition.

### Keep Windows startup smoke output off shared log files — 2026-11-05

The installed-app smoke check read stdout and stderr files while the Windows
process still held them open. The x64 log showed a `ReadAllText` sharing
violation, while the parent workflow accepted a completed PowerShell job and
reported success without proving the ten startup stages. Read the live pipes
asynchronously instead, retain the full stage/outcome/diagnostic assertions,
and require an explicit verifier success marker in the parent workflow. The
fix passed Windows x64 and ARM64 Release verification in run `42111769908` at
`53aaeed2a4b1f1123a12a4f365696968c2b5cc80`; x64 recorded all ten stages in
order. A local verifier invocation also requires a current installer and its
`dist/checksums-windows-x64.txt` sidecar; the user-provided invocation stopped
before extraction because that sidecar was absent.

### Configurable roster capacity and display window — 2026-11-03

Use one saved roster maximum from 1 to 100 across Legacy and Next roster and
Speaking Evaluation views, defaulting to 25. Keep display policy separate from
capacity: show all rows by default, or maintain 5-row increments through 25
blank rows after populated data. Preserve stored tail rows when a smaller
maximum or display window hides them. Confirm a selection above 40 only when
the previously saved maximum is 25 or lower.

Keep the paper templates at their existing physical capacities (25 rows for
By Day/Daily and 23 for Per Class with Extra Info); warn with included and
omitted counts before output. The AI batch prompt remains capped at 25 students
per request while selection can cover the configured roster maximum. When the
capacity change invalidates tests that encoded the former fixed 25-row storage
limit, update the assertions to the 100-row storage contract rather than
truncating preserved transfer data. The unrelated Next Bootstrap Qt header
assertion was reproduced on unchanged `HEAD` and should remain separately
tracked as baseline/environmental test debt.

### Preserve selected Phase 7.5 Windows evidence in Git — 2026-11-02

To let later checkouts continue the Windows follow-ups without access to the
capture machine's temporary directories, the selected W7.5.1 output files,
W7.5.2 Debug-run records, and W7.5.3 raw ETL and capture inputs are versioned
under `evidence/windows/`. Each bundle has a README and SHA-256 manifest.
Retain the recorded outcomes with the files: W7.5.1 has a pages 11–12 parity
mismatch, W7.5.2 timed out before CTest, and W7.5.3 has xperf parser warnings.
Build trees, browser profiles, binaries, and derived symbol-analysis outputs
remain outside the shared evidence bundle.

### Source-matched Windows heap capture and symbol review — 2026-11-02

The elevated Windows run at source commit `fe25e2ff` completed the F564/WPR
route with all three ordered lifecycle snapshots and clean WPR postflight. The
same fresh bundle resolved F579's application-symbol criterion and F598's
exact `after-view-destroyed` owner-metric requirement. Keep the two candidate
dispositions separate. xperf reported two invalid events and a processed-
reference mismatch; report these as parser/completeness limits, not event or
stack counts. No heap threshold was added, and heap allocation totals remain
separate from the Phase 9 working-set measurement. The F598 rejection checks
were reviewed, but no focused negative-injection test was added.

### Verify elevated process state before WPR capture — 2026-11-02

A user's choice to relaunch Codex elevated does not itself change the token of
the active tool process. Check the actual process integrity and enabled
Administrator group immediately before Windows Performance Recorder work; if
the process remains medium-integrity, stop before build or capture. For F579
and F598, one fresh bundle may be analyzed for both only when it independently
meets each item's route, matched-symbol, and owner-metric requirements; assess
the two deferred items separately. Heap allocation totals are not working-set
measurements, and the records define no new heap pass threshold.

### Phase 7.5 Windows follow-ups — 2026-11-02

Classify a Windows Debug build timeout at the stage boundary: a 120-minute
all-target build that never reaches CTest is incomplete evidence, not a test
pass, and cannot confirm or refute historical test names. Keep host/toolchain
facts explicit; in the W7.5.2 run CMake selected SDK 10.0.28000.0 while the
environment separately added SDK 10.0.26100.0 to PATH. Matched F579/F598 heap
captures require an enabled Administrator token; sandbox escalation did not
provide one. Future capture work needs a source-matched optimized executable
and PDB, and the F598 route owner metrics, before claiming results.

### Schedule Import Gateway follow-up — 2026-11-01

After Phase 7's formal exit, finish the previously uncommitted Next
Schedule Import Gateway wiring at pushed commit `033f8dd2`. Route normal
Schedule Page and Initial Setup reads/applies through the active
`WorkspaceStoreGateway`; keep the Gateway store private and retain path/session
and pending-setup guards. Initial Setup already opens its pending profile via
the same runtime Gateway before enabling import. The affected `ClassMngrNext`
target built successfully. No tests were run for this follow-up. Leave the
Legacy Schedule Import path unchanged.

### Phase 7 feature migration exit — 2026-11-01

Accepted the Phase 7 semantic gate at exact pushed SHA
`a60c727d45d48fb4438dbb880dcdbd4a6f986b1a` after the preservation-matrix and
call-path audits found no unresolved v2 feature or prohibited dependency. The
macOS suite ran all 615 registrations with 608 passes and seven known
Legacy/baseline or fixture failures; zero tests were skipped or disabled, so
record the suite as incomplete rather than green. Windows Release x64/ARM64,
Phase 4 resource checks, and C53 passed at that SHA. The x64 Debug baseline
timed out during compilation at the workflow's 120-minute limit and produced no
test result; Phase 7's formal gate does not require that supporting baseline.
Keep Phase 9's packaged memory threshold separate.

The final review found two narrow v2 gaps: Testing Classes' real roster
keyboard trigger had not been exercised through Korean cell input, and Sub
Prep silently ignored typed preference-read failure while still allowing
writes. Add direct interaction coverage for the first. For the second, retain
displayed settings, show a localized inline error, block writes until a
successful reload, and verify recovery. Reuse the existing typed reads on the
active WorkspaceStore Gateway; no extra API or store accessor was needed.

The Initial Setup capture failure came from persisted dialog geometry. A fresh
temporary `CLASSMNGR_SETTINGS_ROOT` per test executable made the existing
460×680 assertion and captured images deterministic without changing product
geometry.

### Phase 7 Gateway partial staging and clean-build check — 2026-11-01

When a C56 adapter include shared a Gateway diff hunk with protected Schedule
Import additions, declining the mixed hunk omitted the C56 include as well.
Focused tests passed only because the local dirty tree still contained it. For
mixed-scope Gateway edits, inspect the cached file diff and validate a clean
source commit before treating an incremental local build as acceptance.

Standalone visual-capture targets that compile `WorkspaceStoreGateway` must
include its path-scoped schedule-action source when the Gateway references
`readSchedulePageFromStore()`. Keep that ownership narrow; the fix belongs in
the test target source list rather than the production runtime dependency set.

Retained visual evidence should identify both the source commit and whether
the capture harness came from uncommitted worktree changes. A verified image
manifest does not by itself make the capture reproducible from the named
commit.

Repeated static-archive arguments in a link command are not by themselves
evidence that object files were compiled or linked twice. Inspect the final
target closure and direct object inputs; a mixed Legacy/Next visual harness may
legitimately inherit an archive through the Runtime dependency graph.

### Phase 7 Co-Teachers navigation — 2026-11-01

Read assigned co-teacher IDs through a typed port on the active WorkspaceStore
Gateway, and project only assigned regular-class teachers into the sidebar.
Preserve the existing ordering and profile activation path. Refresh only after
a successful assignment save or workspace lifecycle transition; clear both
groups if the assignment read fails. Keep the localized Next fallback label
and describe partial appearance captures as examples rather than full parity
evidence.

### Phase 7 Sub Prep PDF text mapping — 2026-11-01

Qt 6.12's PDF writer can emit shaped glyph codes whose `ToUnicode` reverse map
does not preserve the text sent to the painter. PDF-to-PDF text equality can
hide shared corruption. For the Next roster route, capture the actual Qt text
items, derive mappings from source order and emitted codes, and rewrite only
`ToUnicode`; fail closed on unsupported structures, clusters, or conflicting
aliases. Prove both exact source-derived text and same-renderer zero-pixel
parity. Keep this repair out of the Legacy writer path.

### Phase 7 document viewer lifecycle and QML scan scope — 2026-10-29

Keep the selected PDF body in one file-backed viewer session; the catalog and
startup retain metadata only. Close the QtPdf document/view before releasing
the borrowed stream and application session. If the document does not reach
Null, destroy the QtPdf consumers while the stream remains alive, then release
and recreate empty wrappers for a later open. Qt 6.12's QML import scan uses
the target's CMake source directory as its root and follows symlinks. A
root-level Next executable therefore walked the in-repository macOS stage's
`Applications` symlink into system applications. Create the QML-bearing target
in a narrow CMake subdirectory, keep its QRC inputs explicit, and preserve the
import scan; do not delete the stage or disable plugin discovery to hide the
scope problem.

### Phase 7A visual and memory evidence — 2026-10-28

Capture Initial Setup with a fresh temporary Legacy profile and a Next page
whose actions return empty or synthetic values and cannot write. Do not use the
legacy visible-window capture against a real profile: its Wi-Fi and Zoom
password fields can render plaintext. For the Windows memory gate, the existing
Phase 0 Release runner measures Legacy `ClassMngr` only; Phase 7 needs a staged
Windows x64 Release `ClassMngrNext` process and its own runner/checkpoints.
Record the measurements without applying the final `<250 MiB` Phase 9 target
as a Phase 7 threshold.

Initial Setup personal-details captures use a disposable fixture and synthetic
signature across English/Korean and Light/Dark. The Legacy page has no Korean
catalog, so English labels in its Korean-locale capture are expected. Keep a
white preview canvas behind the existing transparent signature in Next dark
mode while preserving the stored PNG bytes; verify both rendered contrast and
save/reopen data. Offscreen widget renders support visual review but do not
establish native desktop-window behavior.

### Phase 7 Calendar import staging and ownership — 2026-10-28

Candidate #34 keeps the existing remote URL and environment override while
staging bounded network chunks to a temporary file for row-streaming parsing.
Release the staged file and parser event projection before the typed,
path-scoped apply. Tests prove multi-chunk transfer, no cell materialization,
and release timing, but the four-event fixture does not establish a
high-event-count memory ceiling. Keep the Next boundary on the narrow shared
parser target; do not pull broad Legacy UI/Core targets into it.

### Phase 7 roster editor model and lifecycle — 2026-10-28

Candidate #35 uses one active-cell delegate model for both My Classes and
Testing Classes; testing mode hides evaluation columns. Keep roster reads and
writes as path-scoped typed WorkspaceStore actions, check custom-column tail
data before removal, and clear the model when the page suspends after dirty
state is resolved. Sparse rows retain absolute indexes; do not compact them
when editing a visible window.

### Phase 7 roster import and transfer boundary — 2026-10-28

Candidate #36 treats the roster's saved-speaking-score import and one-student
roster transfer as separate uses of the shared roster editor. Use the existing
typed score projection/matching and transfer policies, with new Next
WorkspaceStore actions scoped to the editor's explicit profile path. Transfer
must save both roster windows in one transaction. Keep workbook roster import,
Speaking Evaluation name import, templates/printing, evaluation-page migration,
and analytics in their separate features.

### Phase 7 roster output boundary and data lifetime — 2026-10-28

Candidate #37 shares one Qt renderer between Next and the Legacy/SubPrep
facade, while Next owns a path-scoped WorkspaceStore read route. Keep Qt
render types in `Next::Output`; keep `Next::Application` Qt-free. By Day and
Daily traverse sparse rows until 25 nonblank name pairs; Per Class uses
positions 0–22 and only selected extra cells. Render one page at a time and
release its projection before loading the next. Wi-Fi/Zoom fields stay only in
the template payloads that print them; visual fixtures use synthetic values.
The 120-class Daily measurement is a macOS diagnostic, not a Phase 7 threshold.

On Apple test builds, `ClassMngrTestRuntime` already owns Legacy feature
resource objects. Linking `ClassMngrNextCalendarUi` as a normal CMake target
propagated duplicate resource interface sources; the test runtime now links its
archive file with an explicit build dependency. Production links remain
unchanged.

### Phase 7 Calendar page and QML boundary — 2026-10-28

Candidate #33 extends the narrow `ClassMngrNextCalendarUi` source owner with a
lazy Next Calendar page, Store-backed typed actions, and a QML grid adapter.
Keep workbook import in candidate #34, event-type filters on Upcoming Events
only, and the month grid limited to its active ranges. The tracked capture
package records layout and dark-theme differences without claiming pixel
parity; whole-process observations do not establish a page memory budget.

### Phase 7 Schedule output target boundary — 2026-10-28

Candidate #32 must retain the existing PDF preview and printer controls while
keeping `ClassMngrNext` independent of broad `ClassMngrFeatures`,
`ClassMngrUiShared`, and `ClassMngrCore` targets. Reuse the existing Qt print
behavior through narrow source-owner targets; share one value-only Schedule
document and pass resolved fonts at the Legacy and Next boundaries. Keep this
limited to the Schedule output dependency closure. Phase 8 still owns the
generic platform adapter interfaces, broader output handling, and PDF viewer
session lifecycle.

- When splitting a wizard across feature slices, keep the first step's valid
  state as an explicit typed draft and delay persistence until the next
  step's required inputs are present. Reuse one neutral catalog source across
  old and new paths, and compare fallback behavior against committed legacy
  code instead of inferring it from canonical choices.
- Preserve existing persistence failure boundaries when the UI saves a new
  object in stages: class creation can leave a blank row for retry, while the
  later details-and-schedule write must roll back its related tables together.
  Keep the created ID after the second step fails so retry does not duplicate
  the object.
- For schedule imports that replace a snapshot, show how many saved schedules
  will be cleared and report the applied count. Keep source-dialog cancellation
  distinct from review cancellation, and retain typed transaction validation
  and retry behavior in setup flows.
- Keep normal profile creation separate from Initial Setup: use one neutral
  path policy, preserve the current workspace until the new target is ready,
  and update recent history only after creation succeeds. If recovery cleanup
  fails after success, retain and report the recovery path without undoing the
  new active profile.
- Open an existing profile through the coordinator's candidate-open path so a
  failed selection cannot close the active workspace. Guard the interactive
  action while setup or recovery is pending, and update recent history only
  after the new profile opens. Resolve in-memory page drafts separately from
  WorkspaceState/database dirtiness; the coordinator owns commit and rollback.
  Block File > Close while setup is pending, because the recovery lifecycle
  still depends on the open store; application shutdown may close it while
  preserving the journal for restart. Future active-profile editors must use
  the Page dirty hook before they expose edits.
- For Save As from an open SQLite profile, use an online-backup snapshot and
  atomic destination write; reopen the destination before switching the active
  store or recording history. Preserve the session ID across that path change
  and keep its validation tied to the active store. Put shared file/backup
  operations in the WorkspaceStore target rather than linking Next to legacy
  Data. Keep borrowed dialog preferences alive through the dialog flow.
- Keep profile Export separate from Save As: copy a committed SQLite snapshot
  through the shared file helper without reopening it, changing the active
  session/path, resolving ordinary dirty state, or recording history. Exclude
  unsaved Page drafts from the snapshot and block export while setup/recovery
  state is pending. Give profile export its own file-dialog preference purpose.
- Refresh the Next Recent Files menu from persisted history when it opens so all
  existing creation/open/setup writers stay reflected. Restore selected paths
  through the shared open flow, remember the selected profile's directory after
  a successful open, prune only confirmed missing entries, and clear
  recent/last-file keys without touching profile files or the last-directory
  preference. Check setup/recovery before prompting about ordinary dirty state.
- Keep live replacement rollback separate from recovery after process
  interruption. Scan only the active or remembered profile directory for exact
  hidden normal-create siblings; recover one by copying to a new unused profile
  and opening the copy while retaining the source. Leave Initial Setup journal
  recovery and UI separate, with no second journal or startup prompt.
- Treat `.db` as a schema-v6 input, not a conversion signal: open it in place and
  preserve its active path/history; native create, Save As, and Export outputs
  use `.tps`. Reject unsupported schemas without switching the active profile
  or adding copy artifacts. Do not imply older-schema migration.
- Keep the Next setup workbook flow on one typed path: asynchronous parser
  validation and review mapping feed `TeacherImportUseCaseRequest`, and the
  pending `WorkspaceStore` owns the import transaction. Verify selection,
  transaction rollback/retry, retained setup recovery state, and cancellation
  through the real fixture. Base fixture expectations on its checked-in parsed
  contents rather than an assumed larger sample.
- During persistence discovery, distinguish an active v2 caller from a legacy
  compatibility facade or incidental session guard. A `DataService` fallback
  in source is not a new slice when normal composition binds `WorkspaceStore`
  and no production caller reaches that fallback.
- When independent scans find no eligible next slice, record that result
  without inventing a batch or closing the phase. Reopen discovery when
  production callers or service composition change.

- The persisted current-campus preference is an opaque legacy string: existing
  readers accept campus IDs, display labels, and arbitrary stored text. Type
  the exact value without normalization or display-name assumptions, and type
  every writer boundary while keeping each reader's fallback and correction
  behavior unchanged.
- When a UI page reads several preferences, disabling the shared repository
  can trigger unrelated warnings too. Assert the warning for the behavior under
  test by its title/content rather than assuming it is the only prompt.
- Keep a canonical UTC timestamp string at the portable serialization boundary
  distinct from raw imported timestamp text, Qt date-time values, and epoch
  milliseconds; typing the output must preserve import normalization and empty
  legacy sentinels.
- Keep Schedule Import review room membership values separate from display
  labels and simplified, case-folded match keys. The adapter owns trimming;
  Application membership remains exact and case-sensitive.
- The repository is intentionally layered: domain models and validation are
  separate from SQLite repositories, feature services, and shared Qt UI. Keep
  new work at the narrowest appropriate layer.
- Give row-position values distinct Application types when they identify
  different collections or validation roles. Preserve signed no-row defaults
  where callers rely on them, retain original ordering/validation precedence,
  and unwrap only at existing UI or legacy boundaries.
- Verify UI save behavior through the actual button route as well as direct save
  APIs: a Manual button can be enabled and emit an interactive request while a
  separate confirmation argument still defaults off. Likewise, test each
  navigation route that reloads a selection; list-click rollback does not cover
  programmatic opens automatically.
- When a preferences panel combines independent sources, track load errors per
  option group, block writes only for the group whose stored state is unknown,
  and keep successfully loaded groups saveable. Verify the disabled group's
  controls cannot trigger writes to its settings or unrelated rows.
- Validate SQLite `lastInsertId()` as qint64 for conversion, positivity, and the
  consumer's representable range before writing dependent rows. Keep those
  writes in the transaction so an invalid generated identity rolls back rather
  than attaching details or assignments to a narrowed, unrelated record.
- Read persisted IDs into a wide enough type and check the consumer's range
  before constructing narrow typed choices. Fail the whole collection when a
  row is unrepresentable so a partial result cannot expose a colliding alias.
- ClassMngrNext starts as a separate QCoreApplication console bootstrap. Keep
  it outside ClassMngrRuntime and avoid adding a second UI or legacy resource
  and deployment links; UI work belongs in the later shared-UI phase.
- Define next-generation build boundaries before assigning migrated sources.
  Keep their target names separate from legacy object targets, encode allowed
  dependency edges in CMake, and leave source-free interface targets out of the
  bootstrap's link graph until a later slice needs them.
- Measure Qt header dependencies per production object target before narrowing
  shared module links. Keep the legacy runtime's full required module union
  explicit for its executable, tests, and QML/resource graph.
- For explicit ownership, keep per-target source lists as the authority and use
  recursive globs only to detect handwritten files missing from those lists.
  Record QML and included `.inc` fragments too, while keeping generated outputs
  and configure templates outside the handwritten inventory. Compile reused
  test doubles once in object libraries; split variants when test targets need
  different compile-time behavior. Keep platform-specific test inventory
  aligned with platform-conditional target declarations: exclude inactive test
  sources on other platforms while retaining explicit ownership on the target
  platform.
- Keep formatter and static-analysis enforcement scoped to the new code until
  legacy code has been migrated. Generate module/resource reports only after
  targets and resource-pack declarations are finalized. Treat the update-only
  `roster-designs` pack as an optional runtime resource with no baseline RCC.
- ApplicationServices is the preferred application boundary. DataService
  remains as a compatibility facade while callers migrate; UI/controllers
  should not add direct repository usage.
- Keep UI test doubles aligned with the detailed read operation used by an
  adapter. When a feature path switches from a legacy repository read to its
  detailed result, update the fixture to supply, count, and fail that detailed
  call, and delegate the legacy stub through it when both paths remain tested.
- Keep source schedule day and time text as exact UTF-16 values through the
  Application read boundary, including malformed values and original row
  order. Defer trimming and time parsing to the Schedule Builder consumer so
  its established fallback and skip behavior remains the interpretation point.
- The Sub Prep page test target uses settings-repository stubs for UI failure
  feedback; the focused preference-port CTest owns SQLite-trigger write-error
  coverage. Inject failures through the UI target's active stub/session rather
  than a separate profile database handle.
- Navigation parity needs a dirty-page case with an open workspace as well as
  closed-session and clean-landing cases. Verify Cancel preserves the complete
  form and page state, and verify Discard against persisted data so UI reset is
  not mistaken for discarding the edit.
- For a typed Campus Dashboard writer, reuse the owning Qt-free campus snapshot
  across read and save contracts, preserve the repository codec's canonical
  `image_main` rule, and stop selection/create transitions when a save fails so
  dirty edits remain reachable.
- Feature-scoped assets are produced as standalone RCC resource packs. Do not
  assume every asset belongs in the main executable bundle; follow
  cmake/resources.cmake when changing packaging.
- Treat Packaged Release as each platform's actual distribution output from its
  Release install/deploy workflow; do not create a parallel package path.
  Cross-build ARM64 on the Windows x64 runner without executing its binaries.
- Validate the exact compiler/generator used by the shipping workflow. A local
  VS2026/MSVC build with Qt's VS2022 kit is supplemental evidence and does not
  replace a hosted VS2022 result.
- Build evidence must be checked against CMake: the project, BUILDING.md,
  active CI workflows, and release helper now agree on Qt 6.12.0. Keep future
  examples aligned with that minimum.
- The Phase 0 memory contract separates the final <250 MiB end-of-rewrite
  normal target from the temporary <512 MiB diagnostic ceiling. Legacy heavy
  routes retain both comparisons as trend evidence; do not treat an over-target
  legacy route as a Phase 0 failure.
- A semantic-only historical PDF can establish a page-assignment mismatch but
  cannot attribute it to a platform or source change. Keep strict parity checks
  intact and obtain matched source/layout evidence before changing pagination.
- Keep signature-image save-request bytes distinct from prepared read-result
  bytes: preparation and Base64 encoding stay in Platform, while the typed
  save-request value preserves the caller's exact opaque byte sequence.
- Keep Calendar event-type text at raw input and edit boundaries where padded
  labels and the raw byte limit are observable. Split Sub Prep's raw read DTO
  from its normalized query result before using the shared event-type enum.
- Keep repeat-series edit dates raw at the UI input boundary for structured
  `InvalidInput` reporting, then convert them to valid `GregorianDate` values
  before crossing the Application port; persisted occurrence dates remain raw
  so corrupt stored data continues to report `Technical`.
- When native desktop automation is unavailable, a small in-process Qt
  controller can drive real modal dialogs and capture the packaged offscreen
  state. The Sub Prep route now retains both valid-generation and disabled-OK
  validation references, and the Speaking Evaluation route retains the
  PowerPoint renderer-selection reference without claiming external Office
  automation ran.
- Generated output folders may receive sandbox-only ACLs. Before staging
  retained artifacts, verify the exact path and grant the normal Git identity
  read access only to that generated evidence folder; do not discard the
  generated PDFs.
- For packaged feature visuals, an opt-in environment variable on an existing
  Heavy-route lifecycle keeps the production path unchanged while allowing
  in-process screenshots after real selection and re-entry operations. The
  Classes visual slice uses
  CLASSMNGR_STARTUP_CLASSES_VISUAL_OUTPUT_DIR and retains four language/theme
  variants; it records capture success in the same startup profile as the
  lifecycle assertions.
- For a fast asynchronous UI boundary, capture the loading state immediately
  after the real action and retain the event-loop poll as a fallback. The
  Schedule Import slice uses the existing large-workbook route to retain
  Loading workbook..., indeterminate progress, disabled source/load controls,
  and a validated screenshot for both cancel and apply outcomes without
  changing the production path.
- When a loading control is below the visible fold, an evidence-only probe may
  move the existing scroll bar before grabbing the real dialog and restore its
  value afterward. Calendar Import uses this to show Importing events... and
  the disabled Import Events button without changing the production UI path or
  the later Preferences reference state.
- A Schedule Import conflict warning is only created when the projected
  preview actually contains overlapping meetings; a large fixture that merely
  contains invalid patterns does not exercise that modal. For an evidence-only
  boundary, make the cancel fixture overlap deterministic day/time slots, poll
  the existing event loop for the asynchronously queued QMessageBox, capture
  it, and keep the apply fixture conflict-free so the transaction path remains
  independently measurable.
- The Calendar Import parser-failure slice is not accepted until it has fresh
  Release evidence. On this host, the preset MSBuild tree hit a FileTracker
  UnauthorizedAccessException, an ambient Ninja tree could not resolve MSVC
  standard headers, and a correctly initialized Visual Studio shell still did
  not finish CMake generation even with BUILD_TESTING=ON. Treat compiler
  probes/optional-component notices or missing executables as an environment
  blocker, not as evidence that the source compiles; preserve the committed
  implementation for the next clean build attempt.
- The Calendar Import parser-failure boundary uses a deterministic 69-byte
  malformed local HTTP response. Its focused Release route must retain the
  complete workflow/metrics/manifest/trace, prove the real parser error,
  re-enable Import Events, preserve the event count, and omit success
  checkpoints. The unchanged success route and the opt-in-cleared full suite
  are separate required checks.
- When the Calendar Import error status is below the Preferences viewport fold,
  the evidence-only probe must move the Calendar-tab scroll bar to its maximum
  before grabbing calendar-import-error.png, process the view update, and
  restore the prior value. A non-empty screenshot alone is insufficient;
  manually verify that the real error text and re-enabled Import Events control
  are visible.
- Multi-config CMake generators previously exposed the default
  Debug;Release;MinSizeRel;RelWithDebInfo set. The source-level configuration
  guard now limits them to Debug;Release, while single-config presets retain
  their explicit build type.
- Release presets explicitly set BUILD_TESTING=OFF, and test targets without
  a QML module opt out of Qt import scanning. This removed the unnecessary
  qmlimportscan target fan-out seen in the Debug tree without changing test
  source or link ownership.
- The tracked cmake tree remains split by source, resources, deployment,
  platform, and test concerns because those boundaries are active. Only the
  empty root-generated CMakeFiles residue was removed; root CMake output is
  ignored, and build/dist artifacts are preserved.
- The Phase 0 platform contract is Windows x64 plus macOS universal. By user
  decision, Windows ARM64 and Linux are unofficial ports deferred to later;
  do not list them as Phase 0 blockers. The exit gate requires all 24 routes
  for both supported targets; neither a single-platform run nor the retained
  macOS packaging baseline alone satisfies it.
- The scripts/phase0 runner uses existing opt-in packaged Qt routes and a
  fresh caller-selected evidence run directory; its plan mode is non-mutating.
  The validator checks artifacts, JSON/manifests, lifecycle checkpoints and
  memory trends, and can consolidate a macOS run. Use --require-exit-gate
  when automation must fail until all supported-platform evidence passes.
  Legacy 250 MiB measurements remain trend-only; 512 MiB is a diagnostic
  ceiling, not a Phase 0 pass criterion.
- For settings repositories that return the same invalid QVariant for an
  absent key and stored SQL NULL, prove read non-materialization by querying
  row existence/count directly; QVariant validity alone cannot distinguish
  the two states.
- When a Platform adapter replaces a legacy feature-service call with direct
  repository access, preserve the service's normalization, validation, and
  changed-cell persistence semantics at the boundary; the service may own more
  than storage routing.

## macOS universal route-matrix lesson - 2026-09-17

- The first packaged Release matrix's only two failed routes were the Calendar
  Import success/error cases. Both failed at the test harness's
  QTcpServer::listen(QHostAddress::LocalHost) fixture before launching the
  packaged app, with Unknown error. Focused and final full reruns passed with
  unchanged source and binary hashes. This points to a transient host/loopback-
  bind limitation rather than a demonstrated product defect; the available
  logs do not establish a specific sandbox denial. If it recurs, investigate
  host local-listener permissions before changing product code.

## Windows route-matrix and output-reference lessons - 2026-09-17

- Run the complete 24-route Windows x64 matrix from a fresh Release package and
  a separate Debug harness build. Require both each route's process record and
  the runner's validator result to show normal completion and no timeout; a
  per-run pass still leaves Phase 0 open until macOS universal also has 24/24.
- The full route root is 147,732,123 bytes and includes repeat generated PDFs,
  a ZIP, and other machine artifacts. Keep its full root available for
  revalidation when needed; the compact checked-in audit bundle contains the
  original run manifest, validation summary, and per-file hashes, but is not a
  replacement evidence root.
- Retained PDF preview PNGs must composite rendered page pixels onto opaque
  white RGB before saving so transparent PDF backgrounds display as intended.
  The capture helper must keep the renderer's input and generated PDF intact;
  validate image type/alpha, PDF signatures/page counts, manifest byte sizes,
  and representative frames after capture.
- In a noninteractive Windows session, PowerPoint COM can fail before any PDF
  is generated (0x80070520), and clipboard-dependent UI tests can fail while
  opening the system clipboard (0x800401d0). Record these as environment
  limits; do not claim native Office output or suppress the failing checks.

## macOS QtTest sandbox lesson - 2026-09-18

- Qt 6.12's macOS QWizard loads its default background through an
  NSWorkspace/LaunchServices lookup for com.apple.KeyboardSetupAssistant. In a
  restricted test process that lookup can return a nil URL, causing
  NSBundle to throw before test assertions run. Rerun the focused CTest target
  with normal macOS service access before treating this as an application
  regression. A later full macOS universal run with normal service access
  passed 67/67, including the wizard, updater, clipboard, and UI tests that
  failed under restriction. The user also confirmed the application setup flow
  works.

## Qt 6.12 Windows toolchain validation - 2026-09-18

- Qt 6.12's supported Windows compiler is Visual Studio 2022. The local host
  has Visual Studio 2026 only, so use the `windows-2022` hosted runner with
  the matching MSVC 2022 Qt kit for shipping-toolchain acceptance. Local
  VS2026 results remain supplemental. Keep the Windows packaged Release
  workflow on relevant pull requests so this check runs automatically.
- Windows CTest executables need the selected Qt `bin` directory in their
  runtime path even when a developer's machine already has it globally. Add
  that path through CTest environment modifications, and give settings tests
  a build-local `CLASSMNGR_SETTINGS_ROOT` so they do not read or change a
  developer's saved profile.
- Keep the startup performance CTest serial. Running it alongside the large
  batch-report test raised measured startup from about 3 seconds to 8 seconds
  and made the threshold-sensitive run fail; the isolated serial run passed.

## Linux Phase 0/1 follow-up — 2026-09-19

- On Linux, `/proc` pseudo-files report size zero. `QFile::atEnd()` may then
  report end-of-file before reading `/proc/self/status`; read lines until
  `readLine()` returns empty, and test the parser with an injected procfs root.
- Keep the Phase 0 Linux baseline supplemental to its completed Windows/macOS
  exit gate. A headless packaged run must use the staged package's Qt xcb
  plugin under Xvfb; an external development Qt plugin changes the runtime
  under measurement. Record sandbox X11 socket failures as failed evidence.
- The local updater test's loopback listener failures were caused by socket
  creation returning `EPERM` in the sandbox. Preserve those assertions and
  rerun on a host that permits loopback instead of skipping the tests.

## Async prompt title repair — 2026-09-19

- Keep synchronous and asynchronous acknowledge prompts on one fully configured
  `QMessageBox` path. On the Qt 6.12 macOS offscreen path, the requested title
  was not reliably exposed through the message-box setup; reapply it to the
  inherited widget after button configuration and before `exec()`/`open()`.
- Keep `PromptSnapshot::title` sourced from the actual dialog's
  `windowTitle()`. The focused dialog-service target passed after this repair;
  `propagateSizeHints()` and font-alias warnings remain non-fatal.
- A restricted full-suite result of 62/67 was caused by unrelated no-screen GUI
  and local-port binding failures. Preserve those assertions and rerun on a
  host with the required services rather than weakening coverage.

## Phase 2 domain-contract kickoff — 2026-09-19

- Start v2 domain work with standard-library-only typed identifiers and
  structured operation results. Keep the Domain target free of Qt and make
  category mistakes compile-time errors through distinct identifier tags.
- Attach header-only contracts to `ClassMngrNextDomain`, record them in the
  explicit source-ownership manifest, and test them through an app-less QtTest
  target before introducing application services.
- Keep Phase 1 hosted closure separate from Phase 2 implementation. The
  macOS action, quality, dialog-policy, and release evidence are now recorded
  as green on commit `0883009d`; Phase 1 is closed and Phase 2 may proceed.

## Phase 2 settings persistence — 2026-09-23

- When cutting `OptionState` persistence over to a typed port, attach the
  `onPersist` bridge before the first startup `set()`. Preserve exact stored
  integer values and existing malformed-read fallbacks, and keep `onChanged`
  wiring intact. Cover adapter round trips, invalid-write no-ops, startup
  canonicalization, and reload behavior.

## Phase 2 typed preference persistence — 2026-09-23

- Attach each typed OptionState persistence callback before its first startup
  mutation. Once every caller is explicit, remove the generic SettingsManager
  fallback so new options cannot silently bypass their typed contract.
- Preserve existing preference keys, values, malformed-read defaults, and
  purpose slugs while moving writes behind typed ports.
- Keep file-dialog directory values and purpose identifiers in the Qt-free
  Application contract. Let the QSettings adapter own storage compatibility,
  and compose the adapter and service in main before MainWindow. CMake should
  express the Application-to-legacy-UI dependency explicitly without making
  UI depend on Platform.

## Phase 2 Sub Prep summary query contract — 2026-09-23

- Keep schedule scope typed in Application: use explicit weekday and schedule
  mode values rather than localized labels or raw integers.
- Treat an empty class/day scope as a valid empty projection without a read;
  empty feature states are part of the UI contract, not invalid input.
- Keep the Phase 2 query boundary independent from the legacy Sub Prep page.
  Do not claim database batching or memory reduction until a persistence
  adapter and the full feature route provide evidence.

## Phase 2 Sub Prep details and selection lifecycle — 2026-09-23

- Read selected details by typed class ID and keep one detail value for the
  active selection; validate its bounded text and identity at each boundary.
- On every successful scope refresh, retain the selected class only if it is
  still visible and clear the previous detail value. Carry the expected
  teacher ID from the refreshed summary so stale detail results cannot attach
  another teacher's data to the selection.
- Leave fallback tab ordering to the view: the legacy grade/level ordering and
  the v2 summary ordering are different. These contracts are not connected to
  the page and do not establish persistence batching or memory improvement.

## Phase 2 Sub Prep print-source contract — 2026-09-23

- Keep operation-scoped source facts in one bounded owned value, with typed
  class and teacher references and stable adapter order. Reject malformed
  output as a whole; an empty scope should avoid the port call.
- The app-less query verifies value ownership and validation, not adapter
  release or output-stage lifetime. Keep SQL batching, PDF/package cleanup,
  parity, and memory claims behind their later integration gates.

## Phase 2 custom-color caller boundary — 2026-09-23

- Keep legacy settings access in the Platform adapter and pass its typed
  preference port into shared UI utilities. Preserve the color dialog's
  load-before-open and save-after-close behavior, including cancellation; test
  all process-global color slots and restore them after each test.

## Phase 2 calendar import plan — 2026-09-23

- Keep the existing six-field import signature as an opaque UTF-16 identity
  key when moving duplicate selection into a Qt-free Application contract.
  Preserve candidate order, initial parser skips, and batch save behavior; test
  identity-field normalization separately from the pure duplicate planner.
- Keep the importer's existing-event identity at the Qt/legacy boundary when
  moving the read behind a typed Platform port. A general event projection's
  capacity and unrelated metadata validation change legacy import behavior;
  return ordered UTF-16 signature keys and compare them against the canonical
  parser helper, including ranges beyond the projection limit.

## Phase 2 Sub Prep print-source Platform read — 2026-09-23

- Parse typed lexical IDs canonically before mapping to legacy integer keys;
  strings like `"01"` can alias `"1"` after conversion.
- Apply class, weekday, and mode filters in SQL before copying records. Use
  per-class and aggregate limit-plus-one sentinels so overflow is visible and
  returned materialization stays within the Application contract bounds.
- A valid 4,096-class scope exceeds older SQLite bind-variable defaults.
  Decimal formatting is safe after strict integer parsing; continue binding
  weekdays and limits.
- Preserve legacy omissions for classes without a usable teacher. A fixture
  for an orphan teacher assignment must seed that invalid state explicitly
  with foreign-key checks disabled only around the direct update.
- An adapter and focused tests do not prove page/PDF parity, roster/package
  migration, SQL batching, or a memory improvement; keep those gates open.

## Phase 2 Sub Prep selected-class details Platform read — 2026-09-23

- Expose teacher facilities as separate bounded fields so later page consumers
  do not need to parse a formatted string. Keep the selected-class details
  lookup on the active repository session, scoped to one class, with no
  schedule-table read or `DataService` fallback.
- Preserve the legacy empty-teacher fallback for unassigned or stale teacher
  references. Existing classes without class-info rows still yield blank
  details, while absent classes remain `NotFound`; canonical lexical IDs avoid
  integer aliases such as `"01"`.
- Adapter tests and a Debug build prove the read seam and value bounds only.
  Page/output wiring, full parity, and Release memory acceptance remain later
  gates.

## Phase 2 Sub Prep schedule-summary Platform read — 2026-09-23

- Keep class, day, and schedule-mode filters inside the persistence query so
  irrelevant schedule rows are not copied into the summary operation. The
  selected mode should remain independently readable even if the other mode's
  schedule table is unavailable.
- Build one bounded summary per requested class and aggregate roster counts in
  a scoped batch; do not load student roster rows for the list view. Preserve
  the legacy zero-count fallback when the roster aggregate cannot be read.
- The adapter and its focused tests establish a bounded read contract only.
  Wiring the projection into the live page, replacing per-class widget trees,
  output parity, and Release memory evidence remain separate acceptance work.

## Phase 2 Sub Prep live class-information view - 2026-09-23

- Bind navigation to a compact summary model and keep the selected typed ID
  and one selected-details value in Application state. The page renders one
  reusable detail panel; it must not recreate a hidden widget tree per class.
- Refresh the projection in place on schedule-mode changes and preserve a
  selection only while its class remains in the current schedule scope.
- Release the selected details and summary projection from the page lifecycle
  hook on deactivation; mark the page stale so re-entry creates fresh state.

## Phase 2 Sub Prep information-sheet output - 2026-09-24

- Keep the print query scope aligned with the dialog's own selected class IDs,
  weekdays, and active schedule mode. This replaces the old broad all-class
  reads for the main information sheet.
- Preserve every teacher field used by the renderer, including the full
  `preferredDisplayName()` fallback chain. The bounded Application value now
  includes English name, Korean name, preferred name, and preferred
  romanization; a tested UI-boundary mapper builds the compatibility model.
- This only migrates the information sheet. The roster-PDF stage still loads
  full legacy class, teacher, and roster records, and the document model still
  copies the renderer model. Keep those output costs and end-to-end parity open.

## Phase 2 Sub Prep renderer model lifetime - 2026-09-24

- Make the renderer document a synchronous view over the request's
  `classInformation` list. A `std::reference_wrapper<const QList<...>>` makes
  the borrowed boundary visible and removes a second rich class/teacher model
  allocation. Move the page request into the package request so the same list
  is not duplicated at that ownership transfer.
- Keep the request alive through the synchronous renderer call. The package
  service still retains that request through roster generation, so the next
  output slice must release its main-sheet values before materializing roster
  output.

## Phase 2 Sub Prep package stage release - 2026-09-24

- Let `SubPrepPackageService::generate` own the operation request. The page
  moves its package request into the call so a large information-sheet model
  is not copied at the UI/service boundary.
- Render the main sheet before loading full roster output records, then clear
  the request's Sub Prep document input before roster materialization. Preserve
  the existing package tree, document order, and error status behavior.
- The roster source is still legacy class/teacher/roster data. Keep its typed
  operation contract as the next independent migration slice.

## Phase 2 Sub Prep roster-output contract - 2026-09-24

- Keep the roster output projection separate from the information-sheet
  projection. Both are scoped to the dialog's selected class/day/mode, but
  roster cells exist only for the output operation and should be released
  after it finishes.
- Query validation after a read-port call protects the Application boundary,
  but does not bound adapter allocation. The Platform/repository adapter must
  reject excess columns, rows, cells, and bytes while reading, before building
  full `Roster` values. Do not claim the roster memory gate until measured in
  the packaged Release route.
- The repository read uses `MAX(row_index)` over only requested physical
  columns before allocating the dense compatibility rows. It streams selected
  values and SQL-truncates each fetched value before checking the original
  byte length, so oversized text is rejected without materializing a full
  cell or silently truncating it.

## Phase 2 Sub Prep roster-output Platform read - 2026-09-24

- Parse canonical typed class IDs before mapping them to the legacy integer
  keys. Preserve the regular schedule query's default teacher filter and opt
  into unassigned classes only for roster output, whose package includes them.
- Share teacher facts across selected classes, and subtract class/teacher and
  schedule text already copied before passing remaining row/cell/text budgets
  to the bounded roster repository read.
- Keep adapter coverage grounded in valid domain fixtures: teacher preferred
  names must match a display choice, class levels must be valid for their
  grades, roster data must contain all base columns and acceptable student
  names, and same-day meetings must not overlap.
- The Platform source and three focused CTest suites verify the read seam.
  Package mapping, complete output parity, packaged Release memory evidence,
  and Phase 2 acceptance remain open.

## Phase 2 Sub Prep package roster-source integration - 2026-09-24

- Keep the package service dependent on the typed read port. The page can
  construct the session-backed adapter for the synchronous call, while the
  package service maps bounded, owning Application values into renderer
  inputs. This removes its direct service/database reads.
- Validate UTF-8 round trips at the Application-to-Qt renderer boundary and
  parse legacy integer keys canonically. Keep folder-name sanitization in the
  existing helper (`:` becomes `.` on Windows); tests should assert the safe
  path form rather than an unsanitized display string.
- Five focused Windows x64 Debug suites pass across package, page, PDF,
  Application query, and Platform source. This verifies scoped input mapping
  and pre-commit failure cleanup, not full output parity or Release memory.

## Phase 2 Sub Prep output-reference parity - 2026-09-24

- Use the retained 96-class `Sub Prep.pdf` and Daily roster PDF as package
  output oracles. Compare every page's point dimensions and extracted text;
  on the Windows baseline target, render each page at 150 DPI and compare the
  pixels. Both outputs match the reference (19 and 16 pages respectively).
- PDF container hashes differ between runs, so compare semantic text and page
  rendering rather than raw PDF bytes. The Windows pixel comparison is exact.
- Print-only cancellation removes temporary PDFs and commits no folder. Errors
  while reading or mapping the roster source likewise leave no package staging
  directory. Release memory and all feature visual-state gates still require
  their own acceptance run.


## Phase 2 Sub Prep packaged memory measurement - 2026-09-24

A passing packaged route and output parity do not close the Sub Prep memory
gate. Record both one- and five-second settled measurements: F9 stayed below
512 MiB and improved over legacy peaks, while its approximately 307 MB settled
working set remains above the 250 MiB end-of-rewrite target.


## Phase 2 calendar import batch save - 2026-09-24

A duplicate-only calendar import is a valid empty batch. Preserve the planner's
accepted input order and send the whole batch through one service call so the
repository transaction still rolls back earlier rows if a later insert fails.


## Phase 2 calendar reset mutation - 2026-09-24

Keep the calendar reset availability check ahead of the destructive prompt.
After confirmation, route deletion through the typed Platform port and map its
owned UTF-8 error back to the existing warning UI. Verify the service error
path with a database trigger and confirm the seeded event survives the failed
delete.


## Phase 2 calendar availability boundary - 2026-09-24

Availability checks belong at the Platform boundary with the event reads and
writes. Keep import-start and dialog-opening guards behaviorally unchanged, but
do not keep a raw `CalendarService*` in the feature when the adapter can answer
the same question. A source search after the cutover confirmed no direct
calendar-service getter calls remain under `src/features/calendar/`.


## Phase 2 calendar edit-draft flow - 2026-09-24

When the calendar projection is already typed, pass its values directly into
`CalendarEventEditDraft`. Avoid converting through the old `CalendarEvent`
model and back before the dialog. Keep the dialog's Qt conversion private to
its UI boundary and drive save, repeat, and delete requests from the typed
draft.


## Phase 2 calendar display-preference boundary - 2026-09-24

Use the `ApplicationServices*` entry point for the preferences adapter when a
panel currently stores `SettingsService*` only to construct that adapter.
Keep default reads and unavailable saves as successful no-ops, with atomic
multi-key writes owned by Platform.


## Phase 2 academic calendar preference ports - 2026-09-24

When a feature provider only needs persisted values, inject its Application
preference ports and construct Platform adapters at the UI or service
composition boundary. Keep legacy SettingsService ownership inside Platform;
the provider should not recreate its own adapters during each read or write.


## Phase 2 calendar color preference boundary - 2026-09-24

Let the Platform preference adapter own the unavailable-service check. A
calendar UI caller can read an empty stored color and use its existing
default-color policy, or issue a save that becomes a no-op when settings are
unavailable, without holding SettingsService.


## Phase 2 calendar current-campus availability - 2026-09-24

When a feature must preserve a larger preference-loading gate, expose the
availability check through the Application port and map it in Platform.
This keeps the feature from reaching for SettingsService while preserving
unavailable defaults and avoiding unrelated repository reads. Keep the
contract comment explicit about availability versus an empty value.


## Phase 2 calendar import signature query - 2026-09-24

Keep import duplicate detection on its dedicated legacy range query: the
general calendar projection is bounded and applies stricter metadata rules
that are not part of import identity. Expose the dedicated read as a Qt-free
Application contract, and keep QString normalization and UTF-16 key creation
at the Platform boundary. Remove the old concrete API once the workflow uses
the contract; do not bridge through the capped projection.


## Phase 2 personal display-name adapter migration - 2026-09-24

When replacing a legacy store pointer with an existing typed preference
adapter, preserve the caller's event order and transformation rules. In
Sub Prep, name persistence occurs after folder selection and replacement
confirmation but before the later filesystem `mkpath`; a subsequent package
creation failure does not undo that write. Keep that baseline ordering while
moving unavailable-store handling into Platform.


## Phase 2 personal display-name adapter constructor removal - 2026-09-24

Migrate the remaining display-name consumers through the existing
`ApplicationServices&` adapter before removing the `SettingsService*` overload.
Keep each caller's availability guard, whitespace/trim behavior, fill-only-if-
blank rule, and aggregate save path. For PageManager-backed tests, distinguish
missing resource-pack setup failures from failures in the migrated preference
path; report the test limitation rather than treating the whole target as green.


## Phase 2 class-navigation helper removal - 2026-09-24

Once production callers use the typed Application/Platform boundary, remove an
obsolete legacy preference helper together with its source-owner entries and
stale includes. If a header had also been providing an unrelated model type,
include that model directly. Keep the typed adapter and page behavior suites;
an unused helper's removal should not remove active preference coverage.


## Phase 2 calendar-import campus-code query - 2026-09-24

Keep the importer-specific campus-code read separate from general campus
projections when their validation or size limits would change legacy behavior.
Move repository/resource access to Platform, return owning UTF-8 values through
a Qt-free Application port, and preserve the repository's ordering, trim,
blank, duplicate, and silent-empty fallback rules.


## Phase 2 CalendarPage campus metadata query - 2026-09-24

Keep CalendarPage's metadata lookup separate from the importer's code-only
query. Return owning UTF-8 values from the Application contract and leave the
repository/resource path in Platform. When adapting optional codes, omit only
empty strings; whitespace-only values remain observable until the page's
legacy cleanup step. Compare alias construction against the committed baseline
when no page-specific behavior test exists.


## Phase 2 PersonalSignatureImagePort caller cutover - 2026-09-24

When moving read-only UI callers from a settings-service pointer to an
ApplicationServices owner, keep the read adapter's decoding/preparation path
and each caller's existing availability guard intact. Run the exact feature
cases in addition to the whole page suite; missing shared resource packs can
fail unrelated top-level page tests in an isolated tree.


## Phase 2 custom-color adapter constructor cleanup - 2026-09-24

Keep caller-owner cleanup distinct from a previously completed preference
behavior migration. Pass the ApplicationServices owner through existing typed
adapters, and verify every caller compiles even when only a subset has direct
picker tests. Preserve the dialog/save order and cancellation behavior by
leaving the shared ColorUtils flow unchanged.


## Phase 2 Sub Prep typed settings gate removal - 2026-09-24

Sub Prep page tests link a `DataService::isOpen()` stub whose database-open
flag defaults to true; setting it false exercises unavailable typed preference
ports. The fake service has no live session, so do not call `closeDatabase()`.
Set the stub flag before constructing or querying `ApplicationServices` and
assert both service availability and the page-level no-op behavior.


## Phase 2 My Information campus chooser query - 2026-09-24

Keep feature-specific campus metadata queries narrow when directory consumers
need different fields. My Information needs only owning UTF-8 IDs and chooser
labels; a CalendarPage-specific query should not become its implicit contract.
Compare repository order, trim/fallback behavior, and combo ID payloads against
the pre-migration page. A repository codec may normalize blank fields before
the adapter sees them, limiting fixture coverage of defensive empty-value
branches.

## Phase 2 Sub Prep campus detail query - 2026-09-24

Keep campus query projections specific to each feature: Sub Prep needs office
details that My Information's chooser contract does not. When moving Qt records
to owning UTF-8 values, retain original IDs for selection while applying the
existing trim/fallback rules to labels. Test the adapter through repository
fixtures so repository ordering and record omission remain part of the
observed contract.

## Phase 2 Personal Details atomic-save caller cutover - 2026-09-24

Keep the UI callers on the `ApplicationServices` owner when removing raw
settings-service adapter constructors. For My Information, retain the
availability return before autosave cancellation or field normalization, and
test that unavailable saves leave entered values and dirty state intact.
Preserve the atomic `saveAll` operation and test adapter rollback separately
from caller ownership changes.

## Phase 2 Personal Signature Preferences caller cutover - 2026-09-24

Keep read-only preference adapters on the `ApplicationServices` owner, with
availability checked inside the adapter and at any broader page guard that
protects neighboring operations. Test null/unavailable results without adding
writes; retain existing defaults, normalization, and UTF-8 conversions.

## Phase 2 current-campus preferences caller cutover - 2026-09-24

Keep the current-campus preference cutover separate from campus-directory
queries. Retain the page-level availability guard around its other reads, keep
the stored-ID/name correction timing, and verify that unavailable typed reads
and writes keep their existing result behavior.

## Phase 2 Personal Zoom preferences caller cutover - 2026-09-24

When removing raw settings-service callers from a preference adapter, keep
legacy fallback/migration rules explicit. Migrate only when the primary key is
absent, ignore migration-write failure when returning the legacy value, and
test primary precedence separately from the migration failure path.

## Phase 2 typed settings availability guards - 2026-09-24

Reuse a typed persistence-availability query when a page only needs to gate
settings operations. Keep the guard ahead of widget reads and mutations, and
ahead of save-side effects such as autosave cancellation and field
normalization. Directly test unavailable initialization and validation paths;
source inspection alone left the validation path without a regression check.

## Phase 2 Class Notes save boundary - 2026-09-24

When a legacy validator counts `QString` units, use a UTF-16 owning type at a
Qt-free contract boundary; a UTF-8 byte limit would change accepted inputs.
Test the page's default adapter path through real persistence in addition to
separate adapter and page-fake tests, so composition wiring and dirty-state
clearing are covered end to end.

## Phase 2 Sub Prep calendar interval query - 2026-09-24

Use the product's current-and-following-year window instead of carrying the
legacy all-years range forward. Preserve full vacation/holiday intervals so
the dialog can connect blocks across its lookahead; do not apply a generic
projection cap. Capture one reference date for both query bounds and dialog
defaults to avoid a year rollover mismatch.

## Phase 2 plan and exit-gate audit - 2026-09-24

Distinguish app-less contract coverage from production UI integration and
baseline-fixture parity. A coordinator boundary can preserve snapshots in its
tests while the FileController replacement path still closes the active
database before the new open/create succeeds. A source scan of `src/next` also
does not by itself describe the legacy bridge behind outer ApplicationServices
adapters.

## Phase 2 Calendar import planning parity - 2026-09-24

Exercise the live importer with a required local workbook fixture and a loopback
URL override so production parser, typed query/planner, and persistence wiring
are all covered without a changing external sheet. Keep parser signature
deduplication distinct from planner duplicate-candidate handling: the parser
removes those candidates before the planner sees them. Include required binary
fixtures in the slice commit; a passing local test is insufficient if a clean
checkout cannot obtain its workbook.

## Phase 2 Schedule Import state validation - 2026-09-24

A persisted snapshot staying unchanged does not prove a validator ran before
writes; a later transaction rollback can produce the same observation. Use an
aborting SQLite BEFORE UPDATE trigger with a distinct failure message on a
proposed write, then assert the typed validation error wins and persisted data
is unchanged. Convert Qt names, days, and times at the repository boundary so
the Application contract remains standard-C++ only. Keep that claim scoped to
the Application contract; Platform adapters and the Next entry point use Qt.

## Phase 2 Schedule Import matching and preview - 2026-09-24

For a Qt-free matching contract, keep Unicode normalization at the existing
repository edge: carry explicit grade, level, and room match keys produced by
`QString::simplified().toCaseFolded()`, while keeping raw room labels for
preview display. The application projection can then preserve ranked matching
without depending on Qt. Verify edge normalization through the required
workbook integration path by seeding a room with surrounding whitespace. Keep
the checked-in fixture mandatory so preview parity still runs from a clean
checkout. The optional external workbook check remains a separate supplement
and may skip when its environment variable is absent.

F39 moved live projected-overlap review into a Qt-free Application projection
shared with apply validation. Return both conflicting intervals and their class
labels so the UI can localize warnings at its edge while apply validation uses
the same conflict ordering and half-open overlap semantics. Keep adjacency,
weekdays, Normal/Intensive and skipped/preserved schedules, a required
conflict-workbook review path, and pre-write no-mutation evidence explicit in
tests.

## Phase 2 Domain schedule-time value - 2026-09-24

Represent accepted weekday/minute intervals with a validated Domain value and
keep untrusted raw input plus display labels at the Application boundary. Map
invalid values to the existing labeled validation error before conflict
projection, then carry the typed value through review/apply overlap checks.
This avoids repeating validation during pairwise conflict comparisons while
preserving the half-open rule.

## Phase 2 Schedule Import review-decision contract - 2026-09-24

Keep choice acceptance in one Qt-free Application contract used by both review
readiness and repository plan validation. Leave workbook/content checks at the
feature edge, and keep current-state validation immediately before database
writes. Pair the required fixture's successful parse-preview-apply path with
the existing conflict/rejection fixture so baseline parity has both outcomes.


## Phase 2 failure-atomic workspace replacement - 2026-09-24

When repository adapters hold `QSqlDatabase&`, moving a database wrapper out of
a temporary candidate leaves those references dangling even if the SQL
connection handle itself remains registered. Keep the referenced database
object at a stable address and transfer ownership of that object together with
the repositories. Exercise the first settings write after open, failed and
successful replacement, same-path reopen, and candidate-connection cleanup;
the original snapshot tests alone did not expose the lifetime defect.


## Phase 2 Class Transfer review decisions - 2026-09-24

Dialog readiness is only a preview; it cannot authorize apply against choices
the user made earlier. Rebuild repository matches from current database state
and validate every choice against those matches immediately before the existing
apply preflight. Preserve the distinct rules for zero, one, and ambiguous
teacher matches, and keep UI messages localized at the edge.

## Phase 2 fixture boundary evidence - 2026-09-24

For import parity, a required local fixture must traverse the production path
from parsing through the actual dialog-produced plan to repository apply.
Separate parser/apply and dialog-plan tests can both pass while their
connection remains untested. Keep optional external samples supplemental.

## Phase 2 Domain course catalog - 2026-09-24

When rejection must preserve persisted state, seed representative existing
rows and compare their values before and after the operation. Zero-row counts
only show that no rows exist; they do not prove that invalid apply left prior
records unchanged. Keep the Domain catalog as the single source for business
validation and convert to Qt lists only in the existing UI adapter.

## Phase 2 Korean teacher key - 2026-09-24

When promoting a legacy text identity rule into Domain, preserve its exact
code-unit ranges and leave trimming, normalization, empty-value policy, and
localized errors at their existing call boundaries. Test both the shared
value and each production caller so adapters do not silently change identity
matching.

## Phase 2 weekly course meeting-day rule - 2026-09-24

Keep allowed weekday patterns in `Domain::Course` as typed `Domain::Weekday`
values, while Schedule Import retains workbook parsing, course-name
normalization, and localized diagnostics at the feature edge. Preserve the
legacy separation between Course validity and pattern policy: unsupported
`M3 Zeus` has no pattern error, but Course validation still rejects the pair.
Use one Course rule for both parse partitioning and apply validation. A
fixture-derived prohibited pattern plus seeded persisted-state snapshots
proves validation runs before writes; the existing Skip case with prohibited
E5/Zeus Tuesday behavior also needs to remain covered.

## Phase 2 persisted schedule entry - 2026-09-25

Represent a persisted class meeting as a Qt-free value with typed `ClassId` and
validated `ScheduleTime`, and construct it only after the repository resolves
the real database ID. Keep the existing UI `ScheduleEntry` projection separate.
At the persistence adapter, retain the original SQL day/time strings and verify
they match the typed value so migration does not normalize stored text or alter
write order. For rejection parity, seed existing rows and compare snapshots;
empty-table row counts do not prove prior state was preserved.


## Phase 2 Calendar Import use case - 2026-09-25

Keep each opaque import signature paired with its save request through
duplicate planning so accepted indexes cannot select a different request.
Preserve exact UTF-16 identity, including unusual code units, and keep workbook,
network, campus, signal, and localized error handling at the feature edge. A
Qt-free use case can compose existing query, planner, and batch-save contracts;
an observer at the adapter boundary preserves existing profiler timing. Verify
the contract app-less and run a required checked-in fixture through the actual
production service path.


## Phase 2 Calendar Import signature identity - 2026-09-25

Use one Qt-free Application value for the duplicate key shared by workbook
candidate deduplication and the database signature query. Keep Qt title/type/
status normalization and ISO date formatting at both adapter edges, then pass
the normalized UTF-16 fields into the common six-field formatter. Preserve the
legacy order, separators, exact code units, all-day bit, and exclusion of
times/row metadata; check placeholder-like title text against Qt's existing
multi-argument formatter semantics.

## Phase 2 typed Calendar Import signature flow - 2026-09-25

After introducing a shared identity value, carry that type through parser,
query, planner, and use-case boundaries instead of converting it back to raw
UTF-16 strings between layers. Hash the encapsulated exact code units for
membership while preserving the parser's emitted order. When adapting legacy
assertions to a new value type, keep `QCOMPARE` expected/actual diagnostics.

## Phase 2 shared Calendar event timing - 2026-09-25

Share Gregorian date, clock-format, and event-ordering rules in a Qt-free
Domain contract while keeping feature-specific errors and validation order in
Application. Fixed-format validation must require separators at their exact
positions; accepting a separator only when present can let digits pass in its
place. Add malformed-separator regression cases. Preserve the existing rule
that cross-day events may have an earlier or equal end clock time. Keep Sub
Prep's queried interval to the current and following calendar years at most.

## Phase 2 Roster Score Import parity - 2026-09-25

- This legacy workflow imports already-saved speaking evaluations into the
  roster; it does not parse a workbook. Verify parity through the real widget
  slot, autosave, and a fresh service read of persisted roster values.
- Include aggregate-score and partial-name-pair cases. A blank English or
  Korean component must not match a roster student, while a mixed six-score
  evaluation must produce its expected grade through the import path.

## Phase 2 Calendar event vocabulary - 2026-09-25

- Keep vocabulary membership in Qt-free Domain while each Application request
  retains raw strings, boundary trimming, its own length limit, validation
  order, and error wording. Shared classification should not make projections
  stricter or combine operation-specific diagnostics.

## Phase 2 Course grade-band classification - 2026-09-25

- Expose grade-only classification without requiring a valid grade/level
  catalog pair. Keep Qt trimming and uppercasing at each feature boundary and
  preserve the distinct Classes, evaluation-default, and Schedule policies.
- Test consumer policy through the shared helper when full service setup would
  add unrelated infrastructure; verify the production service calls that same
  helper and record the narrower integration coverage.

## Phase 2 Speaking Evaluation aggregate grade - 2026-09-26

- Put the six-score average and rounding in one Qt-free Domain rule, but keep
  parsing policy at each caller: the repository trims saved labels and report
  paths require exact labels. Exercise all valid score combinations, the
  rounding transition, and invalid/missing values; verify import and report
  consumers agree on the same mixed input.

## Phase 2 Evaluation Default Selection - 2026-09-26

- Keep the current/previous term cycle in a Qt-free Application contract and
  leave calendar dates, saved-service access, and exact legacy labels at the
  feature edge. A fixed-date integration fixture with persisted schedules
  verifies the production `forClass` path while app-less cases exhaust the
  cycle, All, and invalid period behavior. Record focused executor and
  independent verification separately when their target results differ.

## Phase 2 Schedule Import matching identities - 2026-09-26

- Use typed TeacherId/ClassId values and an optional suggestion in the
  app-less matching contract; convert to legacy integers at the repository
  edge. Preserve small legacy rules independently: nonpositive class IDs are
  not match suggestions but remain in the initially-absent inventory, while
  teacher IDs are not positivity-filtered. Test each rule instead of deriving
  them from the new type representation.

## Phase 2 Schedule Import state validation identities - 2026-09-26

- Carry typed teacher/class IDs through apply-state snapshots, resolutions,
  links, and projections. Translate action-specific absence and sentinel rules
  only at the repository adapter, and preserve numeric ordering for integer
  database IDs when using typed IDs as map keys. Test mismatched teacher keys
  in skip decisions and conflict ordering across IDs such as 2 and 10. Keep an
  explicit residual note when the full action/sentinel matrix lacks direct
  assertions.

## Phase 2 Schedule Import review-decision identities - 2026-09-26

- Represent an optional selected class target as `std::optional<ClassId>` in
  the app-less contract. Convert positive legacy IDs at each feature boundary
  and map nonpositive sentinel values to absence. Keep UpdateExisting required,
  CreateNew target-free, and Skip target-optional; directly test that absent
  Skip targets remain valid. Preserve issue order/details and convert typed IDs
  only for the UI's legacy class-label lookup.

## Phase 2 Evaluation Default Selection read failure - 2026-09-26

- Prove failure-path behavior through the real `ApplicationServices` adapter:
  verify the repository returns an error after the read table is removed, then
  assert the production default selector returns empty. In the same fixture,
  first assert a successful empty current-period read still selects the
  previous term. Use a fixed date, valid saved schedule, policy, and class data
  so the database-read result is the only changed condition.

## F60 audit correction - 2026-09-26

- `ScheduleImportDialogTests::reviewWarnsForDuplicateClassTargets` directly
  asserts that the conflict warning contains the resolved existing class label
  `E5 Athena`. Do not carry this as an uncovered F60 gap; inspect the named
  production test before retaining a coverage residual in a later audit.

## Phase 2 Schedule Import sentinel matrix - 2026-09-26

- Test legacy sentinels at the narrowest reachable boundary, and separate
  upstream validation from adapter behavior. When an earlier contract
  normalizes an ID before the adapter sees it, end-to-end success cannot prove
  that adapter conversion; state that observability limit rather than claiming
  direct coverage.

## Phase 2 Schedule Import optional preview adapter - 2026-09-26

- When a typed projection uses an optional suggestion but the legacy preview
  requires an integer sentinel, assert the no-match case through the production
  repository adapter. Pair the adapter assertion with the app-less optional
  contract check so both representations stay aligned.

## Phase 2 student name-pair identity - 2026-09-26

- Represent a composite identity as separate typed fields instead of joining
  with a delimiter. Keep trimming at the Qt feature edge, preserve legacy
  duplicate overwrite order, and test the real import path for boundary trim
  and persisted results. When current validation forbids duplicate pairs,
  exercise legacy stored duplicates by filling an in-range persisted row.

## Phase 2 legacy profile migration parity - 2026-09-26

- Test legacy profile migration through the production FileController and
  workspace coordinator, not only the schema manager. Assert both the
  user-visible unassigned-teacher sentinel and the stored NULL repair. Backup
  filenames label the migration being applied: `.pre-schema-v4-backup`
  contains the prior schema version 3.

## Phase 2 teacher display-name precedence - 2026-09-26

- Share legacy name precedence as a Qt-free Domain rule, while keeping
  `QString::trimmed()` at each platform input edge. Preserve adapter-specific
  empty-name outputs in their adapters (`N/A` for schedule summaries and
  empty for class details); the Domain value should represent the selected
  name only.

## Phase 2 Schedule Import class target consistency - 2026-09-26

- Keep the app-less review-decision and apply-state validation contracts
  aligned on action/target combinations. Test the state validator directly,
  including valid targetless CreateNew. Record upstream validation limits
  separately: a production path rejected before the repository cannot prove
  that repository conversion branch.

## Phase 2 calendar campus visibility - 2026-09-26

- When moving a Qt regex rule into an app-less policy, preserve Qt trimming,
  code normalization, and Unicode case-fold behavior at the adapter edge.
  Case-folded ASCII input needs lowercase letters in its token-boundary class.
  Test letters adjacent to campus tokens and Unicode neighbors such as Kelvin
  sign and dotless i; ordinary visible-by-default results can otherwise hide
  a broken match assertion.

## Phase 2 Schedule Import shared state projection - 2026-09-26

- Use `std::variant<ClassId, CandidateIndex>` for persisted and not-yet-created
  classes instead of encoding candidates as fake negative database IDs. Keep
  new-ID lookup at the repository edge after insert. When validation and
  persistence must agree, compute one schedule projection and pass that same
  result through both paths; mark untouched intensive rows `KeepExistingRows`
  so validation includes them without rewriting their row identities.
- In Qt tests, do not place a braced container initializer directly in a
  `QCOMPARE` argument: its commas are parsed as macro separators. Assign it to
  a local first, then compare the local values.

## Phase 2 Class Transfer matching policy - 2026-09-26

- Keep `QString::simplified().toCaseFolded()` at the Qt adapter edge when
  moving matching into a Qt-free policy. Verify assumptions about Qt Unicode
  folding against the supported Qt version; the F70 regression covers ASCII
  case and whitespace and does not claim exhaustive Unicode equivalence.

## Phase 2 Class Transfer typed review targets - 2026-09-26

- Keep category-typed targets and optional absence in the app-less contract.
  Translate only the exact legacy `-1` sentinel to absence at adapters; reject
  other nonpositive IDs there and preserve the existing action-specific error
  message and validation precedence.
- When both the UI and repository build the same typed request, test both
  adapter boundaries. Keep fixture-backed successful replacement assertions
  alongside the existing create and conflict/no-write paths.

## Phase 2 fixture-backed teacher replacement - 2026-09-26

- For a fixture-backed profile replacement, vary every non-identity teacher
  field before applying the fixture and compare all fields afterward. Keep the
  identity names stable so preview matching still selects the same destination.

## Phase 2 Class Transfer skip behavior - 2026-09-26

- A skipped imported class must not trigger replacement of its matched teacher.
  Preserve a fixture-backed collision rejection case, then verify Skip plus
  teacher ReplaceExisting succeeds with the class, teacher, schedule, roster,
  and evaluation state unchanged.

## Phase 2 synthetic Intensive workbook coverage - 2026-09-26

- Keep authored worksheet cells and expected parsed/persisted rows as separate
  literals. A synthetic workbook verifies parser-to-apply behavior, but cannot
  establish historical baseline parity without an independent legacy workbook
  or output oracle.

## Phase 2 typed duplicate name-pair grouping - 2026-09-26

- Put row grouping in the existing Qt-free `StudentNamePair` header to avoid
  adding an unassigned standalone source while the handwritten source-owner
  manifest is protected. Keep trim and incomplete-row decisions at adapters,
  preserve diagnostic formatting, and return groups and row indexes in
  first-seen order.
- Do not repurpose duplicate name pairs as durable student identity or change
  independent score-import lookup semantics such as last-write-wins.

## Phase 2 Class Transfer weekly overlap policy - 2026-09-26

- Existing `Domain::ScheduleTime` deliberately models same-day end-after-start intervals; it cannot stand in for Class Transfer's weekly intervals, where end-at-or-before-start means an overnight meeting and Sunday may overlap early Monday. Keep these semantics explicit in a separate typed policy.
- Keep ordered policy decisions and typed conflict references in the Qt-free layer; leave parsing of legacy text, class labels, localized diagnostics, and rendered-message deduplication in the repository adapter.
- Verify both the pure overlap ordering and the repository conversion path. The checked conflict fixture now locks the combined category diagnostic and no-write behavior, while adapter cases cover Sunday wrap and equal endpoints; this is regression evidence and must not be described as historical parity without a separate legacy oracle.

## Phase 2 Schedule Import duplicate-target fixture rejection - 2026-09-26

- Derive multiple review candidates from the checked workbook and direct them to the same seeded destination to exercise the real apply validation path. Assert the exact rejection and compare a complete persisted-state snapshot to prove no writes occurred.
- Keep checked-fixture regression separate from historical baseline parity claims; a permanent workbook alone does not establish an independently sourced legacy-output oracle.

## Phase 2 Class Transfer validated weekly interval values - 2026-09-26

- Keep interval construction behind a Qt-free factory that validates category, weekday, and minute-of-day bounds. The factory owns equal-endpoint rollover and Sunday week overflow; the repository remains responsible for parsing and legacy diagnostics.
- A checked-fixture regression test is useful adapter evidence, but does not establish historical baseline parity without an independent legacy-output oracle.

## Phase 2 Korean Teacher Import sparse updates - 2026-09-26

- Keep sparse profile merging in a Qt-free policy with the matched typed identity, while leaving Qt's Unicode-aware `QString::trimmed()` and database row binding at the repository edge. Limit the policy to fields the import owns; assert manually maintained profile fields survive.
- Verify both changed and unchanged imports. A database update trigger proves the all-blank no-op skips the UPDATE statement, and a checked workbook path verifies identity, persisted merge values, duplicate avoidance, and source date.
- Treat the checked workbook as regression evidence only unless an independently sourced legacy-output oracle is available.

## Phase 2 common-input differential regression - 2026-09-26

- A later checked-in workbook can still support a useful differential check when both the legacy revision and current code run the same bytes against an identical seed. Record the baseline and fixture provenance, compare semantic preview and persisted-state values, and avoid generated IDs or ordering unless they are stable.
- Label this as common-input differential evidence when the fixture postdates the baseline. It strengthens one path but does not establish broad parity or prove the workbook represents historical production data.

## Phase 2 Schedule Import overlap differential - 2026-09-26

- For legacy/current overlap comparisons, pin the fixture's parsed teacher identity and room values, the ordered conflict diagnostic, and the full persisted snapshot. Include regular and intensive schedules plus settings so rejection-before-write evidence covers rollback scope, not just newly imported rows.
- Preserve common-input wording when the workbook postdates the legacy revision, even when parser, preview, rejection, and database outputs match exactly.

## Phase 2 Teacher Import plan validation boundary - 2026-09-26

- Move deterministic import-plan rules into a Qt-free policy using adapter-normalized identity keys and explicit date validity. Keep Qt normalization, `QDate` interpretation, translation, SQL, and the established validation order at the repository boundary so the policy can be app-less without changing user-facing diagnostics.
- Preserve typed matching identities while keeping display names separate; a valid empty Korean key remains a distinct supported value and must not be confused with an uninitialized key.
- Keep generic review-decision resolution at the adapter boundary, then pass the resolved ordered Korean keys into the plan policy. The policy can validate selection-to-plan correspondence before date and roster checks without depending on review UI or Qt types.

## Phase 2 generated Schedule Import baseline comparison - 2026-09-27

- A source-generated workbook helper that exists in the legacy baseline can support a synthetic baseline comparison when both revisions consume the same pinned bytes and deterministic seed. Pin semantic parse, preview, apply, and full persisted-state outputs; label the result synthetic rather than historical production-workbook parity.
- Normal Schedule Import apply replaces the regular schedule snapshot: unrelated teacher/class metadata and settings remain while prior regular time rows are cleared. Tests should make that full-snapshot behavior explicit in expected state.

## Phase 2 GS Team sparse update policy - 2026-09-27

- Keep Qt normalization at the repository boundary and pass normalized fields into the Qt-free merge policy. The policy preserves the matched row ID, blank fields, and no-op/change result; the adapter should skip SQL for unchanged rows. A database trigger is a direct way to prove the no-op issued no UPDATE.

## Phase 2 intensive Schedule Import baseline comparison - 2026-09-27

- Baseline-era source helpers and inline worksheet data can establish synthetic differential evidence when both revisions use the same generated workbook bytes and deterministic seed. Pin parsed, preview, applied, and full persisted state. Keep provenance explicit: this does not show that the generated workbook represents historical production data.

## Phase 2 Teacher Import match cardinality - 2026-09-27

- A Qt-free count classifier can centralize the zero/unique/multiple decision while leaving identity semantics at the repository. Integrate it in every import namespace and pin exact per-namespace ambiguity diagnostics and rollback; include counts above two in the pure-policy test to establish the 2+ boundary.

## Phase 2 Teacher Import transaction boundary - 2026-09-27

- For a multi-namespace import use case, put reads, writes, latest-source metadata, commit, and rollback behind one transaction-bound persistence port. Test a late metadata-write failure after successful row writes to prove atomic rollback across every affected table and setting. Keep SQL and localized adapter diagnostics outside the Qt-free Application contract.

## Phase 2 Teacher Import common-input evidence - 2026-09-27

- A baseline-present source-generated test plan can establish repository-level behavior, but it does not cover workbook parsing or historical production output. Extend the same input upstream through generated workbook bytes, validation, explicit review choices, and apply when those paths exist in both revisions. If the current full test source no longer compiles at the legacy baseline, use a narrow harness that preserves the entire legacy repository and schema implementation.
- Keep `CalendarPage::filterUpcomingEvents` in the page boundary while its UI filters and next-ten search are composed there. A smaller duplicated start-of-term classification rule is a later app-less contract candidate; the next slice instead prioritizes Teacher Import parse-to-apply evidence for Gate 2.

## Phase 2 Teacher Import generated-workbook parity - 2026-09-27

- Pin generated workbook bytes and compare semantic output on baseline/current when extending parity from repository plans through validation, explicit review, and apply. A successful parse-to-apply case strengthens one path only; rejection parity and historical production-workbook evidence remain separate gaps.
- After a parity-only slice, select bounded app-less behavior to keep Gate 1 progress moving. The Calendar start-of-term predicate is a compact candidate when its normalization, event-type fallback, option semantics, and recognized phrases can be preserved and tested independently of Qt.

## Phase 2 Qt-free Calendar text policy - 2026-09-27

- When moving Qt text classification into a Qt-free policy, match the source framework's full whitespace behavior at the byte-decoding boundary. Qt 6.12 treats U+0085/NEL as whitespace; omitting it changed both title simplification and event-type trimming. A direct framework-versus-policy probe plus app-less regressions caught the mismatch before commit. For ASCII aliases, verify whether non-ASCII lowercase mappings can affect the exact target letters rather than carrying an unbounded Unicode-table dependency.

## Phase 2 negative validation differential - 2026-09-27

- For a baseline-present invalid input, compile each revision's own validator path against one pinned byte sequence and compare the full semantic result. A direct rerun of both saved executables can independently confirm the captured output. Keep validation rejection evidence distinct from repository no-write or rollback claims when the path exits before persistence.

## Phase 2 Calendar repeat planning - 2026-09-27

- Preserve monthly recurrence by advancing from the previous occurrence and clamping to that month's last day (Jan 31 → Feb 28/29 → Mar 28/29). Treat the until date as an inclusive occurrence-start cutoff, preserve the seed's fixed day duration and fields, clear per-occurrence IDs, and reject plans outside supported date or count bounds in the Qt-free Application policy.

## Phase 2 synthetic rollback differential - 2026-09-27

- For cross-revision database rollback evidence, execute the same deterministic plan and failure injection against each revision's own repository and schema sources. Normalize the failure stage and affected persisted state; omit backend-specific error text. State exactly which failure path was exercised, since one synthetic rollback case does not establish workbook parity or behavior for other failure stages.

## Phase 2 Calendar suffix-edit policy - 2026-09-27

- Move repeat-series edit date shifting and field propagation into a Qt-free Application planner fed by an ordered value snapshot. Keep the platform adapter responsible for query order and Qt/domain conversion. Preserve Technical failure behavior for invalid or unrepresentable dates so the adapter does not attempt persistence.
## Phase 2 malformed UTF-8 validation parity - 2026-09-27

- Inject malformed UTF-8 into the XML member before rebuilding a source-generated ZIP so the fixture remains structurally valid and CRC-correct. Run that exact emitted byte sequence through revision-specific parsers; ZIP rewriters can change archive metadata even when member contents match.
- Observe the validator result before pinning assertions. This invalid shared-string marker returns `UnsupportedTemplate` with no preview metadata; it is not an unreadable-workbook result and does not establish persistence rejection or historical workbook parity.

## Phase 2 Calendar repeated-series creation use case - 2026-09-27

- When a UI directly combines an existing pure planner with a persistence port, move that orchestration into Application so success, planner rejection, and port failure can be tested through a fake port. Keep Qt conversions, user feedback, and cache invalidation at the UI boundary.

## Phase 2 Calendar single-event save boundary - 2026-09-27

- Put request validation and save-port result propagation in an app-less use case, then keep Qt mapping and feedback in the UI/platform edges. A one-occurrence repeat save deliberately clears that event's series ID; the suffix-edit path preserves the series and stays separate. Compare seeded create/update rows as persistence parity, not workbook provenance.


## Phase 2 Calendar suffix-delete validation boundary - 2026-09-27

- Keep repeat-series suffix-delete validation in the Application request/use case and reuse the domain canonical-date policy. Preserve adapter validation before service lookup, the current diagnostic, the original series-ID bytes, and the existing Qt date conversion. Leave single-event deletion on its own typed port until a concrete shared scope contract is needed.

## Phase 2 Calendar single-event deletion boundary - 2026-09-27

- Keep ordinary event deletion and repeat-series suffix deletion as separate Application contracts. Preserve typed IDs across the use case boundary; keep legacy integer parsing and service/error/exception conversion in Platform. Seeded repository parity establishes repository behavior only, not UI or historical-workbook parity.
- For differential SQLite evidence, run the same fixture through each revision's own QtTest repository target when a standalone harness fails before database setup. Assert seeded sibling and unrelated snapshots are nonempty before comparing full rows, row count, and sequence state.

## Phase 2 Calendar delete-all boundary - 2026-09-27

- Keep availability separate from the confirmed destructive operation. The Application use case forwards the availability check and delete command independently; the UI owns confirmation/cancel and feedback. Seeded cross-revision parity should report only repository behavior, including row count and sequence state.

## Phase 2 Calendar repeat-series edit boundary - 2026-09-27

- Validate typed repeat-series edit requests in Application before invoking the port. Keep Platform's validation guard for direct callers, the existing planner and service orchestration in their current layers, and UI warnings/cache invalidation at the UI edge.

## Phase 2 Calendar repeat-series repository parity - 2026-09-28

- For suffix-update parity, seed and pin every row before and after, including unrelated events on the selected date; assert ID order, row count, and `sqlite_sequence`. Exercise the same batch-save fixture against each revision's own repository source closure. When the baseline lacks an unrelated newer API, omit only its incompatible test from the temporary harness and keep the parity fixture byte-for-byte the same.

## Phase 2 Calendar event-by-ID query - 2026-09-28

- Keep the app-less lookup request bounded and typed, with exact identifier forwarding and structured result propagation. Retain legacy numeric conversion and service/error handling in Platform; verify UI failure behavior separately from the Qt-free Application and Platform tests. The Sub Prep date window remains January 1 of the reference year through December 31 of the next year at most.

## F108 - compare repository state, including retained sequence state

A delete-path parity fixture should compare the complete ordered surviving rows and the database sequence alongside removed rows and the final count. Deleting selected events can leave `sqlite_sequence` unchanged; pin that behavior rather than assuming it tracks row count. Build both sides from each revision's own repository source closure and identical seed/request, then limit the claim to that repository transition.

## F109 - make baseline inputs independent of new planners

For repository parity of generated records, pass identical explicit facts to each revision's own repository implementation. Do not let a current-only Application planner manufacture the baseline input. Compare returned IDs in order, every persisted column, seeded unrelated rows, row count, and `sqlite_sequence`; label the result as repository-level parity.

## F110 - keep per-event visibility composable and order-preserving

A Qt-free predicate can compose independent display policies while Qt adapters retain preference loading and Unicode normalization. Keep list filtering at the caller so it can preserve cache order and avoid another materialized projection; verify both existing consumers still apply their separate prefilters and append visible rows in order.

## F111 - distinguish session-bound from legacy-only service construction

To prove a session-bound operation cannot fall back through a compatibility facade, bind it to a closed session while a separate DataService is open, then assert both the result and persisted state. Keep the sessionless compatibility construction tested separately. Report service availability state independently from content-read isolation when they use different ownership rules.

## F112 - isolate the complete CalendarService read surface

Exercise every CalendarService content-read method with a closed bound session and a separately open DataService, then repeat through the legacy-only constructor. Keep writes and deletes out of the read-isolation slice. If MSVC reports an invalid generated-file path in a fresh build, rerun from a short temporary path and report the retry evidence without asserting an unproven root cause.

## F113 - isolate output reads while preserving legacy construction

For operation-scoped output adapters, prove a closed bound session plus a separate open DataService cannot supply fallback content, even when the service still reports available. Repeat through sessionless legacy construction and retain normal adapter regressions, especially established failure handling such as zero student count. Isolate fresh verification builds from repository build caches and clean only generated scratch paths after checking containment.

## F114 - close live Calendar mutation fallbacks

When several rejected operations share a seeded legacy store, check the store immediately after each operation as well as at the end of the sequence; the final state alone can hide which call mutated it. Make a bound session authoritative for availability and each live Next Calendar mutation, while separately preserving DataService-only behavior. Re-run the same independent verifier after strengthening assertion granularity.

## F115 - test the service contract beyond its adapter guard

If an adapter checks availability before calling a service, that does not prove the service method itself cannot fall back when called directly. Test the service with a closed bound session plus an open legacy store, verify every persisted field stays unchanged, and separately preserve the sessionless legacy save path.

## F116 - remove the redundant active status query - 2026-09-28

When a v2 adapter's bound services already provide session-authoritative availability, remove its separate `ApplicationServices::hasOpenDatabase()` check so that adapter does not query legacy open state. Verify the closed-session behavior with the lifecycle contrast and audit the exact production call path; a service's retained `DataService*` and the Workspace adapter remain separate isolation work.

## F117 - keep profile editing app-less without duplicating validation - 2026-09-28

Put validate/update/reload ordering and normalized-value flow in the app-less use case, while leaving prompts, dirty-state handling, and page feedback in the UI. Keep the semantic validator injectable and require a production adapter to map the existing `TeacherValidator` result, including field, severity, and bounded arguments; do not create a second normalization rule set. Keep page integration separate until its session-bound persistence path is ready.

## F118 - label common-input conflict evidence precisely - 2026-09-28

When a checked-in fixture postdates the baseline, run its identical bytes against each revision's own production source closure and assert the same normalized review plan, exact diagnostic, full persisted-state snapshot (including `sqlite_sequence`), and zero writes. Record this as common-input regression evidence, not historical input parity.

## F119 - hash the committed snapshot for handoffs - 2026-09-28

Compute handoff SHA-256 values from a fresh archive of the exact commit and compare the archived files to the commit's Git blobs. The initial F119 handoff listed five values that did not match either the Windows working-tree bytes or the fresh archive; do not attribute such a mismatch to line endings without evidence. The corrected archive hashes and independent build/test results now establish the F119 snapshot.

## F120 - remove the operation edge without callback coupling - 2026-09-28

Keep the existing `ApplicationServices` workspace API and route its implementations to the canonical session plus a shared file-operation helper. Make the compatibility facade resolve current repositories from its session so direct session replacement cannot leave cached pointers dangling. A refresh callback from the new workspace path would retain the dependency being removed; prefer live access and verify both the call graph and facade lifecycle.

## F122 - compare Schedule Import Skip final state without erasing row identity - 2026-09-28

The legacy Skip path can recreate schedule rows, advancing `class_times.id` and `sqlite_sequence` even when meeting values are preserved. Assert consumer-visible meeting order before and after, then compare exact baseline/current final snapshots including IDs and sequences. Do not infer a physical no-op from the user-facing Skip choice; label hand-authored seeded comparisons separately from historical workbook provenance.

## F123 - keep live validation feedback while routing saves through the use case - 2026-09-29

Keep `TeacherInfoPage`'s live `TeacherValidator` feedback, then use the app-less
edit contract as the authoritative save gate. Map the validator result into
bounded application issues and restore it in the form binder so warnings still
allow saves and remain visible after canonical reload. Test through a real
temporary session so a legacy `DataService` fallback cannot mask the
integration.

## F124 - normalize the unassigned teacher sentinel at the application edge - 2026-09-29

Translate the UI's `-1` co-teacher sentinel to an absent typed teacher ID in
the app-less use case. The platform adapter should reload the session-backed
`ClassInfo` and change only its teacher assignment before saving; defaulting
after a failed read can overwrite class details, notes, or schedules. Test the
full persisted class-owned fields and both assignment and unassignment.

## F125 - validate bounded notes before calling the save port - 2026-09-29

Put the existing UTF-16 length check in the app-less save orchestration before
port invocation, while keeping the platform adapter defensive for direct
callers. Exercise the exact limit and oversized no-write behavior through the
use case, then verify the page preserves its manual warning and dirty state.

## F126 - normalize schedule text before typed conversion - 2026-09-29

The class schedule UI and validator accept normalized `h:mm AP` values, while
the strict schedule parser accepts only `HH:mm`. Convert only after the
existing UI validation and normalization, and cover AM/PM, noon, and midnight
at the page boundary. Keep the app contract Qt-free and pass typed minute
values to the session-backed adapter.

## F127 - preserve raw schedule rows in a screen query - 2026-09-29

Use ordered Qt-free raw text rows for editor reads; `ScheduleTime` cannot
represent malformed stored rows and would make the read projection lossy.
Keep class, teacher, and roster read outcomes independent so one failed source
does not discard successful display data. After save, refresh title data from
the query but overlay the just-saved class fields so the title stays current
without reloading the form or marking it dirty.

## F128 - persist the selected schedule slot state without moving its transition - 2026-09-29

The slot-state table is globally keyed by weekday and start time, and removes
an override when the selected state equals the slot default. Keep the view
model's transition choice in the UI; send a typed weekday, minute, selected
state, and default state through the use case so the session adapter can
preserve default deletion and write behavior for all shared toggle callers.

## F129 - keep roster table saves lossless and test the enclosing gate - 2026-09-29

Carry a full ordered roster snapshot through the Qt-free save request, including
every row position, UTF-16 values, and column widths; pass the existing
questionable-name confirmation as an explicit flag. Verify UI boundaries too:
invalid-cell focus, silent autosave failure with dirty state retained, and
class-selection rollback when the session-backed save fails.

## F130 - preserve changed-cell semantics through the platform boundary - 2026-09-29

An empty evaluation change list means write all cells, while a non-empty list
limits persistence to those coordinates. Test both cases at the platform edge:
put a distinct unlisted value in the in-memory matrix, save one listed cell,
then assert the unlisted edit did not overwrite the previously stored value.

## F131 - preserve exact evaluation read keys and separate UI fallback - 2026-09-29

Read evaluation names exactly as stored; do not trim a query key when the
repository lookup is exact. Keep an empty successful result distinct from a
structured read failure in the application boundary, while preserving the
page's existing blank, clean grid for either outcome.

## F132 - keep raw roster reads separate from widget normalization - 2026-09-29

Carry stored column order, widths, every raw row, and UTF-16 values through the
Qt-free read snapshot without applying the widget's 25-row presentation limit.
Let the existing roster model own required-column, name, width, and visible-row
normalization; test the raw adapter limit and UI presentation separately.

## F133 - batch compact ClassesPage navigation inputs - 2026-09-29

Keep requested classes in order when class metadata or its teacher is missing.
A fixed set of batched repository reads preserves raw regular and intensive
schedule strings while removing per-class lookups; assert statement counts
across multiple classes so a moved N+1 loop cannot pass.

## F134 - keep schedule input reads compact and lossless

Route the existing ordered repository batch through a Qt-free application
snapshot and session-backed adapter; do not duplicate SQL or call it a query
optimization. Preserve raw meeting text because the builder's day and time
parsing has asymmetric malformed-value behavior. Keep widget preview, slot
state, and testing-assignment sources separate from this read.

For preview verification, distinguish a model already installed in
`ScheduleWidget` from `ScheduleImportReviewDialog`'s pre-model renders: two
`buildUi()` setters and the `prepare()` preference refresh can read live
schedule data before preview installation. That call order predates F134, so
describe the actual call order instead of claiming the entire dialog setup
bypasses reads.

## F135 - preserve legacy slot-state values at the Application read boundary - 2026-09-29

Read intensive slot-state overrides through the active `DatabaseSession`
repository, not `ScheduleService`'s compatibility fallback. Carry ordered raw
day/start/state text into the widget so malformed or unknown stored strings
retain their existing map behavior; a successful empty snapshot must still
clear overrides, while unavailable or failed reads leave the current map
untouched. Pin the existing warning prefix in the widget regression test, and
keep the typed save command separate from the lossless read projection.

## F136 - keep schedule assignment reads bounded and display-only - 2026-09-29

Continue the ScheduleWidget read boundary with the testing-assignment display
query. The Qt-free snapshot returns only fields needed by the current view;
one ordered joined repository read supplies special-class details without
per-assignment reads. Preserve raw day/start keys. Keep unresolved special
class rows in the snapshot so the widget can retain its warning and skip
behavior at the UI boundary. Verify fixed query count with a small and larger
assignment set. Keep writes and broader view-model or import-review lifetime
work in separate slices.

## 2026-09-29 — Mid-slice handoff

Reusable lesson: when a substantive slice is paused before acceptance, preserve the working tree and make the handoff state explicit: what is implemented, what verification remains, the commit boundary, and the next authorized step. The current F144 continuation details are kept in latest_session_work.md.

## 2026-09-29 — F144 acceptance

Keep the full acceptance set explicit when a partial checkpoint resumes:
verify the new Application and Platform boundaries, the owning page behavior,
and the prior page/query regressions. A build error on one tree is not product
evidence; a fresh short-path build completed the two blocked Platform
regressions without establishing the cause of the earlier C1083.

## 2026-09-30 — aqt checksum sidecar failures

`ChecksumDownloadFailure` indicates aqt could not retrieve the archive checksum sidecar; it is distinct from downloading an archive whose hash fails validation. Do not infer a metadata parser bug from the archive filename alone. When the exact sidecar status is unknown, bounded retries with delay and a longer request timeout can address transient availability while preserving fail-closed checksum verification. Do not add trusted mirrors or disable hash checks without verifying the exact sidecar and its provenance. Keep equivalent macOS release and baseline install paths consistent.

## 2026-09-30 — F145 Testing Class details update

Keep existing-class detail updates separate from create-time schedule
assignment and delete cascades. Preserve the page's roster-first ordering and
test the partial-save state explicitly: roster data can commit before a later
detail update fails. Verify the Application contract, active-session adapter,
page behavior, and prior read-path regressions together; a focused 10/10 pass
does not imply the full Phase 2 gate is closed.

## 2026-09-30 — F146 Testing Class creation

Keep the optional pending weekday/start-time assignment in the same create
operation as class, details, and room persistence; splitting it would lose the
repository transaction's rollback behavior. On a slot conflict, assert all
four affected tables remain unchanged, not only the class row. Build fixture
fixes in a test-only change should be followed by the complete requested
focused run before acceptance.

## 2026-09-30 — F147 Testing Class deletion

When a successful delete changes selection, discard the deleted record's dirty
editor and roster before rebuilding the list. Otherwise the page's ordinary
selection autosave can create the deleted draft as a new class. Keep the
failure path's draft intact. Test the full cascade, sibling preservation, and
rollback after a late SQL failure; the destructive prompt should disclose all
record categories the repository removes.

## 2026-09-30 — F148 Class Details save parity

For common-input save parity, drive the same live page and persisted database
case on the current tree and pinned baseline. A fake save port proves request
mapping, not persistence parity; assert the saved fields, untouched values,
ordered schedules, and visible success state on both revisions. Keep one
successful save separate from validation and conflict parity.

## 2026-09-30 — F149 Class Details conflict query

Keep conflict data raw at the typed Application boundary, and leave warning
wording in the page. The Platform adapter can preserve existing order while
reading directly from the active repository; the save-time service guard still
matters. When the pinned baseline has a different dialog test API, adapt only
the temporary warning observer and keep the same page input and assertions.
On Windows/MSVC, C1083 can be caused by a test object path beyond CMake's
length limit; the F149 short-path retry reduced the path from 265 to 233
characters and passed without a source change.

## 2026-09-30 — F150 typed validation conversion

When a Qt-free policy returns normalized values, the UI adapter must apply
every persisted normalized field when reconstructing the save model, including
hidden fields restored from storage. Seeding whitespace into hidden notes and
activity fields caught an omission that issue-validation tests could not; keep
that database-backed save assertion with the page parity case.

## 2026-09-30 — F151 validation parity selection

Extend validation parity through live regular and intensive malformed
schedule inputs, end-before-start, and duplicate rows. Legacy `QHash` does not
define duplicate-group order, so compare duplicate membership and visible
row-specific behavior semantically. Keep the fresh Application read for
hidden persisted validation fields as a separate next boundary.

## 2026-09-30 — F152 validation-context read selection

Fetch the hidden persisted fields fresh for every save attempt; the page-load
snapshot may be stale. Preserve teacher ID `-1` as unassigned, `0` as invalid,
and exact notes/activity text for the Qt-free policy. Keep the query context
out of the save request so the save adapter continues to reread and preserve
the latest persisted record. On query failure, retain the existing empty
context fallback and downstream validation/conflict/save order.

## 2026-09-30 — F151 validation parity

Use a valid cross-class conflict as a warning trap while testing invalid
schedule input through the real page. Assert visible validation and unchanged
database state on current and baseline; direct query-count behavior belongs in
the current page tests when the shared baseline constructor offers no query
observer. Compare duplicate groups by membership and row feedback, not by the
legacy `QHash` iteration order.

## 2026-09-30 — F152 fresh validation context

Read hidden persisted validation fields immediately before each save; the
load-time display snapshot can be stale. Keep the context separate from the
save request so persistence still rereads current values and the service's
final validation guard remains active. If preserving the old read-error
fallback, test its continued validation/conflict/save order explicitly.

## 2026-09-30 — F153 teacher sentinel parity

Persisted teacher ID `0` changed after page load now has current/baseline page
coverage. The pinned legacy comparison can use an isolated test-only overlay
when the parity harness did not exist at the baseline; verify the production
page still matches its pinned blob. Use a seeded conflict only as a warning
trap, and keep direct query-count claims in current-only tests.

## 2026-09-30 — F154 Class Notes read boundary

Keep the Class Notes read seam separate from its existing save port. A
page-sized projection with independent class and teacher results preserves
loaded text when teacher lookup fails. Leave display formatting and trimming
in the UI, use the active session without DataService fallback, and keep reads
out of refresh/save. Compare visible load/discard behavior on the pinned
baseline; assert query counts only in current tests.

## 2026-09-30 — F155 Co-Teacher selected-class read

Move the selected assignment and title inputs behind a separate read query,
but keep teacher choices and assignment saving on their existing boundaries.
Refresh the selected-class snapshot after a successful assignment and on
discard. Use baseline parity for visible selection/title behavior and keep
read-count assertions current-only. Historical F123 candidate notes must not
be treated as current production state after commit `9f7e736b`.

## 2026-09-30 — F155 parity fixture and F156 choice read

Seed page-parity teachers with valid catalog grade/level pairs so save reaches
its intended post-save assertions; English-only teacher names are valid when
the optional Korean name is empty. For baseline parity, adapt only test calls
when the pinned API differs, verify baseline production blobs, and avoid
query-count claims. Keep the Co-Teacher choice catalogue as a separate read
from its selected-class snapshot because they have different data and refresh
timing.

## 2026-09-30 — F156 Co-Teacher teacher catalogue

Keep a page read projection Qt-free and include only fields consumed by its
view. Read the teacher list from the active repository without a service or
DataService fallback, leaving display sorting in the UI. Cross the Korean and
English fixture sort orders so tests can detect swapping the two selectors.

## 2026-09-30 — F157 Teacher Profile persistence boundary

Keep persistence adapters honest about which failure path a test reaches:
failure-trigger fixtures must pass normal page validation first. Moving the
page save port to the active-session `TeacherRepository` retained the existing
use case and validation policy, while current page tests and pinned-baseline
public-page parity checked save/reload and invalid-write behavior.

## 2026-09-30 — F158 parity and F159 directory reads

Pinned-baseline checks needed temporary Qt metadata and copied-test API
adaptations. Keep those changes in the disposable baseline checkout, restore
the original CMake hash, and verify production blobs remain pinned. When disk
space is limited, reuse the verified baseline cache only after checking the
overlay; make no query-count claim. Keep Native English and GS Team reads
separate because their records and repositories differ. Give each table its
own typed ID; keep both save paths and the later table model/view conversion
out of the read slice.

## 2026-09-30 — F160 GS Team directory read

Use a distinct int-backed GS Team member ID and read from the active session's
repository. Availability can change during leave confirmation, so perform the
typed read after confirmation; classify an unavailable session as silent
`NotFound` and repository failure as a warning. Keep baseline-only Qt and API
adaptations inside the scratch checkout and verify pinned production blobs.

## 2026-09-30 — F161 directory save validation

Keep validation decisions in Qt-free Application while the feature edge
supplies Qt's normalized comparison key and date-validity fact; do not replace
Qt's Unicode/date behavior with an approximate standard-library algorithm.
Choose Unicode collision fixtures from the supported Qt version itself:
Qt 6.12 keeps U+00DF and `ss` distinct, while U+00C4 and U+00E4 compare equal.
For GS Team, keep English and Korean uniqueness sets separate and allow the
same comparison key across those namespaces.

## 2026-09-30 — F162 GS Team directory save

Keep GS Team validation separate from the Native English save policy even
when both pages share a directory UI. Their identities and uniqueness scopes
differ. On a disk-constrained Windows host, a serial focused build in a
separate scratch volume can provide the requested slice evidence; report that
scope precisely and do not imply a full build.

## 2026-09-30 — F163 ClassesPage class-list read selection

Keep the class-list query distinct from `ClassesNavigationSnapshot`: the
snapshot enriches a list supplied by the feature and does not own list
enumeration. A class ID/name projection can migrate open and post-save list
reads while leaving metadata, editors, and other legacy operations intact.

For page parity, prove a save refresh visibly changes class order and keeps
the selected class; a second read or a rename that stays in the same position
does not demonstrate the ordering behavior. Reconstruct pinned source from its
exact commit and compare production blobs before using a scratch baseline; a
directory name or existing build cache is not proof of provenance.

## 2026-09-30 — F164 ClassesPage section visibility read

Keep the grade lookup for Analytics/Evaluations visibility separate from the
subtitle and navigation metadata reads. They have independent failures and
fallbacks. A missing or failed grade currently leaves both sections visible;
preserve that behavior with a narrow typed class-grade read. A failed optional
read should not trigger a legacy service fallback.

A stub-backed visible-tab parity slot is sufficient to compare the tab rule
against the pinned page behavior; a separate real-database harness timed out on
both builds and established no mismatch. Report those checks separately.

## 2026-09-30 — F165 ClassesPage subtitle read acceptance

Keep class details and optional teacher display fields as separate outcomes:
a failed teacher lookup must leave successful class details available to the
formatter. Keep display formatting and localized fallback choices at the UI
edge. The active-session repository projection only needs class grade, level,
regular meeting day/start time, and the teacher fields used by
`preferredDisplayName()`; do not widen the contract to full class or teacher
records. The exact pinned-baseline page subtitle and all 584 production source
blobs matched without a production overlay.

## 2026-09-30 — F166 roster subtitle acceptance

Keep outer-query unavailability separate from inner class-detail failure: the
roster header falls back to classroom name/ID only for the outer failure, while
the formatter still supplies defaults when its class fields fail. A failed
teacher read must retain successful class fields. The active-session query can
be reused by another display consumer without moving `SidebarNodeNaming`
formatting out of the UI. Exact current and pinned-baseline subtitles matched
with no production overlay.

F167 reuses the existing `ClassDetailsPageReadSnapshot` and query while
replacing its remaining service-backed Platform reads. Keep class details,
teacher display name, and roster count as separate outcomes; do not infer a
memory or query-count improvement because the roster repository count method
currently loads the roster before counting.

## 2026-09-30 - F167 class details display read

Use distinct values for English name, romanization, and preferred name in the
adapter fixture so field mapping is observable. Check baseline visible parity
for successful reads and independent teacher failure; record fallback
differences already present in the current UI separately instead of attributing
them to an adapter-only change. A class-info failure currently falls back to
the selected classroom name on the migrated page but to `Unknown Class • No
Teacher` on the pinned baseline. Keep the class, teacher, and roster-count
failure outcomes independent. The current roster count repository reads the
roster before counting, so make no efficiency claim.

## 2026-09-30 - F168 class details save port

Keep the save adapter on the active session's `ClassInfoRepository` and preserve
validation plus fields the editor does not expose, including schedules. The
current focused save, display, and parity targets passed; the common visible
save case also matched the pinned baseline without production overlays. F169
continues the same bounded boundary migration for the Class Notes save port;
preserve trimming and notes validation while requiring an open session.

## 2026-09-30 - F169 Class Notes save adapter

Keep the UTF-16 request limit at the typed boundary, trim both values after Qt
conversion, and run `ClassInfoValidator::validateNotes` before the repository
write. Requiring the open session removes the legacy service's `DataService`
fallback; retain the existing typed error mapping and repository failure text.
The focused fixture checks exact 10,000-unit requests with edge whitespace and
surrogate pairs, plus failed-write preservation of both stored fields.

## 2026-10-01 - F170 roster read adapter

Keep roster snapshot conversion at the Platform edge and use the open
session's `RosterRepository` directly. Preserve all sparse rows, source order,
column widths, and UTF-16 cell contents; the UI applies its own display row
limit and model normalization. The current `RosterEditorWidget` path already
uses the typed read port, so its load, empty, and failed-read slots provide the
integration regression without broadening this slice into roster save.

## 2026-10-01 - F171 roster save adapter

Move the write to the open session's `RosterRepository`, but keep
`RosterValidator` normalization and validation at the Platform adapter because
the typed request is a raw snapshot. Test rejected input by comparing the full
persisted snapshot before and after; exercise repository rollback with an
injected write failure. F172 is the Co-Teacher assignment save port, whose
direct repository path must retain full class validation and regular/intensive
schedule-conflict checks.

## 2026-10-01 - F172 Co-Teacher assignment save port

ClassInfo's teacher details are joined from the selected teacher record, while
the repository persists the teacher ID, class fields, and schedules. Verify
assignment by checking the selected teacher's joined metadata separately from
the unchanged stored class fields; verify unassignment clears joined metadata.
Keep full validation and both schedule-conflict preflights before the
transactional class-info save. F173 pairs the already-migrated slot-state read
with its save port.

## 2026-10-01 - F173 schedule slot-state save port

After moving a widget save port from a feature service to its session
repository, route the widget test double through that same repository. Keep
legacy service doubles only for legacy callers. The repository fake should
apply override updates and default-state deletions to its stored fixture so
reload assertions observe the committed state; cover preservation of unrelated
overrides and failed-write behavior.

## 2026-10-01 - F174 Speaking Evaluation read port

Keep evaluation names exact at the typed query boundary. The current query
allows whitespace-only names, while the repository rejects them as blank; the
Platform adapter therefore preserves a Technical failure for this case. Cover
the mapping explicitly when replacing service delegation with direct reads.

## 2026-10-01 - F175 ScheduleBuilder source port

When a feature service only forwards to a repository, the Platform adapter can
replace the wrapper with that same session repository call without changing
query rules. Keep repository read metrics observable; the Platform tests assert
them as well as the mapped source order and page integration.

## 2026-10-01 - F176 Sub Prep class-details read port

Use `ClassInfoRepository::loadSubPrepClassDetails()` on the active session and
keep the post-read session check: a repository result is invalid if the session
closes while the read is in progress. Preserve the existing teacher fallback
and bounded UTF-8 mapping. F177 continues the same Sub Prep read boundary with
the schedule-summary port.

## 2026-10-01 - F177 Sub Prep schedule-summary read port

Call `ClassInfoRepository::loadSubPrepClassSummaries()` through the active
session and preserve the existing scope checks, no-read empty scope, projection
order and error classification. F178 advances the Sub Prep output boundary to
the operation-scoped print-source port; keep its missing-teacher omission and
zero-count fallback for roster-read failures.

## 2026-10-01 - F178 Sub Prep print-source port

Use the active session's class-info, teacher, and roster repositories directly.
Preserve the selected schedule scope, teacher caching/order, missing-teacher
omission, and count-zero fallback only for roster-count failures. F179 moves the
larger roster-output source; pass the remaining row, cell, and text-byte budgets
to the repository and keep failed reads from returning a partial package.

## 2026-10-01 - F196 Current Campus preference adapter

When a `DataService` object remains available after its database session closes,
test the v2 adapter against the session itself and verify it does not fall back
through the compatibility facade. Keep each preference adapter's own defaults,
coercion, and error behavior while migrating persistence to
`SettingsRepository`; do not broaden a one-key preference slice into the
separate aggregate Personal Details writer.

## 2026-10-01 - F197 visibility preference adapter

When a typed preference save returns `void` and the legacy adapter suppresses
repository failures, test an injected open-session write failure explicitly:
the call remains silent and the previous stored value remains intact. Pair that
with a closed-session case where `DataService` still exists to prove the adapter
checks the active session directly.

F198 is the Personal Details aggregate save boundary. Keep its nine settings in
one `SettingsRepository::saveSettings()` transaction; preserve rollback and
signature conversion as one adapter operation.

## 2026-10-01 - F198 Personal Details aggregate save

Keep the Personal Details nine-key write atomic through the active session's
`SettingsRepository`. A closed-session test should retain a live `DataService`
object and verify the whole seeded bundle after reopening, so an accidental
compatibility-facade fallback cannot hide behind the service's lifetime.

## 2026-10-01 - F199 Personal Display Name read port

Pair the `myInfo/name` read port with the aggregate Personal Details writer
that already owns that key. Verify the typed read port sees the aggregate
writer's value, including UTF-8 and whitespace, while keeping callers unchanged.

## 2026-10-01 - F200 Personal Signature preferences reader

The typed signature-preferences reader consumes three keys owned by the F198
aggregate writer. Keep missing/invalid defaults and mode/font conversion at
the Qt adapter edge; retain the compatibility reader's warning and default
result when repository reads fail.

## 2026-10-01 - F201 Personal Signature Image reader

Keep image lookup, Base64 decoding, and signature-image preparation together
at the adapter boundary. When moving reads to the active session repository,
preserve the warning and empty-result behavior for read errors, plus the
existing empty behavior for missing or corrupt stored images.

## 2026-10-01 - F202 Class Visibility preference

Preserve this preference's special default behavior: missing, invalid, or
failed reads attempt to persist `active_schedule`, while a valid unrecognized
string defaults in memory without being rewritten. The void save port keeps
write failures silent; test a rejected write and the prior value explicitly.
SQLite represented a written invalid `QVariant` as a valid empty string in the
focused path, so tests distinguish missing-key materialization from valid
unsupported values instead of treating the empty string as an invalid variant.

## 2026-10-01 - F203 Evaluation Default Policy preference

When choosing between a one-key typed preference and a multi-format palette
adapter, continue with the smaller typed policy boundary first. Preserve the
distinction between missing/read-error values, which attempt default
materialization, and valid unrecognized values, which default only in memory.

## 2026-10-01 - F204 Class Day Filter Reset policy

Independent scans compared the adjacent one-key class-navigation policy with
the multi-format Custom Color Palette adapter. Continue the small typed
preference sequence; keep the palette's legacy payload formats and broad caller
surface for a later bounded slice.

## 2026-10-01 - F205 Class Selection Reset policy

Complete the neighboring class-navigation reset preferences together while
keeping the typed policy adapters separate. Preserve the difference between
page-leave clearing and application-close retention; the existing Classes Page
tests exercise both policies and their interaction with day-filter state.

## 2026-10-01 - F206 Custom Color Palette adapter

After closing the adjacent class-navigation preference pair, continue with
the existing typed palette boundary. Keep its 16-color normalization and
legacy payload decoding in the Qt adapter, preserve warning behavior for read
and write failures, and migrate only persistence ownership; callers and the
typed ColorUtils contract already use the adapter.

When a UI-shared header consumes a persistence adapter, keep database headers
out of that header: forward-declare `DatabaseSession` and move repository calls
to a `.cpp` owned by the existing QtSql-enabled feature target. This preserves
the UI compile boundary without widening its Qt dependencies.

When a preference reader falls back from a primary key to a legacy key, keep
the legacy value as the successful result even if best-effort migration of that
value to the primary key fails. Check session openness before trying either
key so the compatibility facade cannot supply a closed-session fallback.

## 2026-10-01 - F210 recent workspace history policy

Move deterministic mutation policy behind a Qt-free Application use case while
keeping path normalization, UTF-8 conversion, persistence, database-directory
memory, and menu updates at the controller boundary. Test alias cleanup and
`lastPath` behavior independently, and retain the controller lifecycle test as
an integration check.

## 2026-10-01 - F211 Speaking Evaluation read adapter boundary

The Speaking Evaluation read adapter already has a typed application query;
moving its repository and Qt conversion implementation out of the shared
header is a focused structural slice after F209 moved the save adapter. Keep
query identity validation, canonical IDs, UTF-16 row ordering, active-session
errors, and blank-grid behavior intact.

## 2026-10-01 - F212 upcoming birthday bucketing

Move deterministic date parsing, occurrence selection, and week-bucket policy
into the Qt-free Application layer. Keep locale-aware name ordering and
presentation at the feature boundary, and preserve Sunday week endings, year
rollover, the invalid-reference-date empty result, and the existing February
29 fallback. Add exact UTF-16 display-name preservation to the app-less tests
when feature inputs cross into the standard-library contract.

## 2026-10-01 - F213 default evaluation selection

When a feature path already has typed Application read ports and a Qt-free
selection rule, complete that path end to end before taking an adjacent
controller-policy candidate. Keep calendar schedule/date calculations and
localized display labels at the feature boundary; move only row-content policy
and data reads behind the existing contracts. Preserve the rule that any
non-whitespace evaluation cell makes the current term populated.

## 2026-10-01 - F214 class day-filter policy

Move matching and active-schedule visibility decisions behind the Qt-free
Application boundary while keeping weekday-string adaptation and presentation
in the feature. Preserve trimmed case-folded matching, weekend aliases, the
selected regular/intensive schedule, OR matching, and the rule that
ActiveSchedule excludes classes without entries even when the selected-day set
is empty.

## 2026-10-01 - F215 automatic update startup eligibility

Keep lifecycle and filesystem effects in the controller, and make eligibility
a deterministic Application decision. Preserve the order: pass lifecycle
guards, run one-time cleanup, check configuration/preference/URL, then mark the
one-shot state only when dispatching a forced check. A disabled preference can
be retried after the preference changes. `UpdateService` configuration is
immutable, so cover missing-URL eligibility in the app-less matrix and verify
controller non-dispatch without adding mutable configuration solely for a
same-controller recovery test. Re-read the preference before automatic
prompting.

## 2026-10-01 - F216 skipped update-version policy

Keep numeric parsing and settings/dialog effects at the Qt controller boundary
while moving clear/keep and automatic-prompt suppression decisions into
Application. Preserve the legacy two-part comparison: parsed numeric ordering
decides whether a stored skip is stale, while literal version text decides
whether it matches the latest release. Leading-zero values can parse as the
same version without being exact text matches.

## 2026-10-01 - F217 roster score import

Use the existing typed read query at the feature boundary, derive score rows in
a Qt-free Application use case, and keep table-column discovery and model
updates in the widget. Share the existing Qt-compatible UTF-16 trim policy
instead of maintaining a second whitespace list; retain UI pair matching and
last-write-wins behavior for duplicate imported names.

## 2026-10-01 - F218 Speaking Evaluation page reads

For a page migration, query, port, and navigation-model tests do not prove that
the widget wires selected schedule and visibility preferences into the model.
Keep a page-level integration case that exercises both filter dimensions,
class ordering, and selected-class retention through the migrated read path.

## 2026-10-01 - F219 Schedule Import state preflight

Use the shared Application state validator after the dialog has complete
decisions and current snapshots. Keep the dialog's earlier, more specific
status message and detailed overlap-warning list; the repository must repeat
state validation at apply time because the review snapshot can become stale.
Cover ambiguous targeted Skip alongside unique and targetless Skip so review
readiness matches the repository's exact-match rule.

## 2026-10-02 - F220 Schedule Import plan eligibility

Give intrinsic plan checks a Qt-free Application contract while keeping legacy
plan conversion and localized errors at the feature boundary. Preserve the
validator's existing first-error sequence and keep review-decision validation
as its own tested contract. Add a multi-candidate assertion to prove all
candidate basics are checked before any meeting-pattern or color rule.

## 2026-10-02 - F221 Schedule Import snapshot reads

Use the existing typed schedule-state snapshot as the payload for an
Application read query and active-session Platform adapter. The dialog refresh
also uses this one typed snapshot for projection and conflict labels, avoiding
mixed-source reads while it evaluates the user's resolutions. Preserve class
order by mapping aggregate class details back to the active repository's class
list. Missing sessions and read failures surface explicitly without legacy
fallback, and the repository remains authoritative if state changes after
review.

## 2026-10-02 - F222 Schedule Import resolution choices

Keep control construction in the feature UI while moving existing teacher and
class choice reads onto the typed snapshot. Preserve option ordering and
eligibility behavior, and keep schedule preview and apply-time validation in
their current owners so the read-boundary migration stays isolated.

## 2026-10-02 - F223 Schedule Import matching projection

Reuse the existing Qt-free matching projection for review preparation and
adapt Qt text only at the feature boundary. Preserve the legacy simplified,
case-folded keys and ID ordering while sourcing teacher/class state from one
typed snapshot; include class room number in that snapshot because room
matching is part of the current preview behavior. Keep workbook parsing and
repository apply validation with their existing owners.
When a warning depends on projected choices, assert the actual initial target
IDs before checking the warning; a fake preview can otherwise mask a mismatch
between snapshot matching and conflict reporting.

## 2026-10-02 - F224 Schedule Import review readiness

Let the typed snapshot query own review-time session and repository readiness.
Keep the legacy service lookup for the write operation only, and test a closed
session through the typed failure message, absence of controls, and absence of
legacy preview calls.

## 2026-10-02 - F225 Schedule Import apply contract

Validate action/target-ID shape before dispatching an application write port,
while leaving target existence and current-state validation to the repository
transaction. Test both invalid shape rejection without a port call and valid
existing-teacher dispatch.

## 2026-10-02 - F226 Schedule Import review readiness

Compose the existing decision and state validators behind one Application
boundary, preserving decision-first evaluation. Return both typed decisions
and optional state errors so the UI can keep conflict detail and message
priority without re-reading the snapshot.

## 2026-10-02 - F227 Schedule Import proposed summary

Build review counts from the compact decisions already produced during a
refresh plus scalar diagnostic and cleared-schedule counts. Reconstructing the
full apply request for summary text needlessly copies candidate and time data.
Keep localized wording in the dialog and the applied-result summary on the
apply path.

## 2026-10-02 - F228 Schedule Import cleared-schedule count

Move the derived count onto the typed snapshot and decision boundary, while
preserving the feature's full-parse integer ID matching for selected targets.
Keep zero when a refresh has no snapshot or intensive classes are retained;
assert the failed-refresh summary count so this fallback remains visible in
coverage.

## 2026-10-02 - F229 Schedule Import preview projection

Use Application projection membership and preservation markers to select
review-preview schedules, but retain the dialog's control order and per-control
Skip rows. The projector coalesces by ClassId and orders references for apply;
that order is not the established UI order. Preserve targeted Skip times from
the snapshot when another action shares the ID, and test order, targetless
Skip, incomplete actions, and intensive preservation.

## 2026-10-02 - F230 Schedule Import typed apply handoff

When an Application apply request already exists, the dialog should build and
pass that typed contract directly instead of routing through a legacy plan.
Keep confirmation timing, detailed user-facing policy errors, and legacy
conversion at the persistence boundary under explicit parity coverage.

## 2026-10-02 - F231 Schedule Import decision projection

Derive the compact review-decision request from the typed apply request once
in Application and reuse it for apply eligibility, readiness, and summary.
Keep UI ordering and the class skip cascade visible before projection; test
Unicode conversion, typed targets, and normalized/empty rooms at the boundary.
For the persistence follow-up, confirm dependency direction before routing the
Application contract into repository code; keep fresh-state checks and
transaction guarantees at the active-session write boundary.

## 2026-10-02 - F232 Schedule Import session-bound apply

Keep the typed v2 write path on the active session's repository and out of the
legacy service fallback. Preserve the single repository transaction core and
its fresh-state checks for both typed and v1 plan callers; put any interim
request adapter at the repository boundary rather than duplicating writes or
extending the legacy service with the Application DTO.

## 2026-10-02 - F233 Schedule Import shared apply core accepted

Use the existing typed ApplyRequest as the shared repository-core input and
keep ScheduleImportPlan only at the v1 edge. This removes the v2 plan
round-trip without introducing a second persistence command; both entrypoints
preserve their validated results while sharing fresh-state and transactional
behavior. Direct typed requests need their own malformed-index and
action-target rejection coverage because they bypass the legacy plan edge.

## 2026-10-02 - F234 shared typed apply validation accepted

Keep the same typed ApplyRequest validation at both the UseCase and direct
repository boundary. Validate plan eligibility first, then reject invalid
intensive-mode enum values even on normal schedules, then check teacher target
shape. This closes a boundary mismatch while preserving diagnostic ordering,
localized edge messages, and the v1 ScheduleImportPlan validator.

## 2026-10-02 - F235 exact typed target IDs

Keep typed teacher and class IDs intact through fresh-state comparison. Do not
parse and reserialize the IDs before validation: the typed value `01` must not
select the persisted canonical ID `1`. Convert only at the SQL adapter after
state validation, and cover both teacher and class targets before writes.

## 2026-10-02 - F236 structured Schedule Import failures accepted

Carry structured policy, teacher-target, and fresh-state validation failures
through the typed Repository and Platform path so the dialog can use its
existing issue formatters. Keep SQL/transaction failures message-only and
preserve the legacy plan API. Keep overlap start/end context in its typed
error. A dialog result code alone does not prove it stayed open; show it and
assert visibility before and after the failure.

## 2026-10-02 - F237 Speaking Evaluation validation accepted

Share Qt-free normalization and validation between the save use case and page
feedback, preserving baseline issue locations/messages, focus behavior, and
the questionable Korean-name-length option. Compare both flag settings with
the legacy validator, and test that declining the confirmation preserves saved
data.

## 2026-10-02 - F238 initial setup recovery accepted

Address the explicitly named backup/recovery gap with a Qt-free contract for
preserving, finalizing, and restoring an initial-setup profile replacement.
Keep file operations in Platform and test failure ordering, original-profile
survival, UI messages, and recent-file behavior. Defer Teacher Import typed
apply, whose current Application use case already runs in the repository and
whose production integration is a separate boundary migration.

## 2026-10-02 - F241 custom-column name policy accepted; F242 selected

Move custom-column name admission into the Qt-free Application layer while
keeping exact Qt Unicode comparison at its adapter boundary. Preserve
`QString::simplified()` across all UTF-16 code units and copy code units without
standard-string BOM interpretation; that same lossless adapter protects the
adjacent row move/removal contracts. The next bounded Gate 1 gap is
custom-column removal eligibility, with mutation and layout remaining at the
model/widget boundary.

## 2026-10-02 - F242 custom-column removal eligibility accepted; F243 selected

Reuse F241's normalization and injected Qt case-insensitive comparison for
custom-column removal eligibility, while keeping actual mutation, notifications,
validation, dirty state, and widget effects at their current owners. The paired
scan also found transfer-row mapping/admission; choose the narrower adjacent
custom-column append operation for F243, reusing F241 name admission and leaving
model signals and widget width/layout/selection/autosave at the existing
boundaries.

## 2026-10-02 - F243 custom-column append accepted; F244 selected and started

Reuse F241 admission to append a normalized roster column and one empty cell to
each existing row; preserve width metadata in the Qt-free operation. Keep model
signals and widget layout, selection, and autosave at their current owners. The
paired scan found target-side student transfer preparation as the next cohesive
Application boundary, with source removal and the atomic two-roster save left
in the widget workflow. F244 implementation has started, with independent
acceptance pending.

## 2026-10-02 - F244 roster transfer preparation accepted; F245 selected

Keep roster transfer preparation in Application as a compact mapped-row result
with typed rejection and first-empty-slot decision; leave actual target mutation
and the widget's atomic two-roster workflow in their existing owners. For F245,
move the shared first-unused Korean-name suffix suggestion to Application for
both roster and Speaking Evaluation models. Prefer this reusable cross-feature
rule over the widget-only same-grade target filter; keep duplicate-pair
grouping and the suffix choice UI separate.

## 2026-10-02 - F245 Korean-name suffix policy accepted; F246 selected

Commit `99c95146` moves first-unused suffix selection into a Qt-free
Application policy for both roster and Speaking Evaluation. Project the exact
legacy `StudentNameUtils::baseKoreanName()` and `koreanNameSuffix()` results
through the UI boundary: the validation normalizer does not match the legacy
regular-expression behavior for all Unicode whitespace and malformed UTF-16.
Keep duplicate grouping and suffix UI behavior in place. Move the lossless
QString/UTF-16 adapter to neutral `src/ui/shared` so Speaking Evaluation does
not depend on Roster UI. Fresh independent verification passed four focused
CTest entries and one-owner validation for 1,196 handwritten files.

For F246, select the same-grade transfer-target eligibility filter deferred in
the plan. This is the smaller next boundary: class/roster service access,
display labels, sorting, fullness, menus, and the transfer transaction remain
in the widget; Application receives current and candidate class IDs/grades and
returns eligibility only. The paired scans compared this with extracting
Speaking Evaluation roster-name import planning; keep that as a later option.

## 2026-10-02 - F246 transfer-target eligibility accepted; F247 selected

Keep candidate class-info lookups behind a separate Qt-free ID guard so invalid
and same-class IDs do not trigger service reads. Compare source and candidate
grades only after Qt-compatible trimming, with exact case-sensitive equality.
The widget still owns class/roster reads and errors, labels, ordering, fullness,
menus, and the atomic transfer/save workflow. Independent verification passed
the app-less policy and two focused roster/page targets; it also found the
current UI tests do not exercise eligible-target enumeration for a nonempty
grade. Direct contract coverage does exercise ID and grade decisions.

For F247, extract Speaking Evaluation roster-name import planning, leaving data
reads, warnings, per-cell editability and change application at the page edge.
Preserve first matching case-insensitive roster columns, trimmed legacy pair
keys, source order, duplicate filtering, blank-name-row eligibility, and
unchanged-cell omission. Add both policy cases and a page-level import-action
regression because no dedicated coverage currently exercises this path.

## 2026-10-02 - F247 roster-name import planning accepted; F248 selected

Commit `7021e657` moves deterministic Speaking Evaluation roster-name matching
and blank-row assignments into Qt-free Application. Keep first-match column
lookup, page/model editability checks and change application in the UI adapter.
Preserve the legacy trimmed U+001F pair key, including collisions; the query
uses the same Qt-compatible whitespace helper established by earlier slices.
The page regression verifies mixed-case duplicate headers, imports in source
order, preserves unrelated notes, and reports both successful and repeated
imports. Independent verification passed the standalone planner and page-save
CTest entries with one-owner validation for 1,200 handwritten files. Current
model flags make both name cells editable, so the adapter's partial-editability
branch is preserved but not exercised through the page test.

For F248, extract interactive duplicate-peer row lookup shared by RosterModel
and SpeakingEvalModel. Reuse F247's trimmed UTF-16 pair-key rule where clean,
but preserve the legacy U+001F collision behavior, selected-row exclusion, and
candidate order. Keep column choice and duplicate prompts/actions in their
current owners. Prefer this cross-model boundary over the paired scan's AI
batch eligibility candidate.

## 2026-10-02 - F248 duplicate-peer lookup accepted; F249 selected

The shared lookup can reuse F247's pair-key contract while model adapters retain
their own column selection and UI actions. Independent tests verified ordered
peers and collision compatibility. The next paired scans diverged between a
roster first-empty query and AI-batch eligibility; choose the pure student
eligibility decision with its existing dialog boundary and leave review status,
comment application, and the roster query separate.

## 2026-10-02 - F249 AI-batch eligibility accepted; F250 selected

The dialog can keep localization and row presentation while Application returns
a typed first-failure eligibility reason from simple facts. The two clipboard
failures reproduce as environment clipboard errors but lack a pre-slice baseline
comparison, so record them as unresolved environment limits. For the next
slice, choose the documented shared first-empty roster-row query to remove the
duplicate model/transfer decision; defer the more involved AI comment-review
policy until its legacy length thresholds have a clear shared source.

## 2026-10-02 - F250 row availability accepted; F251 selected

Share row occupancy and first-empty ordering once so RosterModel and transfer
preparation use the same trim rule. Reuse the existing Qt-compatible UTF-16
boundary; do not keep the now-unused model helper. The next AI comment-review
policy should take normalized UTF-16 length as input, retain empty parser status
behavior and warning order, and avoid duplicating the legacy maximum constant.

## 2026-10-02 - F251 AI comment quality accepted; F252 selected

F251 centralizes the preferred 420-character threshold with the prompt builder
and keeps the 450-character hard maximum sourced from the existing domain
constant. Independent x64 Debug verification passed the app-less policy and
three focused dialog functions; prompt wording remained unchanged. For F252,
extract the accepted-comment planning loop, including exact no-op filtering and
overwrite counting, while leaving QString normalization, localized confirmation,
and page/table mutation at the UI edge. Paired scans also proposed moving the
checkbox default rule; defer that presentation-only policy.

## 2026-10-02 - F252 accepted comment plan accepted; F253 selected

F252 moves checked/valid report filtering, unchanged-comment removal, ordered
assignments, and overwrite counting into a Qt-free Application policy. Keep
QString simplification, localized confirmation, accepted-dialog state, and
table mutation at the UI edge. Independent fresh x64 Debug verification passed
the app-less planner and the overwrite confirmation and existing apply-flow
dialog slots. For F253, share the exactly duplicated Did Well/Needs Improvement
section splitter between the AI batch dialog and private-notes editor. Keep its
legacy malformed-input fallback and section whitespace intact; leave joining,
bullet editing, and AI response parsing for separate slices.

## 2026-10-07 - Page and QML projection coverage lessons

When a page-level writer stub reports success, assert the artifact the page
actually owns. The Sub Prep page test verifies its information sheet; roster
PDF rendering remains lower-level coverage because the test stub writes no
roster PDF. Navigation availability guards belong before dirty-page leave
confirmation; the Classes route now has focused coverage for both an empty
open workspace and an unavailable database. Calendar month-grid projection can
be tested by enumerating instantiated QML cells and comparing their event rows
with `CalendarEventModel`; no separate legacy month grid was found, so the
coverage records the current projection contract rather than a historical-view
comparison.

## 2026-10-08 - F384 Calendar Preferences restoration accepted

F384 verifies that Restore Term Defaults stages the selected year's schedules in
the Calendar Preferences editors, checks linked schedules, and disables the
dependent Middle School controls without writing preferences or emitting the
calendar-change signal. Pin the academic year and seed both schools so date and
week expectations remain deterministic; saving is a separate action.
Independent current and pinned-baseline verification passed.

The user requested a stop immediately after the F384 acceptance commit. Phase 2
remains open, and no next slice is selected.


## 2026-10-08 - Staff Directory closed-session navigation gate

When a workspace is closed, each Staff Directory route must be rejected before prompting a dirty page to close. F386 covers both Native English and GS Team routes and checks prompt absence, destination-page absence, and preservation of the current dirty page. This supplements tests for open-session routing and sessions that close during confirmation.


## 2026-10-08 - F387 Calendar Preferences event-reset parity

F387 covers unavailable-session rejection, cancel behavior, failure after the destructive prompt, and successful reset with Calendar cache refresh. Its focused target passes on the pinned F386 production source with only the test source and CMake registration overlaid. Repeated canonical transcripts match; no production files changed.


## 2026-10-08 - F388 class route availability parity

F388 covers Class Details, Class Notes, and student Evaluation navigation with
the database open and closed. Closed-session routes preserve dirty Teacher Info
state without prompting; open-session routes navigate to the requested class
section after one Discard confirmation. The evaluation route selects Winter.
The focused Windows x64 Debug CTest passed 1/1, and direct QtTest emitted six
canonical route/session observations. No production sources changed.


## 2026-10-08 - F389 My Info route gate selected

F389 covers the My Workspace root and its Information, Schedule, and Calendar
route keys with open and closed database sessions. Closed-session dispatch must
preserve the dirty current page without prompting; open-session dispatch must
confirm once and select the requested tab. The second-last Batch 13 position
also triggered bounded Batch 14 discovery: Teacher, Campus Directory, and
Document Catalog route parity are the next candidates; the details are in the
Phase 2 progress log.


## 2026-10-08 - F389 My Info route gate accepted

F389 is accepted on the F388 source pin. Independent focused Windows x64 Debug
build and CTest passed, and direct QtTest verified all eight route/session
rows. Closed-session dispatch preserves the dirty Teacher Info page without
prompting, warning, page creation, or activation; open-session dispatch
selects the requested My Workspace tab after one Discard confirmation. The
canonical transcript SHA-256 is
`4d725cd4826c2913dbe97d49b1d10a4173d09c5f9a488a7634119096fe7e8c7d`.

The user supplied seven MSVC errors in the Teacher Profile Edit persistence
target. Commit `0b128601` uses the shared string-backed `TeacherId` and keeps
canonical positive integer conversion at the platform and UI boundaries. It
updates two existing test sources after the first production repair exposed
stale integer ID usage. The named target and standard all-target build passed
independent build-only verification with zero errors; no test binaries or CTest
ran. After the fix commit, F390 Sub Prep route gate parity became the current
slice. Its matrix covers the sidebar root and supported Notes destination with
open and closed sessions; Batch 14 remained inactive until Batch 13 completed.


## 2026-10-08 - F390 Sub Prep route gate accepted

F390 is accepted on the Teacher Profile Edit build-repair commit. The focused
Sub Prep route test passed 1/1 CTest, and independent direct QtTest verified
four route/session rows with byte-identical JSONL transcripts. Closed-session
root and Notes routes preserve dirty Teacher Info without creating Sub Prep or
prompting. Open routes select Important Information or Notes after one Discard
confirmation. The canonical transcript SHA-256 is
`FF1CCDB4ED143C6B4955254A115EA7DF3AFD000878D5EE6CBAEF4F67F3689179`.

F390 completes Batch 13. Batch 14 is active with F391 Teacher route closed-
session leave-confirmation gate parity selected/current; F392 Campus Directory
and F393 Document Catalog/PDF Viewer route parity remain provisional.


## 2026-10-08 - F391 Teacher route gate selected

The current Teacher route reads the profile before asking the dirty current
page to close. The missing parity case is a valid Teacher route with a closed
database and unsaved Teacher Info; it should return before prompting and
preserve the current profile and notes. Existing tests already cover the open
route and invalid IDs. The two regular-Teacher sidebar origins share this
controller branch; Staff Directory routes remain separate. F392 is Batch 14's
second-last slice, so Batch 15 discovery must begin when F392 starts.


## 2026-10-08 - F391 Teacher route gate accepted

F391 adds the missing closed-session case for a valid Teacher route while a
dirty Teacher Info page is current. The focused target build and CTest passed;
independent direct invocation of the new QtTest case and `git diff --check`
also passed. The case confirms the selected profile and exact dirty notes stay
visible with no prompt or captured Qt warning. Batch 14 now has F392 Campus
Directory route parity selected/current and F393 Document Catalog/PDF Viewer
route parity provisional. Batch 15 bounded discovery starts with F392.


## 2026-10-08 - F392 Campus Directory route parity selected

F392 covers Campus Directory root and section navigation. Local source has no
database-session availability gate: navigation from another page confirms
before entering, each child route selects its matching section, and navigation
within Campus Dashboard keeps the current page without a leave prompt. The
acceptance matrix includes root and child cancellation, the five section
destinations, and root/section actions while the dashboard is already dirty.
Batch 15 discovery at this second-last Batch 14 slice found two distinct
candidates: F394 Classes landing open-session confirmation parity and F395
Campus Dashboard typed save boundary. Both activate after F393; the bounded
discovery record is in the Phase 2 progress log.


## 2026-10-08 - F392 Campus Directory route parity accepted

The focused Campus route target and CTest passed, and independent direct
QtTest verified all ten route rows. Root and child navigation from a dirty
page follows the leave confirmation; the root selects Information, each of
the five child routes selects its matching section, and root/child actions
within Campus Dashboard do not prompt to leave. Batch 14 advances to F393
Document Catalog/PDF Viewer route parity. Batch 15 candidates F394 and F395
remain provisional until F393 completes.


## 2026-10-08 - F393 Document Catalog route parity accepted

F393 adds a controller-level test that clicks a real document leaf in the
Sidebar, then checks cancellation, successful PDF loading, and missing-resource
behavior from a dirty page. The controller resolves content before asking to
leave, so a missing PDF does not discard the current edits; cancellation also
releases the preflight resource lease. The focused target build and CTest passed,
and direct QtTest invocation of all three cases passed. Controller warning
capture was empty; the offscreen size-hints and font-directory setup warnings
occurred before the capture scope. No full suite ran.


## 2026-10-08 - F394 Classes landing route parity selected

F393 completes Batch 14. Batch 15 is active with F394 Classes landing
open-session confirmation parity selected/current and F395 Campus Dashboard
typed save boundary provisional. F394 is the second-last slice in this batch,
so Batch 16 discovery begins as F394 work starts.


## 2026-10-08 - F394 Classes landing route parity accepted

F394 adds open-session confirmation coverage from dirty Teacher Info to the
real Classes landing route. Cancel preserves the source form and does not
create Classes; Discard lands on the empty Classes page without persisting the
draft. Its focused target build, CTest, and two direct QtTest invocations
passed.


## 2026-10-08 - F395 Campus Dashboard typed save boundary accepted

F395 shares a Qt-free CampusDashboardCampusSnapshot between selected-campus
reads and a typed save port, with a Platform adapter delegating to the
existing repository. Save failures retain the dirty draft and stop campus
switch or New Campus transitions. Focused Application, Platform, and page
builds and CTests passed 3/3; direct cases covered the value contract,
canonical repository round-trip, error mapping, and page behavior.


## 2026-10-08 - F396 Staff Directory open-session dirty-exit parity accepted

F396 verifies both production Staff Directory Sidebar routes from dirty Teacher
Info with the workspace open. Real route payloads pass through
NavigationController. Cancel preserves the complete dirty form and does not
create the destination; Discard loads the requested seeded directory without
persisting the edit. The focused build and CTest passed, as did all four direct
QtTest cases. The production controller already met the behavior, so this
slice required test and CMake registration changes only. The next selected
slice is F397; Batch 17 discovery is due when it starts.


## 2026-10-08 - F397 Document Catalog retranslation accepted

F397 showed that MainWindow retranslated catalog labels but preserved only
top-level Sidebar expansion. The shared Sidebar snapshot now captures full
stable key paths recursively and restores all keyed open/closed states across
the rebuild. Tests cover a synthetic deeper folder with an expanded descendant
under a collapsed ancestor and a real MainWindow English/Korean action path
using the shipped catalog. Selection/page state remained unchanged, and no PDF
content was requested or loaded. Focused Sidebar and MainWindow CTests passed
2/2; the two direct QtTest cases passed. Batch 16 advances to F398; Batch 17
discovery is recorded and activates after F398.

### F398 same-path workspace reopen - 2026-10-08

Same-path selection preserves the ordinary successful-open transition: the
coordinator invokes its gateway and clears selection, the FileController
reorders recent history, and MainWindow returns to My Workspace/Schedule. This
decision preserves the existing Phase 2 parity behavior. For regression tests,
establish the initial active workspace
through FileController/coordinator. Opening only through the legacy
ApplicationServices facade leaves the controller’s separate WorkspaceState
closed and does not exercise replacement.

## 2026-10-08 - F399 Close File no-workspace parity accepted

The production Close File QAction applies the current page's dirty decision
before attempting workspace close. A real MainWindow test now covers Cancel
preserving the dirty draft and active UI, then Discard closing through the
workspace coordinator and showing Campus Dashboard Information. In an empty
workspace, entity-dependent database actions may already be disabled; snapshot
their initial state when checking Cancel, while requiring core file actions to
start enabled and all database-backed actions to be disabled after close. The
production route already met the contract, so this slice added test coverage
only.

## 2026-10-08 - F400 Open File dirty-page gate accepted

The production Open File action asks the current page before opening the file
chooser. Page Cancel returns before the chooser and preserves the dirty draft.
Discard reloads the saved page data before the chooser; if the chooser is then
cancelled, the current workspace remains open and the discarded draft stays
discarded. The real MainWindow QAction test covers both decision boundaries with
injected prompt and file-dialog services. This records current behavior and
does not claim legacy parity for draft restoration after chooser cancellation.

## 2026-10-08 - F401 Recent menu selection and missing-path pruning accepted

F401 adds real MainWindow coverage for opening a different existing workspace
from the Recent menu and for selecting a missing recent path. The successful
selection activates the chosen workspace and moves it to the front of recent
history without invoking the Open File chooser. A missing selection warns,
prunes recent and matching last-file history, refreshes the menu, and preserves
the active database session and page. FileController already implemented these
behaviors, so the slice changes tests only. The missing-path case uses a clean
page; this slice does not change the existing dirty-page prompt order. The
focused Ninja fallback target built and CTest passed 1/1 (1.02 s); no full suite
ran.


## 2026-10-08 - F402 MainWindow application-exit confirmation accepted

A real visible MainWindow test exercises the application-exit QCloseEvent via
`QWidget::close()` with an open workspace and dirty Details draft. Cancel rejects
the close and preserves the exact session/path, page, tab, Sidebar selection,
draft, and dirty state; Discard accepts a second close and restores the saved
draft. No production change was needed. The focused Ninja/MSVC/Qt 6.12 target
built and filtered CTest passed 1/1 (0.34 s). No full suite ran; the standard
Visual Studio tree remains blocked before source compilation by the existing
FileTracker/CommonApplicationData issue. Batch 17 advances to F403 after the
F402 commit; the ten Batch 18 candidates activate after F403.


## 2026-10-08 - F403 Dynamic Teacher Sidebar leaf navigation accepted

A real MainWindow integration test uses the production startup refresh to
create Co-Teachers and Korean Teachers leaves, clicks each target, and checks
the emitted teacher ID and stable route keys. For both groups, Cancel preserves
the source Teacher Info page and exact dirty draft; Discard loads the target,
cleans the page, and leaves source persistence unchanged. The workspace session
and path remain active. No production changes were needed. The focused
Ninja/MSVC/Qt 6.12 target built and CTest passed 1/1 (0.52 s); independent
filtered CTest passed 1/1. No full suite ran. F403 is ready to commit; F404 is
the first Batch 18 candidate and activates after the F403 commit.


## 2026-10-08 - F404 Save choice on Open/Close File accepted

F404 adds real MainWindow action coverage for the Save choice on both Open File
and Close File. Open→Save→chooser cancel persists the Details draft, clears
dirty state, and preserves the same workspace/session/path/page/tab/Sidebar.
Close→Save persists the draft, closes the workspace, routes to Campus Dashboard
Information, disables database-backed actions, and remains persisted after the
workspace is reopened. No production changes were needed. Both focused
Ninja/MSVC/Qt 6.12 targets built under VS 18 x64, and filtered CTest passed 2/2.
No full suite ran. Batch 18 continues with F405 queued after the F404 commit.

## 2026-10-08 - F405 MainWindow Save As and Export action integration accepted

F405 is accepted and ready to commit. The target built under VS 18 x64 with
Ninja/MSVC; CTest simple-name filter passed 1/1. Batch 18 remains active, with
F406 queued after the F405 commit.

## 2026-10-08 - F405 committed; F406 Manage Campuses transition selected

F405 is committed as 07dc5864. Its target built under VS 18 x64 with
Ninja/MSVC; CTest simple-name filter passed 1/1.

F406 is selected/current in Batch 18. It covers Cancel and Discard from dirty My
Workspace Details through the real Manage Campuses QAction in an admin MainWindow.
Cancel preserves page/tab, draft, Sidebar, session/path and blocks the transition.
Discard must reach Campus Dashboard Information with matching Sidebar selection,
restore the persisted draft cleanly, and preserve session/path/actions. Set the
Dashboard to a different section before Discard: the action changes Sidebar
selection to `campus_information` but does not reset an existing page section;
`CampusDashboardPage::showInformation()` may be needed. This matrix is provisional;
F406 is not accepted. F407-F413 remain queued.

## 2026-10-08 - F406 Manage Campuses QAction accepted

F406 is accepted and ready to commit. With the real Manage Campuses QAction,
Cancel preserves the dirty Details state and stops the transition; Discard from a
different Dashboard section reaches Campus Dashboard Information, restores the
persisted draft cleanly, and preserves the open session/path/actions. MainWindow
now calls `CampusDashboardPage::showInformation()` after showing the reused
Dashboard, fixing the Sidebar/page mismatch. The focused
`ClassMngrMainWindowManageCampusesParityTests` target built under VS 18 x64 with
Ninja/MSVC; simple-name filtered CTest passed 1/1 with both cases. F407 is queued
after the F406 commit; F408-F413 follow.

## 2026-10-08 - F407 Schedule handoff accepted / ready to commit

F406 is committed as 28b27998. F407 is implementation complete and accepted,
ready to commit; F408 is queued after its commit and F409-F413 follow. Real
Testing Classes/back actions cover standalone Schedule and My Workspace →
Schedule, returning to the correct source page/tab and preserving session/path/
Sidebar. The cell-dialog producer forwards the empty choice list’s natural
non-positive ID plus a specific day/time, and class creation persists the slot.
Cancel preserves dirty Testing Classes state; Discard completes the
source-dependent return. The cell-dialog route now uses `QTest::mouseClick` on the rendered table
viewport, covering the actual `QTableWidget` `cellClicked` connection and
downstream handoff. Focused target
`ClassMngrMainWindowScheduleTestingClassesHandoffParityTests` built with
Ninja/MSVC; CTest passed 1/1 (1.54 s) on 2026-10-08.

## 2026-10-08 - F410 committed / F411 discovery started

F407 is committed as `f639fbd3`; F408 Dynamic Teacher Sidebar
selection/state after retranslation is committed as `9f92b78d`; F409 My
Workspace Sidebar root producer-to-handler integration is committed as
`ee319df2`. Sidebar
restoration now uses the saved stable key path plus teacher ID to restore the
exact duplicate occurrence, falling back to ID-based selection if that
occurrence no longer exists. The focused MainWindow test switches
English↔Korean from both Co-Teachers and Campus Staff → Korean Teachers and
verifies the occurrence, selected ID, expansion, no route event, Teacher Info
identity, dirty manual-save draft and no prompt, delete action, database
session/path, and dynamic teacher display. It also verifies translated group
and internet-type labels while keeping the combo’s stable data and user draft
intact. The focused target built under VS 18 x64; filtered CTest passed 1/1
(1.21 s).

F409 My Workspace Sidebar root producer-to-handler integration is implemented
and accepted. Existing route coverage synthesized `NavigationData` and called
the controller directly, while Sidebar structure coverage selected the root
programmatically; neither proved a real root click reached MainWindow’s
connected handler. The new focused test clicks the rendered root and passively
checks its production payload, then verifies the current My Workspace page,
Schedule tab, root selection, unchanged page instance, and open database
session/path. It built under VS 18 x64 and filtered CTest passed 1/1 (0.37 s).
A possible dirty-cancel selection mismatch remains source-inferred and outside
F409.

F410 Classes Sidebar root integration is implemented and accepted. The new
MainWindow test clicks the rendered Classes root, checks its actual payload
(`Page`, displayed label, `classes` key/route, class ID -1), and verifies the
Classes page, root selection, and unchanged open database session/path. The
first run exposed a production teardown lifetime defect: QObject-owned pages
kept non-owning service pointers but were destroyed after MainWindow's service
member. `MainWindow::~MainWindow()` now deletes `m_pages` while
`ApplicationServices` is alive, preserving normal page hide/teardown behavior.
The focused target built under VS 18 x64 and independent CTest passed 1/1
(0.32 s) after the fix. F410 is committed as `14723973`.

F411 Sub Prep Sidebar root integration is implemented and accepted. The new
MainWindow test clicks the rendered root, verifies its actual `Page` payload,
displayed label, stable `sub_prep` key/route and class ID -1, then checks the
Sub Prep page at Important Information, root selection, and unchanged open
database session/path. Existing route-gate tests retain closed-session and
dirty-page coverage. The focused target rebuilt under VS 18 x64; independent
CTest passed 1/1 (0.41 s), and the direct executable exited normally. F412-F413
remain queued in Batch 18; discover Batch 19 when F412 starts.

## 2026-10-08 - F411 committed / F412 selected; Batch 19 discovery completed

F411 Sub Prep Sidebar root integration is committed as `3e5dbea4`. Its focused
VS 18 x64 Debug target rebuilt and independent CTest passed 1/1 (0.41 s); the
direct executable exited normally. F412 Campus Sidebar root plus section
producer integration is now selected/current. Batch 19 discovery began before
F412 implementation, following the second-last-slice trigger in
`00-Start-Here.md`. Two independent bounded reviews produced eight reconciled
provisional candidates for after F413; they do not establish Phase 2 exhaustion.
The user-modified `latest_session_work.md` and untracked `%SystemDrive%/`
artifact remain untouched.

## 2026-10-08 - F412 Campus Sidebar integration accepted / ready to commit

F412 Campus Sidebar root and section producer-to-handler integration is
implemented and independently accepted. The real MainWindow test QTest-clicks
the rendered root and each of its five sections, verifies each emitted payload,
current Campus Dashboard section, selected Sidebar path, and unchanged open
session/path. The VS 18 x64 Debug target rebuilt; independent filtered CTest
passed 1/1 (0.42 s), with no lingering process. No production change or runtime
defect was needed. F413 Initial Setup success navigation remains queued.

## 2026-10-08 - F412 committed / F413 selected-current

F412 Campus Sidebar root and section integration is committed as `76661791`.
It adds real MainWindow clicks for the Campus root and all five sections, with
payload, page, selection, and session/path assertions; independent focused
CTest passed 1/1 (0.42 s). F413 Initial Setup success navigation from the
empty-state button is now selected/current. Its acceptance discovery is
underway; Batch 19 remains provisional until the final Batch 18 slice completes.

## 2026-10-08 - F413 Initial Setup handoff accepted / ready to commit

F413 exercises the real empty-state setup button in MainWindow, the forwarded
BasePage/PageManager signals, and the accepted InitialSetupWizard result. It
verifies the new profile/session, My Workspace Schedule, `my_workspace`
Sidebar selection, and hidden no-database banner. The VS 18 x64 Debug target
rebuilt; independent filtered CTest passed 1/1 (0.46 s), with no lingering
process. No production change or runtime defect was needed. Batch 19 remains
provisional until F413 is committed and Batch 18 closes.

## 2026-10-08 - F413 committed / Batch 18 complete / F414 selected-current

F413 Initial Setup empty-state handoff is committed as `5d8a941a`, completing
Batch 18. Its focused VS 18 x64 Debug target and independent registered CTest
passed 1/1 (0.46 s). Batch 19 is active with F414 Teacher profile save
preserving the selected duplicate Sidebar occurrence selected/current; F415-F421
follow in discovery order.

## 2026-10-08 - F414 Teacher profile save occurrence restoration accepted

The focused MainWindow regression reproduced the selected duplicate shifting
from Campus Staff → Korean Teachers to Co-Teachers after a successful manual
profile save. The fix captures the selected key path before the Sidebar refresh
and restores it when the saved teacher remains selected. The test verifies the
updated duplicate labels, persisted profile, clean same page, no extra route or
prompt, and stable database session/path. The focused VS 18 x64 Debug target
rebuilt; independent filtered CTest passed 1/1 (1.52 s), and direct QtTest
passed 5/5. No LNK4006 warnings occurred. F414 is accepted and ready to commit;
F415 remains queued until that commit.

## 2026-10-08 - F414 committed / F415 selected-current

F414 Teacher profile save preserving the selected duplicate Sidebar occurrence
is committed as `6fb39b2b`. Its focused target rebuilt, the exact filtered
CTest passed 1/1 (1.52 s), direct QtTest passed 5/5, and no LNK4006 warnings
occurred. Batch 19 continues with F415 Campus Dashboard page-tab-to-Sidebar
synchronization selected/current; source discovery and acceptance definition
are underway. F416-F421 remain queued.

## 2026-10-08 - F415 Campus Dashboard tab handoff accepted / ready to commit

The existing MainWindow/open-session test now QTest-clicks the actual Campus
Dashboard tabs for Information, Address, Directions, Housing, and Maps without
adding a test-side connection. Each `sectionChanged` key matched the page and
Sidebar selection; no extra route event fired, and the same page and database
session/path remained active. The focused VS 18 x64 Debug target rebuilt;
independent filtered CTest passed 1/1 (0.46 s). No LNK4006 warnings occurred.
No production change was needed. F415 is accepted and ready to commit; F416
remains queued until the commit.

## 2026-10-08 - F415 committed / F416 selected-current

F415 Campus Dashboard page-tab-to-Sidebar synchronization is committed as
`f4bc5282`. Its focused target rebuilt and its independent filtered CTest
passed 1/1 (0.46 s), with no LNK4006 warnings and no production change. Batch
19 continues with F416 Document Catalog rendered Sidebar leaf through
MainWindow and viewer selected/current; bounded source discovery is underway.
F417-F421 remain queued.

## 2026-10-09 - F416 Document Catalog MainWindow viewer integration accepted

F416 adds a test-only MainWindow click on a rendered Document Catalog leaf,
covering the production route connection through a Ready PDF viewer. The test
checks the viewer is not instantiated before the click, route and selected
keys, resource reference/path, print/save capability, and absence of
navigation-time modal dialogs or Qt warnings. Independent focused CTest passed
1/1. Keep F417 queued: the user requested stopping after the F416 commit.

## 2026-10-09 - F417 Staff Directory MainWindow integration accepted

The user resumed Phase 2 after F416 and requested commit-per-slice continuation.
F417 adds real MainWindow coverage for both rendered Staff Directory leaves
through the production Sidebar-to-NavigationController connection. It verifies
route payloads, selected keys, current pages, sorted rows, and unchanged
workspace session/path; all four existing open-session cancel/discard cases
remain intact. Executor and independent builds succeeded, and the exact
filtered CTest passed 1/1 for each; no production change was needed. The
acceptance matrix and details are in the Phase 2 progress log. The pre-existing
modification to `latest_session_work.md` and untracked `%SystemDrive%/` entry
remain preserved. F417 is accepted and committed as `d04d9bb0`.

## 2026-10-09 - F417 committed / F418 selected-current

F417's seven-file slice is committed as `d04d9bb0`. It adds real MainWindow
coverage for both rendered Staff Directory leaves and retains all four
open-session cancel/discard cases. Executor and independent focused CTest runs
passed 1/1 each. F418 Schedule Import through MainWindow apply and Sidebar
refresh is now selected/current; F419-F421 remain queued.

## 2026-10-09 - F418 Schedule Import MainWindow integration accepted

F418 extends the real MainWindow Schedule target to exercise the rendered
Schedule Import action through the production dialogs, apply use case, stale
Schedule-page refresh, and teacher Sidebar refresh. The test checks the
persisted Korean teacher/class and Monday/Friday times, matching teacher ID in
the Korean Teachers group, refreshed visible schedule, expected prompts, and
unchanged active page, Sidebar selection, session, and workspace path. The
executor and independent Tester builds succeeded after elevated retries for
the known Visual Studio `ZERO_CHECK` FileTracker access error; both focused
CTest runs passed 1/1, and the independent QtTest run passed 7/7 including
init/cleanup. Qt emitted only missing-font-directory and offscreen
`propagateSizeHints()` notices; the project fonts loaded and no test process
remained. No production change was required, and no full suite ran. F418 is
accepted and ready to commit; F419-F421 remain queued until its commit.

## 2026-10-09 - F418 committed / F419 selected-current

F418 Schedule Import through MainWindow apply and Sidebar refresh is committed
as `ea755736`. The six-file commit contains the real MainWindow import
integration and acceptance records. Executor and independent focused CTest
runs passed 1/1; direct QtTest passed 7/7 including init/cleanup. F419
MainWindow Print/Save Current Page As action capability and enabled state is
selected/current; F420-F421 remain queued.

## 2026-10-09 - F419 MainWindow output action state accepted

F419 extends the real Document Catalog MainWindow integration to check the
Print, Save As, and Print / Export actions from the unsupported Campus
Dashboard through a Ready PDF and back after the viewer is released. The
post-navigation state confirms no database is open. Existing route, resource,
no-modal, and warning assertions remain. Executor and independent focused
CTest runs passed 1/1 each; QtTest passed 3/3 including init/cleanup. The
executor build reported `LNK4075`; its elevated retry succeeded, while the
independent elevated retry had no build warnings. Qt's missing `lib/fonts`
directory notice occurred at runtime, but repository fonts loaded. No
production change was needed; no process remained and no full suite ran. F419
is accepted and ready to commit; F420-F421 remain queued until its commit.

## 2026-10-09 - F419 committed / F420 selected-current

F419 MainWindow Print/Save Current Page As action capability and enabled state
is committed as `e2ad222b`. Its six-file commit covers disabled actions on
Campus Dashboard, enabled actions for the Ready PDF, and disabled actions
after document release, including the no-database end state. Executor and
independent focused CTest runs passed 1/1; QtTest passed 3/3. F420
Class/Schedule save signal to Sidebar action-state refresh is selected/current;
F421 remains queued.


## 2026-10-09 - F420 Class and Schedule save refresh accepted

F420 proves that successful saves through Classes Details and the workspace
Schedule Editor refresh the real Sidebar class actions in MainWindow. Both
action pairs transition from disabled to enabled after the production page
signal; the workspace remains open and the saved class details persist.
Executor and independent focused CTest runs passed 1/1, and direct QtTest
passed 9/9 each. The independent first run caught an overlength fixture
teacher name before either save route ran; after correcting it and retaining
the service error, both routes passed. No production change was needed. Qt
font-directory and offscreen sizing notices remained non-failing; no full suite
ran. F420 is accepted and ready to commit; F421 remains queued.


## 2026-10-09 - F420 committed / F421 selected-current

F420 is committed as 4c10f0d1. Its two MainWindow save paths independently passed focused CTest and QtTest, confirming class action refresh, persistence, and session continuity. F421 Useful Links URL handoff is selected/current. Qt supports capturing the real HTTPS openUrl request with a scoped URL handler; the test will also preserve the no-navigation and Sidebar current-item behavior.


## 2026-10-09 - F421 Useful Links URL handoff accepted

F421 covers all seven rendered HTTPS leaves through the MainWindow Sidebar and captures the real Qt openUrl handoff without launching a browser. It verifies exact destinations, no navigation, unchanged page, cleared selection, and current root/leaf keys. The initial runtime exposed an invalid setUrlHandler method signature and a CTest filter mismatch; both were corrected. Executor and independent CTest passed 1/1, and independent QtTest passed 4/4. Only Qt's system-font-directory notice remained; repository fonts loaded. No production change or full-suite run was needed. F421 is accepted and ready to commit.


## 2026-10-09 - F421 committed / F422 selected-current

F421 Useful Links URL handoff is committed as 27c064e3. The focused target and independent CTest passed 1/1; independent QtTest passed 4/4 for the seven real Sidebar URL handoffs. F422 is selected next: verify both standalone and workspace Schedule pages become stale after a Testing Classes save, then refresh through normal page activation. The test must avoid the Back route that independently marks one page stale.

## 2026-10-09 - F422 Testing Classes schedule refresh accepted

A real Testing Classes rename/save marks both distinct Schedule views stale, and normal page activation refreshes each Testing-mode model to the updated class name. The focused build, exact filtered CTest (1/1), and direct QtTest (10/10) passed independently. No production code changed. The fixture must use the slot's HH:mm storage format; diagnostics must not evaluate expected::error() on success.

## 2026-10-09 - F422 committed / F423 selected

F422 is committed as 08f44ac6. Its real Testing Classes save signal marked both distinct Schedule views stale; normal activation refreshed each Testing-mode view to the renamed class. Independent focused CTest and direct QtTest passed. For F423, the test must observe the already-open Classes page change before clicking its Sidebar route again: that route reloads from the persisted mode and could mask a missing live MainWindow signal connection.

## 2026-10-09 - F423 My Schedule mode handoff accepted

The integration test changes My Workspace Schedule to Intensive through its real button and observes the already-loaded Classes page update before routing to Classes again. This catches the missing-connection case that a route reload could mask by reading the saved preference. Executor and independent focused CTest passed; direct target and selected-case QtTest passed. No production code changed.

## 2026-10-09 - F423 committed / F424 selected

F423 is committed as 34966439. The test proved My Workspace Schedule's Intensive action updated an already-loaded Classes page before route reload; this avoids a false pass from stored-preference initialization. F424 targets the Sidebar Add Class QAction's MainWindow/controller connection and resulting selected Details record, beyond the existing signal-only Sidebar test.

## 2026-10-09 - F424 Add Class context-menu handoff accepted

The test now follows the Sidebar tree context-menu connection into the MainWindow SidebarController and verifies the created class opens in Details. Offscreen QtTest did not produce a context-menu event from a right-button mouse click alone; sending QContextMenuEvent through the viewport exercised the production connection. The existing signal-only test remains useful but cannot prove the handler path. Independent focused checks passed; no production code changed.

## 2026-10-09 - F424 committed / F425 selected

F424 is committed as 3342963b. Offscreen QtTest did not produce a context-menu event from a right-click alone; a viewport QContextMenuEvent exercised the production tree connection and Add Class QAction. F425 will trigger the ActionRegistry Upcoming Birthdays QAction and inspect current-date entries across all three staff directories; direct controller tests do not cover its QAction connection.

## 2026-10-09 - F425 Upcoming Birthdays QAction accepted

The real MainWindow action opens the modal with birthday entries and directory details from all three staff sources, while leaving page, Sidebar, database session/path, prompt queues, and dismissal preference unchanged. Existing controller tests did not cover the QAction connection. The MainWindow case reuses the established teacher-directory persistence path; the first fixture seed attempt did not populate it correctly. Independent focused CTest and QtTest passed. No production code changed.

## 2026-10-09 - F425 committed / F426 selected

F425 is committed as 37588279. The ActionRegistry Upcoming Birthdays QAction displayed seeded current-date entries across three directories; no controller shortcut was used. F426 will isolate the Import Classes QAction-to-file-picker connection with a canceled FakeFileDialogService request, since existing direct-controller tests already cover import apply behavior.

## 2026-10-09 - F426 Class Transfer import QAction accepted

The real Import Classes QAction reaches the file-dialog boundary with the ClassTransfer purpose, active database directory, and JSON filter. A scripted cancellation leaves the workspace unchanged. Existing controller tests already cover successful apply, so this slice isolates the missing QAction-to-controller connection. Independent focused CTest and QtTest passed; no production code changed.

## 2026-10-09 - F426 committed / F427 selected

F426 Class Transfer import QAction is committed as 249d57b11ce327923a6416d72e53e034b53cda3c. Executor and independent exact CTest passed 1/1 each; executor target QtTest passed 6/6 and independent selected-case QtTest passed 3/3. The real action reached the scoped file-dialog boundary and cancellation preserved workspace state. F427 was the current Schedule page Save As/PDF action, distinct from the
FileController profile Save As action that writes .tps files. Batch 21 reviews
started with F427 and surfaced ten provisional candidates after F428; F429 is next.

## 2026-10-09 - F427 Schedule Save As/PDF accepted

The real MainWindow saveCurrentPageAs QAction opens SchedulePrintDialog and the test clicks its Save As button. The fake picker request and real PDF are verified, including QPdfDocument validity and stable page/session/path/prompt state. Executor and independent focused CTest both passed 1/1; direct QtTest passed 5/5 and the selected case passed 3/3. Independent CMake regeneration took 220.7 seconds, then the exact Debug CTest passed; no focused process remains. No production change or full-suite run was needed. F427 is accepted and ready to commit.

Batch 21 was discovered while F427, the second-last known Batch 20 candidate, was current. Two bounded reviews surfaced ten provisional candidates after F428; F429 is recommended next once Batch 20 completes.

## 2026-10-09 - F427 committed / F428 selected

F427 Schedule Save As/PDF output is committed as bbdf10e85ba2c5a61066ed6fd32a7c8993c0f04e. Executor and independent focused CTest passed 1/1 each; direct target QtTest passed 5/5 and the new case passed 3/3. The real MainWindow action and SchedulePrintDialog button produced a valid PDF without changing page/session/path/prompt state. F428 is selected next: explicit cancellation of the separate database profile Save As action.

## 2026-10-09 - F428 canceled profile Save As accepted

The MainWindow cancellation case explicitly queues std::nullopt and triggers the real saveAsFile QAction. It verifies the .tps request and unchanged session/path/page/Sidebar/recent-file settings, with no destination or prompts. Executor and independent focused CTest passed 1/1; target QtTest passed 6/6 and the selected case 3/3. No production code changed; no full suite ran. F428 is accepted and ready to commit.

## 2026-10-09 - F428 committed / F429 selected

F428 canceled database profile Save As is committed as b82bddaa59c57d88f773370e94b3163df9055f33. Executor and independent exact CTest passed 1/1; direct target QtTest passed 6/6 and the selected case passed 3/3. Explicit cancellation preserved the open profile and settings. F429 Document Catalog PDF viewer Save As through MainWindow is selected from Batch 21.

## 2026-10-09 - F429 Document Catalog PDF Save As accepted

The new MainWindow test follows the rendered document leaf to a ready PdfViewerPage, triggers the real saveCurrentPageAs QAction, and verifies the GeneratedPdf save request, byte-identical catalog PDF copy, and QPdfDocument validity. Viewer/content/path/page/Sidebar state remains stable, no database is open, and no external URL is launched. Executor and independent CTest passed 1/1; target QtTest passed 4/4 and the selected case 3/3. One include was fixed and a nonfatal LNK4075 remained. No full suite ran. F429 is accepted and ready to commit.



## 2026-10-09 - F429 committed / F430 selected

F429 Document Catalog viewer Save As is committed as 19f6024d113dda41e7e7a2b41acf27961160462b with the six approved slice paths. Batch 21 remains active, with F430 Schedule Print QAction selected/current.

## 2026-10-09 - F430 acceptance matrix recorded

F430 covers the real MainWindow Print QAction through the Schedule print-options dialog. The test will inspect the Print-mode dialog and reject it before the print service or native printer UI, then assert stable workspace state and no picker or prompt. The focused target and CTest are recorded in the Phase 2 progress log; successful physical printing is outside this slice.



## 2026-10-09 - F430 Schedule Print QAction accepted

The real MainWindow Print QAction entered the Schedule Print options dialog and the test rejected it before printer service/native printer UI. Executor and independent Tester each passed the focused CTest 1/1, direct target QtTest 7/7, and selected case 3/3. Workspace state, action state, and empty picker/prompt queues were verified; no production code or full-suite run. F430 is accepted and ready to commit. F431 is next after the commit.



## 2026-10-09 - F430 committed / F431 selected


F430 is committed as aa7fca3761143a1ee0dce403995063799343b699 with exactly the six approved slice paths. The branch is ahead 15. Executor and independent focused CTest passed 1/1; direct QtTest passed 7/7; the selected case passed 3/3. F431 Import Teachers QAction through MainWindow, including the page-leave gate, is selected from Batch 21.



## 2026-10-09 - F431 acceptance matrix recorded


The real MainWindow Import Teachers QAction is the target. Reuse the existing My Workspace Details dirty-draft fixture to cover both page-leave choices: Cancel preserves the unsaved draft and blocks TeacherImportDialog; Discard restores the saved draft and enters TeacherImportDialog, then the test rejects it before file selection or apply. The acceptance matrix is in the Phase 2 progress log. Implementation has not started.



## 2026-10-09 - F431 Import Teachers QAction accepted


The real MainWindow QAction now has Cancel and Discard gate coverage. Cancel preserved a dirty Details draft and blocked TeacherImportDialog. Discard restored the persisted name and reached the actual dialog, which was rejected before file selection or apply. Executor and independent Tester each passed focused CTest 1/1, target QtTest 6/6, and each new case 3/3. No production/CMake change or full-suite run. F431 is accepted and ready to commit; F432 is next after commit.



## 2026-10-09 - F431 committed / F432 selected


F431 is committed as 2ac08388cf8b28258cefd03fa42de25f43c45891 with the six approved slice paths. Executor and independent focused CTest passed 1/1; target QtTest passed 6/6; each new case passed 3/3. F432 Export Classes QAction through its selection dialog and JSON picker is selected next in Batch 21.



## 2026-10-09 - F432 acceptance matrix recorded


F432 covers the real Export Classes QAction through the class selection dialog and JSON save picker. Seed an assigned teacher/class before MainWindow startup to enable the QAction, select the seeded ID in the actual dialog, then explicitly cancel the fake JSON picker. This verifies request metadata and silent cancellation without duplicating lower-level export serialization coverage. Implementation has not started.



## 2026-10-09 - F432 Export Classes QAction accepted


The real MainWindow Export Classes QAction opened the class selection dialog, selected the seeded teacher-assigned class, and reached the fake JSON save picker. Explicit null cancellation preserved the class/table and workspace state without writing a JSON file. Independent review found classTimes missing from the first snapshot assertions; the executor added size/day/startTime/endTime comparisons and final independent verification passed. Executor and independent focused CTest passed 1/1, target QtTest 7/7, selected case 3/3. No production/CMake change or full-suite run. F432 is accepted; F433 is next after commit.



## 2026-10-09 - F432 committed / F433 selected


F432 is committed as 4bfe3dc27c1c3adbc2ca3824d290cffec7d805c0 with the six approved slice paths. Executor and independent focused CTest passed 1/1, direct target QtTest 7/7, and selected case 3/3 after adding the full classTimes snapshot comparison. F433 New Teacher menu QAction is selected next in Batch 21.



## 2026-10-09 - F433 acceptance matrix recorded


The New Teacher menu QAction currently attempts a blank teacher create, receives required-name validation failure, and shows an Add Teacher warning before any row insert or navigation. F433 will characterize that real MainWindow action path without changing the blank-draft contract; F285 remains deferred pending clarification. The matrix is recorded in the Phase 2 progress log before implementation.



## 2026-10-09 - F433 New Teacher QAction accepted


The real New Teacher QAction currently attempts a blank create and captures the expected Add Teacher warning containing teacher.name.required, with no database row or navigation. This is characterization only; F285 remains deferred. Executor and independent CTest passed 1/1, target QtTest 8/8, selected case 3/3. No production/CMake change or full-suite run. F433 is accepted; F434 is next after commit.

## 2026-10-09 - F433 committed; F434 selected

F433 committed as b60c8025c937d8080395479b86dc30b84c75f160 (Phase2 - Cover New Teacher QAction validation warning (F433)); branch is ahead by 18. The commit contains the approved test plus five Phase 2 documentation paths. F434 Delete Teacher QAction confirmation through MainWindow is accepted and ready to commit; F435-F438 remain provisional. latest_session_work.md and unrelated %SystemDrive%/ remain outside slice commits.


## 2026-10-09 - F434 selection and acceptance matrix

Read-only discovery traced Delete Teacher QAction through SidebarController, the real RecordSelectionDialog, destructive confirmation, and repository deletion. F434 will automate the real chooser to select one seeded teacher and reject the fake destructive confirmation, then assert prompt details, retained teacher/survivor data, sidebar state, and stable MyWorkspace/session state. Target: ClassMngrMainWindowTeacherSidebarNavigationParityTests; exact CTest target matches. This covers the MainWindow action path; direct-controller tests already cover lower-level branches. Matrix is recorded before implementation.


## 2026-10-09 - F434 Delete Teacher QAction cancellation accepted

The real MainWindow action and chooser reached the destructive Delete Teacher confirmation; rejecting it preserved the target and survivor records, sidebar rows, MyWorkspace page/widget/selection, session, and path, with no extra prompt. The test includes a five-second modal watchdog and claims cancellation only. Executor and independent Tester passed focused target build, exact Debug CTest 1/1, direct target QtTest 6/6, and selected case 3/3. Executor used Ninja Debug after VS FileTracker errors; independent VS target build passed without retry. No production/CMake change or full-suite run. F434 is committed as 3fb5241347d14c2d9dfa94b5a25a6742d6ba28df; branch is ahead by 19.


## 2026-10-09 - F434 committed; F435 selected

F434 committed as 3fb5241347d14c2d9dfa94b5a25a6742d6ba28df (Phase2 - Cover Delete Teacher QAction cancellation (F434)); branch is ahead by 19. F435 Empty-state Open/New Profile button handoff through Banner, PageManager, and MainWindow is accepted and ready to commit. F436 Invalid UTF-8 document resource references is next after commit; F437-F438 remain provisional. latest_session_work.md and unrelated %SystemDrive%/ remain outside slice commits.


## 2026-10-09 - F435 Open/New Profile matrix

Explorer traced BasePage banner signals through PageManager to MainWindow QAction triggers and FileController. F435 will add separate Open and New success cases to the existing empty-state target. Open loads a seeded temporary profile through the TeacherProfile open picker; New creates a profile at a unique nonexistent temporary path through the TeacherProfile save picker. Both verify signal/action/picker handoff and loaded MyWorkspace Schedule state; New stays separate from Initial Setup. Build target and exact CTest: ClassMngrMainWindowInitialSetupEmptyStateNavigationTests. Matrix was recorded before implementation.


## 2026-10-09 - F435 banner Open/New Profile accepted

The actual empty-state Open and New Profile buttons traversed BasePage, PageManager, the matching MainWindow QAction, and the expected TeacherProfile file picker. Open consumed a seeded temp profile; New created/opened one at a fresh nonexistent temp path. Both reached MyWorkspace Schedule, selected the expected sidebar route, hid the banner, and avoided Initial Setup/prompt/opposite picker. F413 remains separate. Executor and independent Tester passed focused build, exact Debug CTest 1/1, full target QtTest 5/5, and each new case 3/3. No production/CMake change or full-suite run. F435 is committed as 998565115361bdd301f1d06ecc4beb2da7a519b9; branch is ahead by 20.


## 2026-10-09 - F435 committed; F436 selected

F435 committed as 998565115361bdd301f1d06ecc4beb2da7a519b9 (Phase2 - Cover Empty-state Open/New Profile button handoff (F435)); branch is ahead by 20. F436 Invalid UTF-8 document resource references is accepted and ready to commit. F437 is next after commit; F438 remains provisional. latest_session_work.md and unrelated %SystemDrive%/ remain outside slice commits.


## 2026-10-09 - F436 invalid UTF-8 matrix

Explorer and independent contract review support treating invalid UTF-8 as malformed input: InvalidInput, nonrecoverable, while NotFound remains for valid missing resources. Strict validation belongs at the resource-port boundary before path conversion and lease acquisition, covering primary and optional export references. Tests will preserve raw malformed bytes and assert the pack stays unmounted. Exact target/CTest: ClassMngrNextPlatformDocumentContentResourcePortTests. Matrix was recorded before implementation.


## 2026-10-09 - F436 invalid UTF-8 accepted

The port now rejects malformed UTF-8 before path conversion and resource-pack acquisition as nonrecoverable InvalidInput for both primary and export references. The focused test covers invalid continuation, truncation, overlong, surrogate, out-of-range, and standalone continuation bytes, with valid missing-resource behavior still NotFound. Executor and independent Tester passed the Ninja target build, exact CTest 1/1, full target QtTest 9/9, and selected case 3/3. No full-suite run. F436 is committed as c19e247f8066b546bfb71e9177e2413123309112; branch is ahead by 21.


## 2026-10-09 - F436 committed; F437 selected

F436 committed as c19e247f8066b546bfb71e9177e2413123309112 (Phase2 - Reject invalid UTF-8 document references (F436)); branch is ahead by 21. F437 Report worker event-post failure with a zero-capacity queue is accepted and ready to commit. F438 Optional typed occurrence IDs during repeat-series creation is selected/current, with read-only context discovery underway. Batch 21 remains active through F438; Batch 22 remains inactive.


## 2026-10-09 - F437 report worker event-post failure matrix

A zero-capacity ReportJobEventQueue rejects the worker terminal Failed event with Conflict. The bounded case uses an immediate failing callback, then checks lastResult preserves the post error, queue is empty, worker exits and joins, and coordinator remains Running without a pumped event. This follows the analogous Import worker case. Target/CTest: ClassMngrNextPlatformQtJobWorkerTests. Matrix was recorded before implementation; final implementation and independent verification passed. Batch 22 discovery is documented and inactive until Batch 21 completes.


## 2026-10-09 - Batch 22 discovery at F437

Two independent bounded reviews surfaced eight provisional MainWindow/worker integration candidates after F436, with evidence and targets recorded in the Phase 2 progress log. Batch 21 remains active with F438 current; Batch 22 activates after F438 commits. Same-path open remains unselected pending contract definition; successful New Teacher remains deferred under F285.


## 2026-10-09 - F437 report worker terminal-post rejection accepted

An immediate report failure with zero queue capacity rejects the terminal Failed event as Conflict. Worker lastResult retains the post error, the worker exits and joins, the queue is empty, pump consumes zero, and coordinator remains Running because no event was delivered. Executor and independent Tester passed the final Ninja build, exact CTest 1/1, target QtTest 12/12, and selected case 3/3. VS FileTracker blocked rebuilds in the other tree; final Ninja build had no warnings. No production/CMake change or full-suite run. F437 is committed as f355a1aa65d63bbf18ddeda3e8cfa7ff76c985d7; branch is ahead by 22.


## 2026-10-09 - F437 committed; F438 selected

F437 committed as f355a1aa65d63bbf18ddeda3e8cfa7ff76c985d7 (Phase2 - Cover Report worker terminal event-post failure (F437)); branch is ahead by 22. F438 Optional typed occurrence IDs during repeat-series creation is current; create-only acceptance matrix is recorded and implementation is pending. Batch 22 is discovered with eight provisional candidates and remains inactive until F438 commits.


## 2026-10-09 - F438 occurrence-ID matrix

A present CalendarEventId means update in the generic save request; repeat-series creation is create-only. The normal planner clears seed IDs, and calendar import rejects supplied IDs. F438 will reject every present occurrence ID as nonrecoverable InvalidInput before persistence, protecting an existing row and preventing partial series inserts. An integration test will seed a row, submit its ID on a later series occurrence, and verify the request fails, stored row remains unchanged, and count is stable; ID-less series creation stays covered. Target/CTest: ClassMngrNextPlatformApplicationServicesCalendarEventPortTests. Matrix recorded before implementation. Batch 22 remains inactive until F438 commits.


## 2026-10-09 - F438 repeat-series create-only IDs accepted

Series creation now rejects every occurrence with a supplied CalendarEventId as nonrecoverable InvalidInput during request validation, before persistence. A focused integration regression seeds a standalone event and supplies its ID on the second occurrence; both request and adapter return the validation error, all stored row fields and repeatSeriesId are unchanged, and row count remains one. Existing ID-less generated series creation remains covered. Executor and independent Tester passed the Ninja Debug target build, exact CTest 1/1, target QtTest 55/55, and selected case 3/3, with no compiler warnings. No full suite ran. F438 is accepted and ready to commit; after that commit Batch 21 completes and Batch 22 starts at F439 Delete Teacher confirmation success.


## 2026-10-09 - F438 committed; F439 selected

F438 committed as 0c2ceca6136a962f41130f52975bbab7315cd465 (Phase2 - Reject existing IDs in repeat-series creation (F438)); branch is ahead by 23. The exact seven approved paths were committed after the progress-log header path was corrected; diff checks passed. latest_session_work.md and unrelated %SystemDrive%/ remain outside the commit. Batch 21 is complete. Batch 22 is active with F439 Accept Delete Teacher confirmation success selected/current; bounded context discovery is underway. The remaining six Batch 22 candidates are provisional.


## 2026-10-09 - F439 MainWindow Delete Teacher success matrix

F439 will add a focused MainWindow success case beside F434 in mainwindow_teacher_sidebar_navigation_parity_tests.cpp. It will begin on MyWorkspace with no teacher sidebar row selected, create two unassigned teachers, trigger the real Delete Teacher QAction, select the target in the actual chooser using the established QTimer + five-second watchdog, and script PromptChoice::Destructive. Acceptance checks the confirmation request is correct and consumed, no warning is shown, only the target teacher disappears from repository/sidebar, the survivor is unchanged, and MyWorkspace page/widget plus session/path stay active. It does not exercise teacher deletion while a TeacherInfo page is active or class-assignment cleanup. Target/CTest: ClassMngrMainWindowTeacherSidebarNavigationParityTests. Matrix is recorded before implementation; no implementation has started.


## 2026-10-09 - F439 MainWindow Delete Teacher accepted

The F439 success case reuses the real MainWindow QAction and chooser. The target teacher was deleted from the repository and sidebar after the destructive confirmation; the unassigned survivor snapshot and leaf remained unchanged. No teacher row was selected, and MyWorkspace, the page/widget, service, database session, and path remained stable. The prompt was consumed with no extra warning/message. Executor and independent Tester passed the Ninja Debug target build, exact CTest 1/1, full target QtTest 7/7, and selected case 3/3. No compiler warnings; Qt offscreen/font notices only. No full suite or production/CMake change. F439 is accepted and ready to commit; F440 Export Classes JSON completion follows after commit.


## 2026-10-09 - F439 committed; F440 selected

F439 committed as a0c50d2dd37de11a4bfa91cfea044822cba7269f (Phase2 - Cover Delete Teacher QAction confirmation success (F439)); branch is ahead by 24. Only the test file and six approved documentation paths were committed; diff checks passed. latest_session_work.md and unrelated %SystemDrive%/ stay excluded. Batch 22 is active with F440 successful Export Classes JSON output selected/current for bounded discovery; F441-F446 remain provisional.


## 2026-10-09 - F440 successful Export Classes JSON matrix

F440 will add a success case beside F432’s picker cancellation in mainwindow_close_file_parity_tests.cpp. Trigger the real QAction and reuse the observer with its five-second modal watchdog; select exactly one of two seeded classes, then return a temporary .json path from FakeFileDialogService. Verify the saved JSON envelope (ClassMngr Classes, version 1, valid UTC export timestamp), one selected class with its class info and linked exported teacher, and absence of the unselected class. Assert the success information prompt carries count/path and no warning, while MyWorkspace, database session/path, and persisted classes stay unchanged. Avoid asserting a fixed timestamp or serializing DB IDs into generated keys; codec tests already cover full payload parity. Exact target/CTest: ClassMngrMainWindowCloseFileParityTests. Matrix recorded before implementation.


## 2026-10-09 - F440 Export Classes JSON success accepted

The F440 case exercised the real QAction, actual ClassExportDialog and JSON save path. It listed two classes, selected only the target, and verified the saved package metadata, UTC timestamp, target class information, linked teacher profile, and absence of the unselected class. The Export Classes information prompt reported count and output path without warnings. Database class names/count/rows/info, MyWorkspace and page identity, session/path remained unchanged. Executor and independent Tester passed target build, exact CTest 1/1, QtTest 9/9, and selected case 3/3. No compiler warnings; Qt font/offscreen notices only. No full suite or production/CMake change. F440 is accepted and ready to commit; F441 Import Classes apply follows.


## 2026-10-09 - F440 committed; F441 selected

F440 committed as 01d1559caae48eddcda739f4ea6f30dba8667e24 (Phase2 - Cover Export Classes JSON output (F440)); branch is ahead by 25. The exact six approved paths were committed; source changes were test-only and diff checks passed. latest_session_work.md and unrelated %SystemDrive%/ remain excluded. Batch 22 is active with F441 Import Classes QAction apply selected/current for bounded context discovery; F442-F446 remain provisional.


## 2026-10-09 - F441 Import Classes success matrix

F441 will exercise the real MainWindow Import Classes QAction through picker, review, and apply. Use an empty destination and one valid package class with no package teachers/empty teacher_ref; this keeps Import Teachers and replacement/update behavior out of scope. Script the JSON file picker and accept the real ClassImportDialog after confirming Create is selected, using timer automation plus a five-second watchdog. Assert one class with expected ClassInfo, no teachers and teacherId -1, no replacement/skip, an information summary for Created 1/replaced 0/skipped 0, and no warning. The Classes page should show the imported class selected in Details with the Classes sidebar route, while session/path remain stable. Target/CTest: ClassMngrMainWindowCloseFileParityTests. Matrix is recorded before implementation.


## 2026-10-09 - F441 Import Classes MainWindow apply accepted

The F441 test imported a valid one-class, no-teacher package through the actual QAction, JSON picker, review dialog, Create selection, and Apply button. The empty destination now contains one class with its complete expected ClassInfo and no teachers; the class remains unassigned. The exact completion summary is Created 1/replaced 0/skipped 0. The Classes page shows the imported ID in Details, sidebar route is classes, and session/path remain stable. Executor and independent Tester passed the focused target build, CTest 1/1, QtTest 10/10, and selected case 3/3. No compiler warnings; Qt font/offscreen notices only. No full suite or production/CMake change. F441 is accepted and ready to commit; F442 Import Teachers QAction apply follows.


## 2026-10-09 - F441 committed; F442 selected

F441 committed as 75a559ae7bad175cba106d0377bcf59c506cd247 (Phase2 - Cover Import Classes QAction apply success (F441)); branch is ahead by 26. The exact six approved paths were committed; source change was test-only and diff checks passed. latest_session_work.md and unrelated %SystemDrive%/ remain excluded. Batch 22 is active with F442 Import Teachers QAction apply selected/current for bounded context discovery; F443-F446 remain provisional.


## 2026-10-09 - F442 Import Teachers QAction apply matrix

F442 will use the known checked-in sectioned_review.xlsx fixture and an empty destination so the path exercises only creates, not matching/update behavior. Trigger the actual MainWindow Import Teachers QAction, browse via the fake file picker, wait for async validation, set M1 candidate 0 / M2 None / H1 All, then accept the real TeacherImportDialog. The fixture plan imports Korean Hong and Park, Native English Alex, and GS Taylor (2/1/1). Assert one browse request, enabled Valid File state, created counts with zero updated/unchanged, refreshed Korean sidebar entries, exact information summary/no warning or date confirmation, and stable MyWorkspace/session/path. Use the 15-second bounded modal/workbook-validation watchdog. Target/CTest: ClassMngrMainWindowManageCampusesParityTests. Matrix recorded before implementation.


## 2026-10-09 - F442 Import Teachers success accepted; pause after commit

F442 drove the real Import Teachers QAction, Browse picker, asynchronous workbook validation, review choices, and apply path from a fresh database. The checked-in workbook with M1 candidate 0 / M2 None / H1 All created Hong and Park, Alex, and Taylor (2 Korean, 1 Native English, 1 GS), with zero updates/unchanged; the Korean sidebar refreshed and the exact category summary was shown. No warning or date-confirmation prompt appeared, and MyWorkspace/session/path remained stable. Executor and independent Tester passed target build, exact CTest 1/1, target QtTest 7/7, and selected case 3/3. No compiler warnings; Qt font/offscreen notices only. No full suite or production/CMake change. F442 is accepted and ready to commit. Per user request, pause after its commit; F443 Delete Class QAction is next on resume and has not started.


## 2026-10-09 - F442 committed; user resumed at F443

F442 committed as 8cde28263d3c89cc5f3f610d031a1a536ad183d4 (Phase2 - Cover Import Teachers QAction apply success (F442)); branch is ahead by 27. Only the six approved paths were committed; source change was test-only and diff checks passed. latest_session_work.md and unrelated %SystemDrive%/ remain excluded. After the user-requested pause, work resumed at F443 Delete Class QAction; bounded discovery is underway. Batch 22 remains active and F444-F446 provisional.


## 2026-10-09 - F443 Delete Class MainWindow success matrix

F443 will add the missing real MainWindow QAction success route in mainwindow_schedule_testing_classes_handoff_parity_tests.cpp. Start with two unassigned classes, target selected/open in a clean Classes Details page, and target ClassInfo plus a schedule row. Drive the real class chooser with a five-second watchdog and accept the Delete Class confirmation. Verify target/class-info/schedule removal, sibling data preservation and fallback to the sibling in Details, Classes sidebar route, stable session/path, and no warning or unsaved prompt. Keep teacher assignments out of scope. The lower-level controller suite already covers cancellation and success/fallback. Target/CTest: ClassMngrMainWindowScheduleTestingClassesHandoffParityTests. Matrix recorded before implementation.


## 2026-10-09 - F443 Delete Class MainWindow success accepted

F443 committed as `1c03b326567cf52d808bc4c54b7a5e77021bb7bf`; branch is ahead by 28.

The real MainWindow Delete Class QAction and chooser deleted the target after the destructive prompt. Its class, info, and schedule rows were removed; the sibling's info stayed unchanged and it became active in Details. The Classes page/sidebar route and database session/path remained stable, with no warning or unsaved-change prompt. Executor and independent Tester passed target build, exact CTest 1/1, direct target QtTest 12 passes (10 cases plus setup/cleanup), and selected case 3/3. No compiler warnings; Qt font/offscreen notices only. No full suite or production/CMake change. F443 is accepted and ready to commit; F444 successful Open File QAction replacement follows.

## 2026-10-09 - F444 Open File replacement acceptance review

F444 committed as `8a21da618870ba4308415aaf5927fa1393af6e97`; branch is ahead by 29.

Two independent reviews confirmed F444 covers successful replacement of an already-open clean profile with a different profile, which is distinct from F435's empty-state banner handoff and the existing Open File cancellation tests. Acceptance is a real QAction and Teacher Profile picker transition from seeded profile A, initially on My Workspace Schedule, to distinct profile B, verifying the chooser request, target path and persisted data, My Workspace Schedule and Sidebar selection, and no warning or unsaved prompt. The existing `DatabaseSession` is reused in place, so pointer identity is not an assertion. Same-path opening, dirty replacement choices, and load failures stay out of scope. The focused class/target is `MainWindowOpenFileParityTests` / `ClassMngrMainWindowOpenFileParityTests`.

F444 is accepted and ready to commit. The focused target build passed without compiler warnings; the selected QtTest slot passed 3/3 functions (setup, test, cleanup), and exact filtered CTest passed 1/1. The final source review approved the Schedule starting state and assertions. Independent Tester could not inspect or run commands because process creation failed with `helper_unknown_error: setup refresh had errors`. One missing Qt font-directory runtime warning; no full suite.

## 2026-10-09 - F445 Save QAction persistence acceptance review

F445 committed as `d9180f1c465976dfdd707382a1e615108aed9387`; branch is ahead by 30.

F445 covers the MainWindow Save QAction commit effect, a distinct integration from service-level persistence coverage. Acceptance is a clean, file-backed profile already open on My Workspace Schedule with a current path, an explicit active-connection transaction containing a distinctive setting value, and the real Save QAction. Verify the value after persistence through a fresh connection/reopen, with path/page/sidebar stable and no Save As picker, warning, or unsaved prompt. An explicit transaction is necessary because an ordinary setting write auto-commits. Save As and commit-failure/error-reporting behavior stay out of scope. The local source map identifies `MainWindowSaveAsExportParityTests` / `ClassMngrMainWindowSaveAsExportParityTests`; the separate scope review used a default-branch snapshot after local process setup failed. F445 is accepted and ready to commit; F446 remains provisional.

F445 verification passed: target build without compiler warnings, selected QtTest 3/3 functions, full target QtTest 8/8 functions, and exact filtered CTest 1/1. Independent source review approved the transaction, real QAction, fresh-connection readback, and UI-state assertions. `SettingsService::save()` stalled before the action, so the fixture stages the unique setting with a prepared query on the same active connection; Save commits it and fresh `ApplicationServices` reads it. One missing Qt font-directory runtime warning; no full suite or production/CMake changes.

## 2026-10-09 - F446 Close-confirmation Save acceptance review

F446 committed as `4b34a3b8a15a062377a245607228097fb43ee46b`; branch is ahead by 31.

F446 is distinct from F445: it tests the Save decision inside `MainWindow::closeEvent()`, not the File → Save QAction. In the existing Manual Save My Details fixture, persist a known baseline personal name, edit it to a distinct draft name, script the fake unsaved-changes prompt as Save, and close the window. Verify the choice was issued, close was accepted with the window hidden and no second prompt, then reopen via fresh `ApplicationServices` and verify the exact draft replaced the baseline. Manual mode avoids autosave races. The current Cancel/Discard case remains; Save As, save failure, File → Save details, and unrelated fields are out of scope. Local source evidence maps the close path through PageManager to current-page `saveChanges()` and My Details `saveMyInfoInternal()`; target is `MainWindowExitConfirmationParityTests` / `ClassMngrMainWindowExitConfirmationParityTests`. A second scope review relied on the supplied plan excerpt due local source-access failure. F446 is accepted and ready to commit.

F446 verification passed: target build without compiler warnings, selected QtTest 3 pass incidents (setup, slot, cleanup), full target QtTest 4 pass incidents (two slots, setup, cleanup), and exact filtered CTest 1/1. Independent source re-review approved the final test. One Qt font-directory warning; no full suite or production/CMake changes. The first wrapped CTest regex invocation matched no tests because cmd.exe retained quotes; rerunning with the regex passed 1/1.

## 2026-10-09 - F447 New Class QAction acceptance review

F447 committed as `d5b130bd0558146185ebf4cdeab885bde6956fec`; branch is ahead by 32.

Two independent local reviews identified the top-level New Class QAction as a distinct MainWindow wiring gap. Existing context-menu coverage tests the same `addClass()` handler through a different Sidebar action. Acceptance is a real `window.actions().newClass` trigger from a clean open profile, followed by verification that one new persisted class is selected on Details, Classes is selected in the Sidebar, the session/path stay stable, and no warning or prompt appears. Failure paths, dirty-page confirmation, no-database behavior, and unrelated fields are excluded. Focused class/target: `MainWindowClassesSidebarRootNavigationTests` / `ClassMngrMainWindowClassesSidebarRootNavigationTests`. F447 is committed as `d5b130bd0558146185ebf4cdeab885bde6956fec`; creation/read failures remain deferred under F298.

F447 verification passed: target build without compiler warnings, selected QtTest 3 pass incidents (setup, slot, cleanup), full target QtTest 5 pass incidents (three slots, setup, cleanup), and exact filtered CTest 1/1. Independent source review approved the action wiring, count and persisted-ID assertion, Details route, and Sidebar/session/path checks. One missing Qt font-directory warning and offscreen `raise()`/keyboard-grab notices occurred; tests passed. No full project suite or production/CMake changes.

## 2026-10-09 - F448 New File QAction open-profile acceptance review

Two independent local reviews found that F435 exercises New File only from the no-database state, while F444 replaces an open profile through Open File. The MainWindow New File QAction has no successful replacement test for an already-open profile; lower-level lifecycle tests do not cover this UI route.

The acceptance matrix starts with a clean file-backed profile A on My Workspace Schedule, selects a unique nonexistent `.tps` destination B, and triggers the real `window.actions().newFile`. It verifies the picker uses the active profile directory, B is created and active with an open session, A remains on disk with its seeded name and campus unchanged, the Schedule/Sidebar route is correct, and no prompt, warning, or modal remains. Session pointer identity is excluded. Dirty-page choices, cancellation, existing-target overwrite, Initial Setup, and failures remain out of scope. Focused class/target: `MainWindowCloseFileParityTests` / `ClassMngrMainWindowCloseFileParityTests`. Batch 24 is active; matrix defined before implementation.

## 2026-10-09 - F448 New File QAction success accepted

The F448 test opens a clean profile A, triggers the real New File QAction, and creates B at a unique destination. A’s seeded name and campus remain unchanged when reopened through a fresh service, while B is still active and open on My Workspace Schedule with the `my_workspace` Sidebar selection. Picker metadata and the absence of prompts or modal warnings are asserted.

The `ClassMngrMainWindowCloseFileParityTests` target built successfully; the selected slot passed 3 incidents (setup, test, cleanup), filtered CTest passed 1/1, and `git diff --check` was clean. The independent source reviewer approved the revised assertions but could not launch tests because of `helper_unknown_error: setup refresh had errors`; the executor ran the updated build and focused verification. One Qt font-directory warning appeared. No full suite or production/CMake change. F448 is accepted; commit metadata and next-slice discovery are recorded below.

## 2026-10-09 - F448 committed; F449 discovery started

F448 committed as `f825a388db1897bc42cacf43c488850fa48a9de8` (`Phase2 - Cover New File QAction open-profile success (F448)`); the branch is ahead by 33. Exactly the six approved paths were committed, the diff check was clean, and `agent_docs/latest_session_work.md` plus `%SystemDrive%/` remained outside. Batch 24 is complete. Batch 25 is active; two independent read-only reviews selected the Exit QAction close-confirmation handoff as F449 (acceptance matrix follows).

## 2026-10-09 - F449 Exit QAction close-confirmation acceptance review

Two independent read-only reviews found that `ActionRegistry::exitApp` is created and added to the File menu but has no project-level signal connection. Existing close-confirmation tests exercise `window.close()` directly and do not reference `exitApp`, so the menu action does not reach the guarded close path.

Acceptance: Seed a file-backed profile with a persisted baseline personal name, open it cleanly in Manual Save mode, and change the name editor to a distinct unsaved draft. Script the close choices as Cancel then Discard, and trigger the real `window.actions().exitApp` each time. After Cancel, verify the window remains visible, the draft remains unsaved, the active session/path remain, and the close prompt was recorded. After Discard, verify the window is hidden, the second prompt was consumed, and fresh-service readback still returns the baseline name.

Source map: `ActionRegistry::exitApp` -> File menu -> `MainWindow::close()` -> `MainWindow::closeEvent()` -> `confirmCurrentPageCanLeave(true)`. Production connection belongs in MainWindow action/controller wiring. Focused class/target/CTest: `MainWindowExitConfirmationParityTests` / `ClassMngrMainWindowExitConfirmationParityTests`. Exclude F446 Save behavior, OS shutdown, and multi-window behavior. Matrix recorded before implementation. F449 acceptance is recorded; commit metadata and next-slice discovery follow.

## 2026-10-09 - F449 Exit QAction success accepted

The File menu Exit QAction now calls `MainWindow::close()`, so it follows the existing `closeEvent` unsaved-changes guard. The new test drives Cancel then Discard through the QAction: Cancel keeps the dirty draft, active session/path, page, and window; Discard hides the window, and a fresh-service readback confirms the persisted baseline remains unchanged. Existing direct close tests and F446 Save coverage remain intact.

Verification: Ninja target build passed; the exact QtTest slot passed 3 incidents (setup, test, cleanup); full target QtTest passed 5 incidents (three test slots plus setup/cleanup); filtered CTest passed 1/1; `git diff --check` is clean. An MSBuild attempt hit an environment FileTracker access-denied error, so verification used the existing Ninja build with initialized MSVC. Independent Tester reran the slot, full target, and filtered CTest successfully and approved the source scope. Qt reported the known missing-font-directory warning and LF-to-CRLF notices; no whitespace errors. No full project suite or CMake changes. F449 acceptance is recorded; commit metadata and next-slice discovery follow.

## 2026-10-09 - F449 committed; F450 discovery started

F449 committed as `4e42a5a9cbe5c261fb78b2e39a98f81c93ef0372` (`Phase2 - Cover Exit QAction close-confirmation handoff (F449)`); the branch is ahead by 34. Exactly the seven approved paths were committed and the diff check was clean. `agent_docs/latest_session_work.md` and `%SystemDrive%/` remain outside. Batch 25 is complete; Batch 26 is active with bounded read-only QAction coverage discovery underway. No F450 candidate is selected yet.

## 2026-10-09 - F450 Undo QAction focused-editor acceptance review

Two independent read-only reviews found no direct MainWindow Edit QAction coverage. Existing local QUndoStack/component tests do not exercise ActionRegistry wiring or focus-based dispatch through the MainWindow. Undo is a bounded, deterministic path through `EditController` and a personal-details `QLineEdit`.

Acceptance: Seed a file-backed profile with a persisted baseline personal name, start MainWindow on My Workspace Details, focus the name editor, and change the text with keyboard events (`Ctrl+A` plus QTest key typing) so QLineEdit records undo history. Do not call `setText` for the draft. Verify the real `window.actions().undo` is enabled, trigger it, and verify the editor returns to the baseline.

Source map: `ActionRegistry::undo` -> Edit menu -> `MainWindow::connectControllers()` / `EditController::connectActions()` -> focus-based `EditController::undo()` dispatch -> `QLineEdit::undo()`. Dedicated test/target/CTest: `mainwindow_edit_action_parity_tests.cpp` / `MainWindowEditActionParityTests` / `ClassMngrMainWindowEditActionParityTests`, registered in `cmake/tests/pages_and_output.cmake`. Exclude Redo, clipboard actions, read-only widgets, and other editor types. Matrix recorded before implementation; Batch 26 is active.

## 2026-10-09 - F450 Undo QAction success accepted

The dedicated MainWindow test seeds a file-backed baseline personal name, opens My Workspace Details, focuses the name editor, enters a draft through Ctrl+A and QTest keyboard input, confirms the real Undo QAction is enabled, triggers it, and verifies the baseline value is restored. The test covers EditController focus dispatch to QLineEdit undo; no repository write is expected from this local editor operation. Independent source review approved the test and target registration.

Verification: the Ninja target build passed (the independent rerun reported no work to do); the exact QtTest slot and full target each passed 3 incidents (setup, test, cleanup) with zero failures; filtered CTest passed 1/1 using the generated registration `ClassMngrMainWindowEditActionParityTests`; `git diff --check` is clean. Both direct test runs emitted the existing Qt missing-font-directory warning, and bundled Inter/Pretendard fonts loaded. Initial MSVC attempts needed CMake regeneration and `VsDevCmd` initialization; the final executor and independent runs passed with that environment. No full project suite or production-code changes. F450 is accepted; commit metadata and next-slice discovery follow.

## 2026-10-09 - F450 committed; F451 discovery started

F450 committed as `e39852c8a9cef33c80d684dd0e63e18d19a6acf7` (`Phase2 - Cover Undo QAction focused-editor dispatch (F450)`); the branch is ahead by 35. Exactly the seven approved files were committed and the commit diff check was clean. `agent_docs/latest_session_work.md` and `%SystemDrive%/` remain outside. Batch 26 is complete. Batch 27 is active; two independent read-only reviews are beginning bounded MainWindow QAction coverage discovery for F451. No candidate is selected yet.

## 2026-10-09 - F451 Redo QAction focused-editor acceptance review

Two independent reviews found no direct MainWindow Redo QAction coverage. Existing update-controller tests do not exercise Edit action focus dispatch, and the committed F450 test verifies only Undo. Redo is a bounded continuation of the same focused QLineEdit path in EditController.

Acceptance: In the file-backed profile and My Workspace Details setup used by `MainWindowEditActionParityTests`, focus the personal-name editor, and create a distinct draft using keyboard input (`Ctrl+A` and QTest key typing). Trigger the real Undo QAction and verify the baseline value returns. Then verify the real Redo QAction is available, trigger it, and verify the draft value returns while the editor remains focused. Keep the operation local to the editor; do not call `setText` for the draft.

Source map: `ActionRegistry::redo` -> Edit menu -> MainWindow/EditController wiring -> focus-based dispatch -> `QLineEdit::redo()`. Test class/target/CTest remain `MainWindowEditActionParityTests` / `ClassMngrMainWindowEditActionParityTests`, already registered in `cmake/tests/pages_and_output.cmake`; add the focused Redo behavior to `mainwindow_edit_action_parity_tests.cpp`. Exclude Cut/Copy/Paste, read-only widgets, other editor types, and update-controller behavior. Matrix recorded before implementation; Batch 27 is active.

## 2026-10-09 - F451 Redo QAction success accepted

The existing focused MainWindow edit-action case now covers the paired path: after keyboard-entering a distinct draft in the focused personal-name QLineEdit, it triggers the real Undo QAction and verifies the persisted baseline value returns, then triggers the real Redo QAction and verifies the draft returns while the editor retains focus. The test slot is `undoAndRedoActionsRestoreAndReapplyPersonalNameInFocusedLineEdit`; this extends the F450 focused-editor test without production or CMake changes.

Verification: the Ninja target build passed; the exact slot passed 3 incidents (setup, test, cleanup) with zero failures, and verbose output confirmed the slot ran; full target QtTest passed 3 incidents; filtered CTest `ClassMngrMainWindowEditActionParityTests` passed 1/1; `git diff --check` is clean. The direct runs emitted Qt’s known missing-font-directory warning; bundled Inter and Pretendard fonts loaded. No full project suite. F451 is accepted; commit metadata and next-slice discovery follow.

## 2026-10-09 - F451 committed; F452 discovery started

F451 committed as `3137d522796365e81d4c3f99e341aacaf83cc392` (`Phase2 - Cover Redo QAction focused-editor dispatch (F451)`); the branch is ahead by 36. Exactly the six approved files were committed and the commit diff check was clean. `agent_docs/latest_session_work.md` and `%SystemDrive%/` remain outside. Batch 27 is complete. Batch 28 is active; two independent read-only reviews are beginning bounded QAction coverage discovery for F452. No candidate is selected yet.

## 2026-10-09 - F452 Paste QAction focused-editor acceptance review

Two independent reviews found no direct MainWindow Cut/Copy/Paste QAction tests. Paste is selected for its distinct clipboard-dependent enablement path and dispatch to the focused editor.

Acceptance: In `MainWindowEditActionParityTests`, snapshot the current clipboard MIME data and restore it during cleanup, including early assertion exits. Open the file-backed profile on My Workspace Details and focus the personal-name QLineEdit. Clear clipboard content and verify the real Paste QAction is disabled; then set non-empty text, wait for the QAction to enable, select the editor content using Ctrl+A, trigger the actual Paste QAction, and verify the editor contains the clipboard text and retains focus. Avoid `setText` for the edit operation.

Source map: ActionRegistry::paste -> Edit menu -> MainWindow/EditController wiring -> clipboard-change/focus action-state refresh -> focused QLineEdit::paste(). Test class/target/CTest remain `MainWindowEditActionParityTests` / `ClassMngrMainWindowEditActionParityTests`, already registered in `cmake/tests/pages_and_output.cmake`; add coverage in `mainwindow_edit_action_parity_tests.cpp`. Exclude Cut/Copy, read-only gating, non-text clipboard formats, and other editor types. Matrix recorded before implementation; Batch 28 is active.

## 2026-10-09 - F452 Paste QAction success accepted

Added `pasteActionReplacesSelectedPersonalNameFromClipboard()` to the existing MainWindow edit-action target. The test snapshots clipboard MIME formats and payloads in an RAII restorer, opens a file-backed profile on My Workspace Details, focuses the personal-name QLineEdit, verifies Paste is disabled with empty clipboard content, sets clipboard text and waits for the action to enable, selects the existing name with Ctrl+A, triggers the actual Paste QAction, and verifies replacement text and retained focus. The clipboard is restored on normal and assertion-failure exits. No production or CMake changes.

Verification: Ninja target build passed; the exact slot passed 3 incidents (setup, test, cleanup) with zero failures; full target QtTest passed 4 incidents; filtered CTest `ClassMngrMainWindowEditActionParityTests` passed 1/1; `git diff --check` is clean. Independent verification captured the selected-slot output in a temp log after initializing VS 18 and Qt 6.12 paths. Qt emitted the known missing-font-directory warning; bundled Inter and Pretendard fonts loaded. No full project suite. F452 is accepted; commit metadata and next-slice discovery follow.

## 2026-10-09 - F452 committed; F453 discovery started

F452 committed as `249dd38b8b3ee2223292c99ec740f2470e20e5e9` (`Phase2 - Cover Paste QAction focused-editor dispatch (F452)`); the branch is ahead by 37. Exactly the six approved paths were committed and the commit diff check was clean. `agent_docs/latest_session_work.md` and `%SystemDrive%/` remain outside. Batch 28 is complete. Batch 29 is active; two independent read-only reviews are beginning bounded QAction coverage discovery for F453. No candidate is selected yet.

## 2026-10-09 - F453 Cut QAction focused-editor acceptance review

Two independent reviews found no MainWindow Cut or Copy QAction coverage after the Undo/Redo/Paste cases. Select Cut as a focused text-edit action with a direct clipboard result.

Acceptance: Add a dedicated Cut slot to `MainWindowEditActionParityTests`, reusing the file-backed personal-name editor setup and `ClipboardMimeDataRestorer`. Open My Workspace Details, focus the personal-name QLineEdit, seed a distinct sentinel clipboard value, select the existing name with Ctrl+A and verify it is the selected text. Confirm the real Cut QAction is enabled, trigger it, and verify the editor is empty, clipboard text now equals the selected baseline name, focus remains in the editor, and the active workspace stays open without a prompt. Do not use `setText` for the edit.

Source map: ActionRegistry::cut -> Edit menu -> MainWindow/EditController wiring -> focused-widget dispatch with editable-text guard -> QLineEdit::cut(). Test class/target/CTest remain `MainWindowEditActionParityTests` / `ClassMngrMainWindowEditActionParityTests`, already registered in `cmake/tests/pages_and_output.cmake`; add the focused Cut case to `mainwindow_edit_action_parity_tests.cpp`. Exclude Copy, read-only gating, other editor types, persistence assertions, and non-text clipboard formats. Matrix recorded before implementation; Batch 29 is active.

## 2026-10-09 - F453 Cut QAction success accepted

Added `cutActionCopiesSelectedPersonalNameFromFocusedEditor()` to the existing MainWindow edit-action test. It seeds a file-backed baseline, snapshots/restores clipboard MIME data, focuses the personal-name QLineEdit in My Workspace Details, puts sentinel text on the clipboard, selects the baseline using Ctrl+A, and triggers the real enabled Cut QAction. Assertions verify the editor clears, the clipboard now contains the selected name, focus remains, the workspace stays open on Details, and no modal prompt appears. Manual Save mode keeps the intentionally empty field local during the test. No `setText` editing, production or CMake changes.

Verification: Ninja target build passed; the exact Cut slot passed 3 incidents (setup, test, cleanup) with zero failures; full target QtTest passed 5 incidents; filtered CTest `ClassMngrMainWindowEditActionParityTests` passed 1/1; `git diff --check` is clean. Independent rerun used the CTest offscreen Qt environment and captured both QtTest logs. The first direct launch without Qt runtime settings failed to start; after setting VS 18/Qt 6.12 paths and offscreen mode, the selected slot and full target passed. Qt emitted the known missing-font-directory warning; bundled Inter and Pretendard fonts loaded. No full project suite. F453 is accepted; commit metadata and next-slice discovery follow.

## 2026-10-09 - F453 committed; F454 discovery started

F453 committed as `4e9b3d6d79aff3c43b943aec8e165a6ab16ca8a9` (`Phase2 - Cover Cut QAction focused-editor dispatch (F453)`); the branch is ahead by 38. Exactly the six approved paths were committed and the commit diff check was clean. `agent_docs/latest_session_work.md` and `%SystemDrive%/` remain outside. Batch 29 is complete. Batch 30 is active; two independent read-only reviews are beginning bounded QAction coverage discovery for F454. No candidate is selected yet.

## 2026-10-09 - F454 Copy QAction focused-editor acceptance review

Two independent reviews found no direct MainWindow Copy QAction coverage after Undo/Redo, Paste, and Cut. Copy is a bounded focused-widget action that should update the clipboard while preserving editor and workspace state.

Acceptance: Add a dedicated Copy slot to `MainWindowEditActionParityTests`, reusing the file-backed personal-name editor setup and `ClipboardMimeDataRestorer`. Open My Workspace Details, focus the personal-name QLineEdit, seed a sentinel clipboard value, select the baseline name using Ctrl+A, and verify the selection. Confirm the real Copy QAction is enabled, trigger it, then verify clipboard text equals the selected name while editor text, editor focus, active workspace/path, and Details route remain unchanged with no modal prompt. Restore clipboard MIME data on all exits. Exclude empty selection behavior, keyboard-shortcut dispatch, other editor types, and production/CMake changes.

Source map: ActionRegistry::copy -> Edit menu -> MainWindow/EditController wiring -> focused-widget dispatch -> QLineEdit::copy(). Test class/target/CTest remain `MainWindowEditActionParityTests` / `ClassMngrMainWindowEditActionParityTests`, already registered in `cmake/tests/pages_and_output.cmake`; add the focused Copy case in `mainwindow_edit_action_parity_tests.cpp`. Matrix recorded before implementation; Batch 30 is active.

## 2026-10-09 - F454 Copy QAction success accepted

Added `copyActionCopiesSelectedPersonalNameFromFocusedEditor()` to the existing MainWindow edit-action test. It snapshots clipboard MIME formats/payloads, opens a file-backed profile on My Workspace Details, focuses the personal-name QLineEdit, seeds sentinel clipboard text, selects the baseline with Ctrl+A, and triggers the real enabled Copy QAction. Assertions verify the clipboard receives the selection, the editor value/focus and selection stay unchanged, the workspace/path and Details route remain active, and no modal prompt appears. The test explicitly restores clipboard data and verifies the original formats and payload bytes; the RAII destructor remains a fallback on early assertion returns. No production or CMake changes.

Verification: Ninja target build passed; the exact Copy slot passed 3 incidents (setup, test, cleanup) with zero failures; full target QtTest passed 6 incidents; filtered CTest `ClassMngrMainWindowEditActionParityTests` passed 1/1; `git diff --check` is clean. Independent rerun confirmed the selection and clipboard restoration assertions. Qt emitted the known missing-font-directory warning; bundled fonts loaded. No full project suite. F454 is accepted; commit metadata and next-slice discovery follow.

## 2026-10-09 - F454 committed; F455 discovery started

F454 committed as `dd73b6d9c536809f05d38487ecca4bc873b9ea86` (`Phase2 - Cover Copy QAction focused-editor dispatch (F454)`); the branch is ahead by 39. Exactly the six approved paths were committed and the commit diff check was clean. `agent_docs/latest_session_work.md` and `%SystemDrive%/` remain outside. Batch 30 is complete. Batch 31 is active; two independent read-only reviews are beginning bounded QAction coverage discovery for F455. No candidate is selected yet.

## 2026-10-09 - F455 About QAction modal-handoff acceptance review

Independent Help-action reviews found no About QAction test. Select a bounded modal-handoff case that verifies the actual Help QAction opens the parented AboutDialog.

Acceptance: In a dedicated offscreen `MainWindowAboutActionParityTests` target, isolate `CLASSMNGR_SETTINGS_ROOT` in a temporary directory because DialogShell persists geometry. Construct and show MainWindow without an update controller; verify the real About QAction exists and is enabled. Queue a zero-delay timer before triggering it; while the QAction’s modal `exec()` is active, capture that `QApplication::activeModalWidget()` is an AboutDialog, it is visible/modal and parented to the MainWindow, then close it so the trigger returns. Afterward verify the observations, MainWindow remains visible, and no modal widget remains.

Source map: ActionRegistry::about -> Help menu -> MainWindow action connection -> `AboutDialog dialog(this); dialog.exec()`. Test file/target/CTest: `mainwindow_about_action_parity_tests.cpp` / `MainWindowAboutActionParityTests` / `ClassMngrMainWindowAboutActionParityTests`, registered in `cmake/tests/pages_and_output.cmake` with the neighboring MainWindow Qt/resource setup. Exclude license buttons/content, external links, and Check for Updates/network/download behavior. Matrix recorded before implementation; Batch 31 is active.

## 2026-10-09 - F455 About QAction modal handoff accepted

Added `aboutActionShowsModalAboutDialogAndReturnsToMainWindow()` and the dedicated `MainWindowAboutActionParity` target/`ClassMngrMainWindowAboutActionParityTests` registration. The test isolates settings in QTemporaryDir, creates a MainWindow without an update controller, and triggers the actual enabled About QAction. A zero-delay timer captures the visible modal AboutDialog, confirms it is modal and parented to MainWindow, then closes it. A mismatch branch closes any active modal and child AboutDialog so the test reaches its assertions instead of hanging. After the trigger, assertions verify the observations, MainWindow visibility, and no remaining modal. No production changes.

Verification: Ninja target build passed; the exact QtTest slot and full target each passed 3 incidents (setup, test, cleanup) with zero failures; filtered CTest `ClassMngrMainWindowAboutActionParityTests` passed 1/1; `git diff --check` is clean. Independent rerun confirmed the exact slot and modal assertions. An initial direct shell launch hung during QApplication startup due to missing Qt runtime settings; the final run used VS 18/Qt 6.12 and offscreen settings. CMake emitted pre-existing missing-Vulkan and object-path warnings; Qt emitted the known missing-font-directory warning while bundled Inter/Pretendard fonts loaded. No full project suite. F455 is accepted; commit metadata and next-slice discovery follow.

## 2026-10-09 - F455 committed; F456 discovery started

F455 committed as `76c67663cda5604353b4ba25e54c97160f6daf90` (`Phase2 - Cover About QAction modal handoff (F455)`); the branch is ahead by 40. Exactly the seven approved paths were committed and the commit diff check was clean. `agent_docs/latest_session_work.md` and `%SystemDrive%/` remain outside. Batch 31 is complete. Batch 32 is active; two independent read-only reviews are beginning bounded QAction coverage discovery for F456. No candidate is selected yet.

## 2026-10-09 - F456 Check for Updates QAction acceptance scope

Cover the real enabled `window.actions().checkForUpdates` QAction and its handoff to a visible, manual `UpdateDialog`. Inject an empty `UpdateConfiguration` so checking fails deterministically before network access. Assert exactly one `GitHub releases API URL is not configured.` failure, a visible MainWindow-parented dialog with `automaticUpdatePrompt == false`, the expected failure title/details and enabled “Try Again” button, and that MainWindow remains visible. Isolate startup cleanup by setting `TMP`, `TEMP`, and `TMPDIR` to a dedicated CTest build-directory root and asserting `QStandardPaths::TempLocation` resolves there before triggering the action; create that private root before constructing the settings `QTemporaryDir`. No production changes or successful online update behavior are in scope.

## 2026-10-09 - F456 Check for Updates QAction accepted

Added `mainwindow_check_for_updates_action_parity_tests.cpp` and the dedicated `MainWindowCheckForUpdatesActionParity` CTest target, including keyboard resources/translations and the isolated temp environment. The actual QAction opened the manual update dialog; the test observed one configuration failure, verified the failure UI and retry action, and confirmed MainWindow remained visible. Because the service configuration has no API URL, the action makes no network request; startup cleanup resolves only inside the test-specific temp root. No production changes.

Verification: the Ninja target build passed under Visual Studio 18 with Qt 6.12; focused CTest `ClassMngrMainWindowCheckForUpdatesActionParityTests` passed 1/1; direct full-target and selected-slot QtTest runs each passed 3/0; an independent tester reran CTest and confirmed temp isolation and action-path assertions. Qt emitted the existing missing-font-directory and offscreen size/raise warnings while bundled fonts loaded. No full project suite. F456 is accepted and ready to commit; Batch 32 remains active until commit.

## 2026-10-09 - F456 committed; F457 discovery started

F456 committed as `d90def93f7947d0f031dc6f37a8a4a491f4d3718` (`Phase2 - Cover Check for Updates QAction manual handoff (F456)`); the branch was ahead by 41. Exactly the seven approved paths were committed and the cached diff check was clean. `agent_docs/latest_session_work.md` and `%SystemDrive%/` remain outside. Batch 32 is complete. Batch 33 is active with F457 selected for implementation.

## 2026-10-09 - F457 Font Size QAction accepted

The next bounded QAction gap was the MainWindow Font Size option. Existing tests cover persistence and visual effects by calling `OptionState::set(...)`, but do not trigger MainWindow's Font Size QAction. The new offscreen parity target isolates settings, uses an English/Normal baseline, disables recent-database loading, then triggers Large and checks state, saved preference, FontManager offset, and QApplication font size. An RAII guard restores the original app font and static offset after MainWindow destruction, including assertion-return paths. No production behavior changed.

Verification passed with VS18/Qt6.12/Ninja: focused target build succeeded; focused CTest passed 1/1; direct QtTest and independent rerun passed setup/test/cleanup (3/0 each); independent focused CTest passed 1/1; `git diff --check` is clean. Reconfigure warnings noted pre-existing long object paths and missing optional Vulkan headers; Qt's bundled `lib/fonts` path warning remained while Inter/Pretendard loaded. No full suite was run. F457 is accepted; commit transition follows.

## 2026-10-09 - F457 committed; F458 discovery started

F457, `Phase2 - Cover Font Size QAction application handoff (F457)`, committed as `719efeacb6e5a8533f2dd45f6fb0fdfe152c0714` on `Qt-Rewrite` (42 commits ahead of origin). Exactly seven scoped paths were committed and the cached diff check was clean. Batch 33 is complete; Batch 34 is active with F458 Theme QAction coverage selected for implementation. `agent_docs/latest_session_work.md` and `%SystemDrive%/` remain excluded user changes.

## 2026-10-09 - F458 Theme QAction accepted

Theme was the next uncovered MainWindow option QAction with a direct visible effect; existing tests used `themeState->set(...)` but did not exercise the QAction-to-ThemeController path. The new test isolates settings, injects a Light ThemeService, triggers Dark, and checks action/state/persistence plus service theme, application Window palette, and MainWindow theme property. It then triggers Light and verifies the restored state and presentation. A cleanup guard now captures the application palette/stylesheet before applying Light and restores them while MainWindow and its service remain alive, including assertion-return paths. Save mode remains an alternative with broader autosave/timer effects. No production changes.

Verification passed with VS18/Qt6.12/Ninja: focused target build succeeded; focused CTest passed 1/1; independent direct QtTest and CTest reruns passed (3/0 incidents and 1/1 CTest); `git diff --check` and untracked-source whitespace checks are clean. CMake reported unrelated long object paths during reconfigure; Qt's missing bundled `lib/fonts` directory warning remained while packaged Inter/Pretendard loaded. No full suite. F458 is accepted; commit transition follows.

## 2026-10-09 - F458 committed; F459 discovery started

F458, `Phase2 - Cover Theme QAction application handoff (F458)`, committed as `2ec351a805af2064a865c34b76b46f60df80acdc` on `Qt-Rewrite` (43 commits ahead of origin). Exactly seven scoped paths were committed and the cached diff check was clean. Batch 34 is complete; Batch 35 is active with F459 Document Viewer Background QAction coverage selected for implementation. `agent_docs/latest_session_work.md` and `%SystemDrive%/` remain excluded user changes.

## 2026-10-09 - F459 Document Viewer Background QAction accepted

The next gap was the MainWindow Document Viewer Background option. Existing tests exercise preference persistence through `OptionState::set(...)` but do not trigger the MainWindow QAction. The new offscreen test creates a blank viewer via PageManager, triggers Black, and checks the actual action/state, persisted value, viewer/viewport properties, and palette color before restoring Default. This gives a direct presentation assertion without loading a PDF or creating a database. Save Mode remains uncovered but crosses into autosave state and timer behavior. No production changes.

Verification passed with VS18/Qt6.12/Ninja: focused target build succeeded; focused CTest passed 1/1; independent direct QtTest and CTest reruns passed (3/0 incidents and 1/1 CTest); `git diff --check` and untracked-source whitespace/conflict checks are clean. CMake reported unrelated long object paths during reconfigure; Qt's missing bundled `lib/fonts` warning remained while packaged Inter/Pretendard loaded. No full suite. F459 is accepted and ready to commit; Batch 35 remains active until commit.

## 2026-10-09 - F459 committed; F460 discovery complete

F459 committed as `cba31503f0bb5accf68de2032131db984403deff` (`Phase2 - Cover Document Viewer Background QAction parity (F459)`); `Qt-Rewrite` is 44 commits ahead of origin. Exactly seven scoped paths were committed and the cached diff check was clean. Batch 35 is complete. Two independent read-only reviews identified Page Spacing QAction parity as the next bounded gap: existing coverage sets the option directly and does not trigger the MainWindow action. Batch 36 is active with F460 selected. The pre-existing changes to `agent_docs/latest_session_work.md` and `%SystemDrive%/` remain excluded.

## 2026-10-09 - F460 Document Viewer Page Spacing QAction acceptance

Acceptance: Add a dedicated offscreen MainWindow parity target that isolates settings, disables recent-database loading, and creates a blank viewer using `pageManager()->ensurePdfViewerPage()`. Trigger the actual Large then Small Page Spacing actions. Check that each is enabled and selected, that the option state and persisted preference match Large/Small, and that the public `QPdfView::pageSpacing()` accessor reports 32/8 pixels. Use RAII to restore Small while MainWindow remains alive even if a QtTest assertion returns early. No PDF load, database, network, autosave timer, production change, or user-file access.

Source map: ActionRegistry Page Spacing options -> Documents menu -> MainWindow action connection -> PageManager -> `PdfViewerPage::setDocumentPageSpacing()` -> `QPdfView::setPageSpacing()`. The focused test will be registered in `cmake/tests/pages_and_output.cmake`. Batch 36/F460 is selected; implementation, independent verification, and commit are pending.

## 2026-10-09 - F460 Document Viewer Page Spacing QAction accepted

Implementation added a dedicated `MainWindowDocumentViewerPageSpacingActionParity` target and test. The test creates a blank PDF viewer, triggers Large then Small through the actual MainWindow actions, and checks action selection, option state, persisted values, and the public QPdfView spacing values (32 and 8 pixels). A scoped restorer changes the option back to Small while MainWindow and the viewer still exist, including QtTest early-return paths. Settings are temporary and recent-database loading is disabled; no PDF is opened and there is no database, network, or autosave activity. No production code changed.

Verification passed: VS18/Qt6.12/Ninja target build; focused CTest 1/1; independent direct QtTest setup/test/cleanup 3 passed, 0 failed; independent CTest rerun 1/1. Qt logged the existing missing bundled `lib/fonts` path while packaged Inter/Pretendard loaded. No full suite. F460 is accepted and ready to commit; Batch 36 is active pending commit.

## 2026-10-09 - F460 committed; F461 discovery started

F460 committed as `fba46915d76b05aab53de85760a3f857dc4ed2a2` (`Phase2 - Cover Document Viewer Page Spacing QAction parity (F460)`). The commit contains exactly seven scoped paths and its cached diff check was clean. `Qt-Rewrite` is 45 commits ahead of origin. Batch 36 is complete; Batch 37 is active with two independent read-only reviews beginning F461 coverage discovery. No candidate is selected yet. The pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/` changes remain excluded.

## 2026-10-09 - F461 Sidebar Overflow Tooltips QAction selected

Two independent read-only reviews compared the remaining MainWindow action gaps. Select Sidebar Show Tooltips: its standalone test only covers option persistence, while the actual MainWindow connection updates tooltip text on overflowing tree items. The separate Save Mode path reaches autosave coordinators and has broader timer/state setup.

Acceptance: In a dedicated offscreen MainWindow target, isolate settings, disable recent-database loading, add a synthetic teacher with a very long display name, narrow the Sidebar/tree, then show the window and process events. Trigger the actual `showSidebarTooltips` action false→true→false. Verify action/check and persisted preference state plus the overflow item tooltip (full name when enabled, empty when disabled). A scoped guard ends false while MainWindow remains alive. No DB, network, autosave timer, or production changes. Batch 37/F461 is selected; implementation and verification are pending.

## 2026-10-09 - F461 Sidebar Overflow Tooltips QAction accepted

Implementation adds a dedicated offscreen `MainWindowSidebarOverflowTooltipsActionParity` test. With temporary settings and recent-database loading disabled, it inserts a synthetic long-name teacher, constrains the Sidebar and tree, and confirms measured text exceeds available viewport width. The actual enabled/checkable `showSidebarTooltips` action is driven false→true→false; assertions cover action and persisted state and the item tooltip changing from empty to the full teacher name and back. An RAII restorer ends false while MainWindow remains alive even when a QtTest assertion exits early. No production code, database, network, or autosave activity.

Verification passed: VS18/Qt6.12/Ninja target build; focused CTest 1/1; independent direct QtTest setup/test/cleanup 3 passed, 0 failed; independent CTest rerun 1/1. Qt logged the missing bundled `lib/fonts` path while packaged Inter/Pretendard loaded. No full suite. F461 is accepted and ready to commit; Batch 37 is active pending commit.

## 2026-10-09 - F461 committed; F462 Save Mode selected

F461 committed as `e590ea773d4b6b1d415d248c9c3f5068094d5d4c` (`Phase2 - Cover Sidebar Overflow Tooltips QAction parity (F461)`). The commit contains exactly seven scoped paths and its cached diff check was clean. `Qt-Rewrite` is 46 commits ahead of origin. Batch 37 is complete; Batch 38 is active. Two independent reviews compared Save Mode with remaining Sidebar Marquee and automatic-update actions. Save Mode is selected because its downstream coordinator has a direct mode accessor and a clean page can be prepared without activation or database reads; Marquee depends on hover and timer timing. The pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/` changes remain excluded.

Acceptance: In a dedicated offscreen MainWindow target, isolate settings and disable recent-database loading. Ensure a `TestingClassesPage` without activating it, then inspect its direct-child `AutosaveCoordinator`. Trigger the actual Manual and Automatic actions, asserting action/option/persisted state, coordinator mode, and zero `saveRequested` emissions while the page is clean. A scoped guard restores Automatic while MainWindow is alive, including QtTest early returns. No database, network, user file, or dirty-page autosave. Batch 38/F462 is selected; implementation and verification are pending.

## 2026-10-09 - F462 Save Mode QAction accepted

Implementation adds a dedicated offscreen Save Mode MainWindow parity target. It creates a `TestingClassesPage` through PageManager without activating it, then inspects its direct-child `AutosaveCoordinator`. With temporary settings and recent-database loading disabled, it triggers the real Manual and Automatic actions and checks QAction/OptionState/persisted values, coordinator mode, and clean page/coordinator state. A `saveRequested` spy remains at zero after both changes. The RAII guard restores Automatic while MainWindow is alive, including early assertion returns. No production code, database, network, or user-file access.

Verification passed: VS18/Qt6.12/Ninja target build; focused CTest 1/1; independent direct QtTest setup/test/cleanup 3 passed, 0 failed; independent CTest rerun 1/1. Qt logged the missing bundled `lib/fonts` path while packaged Inter/Pretendard loaded. No full suite. F462 is accepted and ready to commit; Batch 38 is active pending commit.

## 2026-10-09 - F462 committed; F463 Automatic Update Preference selected

F462 committed as `ad0d4de70aa5d984dd50eb0da13c1e3506e2be70` (`Phase2 - Cover Save Mode QAction application handoff (F462)`). The commit contains exactly seven scoped paths and its cached diff check was clean. `Qt-Rewrite` is 47 commits ahead of origin. Batch 38 is complete; Batch 39 is active. Two independent read-only reviews compared Sidebar Marquee with the Automatic Update preference action. Select the latter: its preference-port value is directly observable, while Marquee needs hover/timer rendering and has no public enabled-state getter. The pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/` changes remain excluded.

Acceptance: In a dedicated offscreen MainWindow test, isolate settings, use English, and disable recent-database loading. Do not inject an UpdateController. Trigger the actual `automaticallyCheckForUpdates` QAction off then on, verifying check state and `SettingsManagerAutomaticUpdatePreferencesPort::read()` after each change. A scoped guard restores the original preference while MainWindow remains alive, including QtTest early-return paths. No network/startup cleanup, database, or user-file activity. Batch 39/F463 is selected; implementation and verification are pending.

## 2026-10-09 - F463 Automatic Update Preference QAction accepted

Implementation adds a dedicated offscreen MainWindow parity target for the Automatic Update preference. The test isolates settings and temporary paths, uses English, disables recent-database loading, and passes a null UpdateController. It triggers the actual `automaticallyCheckForUpdates` QAction off and on, checking both QAction state and `SettingsManagerAutomaticUpdatePreferencesPort::read()`. The guard restores the original setting while MainWindow remains alive. With no controller attached, no startup update cleanup or network request occurs.

Verification passed: VS18/Qt6.12/Ninja focused build; focused CTest 1/1; direct and independent QtTest setup/test/cleanup 3 passed, 0 failed; independent CTest 1/1; `git diff --check` clean. Initial CMake regeneration exceeded a 180-second wrapper timeout; no build process remained, and a sequential retry passed after CMake configuration completed in about 244 seconds. Qt logged the missing bundled `lib/fonts` path while packaged Inter/Pretendard loaded. No full suite. F463 is accepted and ready to commit; Batch 39 is active pending commit.

## 2026-10-09 - F463 committed; F464 AI Comment Voice selected

F463 committed as `e0771d5a3b87f75f6385bff23dd869e24e237242` (`Phase2 - Cover Automatic Update Preference QAction parity (F463)`). The commit contains exactly seven scoped paths and its cached diff check was clean. `Qt-Rewrite` is 48 commits ahead of origin. Batch 39 is complete; Batch 40 is active. Two independent read-only reviews compared Sidebar Marquee with AI Comment Voice. Select the latter because generated prompt text is a deterministic downstream observable, while marquee needs hover and timer-driven rendering. The pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/` changes remain excluded.

Acceptance: In a dedicated offscreen MainWindow target, isolate settings and disable recent-database loading. Trigger the real Third Person voice QAction and verify action state plus `SettingsManagerAiCommentVoicePreferencesPort::read()`. Construct an AI batch dialog with a synthetic eligible grade-4 report, click its Create Prompt button, and verify the generated prompt contains parent/guardian and they/their wording. Do not copy or open it. A scoped guard restores the original voice while MainWindow remains alive. No database, network, timer, or user-file activity. Batch 40/F464 is selected; implementation and verification are pending.

## 2026-10-09 - F464 AI Comment Voice QAction accepted

The new offscreen MainWindow test triggers the real Third Person AI Comment Voice preference action and checks the selected action, `OptionState`, and preference port. A synthetic eligible grade-4 report is passed to `SpeakingEvalAiBatchDialog`; clicking Create Prompt generates text that contains the parent/guardian and they/their instructions. Copy and Copy/Open are not invoked. Settings are temporary and recent-database loading is disabled. The scoped restorer restores and syncs the original voice while MainWindow remains alive, including early QtTest returns. No production code or external activity.

Verification passed: VS18/Qt6.12/Ninja target build; focused CTest 1/1; independent direct QtTest setup/test/cleanup 3 passed, 0 failed; independent CTest 1/1; whitespace checks clean. CMake logged the unavailable optional Vulkan headers; Qt logged the missing bundled `lib/fonts` path while packaged Inter/Pretendard loaded. No full suite. F464 is accepted and ready to commit; Batch 40 is active pending commit.

## 2026-10-09 - F464 committed; F465 AI Comment Provider selected

F464 committed as `27d30bbd8452f0d350e968ef462af83ae340cdd3` (`Phase2 - Cover AI Comment Voice QAction prompt handoff (F464)`). The commit contains exactly seven scoped paths and its cached diff check was clean. `Qt-Rewrite` is 49 commits ahead of origin. Batch 40 is complete; Batch 41 is active. Two independent read-only reviews compared AI Comment Provider with Sidebar Marquee and the macOS-only PowerPoint notice. Select the built-in provider action because the batch dialog's provider-specific button label is a stable observable and requires no hover/timer behavior. The pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/` changes remain excluded.

Acceptance: In a dedicated offscreen MainWindow test, isolate settings, use English, and disable recent-database loading. Trigger the actual Gemini provider action and check selection plus `SettingsManagerAiCommentProviderPreferencesPort::read()`. Construct the AI batch dialog and verify the “Copy Prompt and Open Gemini” button label without clicking it. Do not exercise Custom Website or external behavior. A scoped guard restores and syncs the original provider while MainWindow remains alive. No database, network, timer, or user-file activity. Batch 41/F465 is selected; implementation and verification are pending.

## 2026-10-09 - F465 AI Comment Provider QAction accepted

The new offscreen MainWindow target starts with temporary ChatGPT settings, triggers the real Gemini preference QAction, and verifies QAction state and the synced provider port. It then creates the AI batch dialog and checks its Copy/Open button label contains Gemini without clicking it. The scope-bound restorer triggers and syncs the original provider while MainWindow remains alive, including QtTest early returns. No external clipboard/browser behavior occurs.

Verification passed: VS18/Qt6.12/Ninja target build; focused CTest 1/1; independent direct QtTest setup/test/cleanup 3 passed, 0 failed; independent CTest 1/1; whitespace checks clean. CMake logged unavailable optional Vulkan headers and long object paths; Qt logged the missing bundled `lib/fonts` path while packaged Inter/Pretendard loaded. No full suite. F465 is accepted and ready to commit; Batch 41 is active pending commit.

## 2026-10-09 - F465 committed; F466 Custom Website provider selected

F465 committed as `599916bada7a2a59ae041dc80d59cba2187cf3be` (`Phase2 - Cover AI Comment Provider QAction dialog handoff (F465)`). The commit contains exactly seven scoped paths and its cached diff check was clean. `Qt-Rewrite` is 50 commits ahead of origin. Batch 41 is complete; Batch 42 is active. Reviews identified Sidebar Marquee and a macOS-only notice gap; source inspection also found the uncovered Custom Website provider action, whose input dialog leads to a clear persisted URL and provider selection. Select this modal handoff rather than timer-driven marquee rendering. The pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/` changes remain excluded.

Acceptance: In a dedicated offscreen MainWindow target, isolate settings, use English, and disable recent-database loading. Trigger the actual Custom Website provider QAction; a zero-delay timer captures the active QInputDialog, enters a valid test URL, and accepts it. Verify the modal was observed, the provider is CustomWebsite, and the URL port stores the entered URL. Close unexpected modals on failure to prevent hangs. A scoped guard restores the original provider and URL without another prompt while MainWindow is alive. Do not click Copy/Open or perform network access. Batch 42/F466 is selected; implementation and verification are pending.

## 2026-10-09 - F466 Custom Website provider QAction accepted

The dedicated offscreen MainWindow test triggers the actual Custom Website provider action. A zero-delay timer captures its `QInputDialog`, supplies `https://example.test/`, and accepts it. The test verifies the modal closed, the provider state is CustomWebsite, and the URL preference matches. Unexpected modals close on the failure path. A scoped restorer restores the original provider and URL while MainWindow is alive. The test never clicks Copy/Open; no browser or network call occurs. Settings are temporary and recent-database loading is disabled.

Verification passed: VS18/Qt6.12/Ninja build; focused CTest 1/1; independent direct QtTest setup/test/cleanup 3 passed, 0 failed; independent CTest 1/1; `git diff --check` clean. CMake logged unavailable optional Vulkan headers and used bundled zlib fallback; Qt logged the missing `lib/fonts` path and offscreen size-hint warnings while packaged Inter/Pretendard loaded. No full suite. F466 is accepted and ready to commit; Batch 42 is active pending commit.

## 2026-10-09 - F466 committed; F467 Sidebar Marquee selected

F466 committed as `0abbaf9238a25407f3c8a6c88a07adb4e93aa238` (`Phase2 - Cover Custom Website provider QAction modal handoff (F466)`). The commit contains exactly seven scoped paths; `Qt-Rewrite` is 51 commits ahead of origin. Batch 42 is complete. The pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/` changes remain excluded.

Discovery left the portable Sidebar Marquee QAction as the remaining MainWindow option gap; the PowerPoint notice is macOS-only. F467 extends the already registered Sidebar Overflow parity target and adds a read-only delegate enabled-state query. Acceptance verifies the actual `animateSidebarText` QAction updates delegate state and the persisted preference across both transitions. A scope-bound restorer returns the original state while MainWindow remains alive. This covers configured handoff, not hover, timer, or rendered animation. Batch 43/F467 is selected; implementation and verification are pending.

## 2026-10-09 - F467 Sidebar Marquee QAction parity accepted

F467 adds a read-only delegate enabled-state query and extends the existing Sidebar Overflow parity test. It triggers the actual `animateSidebarText` QAction in both directions and checks action state, delegate state, and the persisted preference each time. The test starts with the setting disabled in its temporary settings root, disables recent-database loading, and restores the original action state with RAII before MainWindow destruction. The scope covers configuration handoff; it does not test hover, timer movement, or visible animation. No CMake change.

The focused target build passed; focused CTest passed 1/1 and an independent CTest rerun passed 1/1. The direct executable exited 0 from the build directory with the offscreen environment, but emitted no QtTest summary, so no count is claimed. `git diff --check` passed and independent review accepted the source/test lifecycle. No full suite. F467 is accepted and ready to commit; Batch 43 remains active pending commit.

## 2026-10-09 - F467 committed; F468 language preference selected

F467 committed as `0384c3768c18009689f918f456ae932c0c1d5a89` (`Phase2 - Cover Sidebar Marquee QAction parity (F467)`). Its commit contains exactly seven scoped paths and a clean cached diff check; `Qt-Rewrite` is 52 commits ahead of origin. Batch 43 is complete. The pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/` entries remain excluded.

Independent plan and code scans agree on F468: the existing retranslation test drives real Korean and English language QActions and checks locale/UI changes, but does not read back the typed persisted preference or selected action. Extend those same transitions with preference, OptionState, and QAction assertions. A scoped restorer returns to the English baseline through the action and syncs while MainWindow remains alive. Temporary settings and disabled recent-database loading remain in place. No production or CMake change. Batch 44/F468 is selected; implementation and verification are pending.

## 2026-10-09 - F468 Document Catalog Language QAction parity accepted

F468 extends the existing MainWindow document-catalog retranslation parity test. The actual Korean and English language QAction transitions now verify `languageState->current()`, selected/unselected actions, and the typed persisted language preference after syncing. The fixture starts from English under temporary settings and disables recent-database loading. A scoped guard restores English through the QAction only when needed and syncs before MainWindow destruction on assertion exits. No production or CMake change.

Focused build passed; CTest passed 1/1; direct offscreen QtTest passed 4/0/0; `git diff --check` passed. Independent Tester confirmed the test scope, fixture/restorer order, and reran CTest 1/1 and direct QtTest 4/0/0. Qt warned about a missing configured font directory, while packaged Inter/Pretendard fonts loaded. No full suite. F468 is accepted and ready to commit; Batch 44 remains active pending commit.

## 2026-10-09 - F468 committed; F469 Page Spacing variants selected

F468 committed as `219ca8fb64b50247c24a722f7a091d75a2a6d86e` (`Phase2 - Cover Document Catalog Language Preference QAction parity (F468)`). Its commit contains six scoped paths and a clean cached diff check; `Qt-Rewrite` is 53 commits ahead of origin. Batch 44 is complete. The existing `agent_docs/latest_session_work.md` and `%SystemDrive%/` changes remain excluded.

F469 extends the existing Document Viewer Page Spacing parity test. F460 covers Small/Large; the `DocumentPageSpacing` enum also includes None and Medium, with viewer mappings 0 px and 16 px. Drive those actual QActions and assert OptionState, checked actions, persisted setting, and `QPdfView::pageSpacing()` while retaining the existing assertions. Keep temporary settings, disable recent-database loading, and sync the Small-state restorer on assertion exits. The blank PDF viewer is constructed without loading a PDF. No production or CMake change. This deterministic viewer-state slice was selected over System Default language. Batch 45/F469 is selected; implementation and verification are pending.

## 2026-10-09 - F469 implementation and focused verification

Extended the existing page-spacing parity test to trigger None and Medium and assert the QAction group state, `OptionState`, persisted integer values, and viewer spacing (0 px and 16 px). Existing Small/Large checks remain. The scoped Small restorer triggers only when needed and syncs settings on normal and assertion-return exits. The test uses temporary settings, disables recent-database loading, and does not load a PDF. No production or CMake changes.

Focused target build passed; focused CTest passed 1/1; direct offscreen QtTest passed 3/0/0. `git diff --check` passed. Qt warned that its optional configured fonts directory is missing; packaged Inter/Pretendard fonts loaded. An initial plain-shell build lacked MSVC headers; the focused build succeeded under the VS18 developer environment. Independent review is pending; F469 remains active in Batch 45.

Independent review accepted F469: the Tester confirmed the test scope and restorer, reran focused CTest (1/1), and passed `git diff --check`. The independent direct offscreen invocation exited 0 without a QtTest summary, so it provides no count; the executor invocation reported 3/0/0. No full suite. F469 is independently verified and ready to commit; Batch 45 remains active pending commit.


## 2026-10-09 - F469 committed; F470 Background White selected

F469, `Phase2 - Cover Document Viewer Page Spacing None and Medium QAction parity (F469)`, committed as `4044c80a` on `Qt-Rewrite`. The commit contains the six reviewed test and Phase 2 tracking paths. Batch 45 is complete. The only post-commit worktree entries are the excluded pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/`.

Two independent F470 scans selected the omitted White action in the registered Document Viewer Background parity test. Extend the blank-viewer test to trigger White and assert `OptionState`, exclusive Default/White/Black QAction checks, persisted value `1`, viewer/viewport properties `white`, and the viewer `QPalette::Dark` color. Retain Black and Default behavior and cleanup. Use temporary settings, disable recent-database loading, and sync the Default restorer on assertion exits; no PDF load, production change, or CMake change is needed. F470 is selected for implementation; Batch 46 is active.

## 2026-10-09 - F470 implementation and focused verification

Extended the registered Document Viewer Background parity test to cover the White QAction before the existing Black and Default transitions. It checks `OptionState`, exclusive Default/White/Black action state, persisted value 1, viewer and viewport `pdfViewerBackground` properties, and `QPalette::Dark == white`. Existing Black and Default assertions remain. The scoped Default restorer triggers only when needed and syncs on normal and assertion-return paths. No production or CMake change.

The focused target built under VS18; focused CTest passed 1/1; direct offscreen QtTest passed 3/0/0; `git diff --check` passed. Qt reported a missing optional configured fonts directory while packaged Inter/Pretendard fonts loaded. Independent review is pending; Batch 46 remains active.

Independent review accepted F470. The Tester confirmed the action, persistence, viewer-property, palette, and restorer assertions, and independently passed focused CTest 1/1 and `git diff HEAD --check`. Its direct offscreen invocation exited 0 without a summary, so no independent case count is claimed; the executor run reported 3/0/0. No full suite. F470 is independently verified and ready to commit; Batch 46 remains active pending commit.


## 2026-10-09 - F470 committed; F471 Font Size matrix selected

F470, `Phase2 - Cover Document Viewer Background White QAction parity (F470)`, committed as `738f40f1` on `Qt-Rewrite`. The commit contains the six scoped test and Phase 2 tracking paths. Batch 46 is complete; the only post-commit worktree entries are the excluded pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/`.

Two independent F471 scans selected the missing Font Size actions in the existing registered parity test. It currently starts at Normal and exercises Large only. Extend it to trigger Small, retain Large, trigger Extra Large, and return through the Normal action. At each transition assert `OptionState`, exclusive action checks, the typed persisted preference after sync, `FontManager::sizeOffset()`, and runtime-relative application point size (`FontManager::getPlatformFontSize() + offset`). Keep English and temporary settings, disable recent-database loading, and restore the original application font/offset plus the Normal preference on assertion exits. Use dynamic base-size assertions, not hard-coded visual sizes. No production or CMake change. F471 is selected; Batch 47 is active.

## 2026-10-09 - F471 implementation and focused verification

Extended the existing Font Size QAction parity test to cover Small, Large, Extra Large, and Normal. Each action transition checks OptionState, exclusive checks, typed persisted preference after sync, FontManager offset, and QApplication point size relative to the runtime platform base. The scoped restorer preserves the original application font and offset and syncs the Normal preference on normal or assertion-return exits.

The focused target built under VS18 and CTest passed 1/1. Direct offscreen QtTest exited 0 without a summary, so no direct count is claimed. `git diff --check` passed. Independent review is pending; Batch 47 remains active.

Independent review accepted F471. The Tester confirmed the four QAction transitions and cleanup, and independently passed focused CTest 1/1 and `git diff --check`. The direct offscreen invocation exited 0 without output, so no case count is claimed; the executor direct invocation also exited 0 without a summary. No full suite. F471 is independently verified and ready to commit; Batch 47 remains active pending commit.


## 2026-10-09 - F471 committed; F472 System Default Theme selected

F471, `Phase2 - Cover Small and Extra Large Font Size QAction parity (F471)`, committed as `0d972b53` on `Qt-Rewrite`. The commit contains the six reviewed test and Phase 2 tracking paths. Batch 47 is complete; the only post-commit worktree entries are the excluded pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/`.

Two independent F472 scans selected the omitted System Default Theme action in the existing MainWindow Theme parity test. Extend its Light → Dark → System Default → Light flow to assert the three exclusive actions, `OptionState`, typed persisted preference after sync, and the effective resolved theme from `ThemeService::currentTheme()` plus the window theme property. Compute the expected Light/Dark result from `QApplication::styleHints()->colorScheme()` (Unknown resolves Light); do not assume a host scheme. Restore Light while MainWindow remains alive and sync settings, retaining the existing palette/stylesheet cleanup. Keep temporary settings, English, and recent-database loading disabled; no production or CMake change. F472 is selected; Batch 48 is active.

## 2026-10-09 - F472 implementation and focused verification

Extended the existing theme parity test with the System Default QAction while retaining Dark and Light transitions. The test checks all three actions’ exclusive group, selected checks, OptionState, and typed persisted preference after sync. It computes the resolved theme from `QApplication::styleHints()->colorScheme()` (Unknown resolves to Light) and verifies ThemeService, application palette, and the window theme property. The scoped restorer returns to Light while MainWindow lives, syncs settings, and restores the original palette and stylesheet. No production or CMake change.

The VS2026 x64 focused build passed; focused CTest passed 1/1; direct offscreen QtTest passed 3/0/0; `git diff --check` passed. Independent review is pending; Batch 48 remains active.

Independent review accepted F472. The Tester confirmed all action transitions and the dynamic color-scheme expectation, and independently passed focused CTest 1/1, direct offscreen QtTest 3/0/0, and `git diff --check`. Qt warned about a missing optional configured fonts directory; packaged Inter/Pretendard fonts loaded. No full suite. F472 is independently verified and ready to commit; Batch 48 remains active pending commit.


## 2026-10-09 - F472 committed; F473 Claude Provider selected

F472, `Phase2 - Cover System Default Theme QAction parity (F472)`, committed as `88fd2088` on `Qt-Rewrite`. The commit contains the six reviewed test and Phase 2 tracking paths. Batch 48 is complete; the only post-commit worktree entries are the excluded pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/`.

Two independent F473 scans nominated System Default Language and Claude AI Provider. Select Claude in the existing MainWindow provider parity test: it already triggers Gemini and checks the local batch-dialog provider label, while Claude’s QAction, saved preference value, and consumer label have stable local behavior. System Default Language remains locale-dependent and was set aside during F469. Extend the test to trigger the actual Claude action after Gemini, assert provider state and exclusive ChatGPT/Gemini/Claude checks, typed persisted preference after sync, and a newly constructed batch dialog label identifying Claude. Retain Gemini checks. Keep temporary settings, English, and recent-database loading disabled; do not click the open button or access a browser/network. Reuse the existing restorer to return to ChatGPT and sync. No production or CMake change. F473 is selected; Batch 49 is active.

## 2026-10-09 - F473 implementation and focused verification

Extended the existing Gemini provider QAction test with Claude. It checks actual selected/exclusive actions, typed saved preference after sync, and the batch dialog’s “Copy Prompt and Open Claude” label while retaining Gemini coverage. The test uses temporary settings, English, and disabled recent database loading. It does not click the open button or access a browser/network. The existing restorer returns to ChatGPT and syncs. No production or CMake change.

The VS18 x64 focused build passed and focused CTest passed 1/1. Direct offscreen QtTest exited 0 without a summary; no direct count is claimed. `git diff --check` passed. Independent review is pending; Batch 49 remains active.

Independent review accepted F473. The Tester confirmed Gemini/Claude action state, persistence, dialog labels, fixture, and restorer, and independently passed focused CTest 1/1 and `git diff --check`. The existing executable was newer than source; its direct offscreen run exited 0 without output, so no count is claimed. No full suite or network behavior. F473 is independently verified and ready to commit; Batch 49 remains active pending commit.


## 2026-10-09 - F473 committed; F474 Microsoft Copilot selected

F473, `Phase2 - Cover Claude AI Comment Provider QAction parity (F473)`, committed as `438f541a` on `Qt-Rewrite`. The commit contains the six reviewed test and Phase 2 tracking paths. Batch 49 is complete; the only post-commit worktree entries are the excluded pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/`.

Two independent F474 scans found provider action gaps: the code scan nominated Microsoft Copilot; the plan scan noted ChatGPT’s consumer label/transition is not asserted. Select Copilot because the existing provider test already verifies ChatGPT baseline/restoration and Gemini/Claude action handoffs, while Copilot has no actual selected-action or consumer-label coverage. Extend `mainwindow_ai_comment_provider_action_parity_tests.cpp` to trigger Copilot after Claude, assert state and exclusivity across ChatGPT/Gemini/Claude/Copilot/CustomWebsite, typed persisted MicrosoftCopilot preference after sync, and a new batch dialog label containing “Microsoft Copilot.” Retain Gemini and Claude checks. Use temporary settings, English, and disabled recent-database loading; do not click the open button or access browser/network. Reuse the ChatGPT restorer and sync. No production or CMake change. F474 is selected; Batch 50 is active.

## 2026-10-09 - F474 implementation and focused verification

Extended the existing provider action test with Microsoft Copilot after Gemini and Claude. It verifies action exclusivity across all five providers, persisted typed Copilot preference after sync, and the batch dialog’s “Microsoft Copilot” label. Gemini and Claude checks remain. The test uses temporary settings, English, and disabled recent database loading; it does not click the open button or access a browser/network. The existing guard restores ChatGPT and syncs. No production or CMake change.

The VS18 focused build passed and focused CTest passed 1/1. Direct offscreen QtTest exited 0 without output, so no direct count is claimed. `git diff --check` passed. Independent review is pending; Batch 50 remains active.

Independent review accepted F474. The Tester confirmed all provider transitions, exclusivity, typed persistence, Copilot label, and ChatGPT restoration, and independently passed focused CTest 1/1 and `git diff --check`. The direct offscreen invocation exited 0 without output; no direct count is claimed. No full suite or network behavior. F474 is independently verified and ready to commit; Batch 50 remains active pending commit.


## 2026-10-09 - F474 committed; F475 Custom Website label selected

F474, `Phase2 - Cover Microsoft Copilot AI Comment Provider QAction parity (F474)`, committed as `f102e7ad` on `Qt-Rewrite`. The commit contains the six reviewed test and Phase 2 tracking paths. Batch 50 is complete; the only post-commit worktree entries are the excluded pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/`.

Two independent F475 scans found missing batch-dialog label coverage: one nominated ChatGPT at the existing default baseline, and the other nominated Custom Website after its modal action flow. Select Custom Website because the existing isolated test verifies the unique URL-entry action, saved provider, and URL; asserting its local consumer label closes the end-to-end handoff without host or network dependence. Extend `mainwindow_custom_website_ai_comment_provider_action_parity_tests.cpp` to construct a batch dialog with synthetic report data after the action saves the custom URL, then assert `speakingEvalAiBatchCopyOpen` contains “Custom AI Website.” Retain provider/URL persistence assertions and the ChatGPT/URL restorer. Do not click the button or access a browser/network. Use temporary settings, English, and disabled recent-database loading; no production or CMake change. F475 is selected; Batch 51 is active.

## 2026-10-09 - F475 implementation and focused verification

Extended the existing Custom Website modal/action parity test to construct a batch dialog after saving the custom provider and URL, then assert its “Custom AI Website” button label. Existing preference/URL persistence and ChatGPT/URL restoration checks remain. The test does not click the button or access browser/network behavior. No production or CMake change.

The VS18 focused target build passed and focused CTest passed 1/1. Direct offscreen QtTest exited 0 without a summary; no count is claimed. `git diff --check` passed. Git emitted its LF-to-CRLF normalization notice for the test file. Independent review is pending; Batch 51 remains active.

Independent review accepted F475. The Tester confirmed the custom URL modal, persistence, batch dialog label, fixture, and restorer, and independently passed focused CTest 1/1 and `git diff --check`. Its direct invocation exited 0 without a summary, so no direct count is claimed; the existing executable was newer than source. No full suite or network behavior. F475 is independently verified and ready to commit; Batch 51 remains active pending commit.

F475, `Phase2 - Cover Custom Website batch dialog label (F475)`, committed as `643d9674` on `Qt-Rewrite` with six scoped paths; Batch 51 is complete. The only remaining worktree entries are the excluded pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/`.

Independent F476 reviews found both a missing ChatGPT consumer label and an untested Direct to Student voice handoff. Choose the voice slice because it verifies a complete local transition from QAction through persisted preference into generated prompt text. Preserve the ChatGPT label gap for a later slice if still needed.

F476 implementation now covers both voice choices through the real QAction, persisted preference, and local prompt consumer. The focused target build, CTest (1/1), and diff check passed; independent verification remains pending.

Independent review accepted F476. Focused CTest passed 1/1, the direct offscreen executable exited 0 without a summary, and `git diff --check` passed. The Tester confirmed prompt behavior and cleanup. The executor's successful focused build is the build evidence; no full suite.

F476 committed as `9e58daae` with exactly six scoped paths; Batch 52 is complete. The only remaining worktree entries are the excluded pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/`. F477 discovery begins after this commit.

Select F477 for the deferred ChatGPT batch-dialog label gap. Independent plan and code scans found the same missing consumer assertion; extend the existing registered provider parity test through the real ChatGPT QAction, persisted preference, and fresh local dialog label. The other provider labels remain covered.

F477 implementation completes the provider label matrix for ChatGPT through its QAction, saved preference, and fresh local batch dialog. The executor's focused build, CTest (1/1), and diff check passed; independent verification remains pending.

Independent review accepted F477. CTest passed 1/1; the direct offscreen executable exited 0 without a summary; `git diff --check` passed. The Tester confirmed provider action/persistence, label, and cleanup. The focused artifacts postdate the source; no full suite.

F477 committed as `9a4c9e85` with exactly six scoped paths; Batch 53 is complete. The only remaining worktree entries are the excluded pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/`. F478 discovery begins after this commit.

F478 follows the provider-label matrix into the separate single-student report dialog, whose main provider button had only a Gemini assertion. The plan scan found F285/F298 still contract-dependent; the code scan found a bounded local label consumer, so this testable gap was selected. Keep the modal preview popup for a later focused slice.

F478 implementation covers the main single-student report dialog provider label across all five providers while preserving batch-dialog coverage. Both focused builds, CTests (2/2), direct QtTests (3/0 each), and diff check passed; independent review remains pending.

Independent review accepted F478. Both focused CTests passed 2/2, direct QtTests passed 3/0 each, and diff check passed. The Tester confirmed persisted provider labels and cleanup for all five providers. Only optional Qt font/offscreen warnings and Git line-ending notices were reported; no full suite.

F478 committed as `d5a0eef5` with exactly seven scoped paths; Batch 54 is complete. The only remaining worktree entries are the excluded pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/`. F479 discovery begins after this commit.

F479 covers the preview popup's provider label using the existing safe modal harness. The plan scan found only contract-dependent F285/F298; the code scan found a directly testable local consumer. Keep the preview test local: inspect the button, close the popup, and do not click it.

F479 implementation covers the preview popup label for all five providers. The executor's focused build, CTest, and diff check passed; direct offscreen invocation exited 0 without output. Independent review is pending.

Independent review accepted F479. CTest passed 1/1; direct QtTest passed 3/0/0; diff check passed. The Tester reviewed the five-provider preview labels, modal closure, and RAII restoration. No full suite or browser/network behavior.

F479 committed as `803ff239` with exactly six scoped paths; Batch 55 is complete. The only remaining worktree entries are the excluded pre-existing `agent_docs/latest_session_work.md` and `%SystemDrive%/`. F480 discovery begins after this commit.

Select F480 for Custom Website chooser cancellation rollback. The action handler has an explicit cancel branch, and the existing test already contains a safe modal timer. Verify provider and URL remain unchanged after rejecting edited text; keep invalid URL and provider-open behavior in separate slices.

F480 implementation covers Custom Website chooser cancellation without a URL write or provider change. Focused build/CTest and diff check passed; direct offscreen slot exited 0. Independent verification is pending.

Independent review accepted F480. Focused Debug CTest passed 1/1; the direct cancellation slot exited 0 without a summary; diff check passed. The Tester confirmed provider/URL rollback and RAII cleanup. No full suite or external behavior.

F480 committed as `869b7331` with exactly six scoped paths; Batch 56 is complete. Only the excluded pre-existing worktree entries remain. F481 discovery begins.

F481 discovery selected the preview Copy/Open handoff after independent plan and code scans. The existing test suite can capture QDesktopServices HTTPS URLs. Acceptance uses one synthetic ChatGPT preview, verifies exact prompt clipboard and captured ChatGPT URL, and restores the provider and handler. No browser/network or production/CMake changes. Batch 57 active; implementation pending.

Code review corrected the modal expectation: the ActionRole Copy/Open button leaves the preview open. F481 will assert it stays open after handoff, then explicitly dismiss it and verify closure. Clipboard and captured-URL assertions are unchanged.

F481 implementation and independent review accepted. Focused Ninja build/CTest passed; direct slot passed, with independent exit 0; diff checks passed. The test captures the ChatGPT URL and clipboard prompt, preserves the ActionRole modal, and restores provider/URL handler state. No full suite or external browser/network behavior; ready to commit.

F481 committed as `ae1da379` with exactly six scoped paths; Batch 57 is complete. Only the excluded pre-existing worktree entries remain. F482 discovery begins.

F482 discovery selected Custom Website preview Copy/Open handoff after independent plan and code scans. The resolver reads and returns the saved valid HTTPS URL, and the existing URL handler captures it. Acceptance uses a deterministic path/query URL, exact anonymous clipboard prompt, scoped provider/URL restoration, and the existing ActionRole modal behavior. No browser/network, invalid-URL, or production/CMake changes. Batch 58 active; implementation pending.

F482 implementation adds Custom Website Copy/Open destination coverage with scoped provider/URL restoration and intercepted HTTPS handoff. Focused build/CTest and direct slot passed; diff check passed. Independent review is pending.

Independent review accepted F482. CTest passed 1/1, direct slot exited 0, and diff check passed. The scoped test captures the saved Custom Website URL without browser/network launch and restores provider and URL settings. Ready to commit.

F482 committed as `82733b05` with six scoped paths; Batch 58 is complete. Only the excluded pre-existing worktree entries remain. F483 discovery begins.

F483 discovery selected Gemini preview Copy/Open destination coverage. The plan and code scans found it uncovered; production maps Gemini to https://gemini.google.com/app. Acceptance reuses the scoped HTTPS handler and ActionRole checks, restores provider state, and verifies clipboard anonymization. No browser/network or production/CMake changes. Batch 59 active; implementation pending.

F483 Gemini preview handoff implementation and focused checks passed: build, CTest 1/1, direct slot 3/0/0, and diff check. Independent review is pending.

Independent review accepted F483. CTest passed 1/1, direct slot exited 0, and diff check passed. The slot captures Gemini’s URL without external navigation, verifies the anonymous prompt, and preserves modal/provider cleanup. Ready to commit.

F483 committed as `3589209f` with six scoped paths; Batch 59 is complete. Only the excluded pre-existing worktree entries remain. F484 discovery begins.

F484 discovery selected Claude preview Copy/Open destination. Independent scans confirmed the destination is uncovered and production maps Claude to https://claude.ai/. Acceptance reuses the scoped handler/restorer and verifies anonymous clipboard and ActionRole modal behavior. No browser/network or production/CMake changes. Batch 60 active; implementation pending.

F484 Claude preview handoff implementation and focused checks passed: build, CTest 1/1, direct slot 3/0/0, and diff check. Independent review is pending.

Independent review accepted F484. CTest passed 1/1, direct slot exited 0, and diff check passed. The slot captures Claude’s URL without external navigation and verifies anonymous clipboard and modal cleanup. Ready to commit.

F484 committed as `4116c83f` with six scoped paths; Batch 60 is complete. Only the excluded pre-existing worktree entries remain. F485 discovery begins.

F485 discovery selected Microsoft Copilot preview Copy/Open destination. Both scans confirmed this is the remaining uncovered provider; production maps it to https://copilot.microsoft.com/. Acceptance reuses the scoped handler and provider restorer and verifies the anonymous prompt and ActionRole lifecycle. No browser/network or production/CMake changes. Batch 61 active; implementation pending.

F485 Copilot preview handoff implementation and focused checks passed: build, CTest 1/1, direct slot 3/0/0, and diff check. Independent review is pending.

Independent review accepted F485. The tester confirmed provider restoration precedes the MicrosoftCopilot write, the scoped HTTPS handler captures exactly one https://copilot.microsoft.com/ URL, and the clipboard exactly matches the anonymous prompt with STD_NAME present and student names absent. The ActionRole preview remains active until explicit rejection; the timeout handles unexpected modals. The executable lists the slot, focused CTest passed 1/1 in 8.31 seconds, direct offscreen execution exited 0, and scoped diff check passed. No full suite, browser, or network. F485 is accepted and ready to commit; Batch 61 remains active.

F485 committed as f8453210 with six scoped paths; Batch 61 is complete. Only the excluded pre-existing worktree entries remain. Batch 62 F486 candidate discovery begins; selection is pending.

F486 discovery selected invalid Custom Website URL rejection in the provider chooser. The plan scan identified this as repeatedly deferred in F466, F480, and F482; source inspection confirms an invalid/non-HTTPS value shows an Invalid AI Website warning and restores the previous provider before any URL/provider write. The code scan also found an uncovered batch-dialog Copy/Open handoff, retained as a future candidate. Acceptance: add one focused slot in mainwindow_custom_website_ai_comment_provider_action_parity_tests.cpp using temporary English settings and the existing RAII restorer. Start with ChatGPT plus a saved valid HTTPS URL, accept an HTTP replacement in the actual chooser, assert the warning title/message, dismiss it, then verify ChatGPT remains selected/persisted and the saved URL remains unchanged. No production/CMake/browser/network changes. Batch 62 active; implementation pending.

F486 implementation adds one chooser invalid-HTTP test in mainwindow_custom_website_ai_comment_provider_action_parity_tests.cpp. It enters and accepts the HTTP replacement, captures/dismisses the warning, and verifies ChatGPT and the saved HTTPS URL remain unchanged. Focused Ninja build succeeded; CTest passed 1/1; direct slot passed 3/0/0; scoped diff check passed. Routine Qt font/offscreen size-hint warnings only. Independent review is pending.

Independent review accepted F486. The tester confirmed the actual Custom Website action accepts the HTTP replacement, displays the exact Invalid AI Website warning, and preserves ChatGPT selection/persistence plus the saved HTTPS URL. The RAII restorer runs before window destruction. Focused CTest passed 1/1; direct offscreen slot passed 3/3 including setup/cleanup; the executable lists the slot; scoped diff check exited 0 with an LF-to-CRLF notice only. No browser/network. F486 is accepted and ready to commit; Batch 62 remains active.

F486 committed as 964da4e3 with six scoped paths; Batch 62 is complete. Only the excluded pre-existing worktree entries remain. Batch 63 F487 candidate discovery begins; selection is pending.

F487 discovery selected the batch AI dialog Copy/Open handoff. The plan scan found plan coverage for batch prompt creation and F477 label-only provider coverage, while the code scan confirmed the actual batch button calls copyPrompt(true) and preferredProviderUrl() with no existing Copy/Open handoff test. The scans also identified selection-change prompt reset as an alternate. Acceptance: add one slot in speaking_eval_batch_report_service_tests.cpp; RAII-restore the prior provider before seeding/syncing Gemini; create a prompt for synthetic eligible report data, click speakingEvalAiBatchCopyOpen, assert clipboard exactly matches the anonymous prompt (STD_NAME present, Alice/김민지 absent), and the scoped HTTPS handler captures exactly one https://gemini.google.com/app URL. No production/CMake/browser/network changes. Batch 63 active; implementation pending.

F487 implementation adds one batch AI dialog Gemini Copy/Open test. It checks the generated anonymous prompt, clicks the actual batch button, and verifies exact clipboard equality plus one captured https://gemini.google.com/app URL. Focused Ninja build succeeded; CTest passed 1/1; direct slot passed 3/0/0; scoped diff check passed. A routine Qt font-directory warning appeared. Independent review is pending.

Independent review accepted F487. The Tester confirmed provider restoration precedes Gemini, the batch dialog Copy/Open button copies the generated anonymous prompt, and the scoped HTTPS handler captures exactly one https://gemini.google.com/app URL without browser/network launch. Focused CTest passed 1/1 and direct native execution of the slot exited 0; the executable lists the slot and scoped diff check passed. The direct offscreen run timed out, as did a simple control slot under the same offscreen setup; the cause was not established. F487 is accepted and ready to commit; Batch 63 remains active.

F487 committed as efa93a42 with six scoped paths; Batch 63 is complete. Only the excluded pre-existing worktree entries remain. Batch 64 F488 candidate discovery begins; selection is pending.

F488 discovery selected invalidation of batch-dialog generated content when the Include selection changes. Both plan and code scans confirmed there is no post-generation selection-change test; production reset clears the selected IDs, prompt, response, review rows, and parse summary, then disables Copy, Copy/Open, Parse, and Apply while Create Prompt remains available for a remaining eligible student. Acceptance: add one focused slot in speaking_eval_batch_report_service_tests.cpp with two eligible reports; create the two-student prompt and parse valid response blocks to populate review state; uncheck the second Include item; assert prompt/response/summary/review clear, dependent buttons disable, and Create Prompt stays enabled; recreate and verify only the remaining student ID is in the prompt. No production/CMake/browser/network changes. The code scan also found response-edit invalidation, but selection change exercises the broader reset. Batch 64 active; implementation pending.

F488 implementation adds one batch Include-change reset test. It starts with two eligible reports, creates a prompt, parses two Ready response blocks, unchecks the second Include item, verifies all generated/review state clears and dependent actions disable, then regenerates for STUDENT_01 only. Focused Ninja build succeeded; CTest passed 1/1; direct slot passed 3/0/0 in 19 ms; scoped diff check passed. A routine Qt font-directory warning appeared. Independent review is pending.

Independent review accepted F488. The tester confirmed two Ready rows are created before unchecking the second Include item; the prompt, response, summary, and review rows clear; Copy, Copy/Open, Parse, and Apply disable; Create remains enabled; regeneration contains only STUDENT_01. Focused CTest passed 1/1; direct offscreen slot passed 3/3; executable lists the slot and the build is fresh; scoped diff check passed with a line-ending notice only. No full suite, browser, or network. F488 is accepted and ready to commit; Batch 64 remains active.

F488 committed as f4c10bfc with six scoped paths; Batch 64 is complete. Only the excluded pre-existing worktree entries remain. Batch 65 F489 candidate discovery begins; selection is pending.

F489 discovery selected batch-dialog response-edit invalidation. Both scans confirmed the textChanged handler clears parsed review rows and the parse summary and recalculates Parse/Apply state, but no test edits a response after a successful parse. F488 covers the separate Include-checkbox reset. Acceptance: one focused slot in speaking_eval_batch_report_service_tests.cpp with one eligible report; create prompt, enter a valid response, parse to one Ready row with Apply enabled, then edit the response. Assert the edited response and prompt remain, old review/summary clear, Apply disables, Parse remains enabled, and Copy/Copy/Open stay available. Reparse and verify the review reflects the edited text. No production/CMake/browser/network changes.

F489 implementation adds one batch response-edit invalidation test. It parses a valid response into a Ready row, edits a phrase, confirms stale review and summary clear while prompt/response and copy/parse actions remain available, then reparses and verifies the edited phrase in review. Focused Ninja build succeeded; CTest passed 1/1; direct slot passed 3/0/0; scoped diff check passed. A routine Qt font-directory warning appeared. Independent review is pending.

Independent review accepted F489. The Tester confirmed the test creates a prompt and Ready review row, edits the response, verifies prompt/edited response remain while stale review/summary clear and action states update, then reparses and sees the edited phrase. The executable lists the slot; focused CTest passed 1/1; direct offscreen slot passed 3/3; scoped diff check passed with a line-ending notice only. No full suite/browser/network. F489 is accepted and ready to commit; Batch 65 remains active.

F489 committed as db95dde0 with six scoped paths; Batch 65 is complete. Only the excluded pre-existing worktree entries remain. Batch 66 F490 candidate discovery begins; selection is pending.

F490 discovery selected the empty-response boundary in the batch dialog. Both scans confirmed clearing response text after a Ready parse should clear stale review/summary and disable Parse/Apply while preserving the generated prompt and copy controls; this adds the empty state missing from F489 nonempty edits. Acceptance: add one focused slot in speaking_eval_batch_report_service_tests.cpp with one eligible report, create prompt, parse valid response into one Ready row, clear the response, assert response/review/summary empty, Parse and Apply disabled, prompt unchanged and Copy/CopyOpen enabled, then restore the valid response and verify parse/review can recover. Dialog-level malformed-status mapping remains a later candidate because parser outcomes already have unit coverage and dialog mapping is a broader case. No production/CMake/browser/network changes. Batch 66 active; implementation pending.

F490 implementation adds one response-clear regression test. It parses a valid response into a Ready row, clears response text, verifies review/summary clear and Parse/Apply disable while prompt and copy controls remain, then restores the response and confirms parsing/review recover. Focused Ninja build succeeded; CTest passed 1/1; direct offscreen slot passed 3/0/0; scoped diff check passed. A Qt font-directory warning appeared; Git printed an LF-to-CRLF notice. Independent review is pending.

Independent review accepted F490. The Tester confirmed parsing reaches Ready, clearing response clears review/summary and disables Parse/Apply while preserving prompt and copy controls, and restoring valid response restores the Ready row. The executable lists the slot; focused CTest passed 1/1 in 8.51 seconds; direct QT_QPA_PLATFORM=offscreen invocation exited 0; scoped diff check passed with a line-ending advisory only. No full suite/browser/network. F490 is accepted and ready to commit; Batch 66 remains active.

F490 committed as ac2b8042 with six scoped paths; Batch 66 is complete. Only the excluded pre-existing worktree entries remain. Batch 67 F491 candidate discovery begins; selection is pending.

F491 discovery selected dialog-level mapping of batch parser classifications. The plan scan identifies the malformed-status mapping as a deferred candidate from F490; the code scan confirms parser unit tests cover duplicate/malformed/unknown classifications, while no dialog test verifies review-row statuses or unknown-ID summary. Acceptance: add one focused slot in speaking_eval_batch_report_service_tests.cpp with three eligible reports; parse a duplicated STUDENT_01 block, valid STUDENT_02 block, truncated STUDENT_03 block, and unknown STUDENT_99 block. Assert row statuses are Duplicate response blocks, Ready, and Malformed response block; only the valid row is checked for Apply; summary exactly reports 1 of 3 parsed and STUDENT_99 ignored. No production/CMake/browser/network changes.

F491 implementation adds one dialog-level parser-status test. It verifies duplicate STUDENT_01 maps to Duplicate response blocks, valid STUDENT_02 to Ready, truncated STUDENT_03 to Malformed response block, and the valid row alone is checked. The summary reports 1 of 3 selected students parsed and STUDENT_99 ignored. Focused Ninja build succeeded; CTest passed 1/1; direct offscreen slot passed 3/0/0; scoped diff check passed. Routine Qt font warning and LF-to-CRLF notice only. Independent review is pending.

Independent review accepted F491. The Tester confirmed exact row statuses (Duplicate response blocks, Ready, Malformed response block), check states (unchecked/checked/unchecked), Apply enabled, and summary: 1 of 3 selected students were parsed. Unknown IDs were ignored: STUDENT_99. The executable lists the slot; focused CTest passed 1/1 in 8.53 seconds; direct offscreen invocation exited 0 but emitted no per-slot output; scoped diff check passed. No full suite/browser/network. F491 is accepted and ready to commit; Batch 67 remains active.

F491 committed as d6564476 with six scoped paths; Batch 67 is complete. Only the excluded pre-existing worktree entries remain. Batch 68 F492 candidate discovery begins; selection is pending.

F492 decision: selected the batch prompt redaction handoff for an unchecked classmate's English/Korean name. Code discovery showed this narrow dialog edge lacks direct coverage; the existing UI disclosure promises name removal, and existing mixed-row coverage already clicks Apply. Acceptance is recorded before implementation in the Phase 2 plan; no production change is expected unless the test exposes a defect.

F492 adds regression coverage for the batch-dialog-to-prompt redaction handoff. An eligible but unchecked classmate's English and Korean names mentioned in selected feedback are converted to CLASSMATE; the selected student's names become STD_NAME. Executor and independent Tester verified the slice with focused build/CTest/offscreen checks; the font-directory warning is environmental. Ready to commit.

F492 committed as 31f84450 with six scoped paths. The only post-commit worktree entries are the excluded latest_session_work.md change and %SystemDrive%/. Batch 68 is complete; Batch 69 F493 discovery begins with selection pending.

F493 decision: test opting out of one otherwise valid AI comment in the batch review table. The plan scan's prompt-reset alternative lacks a precise trigger and may overlap F488's Include-checkbox invalidation; the code scan found a crisp gap in checked/valid filtering. F252 already records that filtering as application behavior.

F493 verifies the review-table opt-out boundary: unchecking both valid comments disables Apply; rechecking one applies only that accepted comment. Independent focused verification passed; this remains a UI test with no production change.

F493 committed as 57da53c7 with six scoped paths. The only post-commit worktree entries are the excluded latest_session_work.md change and %SystemDrive%/. Batch 69 is complete; Batch 70 F494 discovery begins with selection pending.

F494 decision: make the overwrite-decline state observable in the existing batch-dialog test. The decline/retry behavior is already exercised, but without showing the dialog it does not prove that the UI stays open with its Ready review selection intact. Acceptance requires visible state after decline and the existing successful retry.

F494 adds visible-state coverage for declining an AI-comment overwrite: the batch dialog remains open and keeps the Ready selected comment, while returning no accepted comments. Retrying with confirmation preserves the existing accepted-result test. Independent focused verification passed.

F494 committed as b89fe5d4 with six scoped paths. The only post-commit worktree entries are the excluded latest_session_work.md change and %SystemDrive%/. Batch 70 is complete; Batch 71 F495 discovery begins with selection pending.

F495 decision: test cancellation after a valid AI comment is staged as Ready and selected. This closes the Phase 2 cancellation-state requirement at the batch dialog boundary; a malformed-response correction case remains a candidate for a later slice.

F495 verifies batch review cancellation after a Ready checked comment exists: Cancel rejects and closes the dialog without returning any accepted comments. Independent focused verification passed.

F495 committed as eb003134 with six scoped paths. The only post-commit worktree entries are the excluded latest_session_work.md change and %SystemDrive%/. Batch 71 is complete; Batch 72 F496 discovery begins with selection pending.

F496 decision: use the previously deferred malformed-row repair gap. A valid manual edit can recover a malformed parsed review row to a selectable state with the parser-origin advisory Ready — name placeholder was omitted, then be applied. This connects parser feedback, row validation, and accepted output in one bounded test. The 451-character edit boundary remains a separate later candidate.

F496 verifies manual repair of a malformed batch review row. The edited comment becomes valid/selectable while retaining the parser-origin name-placeholder advisory, and Apply returns the exact text/source row. Independent focused verification passed; the slice required no production change.

F496 committed as da5540bb with six scoped paths. The only post-commit worktree entries are the excluded latest_session_work.md change and %SystemDrive%/. Batch 72 is complete; Batch 73 F497 discovery begins with selection pending.

F497 decision: fill the batch dialog's missing-response-block classification gap left by F491. Pairing one missing row with one valid row verifies failure isolation: the missing row stays unchecked and the valid response remains applicable.

F497 covers failure isolation for a missing response block: the missing row remains unchecked, while a valid peer row is applied with the expected source row and restored comment. Independent focused verification passed.

F497 committed as f5f9b561 with six scoped paths. The only post-commit worktree entries are the excluded latest_session_work.md change and %SystemDrive%/. Batch 73 is complete; Batch 74 F498 discovery begins with selection pending.

F498 decision: verify AI batch IDs stay tied to original report positions when an ineligible report creates a gap. The prompt, response parser, and accepted-source mapping all use the same report index; selected IDs should remain 01 and 03 and apply to the correct two source rows.

F498 verifies stable AI prompt IDs and accepted-comment mapping across an ineligible report gap: the selected reports retain IDs 01/03 and apply to source rows 5/14 in order. Independent focused verification passed.

F498 committed as 76df67b6 with six scoped paths. The only post-commit worktree entries are the excluded latest_session_work.md change and %SystemDrive%/. Batch 74 is complete; Batch 75 F499 discovery begins with selection pending.

F499 decision: test the live UI projection when an edited AI comment crosses the 420-character preferred maximum. It should gain an advisory at 421 yet remain valid/checked/applicable under the 450 hard maximum; this complements the app-less boundary test with the dialog's visible state.

F499 verifies the dialog's preferred length advisory at the 420/421 boundary: 421 characters remain valid, selected, and applicable while showing the warning. Apply preserves the edited text. Independent focused verification passed.

F499 committed as b253db85 with six scoped paths. The only post-commit worktree entries are the excluded latest_session_work.md change and %SystemDrive%/. Batch 75 is complete; Batch 76 F500 discovery begins with selection pending.

F500 selected: cover the Korean-only prompt-name fallback through the batch flow. Existing coverage proves Korean-only eligibility and separately proves redaction when English and Korean names are present, but does not exercise prompt anonymity plus Korean-name restoration on parse/apply. Acceptance: with one otherwise eligible report whose English name is whitespace and Korean name is 김민지, generate the prompt and confirm the name is absent; parse a valid STD_NAME response, confirm the review row is Ready/checked with the Korean name restored, then apply and assert the exact restored comment and original sourceRow. Source already uses the trimmed Korean name for STD_NAME substitution and supplies both names to prompt redaction. Test-only expected; Batch 76 active, F500 implementation pending.

F500 implementation adds aiBatchDialogUsesKoreanNameWhenEnglishNameIsBlank. The Korean-only report is selected by default; the generated STUDENT_01 prompt omits 김민지; parsing restores 김민지 into the exact Ready, checked review comment; Apply accepts that exact text at sourceRow 37. Executor focused Ninja build via VsDevCmd, CTest 1/1, direct offscreen slot, function listing, and scoped diff check passed. Direct run emitted a nonfatal Qt font-directory warning. Independent verification is pending; test-only change.

F500 independent verification passed. The Tester confirmed Korean-only default selection, prompt anonymity, Ready/checked review with the Korean name restored, and exact accepted comment/sourceRow 37. Focused Ninja target build passed, CTest 1/1, direct offscreen slot and function listing passed, and diff check passed; Git emitted only its LF-to-CRLF advisory. F500 is accepted and ready to commit; Batch 76 remains active until commit.

F500 committed as 0f54d965 with six scoped paths. The only post-commit worktree entries are the excluded latest_session_work.md change and %SystemDrive%/. Batch 76 is complete; Batch 77 F501 discovery begins with selection pending.

F501 selected: cover the batch dialog’s standalone Copy Prompt handoff, distinct from Copy Prompt and Open. The plan explicitly carried this Copy-only case forward from F487 and again in F498/F500. Acceptance: with one eligible bilingual report, generate the nonempty anonymous prompt, verify STD_NAME is present and raw English/Korean names are absent, then click Copy Prompt and assert the clipboard exactly equals the generated prompt and the captured provider URL handler remains unused. Test-only expected; Batch 77 active, implementation pending.

F501 implementation adds aiBatchDialogCopyPromptCopiesWithoutOpeningUrl. The test generates an anonymous batch prompt for an eligible bilingual report, clicks the distinct Copy Prompt action, asserts the clipboard equals the exact generated prompt, and asserts the captured HTTPS URL handler stays empty. Executor focused Ninja build, CTest 1/1, direct offscreen slot, function listing, and scoped diff check passed; direct run emitted a nonfatal Qt font-directory warning. Independent verification is pending; test-only.

F501 independent verification passed. The Tester confirmed the batch prompt is anonymous, Copy Prompt places the exact generated text on the clipboard, and the captured HTTPS handler remains empty. Focused Ninja build, CTest 1/1, direct offscreen slot, function listing, and diff check passed; LF-to-CRLF advisory only. F501 is accepted and ready to commit; Batch 77 remains active until commit.

F501 committed as 030ac493 with six scoped paths. The only post-commit worktree entries are the excluded latest_session_work.md change and %SystemDrive%/. Batch 77 is complete; Batch 78 F502 discovery begins with selection pending.

F502 selected: cover the zero-selected-students prompt gate. Current tests verify selection reset with one included report remaining, while F493 unchecks review rows rather than the prompt-input selection table. The dialog enables Create Prompt when at least one Include item is checked. Acceptance: with two eligible reports initially selected, uncheck both Include items and assert Create Prompt is disabled; clicking it leaves the prompt empty; rechecking one item re-enables Create Prompt. This is the zero-selection boundary under Phase 2 §§2.3–2.4. Test-only expected; Batch 78 active, implementation pending.

F502 implementation adds aiBatchDialogDisablesPromptWhenNoReportsAreIncluded. With two eligible reports checked, unchecking both disables Create Prompt and clicking it leaves the prompt empty; rechecking one enables the action. Executor focused build, CTest 1/1, direct offscreen slot, function listing, and scoped diff check passed; direct run emitted a nonfatal Qt font-directory warning. Independent verification is pending; test-only.

F502 independent verification passed. The Tester confirmed two checked input rows, disabled Create Prompt after the last row is unchecked, no prompt from a disabled click, and re-enabled action after rechecking one row. Focused Ninja build, CTest 1/1, direct offscreen slot, function listing, and diff check passed; LF-to-CRLF advisory only. F502 is accepted and ready to commit; Batch 78 remains active until commit.

F502 committed as 4b95a041 with six scoped paths. The only post-commit worktree entries are the excluded latest_session_work.md change and %SystemDrive%/. Batch 78 is complete; Batch 79 F503 discovery begins with selection pending.

F503 selected: close an unchecked-classmate privacy leak caused by overlapping names. F492 verifies redaction when selected Alice and unchecked Bob have distinct names; current replacement applies selected “Alice” before unchecked “Alice Jones,” which can leave “Jones” in the prompt. Acceptance: select Alice, leave Alice Jones unchecked, and include both names in Alice’s notes. Generate the prompt and assert selected-student references use STD_NAME, the unchecked classmate phrase uses CLASSMATE, and no raw Alice/Alice Jones/Jones or classmate Korean name remains. Update the redaction order and add one dialog-level regression test. The ambiguous selection-reset candidate is not selected because F488 already tests the Include-checkbox reset. Production fix plus focused tests only; no CMake/browser/network changes expected. Batch 79 active, implementation pending.

F503 implementation changes prompt redaction to match trimmed names from original observations in longest-first order, then assigns STD_NAME to the selected student’s own names and CLASSMATE to others. This prevents an overlapping name such as Alice Jones from leaving “Jones” after Alice is replaced. The new batch-dialog regression failed against the original ordering at the expected token assertion and passes after the fix. Executor focused Ninja build, CTest 1/1, direct slot (3 passed), function listing, and scoped diff check passed; nonfatal font-directory warning and LF-to-CRLF advisory only. Independent verification is pending.

F503 independent verification passed. The Tester confirmed the overlapping-name prompt maps Alice to STD_NAME and Alice Jones to CLASSMATE with no raw English, suffix, or Korean names, and the existing distinct-name redaction test still passes. Focused Ninja build, CTest 1/1, direct offscreen slot, function listing, and scoped diff check passed; LF-to-CRLF advisory only. F503 is accepted and ready to commit; Batch 79 remains active until commit.

F503 committed as b07c09af with seven scoped paths, including the prompt redaction source fix. The only post-commit worktree entries are the excluded latest_session_work.md change and %SystemDrive%/. Batch 79 is complete; Batch 80 F504 discovery begins with selection pending.

F504 selected for Batch 80: add a SpeakingEvalPage Generate Comments action integration test. Existing coverage checks dialog sourceRow values and table undo separately, but does not exercise the page handoff. With an unnamed model row between two named students, the test will accept a valid comment for the later student, verify it is applied to that student’s original row with adjacent rows unchanged, and verify a single undo restores the prior value. This is integration coverage only; Batch 80 is active.

F504 implementation adds generateCommentsAppliesToOriginalRowAndUndoesAsOneAction(), driving the page button through the batch dialog and back to model row 2 across an unnamed row. It verifies filtered STUDENT_02, the accepted Carol comment, unchanged Alice and unnamed-row comments, explicit overwrite confirmation, and one undo restoring Carol’s prior comment. Executor built ClassMngrSpeakingEvalPageSaveTests via VsDevCmd; registered CTest passed 1/1, direct offscreen slot passed (3 passed), function listing and scoped diff check passed. The modal timer ordering and overwrite prompt required corrections; a 5-second safety close is present. Independent verification pending; Batch 80 active.

F504 independent verification passed. The Tester confirmed the page integration test selects Carol only after an unnamed source row, checks her STUDENT_02 prompt and Ready review row, confirms replacement, leaves Alice and the unnamed row unchanged, and restores Carol’s old comment with one undo. Independent focused build was up to date with the edited test object newer than the source; registered CTest passed 1/1, direct offscreen slot exited 0, function listing included the slot, and scoped diff check passed with only an LF-to-CRLF advisory. F504 is accepted and ready to commit; Batch 80 remains active until commit.

F504 committed as f3ced0e5, “Phase2 - Cover page AI comment sourceRow handoff (F504),” with six scoped paths. Batch 80 is complete and Batch 81 candidate discovery is underway with F505 selection pending. Post-commit worktree contains only the excluded agent_docs/latest_session_work.md change and untracked %SystemDrive%/.

F505 selected for Batch 81: verify the SpeakingEvalPage Generate Comments action honors dialog cancellation after a replacement comment is Ready. F495 tests dialog-only cancellation and empty acceptedComments; F504 tests the accepted page handoff; the page’s rejected-result return has no integration coverage. Acceptance: cancel from the page modal and assert the existing comment/model is unchanged, no undo entry is added, and dirty state remains at its pre-dialog value. Test-only; Batch 81 active.

F505 implementation adds cancelingGenerateCommentsLeavesPageStateUntouched(). It prepares a valid Ready replacement for an existing comment, cancels the page-launched batch dialog, then asserts the model rows/comment, dirty state, and zero undo entries match their pre-dialog baselines. Executor focused page-save target build, registered CTest (1/1), direct offscreen slot (3 passed), function listing, and scoped diff check passed. The modal has a bounded safety close and visible state checks; offscreen font/icon/size-hint warnings and LF-to-CRLF advisory were nonfatal. Independent verification pending; Batch 81 active.

F505 verification refinement: the Independent Tester noted that unchanged rows, dirty state, and undo count could also pass if a Cancel click returned Accepted with an empty change list. Strengthen acceptance to capture/assert the dialog’s actual `QDialog::Rejected` result after the Cancel button click; implementation and focused re-verification are underway. No product defect found. Batch 81 active.

F505 test refinement captures `QDialog::finished(int)` and now asserts that clicking Cancel produces `QDialog::Rejected`, closing the acceptance gap around empty Accepted changes. The executor reran the focused build, registered CTest 1/1, direct offscreen slot (3 passed), function listing, and scoped diff check; all passed. Existing offscreen font/SVG warnings only. Independent reverification pending; Batch 81 active.

F505 independent reverification accepted. The Tester confirmed the finished-result capture is live and safely asserts `QDialog::Rejected` after Cancel, so an Accepted empty change list cannot pass. The test also asserts Ready review, unchanged model/comment/dirty state, zero undo entries, and timeout visibility. Independent focused CTest passed 1/1; direct offscreen slot exited 0; F504/F505 appear in `-functions`; focused build was up to date with the edited object newer than source; scoped diff check passed with LF-to-CRLF advisory only. F505 is accepted and ready to commit; Batch 81 remains active until commit.

F505 committed as 735ebf64, “Phase2 - Cover page AI comment cancellation (F505),” with six scoped paths. Batch 81 is complete and Batch 82 candidate discovery begins for F506, selection pending. Post-commit worktree contains only the excluded agent_docs/latest_session_work.md change and untracked %SystemDrive%/.

F506 selected for Batch 82: extend the page-action integration to accept comments for two named students with an unnamed source row between them. Both original rows must update while the unnamed row stays unchanged, and one undo must restore both prior comments. F504 covers only one accepted comment; production gathers the accepted list and submits it to one table edit command. This records one-undo grouping as the batch-page acceptance; test-only expected. The possible single-prompt peer-name privacy extension is deferred because the explicit promise covers the current student’s name only. Batch 82 active, implementation pending.

F506 implementation extends the page-action integration to accept valid comments for both Alice and Carol (`STUDENT_01/02`) around unnamed model row 1. It asserts Ready/checked review rows, source rows 0 and 2 updated, unnamed row unchanged, one undo command, and one undo restoring both old comments. The F505 QDialog::Rejected cancellation test remains present. Executor focused build, CTest 1/1, direct offscreen slot (3 passed), function listing, and scoped diff check passed; LF-to-CRLF advisory only. Independent verification pending; Batch 82 active.

F506 coverage refinement: the Independent Tester confirmed the two-student apply/undo scenario passes but noted it replaced F504’s committed Carol-only single-comment scenario. Preserve F504 as its original separate slot and add F506 as a distinct multi-comment slot; rerun focused CTest and both direct slots. F506 remains unaccepted pending this refinement.

F506 independent verification accepted. The Tester confirmed F504’s Carol-only and F505’s cancellation slot bodies match their committed versions; F506 remains a separate multi-comment slot. It verifies both checked Ready responses, source rows 0/2 updated, unnamed row1 unchanged, one undo command, and one undo restoring both originals. Focused build was up to date with edited source newer than object; CTest 1/1; direct F504 and F506 slots exit 0; function list includes F504/F505/F506; scoped diff check passed with LF-to-CRLF advisory only. F506 is accepted and ready to commit; Batch 82 remains active until commit.

F506 committed as e6891f3f, “Phase2 - Cover multi-comment page apply undo (F506),” with six scoped paths. Batch 82 is complete; Batch 83 candidate discovery begins for F507, selection pending. Post-commit worktree contains only the excluded agent_docs/latest_session_work.md change and untracked %SystemDrive%/.

F507 selected for Batch 83: add a separate Sub Prep page integration test for selected scope forwarding across multiple weekdays/classes. Use two classes on distinct selected days (Tuesday/Thursday) and a Friday-only sentinel; drive the real print dialog with Tuesday and Thursday selected, assert the exact selected days/class IDs/order and mode reach the print-source port, then verify generated information PDF contains both selected classes and excludes the sentinel. Keep the existing F380 single-day test unchanged. The plan explicitly requires selected IDs/days/mode and filtering/order; this is test-only with no production defect shown. Do not introduce a general “union” algorithm rule. Batch 83 active.

F507 independent verification accepted. The separate page integration slot selects Tuesday and Thursday through the real print dialog and uses class IDs 100 and 43 in schedule-cell order, with a Friday-only ID 44 sentinel. It verifies the application read request is [100,43] (so ascending numeric sorting would fail), regular mode, selected-class/teacher data, generated PDF markers for both selected classes, and sentinel absence. F380 remains a separate unchanged single-day slot; the independent tester confirmed its body matches HEAD after line-ending normalization. Focused build passed; direct F380 and F507 each passed 3/3; the function list includes F507; scoped diff check passed. Registered ClassMngrSubPrepPageTests remains red at 17 passed and 5 failed in untouched existing grading, campus, Zoom, username-save, and database-state slots; F507 passes in that full run. F507 is accepted and ready to commit; Batch 83 remains active until commit.

F507, “Phase2 - Cover multi-day Sub Prep page scope (F507),” committed as a5ff8b1c with six scoped paths. Batch 83 is complete. The commit records the independently accepted Tuesday 100 / Thursday 43 regular-mode request order, selected PDF markers, Friday sentinel exclusion, and F380 preservation. Its registered target CTest remains red at 17 passed/5 failed in the untouched grading, campus, Zoom, username-save, and database-state slots; F380 and F507 each pass individually 3/3. Batch 84 discovery found an uncovered Intensive-mode page print handoff and queued the explicit packaged Release memory gate after it. Post-commit worktree entries were only excluded agent_docs/latest_session_work.md and untracked %SystemDrive%/.

F508 acceptance recorded before implementation: add a separate Sub Prep page print-action test in tests/sub_prep_page_tests.cpp, preserving F380 and committed F507. Persist ScheduleWidget’s Intensive mode, open/accept the real Generate Sub Prep dialog, select Tuesday only for the target class, and assert the print-source request carries Intensive mode and that target class ID while request.selectedClassIds excludes the Friday-only sentinel. The page-level generation tests currently assert Regular; existing Intensive coverage tests summary refresh and Application query forwarding separately, not this page action. This is a contract-coverage gap, with no production defect asserted. F509 remains the packaged Release 96-class lifecycle/memory gate; the Sub Prep plan’s prior ~306 MiB settled samples exceed its 250 MiB target. Batch 84 active, F508 implementation pending.

F508 independently verified and accepted, ready to commit. The separate page-generation slot opens the real Generate dialog with persisted Intensive mode, selects Tuesday for class 4201, excludes the Friday-only 9901 sentinel, and verifies ScheduleViewMode::Intensive plus the filtered source request before asserting the expected Load Class Information warning from the deterministic fake source failure. The temporary SQLite schema is required because Generate refreshes the persisted schedule display preference. F380 and committed F507 remain unchanged. Focused ClassMngrSubPrepPageTests build passed; direct F508 and F380 each passed 3/3; -functions lists F380/F507/F508; scoped diff check passed. Registered ClassMngrSubPrepPageTests remains red: the full target reported 18 passed and 5 failed in the same untouched grading-settings, campus-details, Zoom-credentials, username-save, and clear-database-state slots. F508 passes directly. Batch 84 remains active until commit; F509 is next as the separate Packaged Release 96-class Sub Prep memory gate.

F508, “Phase2 - Cover Intensive Sub Prep page handoff (F508),” committed as 6d6f0186 with six scoped paths. Batch 84 is complete. The committed test uses the real Generate dialog and persisted Intensive preference, selects Tuesday for target class 4201, excludes Friday sentinel 9901 from request.selectedClassIds, and verifies the source-failure warning. Direct F508/F380 each passed 3/3; the registered target remains red at 18 passed/5 failed in the same untouched slots.

F509 is committed as 37621c16. Batch 85 evidence capture is complete; the 250 MiB target and output parity remain open. F510 diagnostic tracing is complete and F511 is next for the large Sub Prep-to-My Classes widget increase.


### F509 packaged Release evidence capture - 2026-10-09

Evidence root: C:\Users\wfelt\AppData\Local\Temp\ClassMngr-F509-Evidence\subprep-20261009-01. The packaged Windows x64 Release configure, build, install, startup-test harness configure/build, both requested route processes, and evidence validator exited 0. The validator reports no failures for the selected routes; this is only 2 of 24 Phase 0 routes on Windows, with macOS universal absent, so it does not complete the Phase 0 route gate.

lifecycle-sub-prep ran the 96-class fixture through two Sub Prep refresh/leave/re-entry cycles and completed normally. Its Sub Prep lifecycle checkpoint measured 226,119,680 working-set bytes and 215,777,280 private bytes; the route later settled at 338,866,176 working-set bytes after visiting My Classes and the PDF workflow, with a 348,200,960-byte peak working set.

output-sub-prep generated Sub Prep.pdf and Rosters - By Day.pdf: 2 PDFs, 17 pages, 139,650 combined bytes. The output-operation release checkpoint reports no retained documents or operation. Its Sub Prep lifecycle checkpoint was 226,119,680 working-set / 215,777,280 private bytes; output release was 233,619,456 / 220,405,760, with 242,655,232 peak working set. At the subsequent Sub Prep-to-My Classes transition, working set rose to 300,208,128 bytes and widget count from 2,168 to 6,412. The PDF workflow released both loaded documents; at settled-1s/5s it measured 307,519,488 / 307,523,584 working-set bytes, 324,579,328 private bytes, and 316,862,464 peak working set.

The output route validator passed its selected-route checks, but the final 250 MiB target (262,144,000 bytes) remains open: its 5-second settled sample is 307,523,584 bytes. The result does not establish visual parity against a baseline. Retained JSON, manifests, PDFs, and captures remain outside the repository at the evidence root. Batch 85 evidence capture is complete; memory acceptance is not.

### F510 selected for Batch 86 - 2026-10-09

Investigate the measured working-set and widget-count increase as the packaged output route leaves Sub Prep for My Classes. Trace My Classes page construction, ownership, and release in the page manager and feature UI, and confirm which allocations explain the checkpoint delta before choosing a narrowly scoped remedy. Keep the 250 MiB gate open while cause and release behavior remain unproven.


### F510 diagnostic result - 2026-10-09

The output route takes the large measurement after My Classes activation: main.cpp calls showPage(), processes events, and then records workflow-page-left/ready. At output-operation release, the route had 2,168 Qt widgets, 9 instantiated pages, and a 233,619,456-byte working set. After entering My Classes, the page-left checkpoint had 6,412 widgets, 10 instantiated pages, and a 300,208,128-byte working set. This is a 4,244-widget and 66,588,672-byte increase.

The source path explains the timing and widget count. MyClassesPage::refresh rebuilds the full class-information navigation. For every summary, both flat and grade-grouped paths call createClassPage while adding every class tab; the page builder creates a teacher profile card, class details, and read-only text editors. Thus the 96-class fixture constructs the detailed QWidget tree for every class when My Classes first activates, although only one class tab is selected.

PageManager caches the page in its m_pages map and QStackedWidget. Leaving a page calls deactivate/releaseFeatureResources, but MyClassesPage does not override resource release or clear its generated tree on deactivation. The hidden page therefore retains its per-class widget tree during the later PDF workflow. Source evidence and the post-activation route sample strongly identify eager all-class construction plus page caching as the cause of the jump; the route does not partition the exact byte contribution per QObject, so the 66,588,672 bytes are not claimed as an isolated My Classes allocation measurement.

F510 diagnostic slice complete. F511 is selected in Batch 87 to keep the existing navigation tabs and class summaries while materializing the detailed widget tree only for the selected class and releasing the prior detail tree on selection changes. Keep the packaged 250 MiB memory gate open until the Release route is rerun.

F511 retains every My Classes tab while materializing one selected class's detail tree and clearing it immediately on selection changes. The three focused Debug CTests passed. The validated packaged 96-class output route measured 2,471 widgets and 234,868,736 working-set bytes after My Classes activation, down from F509's 6,412 widgets and 300,208,128 bytes at that checkpoint. The lifecycle route still peaked at 280,035,328 bytes during PDF reopen/render; memory and visual parity remain open. F512 begins tracing that remaining lifecycle peak.

F512 localized the lifecycle-route maximum to active PDF rendering but found the route already above 250 MiB at My Classes activation. That page activation added 321 widgets overall, and the cached page retained its selected detail tree after navigation; the PDF document was closed after rendering and the live-document metric returned to zero. F513 will release the hidden detail tree and restore it from cached summaries when My Classes returns; the memory gate remains open.

## F513 verification lesson - 2026-10-09

A successful packaged route run verifies only the exercised checkpoints and emitted metrics: lifecycle-sub-prep/output-sub-prep validation lacked My Classes metrics, so it does not establish F513's summary-read or hidden-tree behavior. Use focused My Classes re-entry tests for that contract and keep process-wide memory separate from feature attribution.

## F514 metric semantics - 2026-10-09

The Classes diagnostic separates batched query executions from returned rows: three class-info snapshot calls and zero separate teacher calls yielded 288 info and teacher rows. Keep both counts asserted instead of treating rows as requests. Process-wide working-set and widget totals do not identify memory ownership; use the explicit navigation descendant and editor counters for feature-specific object counts.

## F515 hidden Classes freshness boundary - 2026-10-10

A cached navigation summary needs invalidation coverage at every successful writer that changes displayed values while the page is hidden. Classes handles local detail and co-teacher saves, but teacher profile saves, external SchedulePage saves, and schedule imports can change teacher labels or schedules without touching the hidden page. Keep invalidation separate from widget lifetime: release the navigation widgets on leave, retain value summaries and nested editor state, and mark the summary stale only after successful external writes.

F515 also exposed a route-level cache bypass: NavigationController reloaded Classes before PageManager could reactivate a fresh cached page. Fresh root-sidebar return now skips that read, while stale and current-page routes retain their prior refresh behavior. When releasing UI widgets, retranslation must still recompute section values without rematerializing the widgets.

F516 confirmed the expected metric change after navigation release: a fresh return must rebuild the widget tree from cached values, so the two-cycle route ends with five navigation builds, while class and class-info reads remain at three each. Keep UI rebuild counters distinct from data-read counters. The lifecycle runner currently captures a one-second settled sample only; a five-second point is needed for the memory comparison.

## F517 five-second lifecycle samples - 2026-10-10

Both packaged 96-class lifecycle routes now emit settled-1s and settled-5s measurements. Their five-second working sets remain just over the 250 MiB line: Classes by 5,099,520 bytes and Sub Prep by 679,936 bytes. The samples are nearly unchanged from one second, so additional idle time alone did not bring either selected route under target. Classes navigation returned from 0 widgets on leave to 473 on re-entry with no additional class or class-info reads; its global widget count changed across the route while PageManager's instantiated-page count stayed stable. Global totals and process bytes cannot identify the owning page. F518 will count descendants per instantiated page and within the selected Classes editor while keeping object counts separate from memory attribution.

## F518 page-owner lifecycle evidence - 2026-10-10

Value-only page descendant counts and a selected-editor descendant count now appear in the startup metrics. Focused PageManager and Classes lifecycle checks passed, and the corrected paired packaged Release run passed both route validators. The Classes page count changed across each refresh/leave/re-entry cycle, while selected-editor descendant counts remained stable from refresh completion through leave and return; these counts do not estimate bytes. At the final settled snapshots, Classes had 643 descendants and its selected editor had 577; later workflow pages had also been instantiated, bringing the page-owner key set to 11. Working sets at five seconds remained 5,136,384 bytes over target for Classes and 589,824 bytes over for Sub Prep. This narrows which page owns current widget descendants, but the process memory values remain unattributed. F519 will compare current schedule rows and navigation roots with all live descendants across a normal event-loop return and page leave.

## F519 deferred widget cleanup - 2026-10-10

The packaged route confirmed the `deleteLater()` explanation for the Classes count changes. After refresh, 8 current schedule rows had 24 live row widgets; after the second refresh, 9 current rows had 42 live widgets. At the natural event-loop return, the count was 9/9. Tab roots were 1 active / 2 live after refresh, 1/1 after the event-loop return, 0/0 on synchronous leave, and 1/1 on re-entry. Focused tests reproduced the 3-old-to-2-current row window (2 current/5 live before event processing, then 2/2) and confirmed the retained Details rows. This establishes deferred cleanup timing and navigation ownership, but not process bytes per object. The five-second process working sets still exceed 250 MiB; F520 will assess whether synchronously disposing a replaced tab root is safe and useful.

## F671 Custom Color Palette typed failure feedback - 2026-10-12

F671 changed the palette preference write to a typed Technical result and
propagated the diagnostic through all seven color chooser callers. The shared
ColorUtils callback runs after the color dialog closes on both Accept and
Cancel; a failed palette write does not discard an accepted feature color.
The independent trigger-backed test verifies the original compact palette
JSON and an unrelated setting remain unchanged. Both focused CTests passed
2/2; no full suite ran. F671 is committed as
d34ace9387199dc59c856d4edfff24da700c10a2.

## F672 Theme preference transaction - accepted - 2026-10-12

F672 added a checked SettingsManager theme-write path that discards a failed
QSettings object, made the preference port return a typed result, and moved
persistence into the ThemeController transaction. The focused three CTests
passed; failure coverage confirms the prior stored theme, live theme,
preference snapshot, and checked action remain consistent, with one diagnostic
callback and a successful retry. The MainWindow modal warning binding was
source-reviewed but not rendered in a UI test. F672 is committed as
`a6543994484b5b504383c95251a29997b71c3788`.

## F673 current-campus correction feedback - accepted - 2026-10-12

PersonalDetailsPage now reports any failed typed current-campus correction,
including a saved campus ID that resolves to a combo item but still needs its
display name persisted. It keeps retrying, suppresses repeat warnings for the
same unresolved stored-value-to-selection pair, and clears suppression after a
successful correction or database-state reset. The focused page and port
CTests passed 2/2, including fallback, ID normalization, repeat, reset, and
recovery paths. F673 is committed as
`d9e8398d375c1e4c07e41feb0b3b3d81fe767cf6`.

## F674 Excel Import Timeout feedback - accepted - 2026-10-12

The Excel Import Timeout is read later by workbook validation, so a failed
save could leave the Preferences combo showing a timeout that import would not
use. F674 adds a checked typed write and restores the previous combo selection
on failure. Its real Preferences QAction test confirms the prior effective and
stored values, one diagnostic warning, and a successful retry. Both focused
CTests passed 2/2; the Visual Studio tree was blocked before compilation by
FileTracker, so verification used Ninja under the VS developer environment.
F674 is committed as `60b0159f2c3590634a116e3deecc673c0b9ac83e`.

## F675 Save Mode persistence failure - accepted - 2026-10-12

The Save Mode QAction now persists before committing its OptionState and live
PageManager mode. A failure keeps the stored value, checked action, and
effective mode unchanged, reports one diagnostic, and permits retry. Direct
programmatic `OptionState::set()` callers retain the existing callback
semantics. `ClassMngr` and both focused targets built, and the two selected
CTests passed. The MainWindow test exercises an eligible autosave timer for
failure preservation; its no-database page has no active timer after later
Automatic restoration. F675 is committed as
`72cc672f22ec23c19e6c0181b6c81bb451cd6148`.

## F676 Automatic Update preference failure feedback - accepted - 2026-10-12

The checked SettingsManager path and typed port now report sync failures and
preserve the previous preference. The real MainWindow QAction restores its
checked value on failure, reports one diagnostic through the injected handler,
and permits retry. The enabled-by-default behavior and manual Check for Updates
action remain unchanged. `ClassMngr` and both focused targets built; the exact
two port and action CTests passed. F676 is committed as
`09b848e46c75f5247c4de3796c1db9f22f27d2ea`.

## F677 Font Size persistence failure feedback - accepted - 2026-10-12

Font Size now uses a checked typed write before committing the selected action
and applying FontSizeController. Failure preserves the old setting, checked
action, FontManager offset, and QApplication font, with one diagnostic and a
successful retry. Startup hydration occurs before the persistence callback is
attached, so initialization does not issue an extra write; later programmatic
sets retain their write behavior. Both selected CTests passed 2/2. F677 is
committed as `fd1dd763503a60deb54ffa1b00c3221b20bca264`.

## F678 AI Comment Voice persistence failure feedback - accepted - 2026-10-12

The AI Comment Voice action now persists before committing its selection.
Failure preserves the old voice in storage and in report/batch prompts, with
one diagnostic; retry updates selection and prompts together. Startup
hydration performs no preference write. Both selected CTests passed 2/2.
F678 is committed as `c3ab5a7a4308e0c52230f2047a240e1c97d31348`.

## F679 AI Comment Provider persistence failure feedback - accepted - 2026-10-12

Provider selection now persists before it changes the selected option. A
failed write keeps the previous provider and subsequent report/batch provider
labels; the Custom Website path also retains the previous URL. Failures report
one diagnostic, and retry updates storage and the selected provider together.
Startup hydration still performs no write. The three focused CTests passed
3/3; no full suite ran. F679 is committed as
`e907cf058618a3554d926b189b1111b1059b27d3`.

## F680 Language Preference persistence failure feedback - accepted - 2026-10-12

Language changes now use checked typed persistence. A failed QAction save
preserves the selected action, LanguageService locale, global font, and
translated UI, reports one diagnostic, and allows retry. Startup hydration
does not make an ordinary write; programmatic OptionState changes retain
their prior callback behavior while reporting failures. The three selected
CTests passed 3/3; no full suite ran. F680 is committed as
`b85bfd582dde286e86413ba00c4f42c52c0a0644`.

## F681 Sidebar Display persistence failure feedback - selected - 2026-10-12

Sidebar tooltips and overflowing-text marquee are both stored through void
SettingsManager calls. A failed write can leave the checked controls or live
Sidebar behavior inconsistent with the saved values. F681 will add one
checked write for both settings, restore both exact prior values on sync
failure, and preserve the prior action and live behavior with one diagnostic.
Retry must align storage, controls, and Sidebar behavior. Existing defaults,
legacy QVariant coercion, key names, and successful behavior stay intact.
The full matrix and two exact existing CTests are in the Phase 2 progress log.

## F681 Sidebar Display persistence failure feedback - accepted - 2026-10-12

Sidebar tooltips and overflowing-text marquee now use a checked two-key write.
A failed sync restores both exact previous values or absences, preserves
unrelated settings and the live Sidebar behavior, rolls back the selected
action, and reports one diagnostic. Retry persists both values and applies
the new behavior. The settings-port and MainWindow overflow-action CTests
passed 2/2; no full suite ran. F681 is committed as
`e644a60a604c19d6895336659b0f7a538b1a3903`.

## F682 PDF Viewer Background failure feedback - accepted - 2026-10-12

The PDF Viewer Background port currently writes through the void
SettingsManager API, and OptionState changes its value before invoking that
write without receiving a result to gate the viewer update. A failed sync can
therefore leave the checked action, selected state, stored setting, and viewer
appearance out of sync. F682 added checked typed persistence and a pre-commit
path that preserves the prior selection, stored value, viewer/viewport
properties, and palette on failure, with one diagnostic and a successful
retry. The `Default`/`White`/`Black` mapping, canonical key, and direct
programmatic OptionState persistence remain intact.

`ClassMngr` and the two feature targets built in the Windows x64 Debug Ninja
tree under Visual Studio 2026 Developer Command Prompt v18.10.1. The exact
PDF Background port and MainWindow parity CTests passed 2/2. The selected
existing `ClassMngrAiCommentOptionsTests` CTest failed in two Theme direct-set
assertions: `themeDefaultsToSystemDefaultAndPersists` (expected 2, got 0) and
`saveModeStartupAndWritesCanonicalValues` (expected 1, got 0). The PDF
Background slot passed when run directly; F682 did not change the Theme
path. No full suite ran. F682 is committed as
`086a55c07a806be21eb56e2a946712184f979a5c`.

## F683 Theme programmatic persistence - accepted - 2026-10-12

F682's selected `ClassMngrAiCommentOptionsTests` regression target identifies
the gap: standalone `ActionRegistry` calls to `themeState->set()` expect the
canonical Theme preference to persist, but F672 moved writes into
`ThemeController`, which is only attached by MainWindow. This is a separate
existing contract gap exposed by the broader regression target, not an F682
PDF Background regression. Restore the typed standalone persistence callback
and keep MainWindow's failure-aware Theme path as the single writer for
connected application actions. Preserve canonical enum values, the existing
default persistence behavior, and the failure rollback/diagnostic contract.
The restored callback writes the mapped Theme value during hydration and
subsequent standalone programmatic changes. Once connected, ThemeController's
pre-commit gate owns the single save/apply operation and suppresses the
standalone callback. Failed writes leave state, action, live theme, and
preference snapshot unchanged; the retry path still succeeds with one
diagnostic.

`ClassMngr` and the four selected targets built in the Windows x64 Debug Ninja
tree under Visual Studio 2026 Developer Command Prompt v18.10.1. The exact
CTests passed 4/4: `ClassMngrAiCommentOptionsTests`,
`ClassMngrNextPlatformSettingsManagerThemePreferencesPortTests`,
`ClassMngrStartupVisualSettingsTests`, and
`ClassMngrMainWindowThemeActionParityTests`. Both previously failing direct
Theme slots now pass. The Visual Studio generator was blocked before
compilation by FileTracker `E_ACCESSDENIED`; no full suite ran. F683 is
committed as `db3578b7aa3d24f0da956cf63e1ee6d870e0ae39`.

## F684 PDF Page Spacing checked persistence - selected - 2026-10-12

The Page Spacing port writes through void SettingsManager calls, while
MainWindow's OptionState `onChanged` immediately updates the PDF viewer. A
failed write therefore cannot preserve the old selected action and visible
spacing. Select this cross-platform candidate over AI Comment Custom Website,
whose separate URL save, provider save, validation, and modal cancellation
make its acceptance boundary broader; the PowerPoint notice is Apple-only.
Keep the exact page-spacing key and legacy conversions. Batch 159 is active
with F684; its acceptance matrix is in the Phase 2 progress log.

## F684 PDF Page Spacing checked persistence - accepted - 2026-10-12

The checked page-spacing write now returns typed errors and restores the exact
previous QVariant or absent key after sync failure. Standalone hydration and
direct `OptionState::set` persistence remain intact. Connected QAction and
programmatic changes save before committing state or applying viewer spacing;
failure preserves the action, state, storage, and live spacing, reports one
diagnostic, and allows retry. `ClassMngr` plus the port, MainWindow parity, and
standalone `ClassMngrAiCommentOptionsTests` targets built; the exact three
CTests passed 3/3. No full suite ran. F684 is committed as
`73948dfa0f9d302be8a1cd5bfb767ee090d242a3`. Batch 159 is complete.

## F685 Skip Version checked persistence - selected - 2026-10-12

The candidate scan compared the Custom Website URL/provider pair, the skipped
update version, and the PowerPoint data-access notice. Select the skipped
version's single-key write because its cross-platform port and automatic-update
controller tests already cover the surrounding behavior; a failed Skip
Version write currently closes the dialog and suppresses prompts in memory.
F685 makes that action persist before close/suppression, leaving the stored
value and dialog open on failure with one diagnostic and a successful retry.
Existing read, trimming, key, and successful behavior stay intact. The legacy
clear path for unskip and stale-version cleanup is deferred. Batch 160 is
active; the full matrix is in the Phase 2 progress log.

## F685 Skip Version checked persistence - accepted - 2026-10-12

The checked `updates/skippedVersion` write restores the exact prior QVariant or
key absence when synchronization fails. UpdateController now saves before the
automatic Skip Version dialog closes or changes suppression state. On failure
the prompt stays open with its previous displayed value and one inline
diagnostic; retry saves and completes the action. `ClassMngr` and the port and
automatic-startup targets built in the Windows x64 Debug Ninja tree under VS
2026 Developer Command Prompt v18.10.1; the exact two CTests passed 2/2. No
full suite ran. Commit: `8360c8a0181858b4a79fa042f62a46bf771d7031`.

## F686 checked Skip Version clear - selected - 2026-10-12

Make the skipped-version clear operation checked and typed for both user
Unskip and stale-version reconciliation. A user Unskip must update the dialog
and reset prompt suppression only after the key is durably removed. A failed
clear preserves the saved/displayed version and current action, keeps the
dialog open, reports one inline diagnostic, and can be retried. Stale cleanup
is a separate background case: a failed removal preserves the setting and
display, does not suppress an eligible newer update prompt, and can retry on a
later check. The full matrix is in the Phase 2 progress log; Batch 161 is
active.

## F686 checked Skip Version clear - accepted - 2026-10-12

The checked clear restores the exact saved value or key absence after sync
failure and preserves unrelated settings. User Unskip now preserves the
displayed state and automatic-prompt suppression on failure, shows one
diagnostic, and clears the setting only after success. Stale cleanup keeps a
newer update eligible for prompting after a failed removal and succeeds on a
later check. `ClassMngr` and the three selected targets built in the Windows
x64 Debug Ninja tree under Visual Studio 2026 Developer Command Prompt
v18.10.1; the exact three CTests passed 3/3. Invalid stored text was not
separately failure-injected; no full suite ran. Commit:
`31511035b7f0d492a37241ac454523a99716c7a7`.

## F687 Last Selected Campus checked persistence - accepted - 2026-10-12

The checked `campus/lastSelectedJsonId` writer restores the exact previous
QVariant or absent key after sync failure and returns a typed `Technical`
result. The dashboard reports a failed preference save while retaining the
successfully loaded campus and its visible data. A later selection saves and
clears the diagnostic. `ClassMngr` and the port/dashboard test targets built
in the Windows x64 Debug Ninja tree under the Visual Studio 2026 x64
developer environment; the exact two CTests passed 2/2. The Visual Studio
generator stopped at ZERO_CHECK with FileTracker `E_ACCESSDENIED`; no full
suite ran. F687 is committed as
`6b7c01fa255637689a30fe355431827896b03985`. Batch 162 is complete.

## F688 Last Database Directory checked persistence - selected - 2026-10-12

`FileController::rememberDatabaseDirectory()` funnels successful database
load, Save As, and export paths into one void `files/lastDirectory` preference
write. Select this cross-platform candidate over the Apple-only PowerPoint
notice. Add a checked typed write and one warning on failure while preserving
each already-completed file operation. Existing port, workspace lifecycle,
and MainWindow Save As/export tests provide focused coverage. Batch 163 was
active when F688 was selected and has since completed; the exact matrix and
acceptance are in the Phase 2 progress log.

## F692-F694 display-time parsing - 2026-10-12

F692 centralized ScheduleBuilder's eight display-time formats in the Domain
parser without changing its strict canonical time parser. F693 added a typed
format allowlist so roster printing could share that implementation while
retaining its narrower spaced AM/PM and H:mm grammar. The default overload
keeps all eight F692 formats. F693 is committed as
504316a9c24c076e9d6aa474a5b713e9abd52e66; the four-target Windows x64 Debug
Ninja build and three focused CTests passed. No full suite ran.

The roster test confirmed that Qt's H:mm format reads 4:00 as 04:00. Use an
explicit 16:00 fixture when asserting an afternoon result. F694 reuses the
default parser in Sub Prep's duplicate eight-format meeting-time reader. Its
three direct model test targets must compile schedule_value_parser.cpp
directly; linking the broad legacy ClassMngrDomain object target would
duplicate existing test objects. Preserve visible-day filtering, invalid-time
omission, ordering, grouping, and labels while making that migration.

## F694-F695 continuation - 2026-10-12

F694 is committed as b1654499e391656b0e7abb5625a1e1af293bc5bb. Its five
Windows x64 Debug Ninja targets built, and the four focused CTests passed
4/4. No full suite ran.

For F695, ClassTimeValidator's h:mm AP round-trip check is part of its input
contract. The generic display parser may accept forms that the validator's
round-trip rejects. Route the parse through the restricted Domain overload but
retain the caller's round-trip equality check so lowercase input still
normalizes while padded, compact, and seconds forms remain invalid.

## F695-F696 continuation - 2026-10-12

F695 is committed as `b5bf5672cf826180cbcc8964738f3450adaad365`. The product,
SharedPolicy, and ClassDetails save-parity targets built in the Windows x64
Debug Ninja tree under the VS 2026 developer environment; the two exact CTests
passed 2/2. A plain shell initially lacked MSVC standard-header paths, and the
Developer Command Prompt retry built fresh executables. No full suite ran.

F696 is committed as `1437528297279a0814b664eafd5dc8622c5d069e`. The product
and schedule print-model test targets built in the Windows x64 Debug Ninja
tree under the VS 2026 x64 developer environment, and the exact focused CTest
passed 1/1. Direct cases preserve malformed and whitespace-padded labels,
12/24-hour display, 50/55-minute ranges, and midnight crossing. No full suite
ran.

F697 is committed as `0e6ddf5a6ec06cb1f76b8e9534890edd43327114`. The product,
ClassTab navigation model, Classes Page, and Sub Prep Page test targets built
in the Windows x64 Debug Ninja tree. The exact navigation model CTest passed
1/1 with a fresh executable and test object. Coverage includes all eight
display formats, trimmed input, malformed compact fallback, invalid-time
sorting, and seconds omission from minute ordering. No full suite ran.

F698 is committed as `9ff01caa2b2b7214f529f235c8fb1732ff16166f`. `ClassMngr`
and `ClassMngrSchedulePrintModelTests` built in the Windows x64 Debug Ninja
tree; the focused CTest passed 1/1 with fresh helper/model and test objects
and executable. Coverage verifies 15:00/15:55 empty, 16:00 Essay, malformed
and whitespace-padded Essay fallback, plus weekend/intensive behavior. No
full suite ran.

F699 is committed as `958962356eb3fe8652fa43b32354a1d2c98dd7ec`. `ClassMngr`
and `ClassMngrCalendarEventCacheTests` built in the Windows x64 Debug Ninja
tree; the focused CTest passed 1/1 on final fixtures with fresh adapter
objects and test executable. Coverage retains all five injected projection
records while both legacy consumers expose only the canonical timed event,
and directly asserts model start/end parity. No full suite ran.

F700 is selected in Batch 175 to reuse the Domain display-time parser in the
two matching Schedule Import review minute helpers. Use the explicit ordered
four-format allowlist, retaining trim, minute-of-day conversion, and -1 for
invalid input. Keep `compactTimeDisplay` and `reconciliationTimeDisplay`
unchanged because they parse raw untrimmed strings and have different
fallbacks. Extend presentation and review-dialog tests to cover supported
formats, trimming, invalid time, and order; add parser source to the dialog
test target because the formatter migration already depends on it. The exact
build/CTest matrix is in the Phase 2 progress log.

## Phase 2 Schedule Import repository time parser - 2026-10-12

F700 is accepted and committed as
`ec0728b15f3ac59571fa9415d3058425e9f07b69`. `ClassMngr` and
`ClassMngrScheduleImportDialogTests` built in the Windows x64 Debug Ninja
tree, and the exact CTest passed 1/1 with fresh review-helper and test objects
and executables. Coverage includes all four supported display-time formats,
trimmed input, malformed review status with Import disabled, and compact
AM/PM through the review overlap path. No full suite ran.

Batch 175 is complete. Read-only discovery compared the Schedule Import
repository's matching four-format parser with the Calendar Page's canonical
projection formatter. F701 selects the repository helper because it has the
same explicit format and trim contract as F700 and can be verified through
the typed repository path. The Calendar Page candidate is deferred because
its private rendering helper has no direct malformed/padded projection test
seam. F701 is selected in Batch 176: migrate only
the repository's `timeMinutes` helper to the explicit four-format Domain
parser, preserving -1 failure behavior, raw persisted time strings, and
existing validation/write behavior. The matrix is recorded before
implementation in the Phase 2 progress log. Phase 2 remains In Progress with
Gates 1 and 2 Partial.

## Phase 2 Speaking Evaluation report-folder time parser - 2026-10-12

F701 Schedule Import repository time parsing is accepted and committed as
`c95b476ca69bc1d3ae53a1b882c703b8f28170f5`. Its focused repository tests
passed after correcting the malformed-time case to reach the projection-time
validation path. For F702, prefer Speaking Evaluation's `shortTime` helper:
the public default-output-directory service test observes its result directly,
and the batch service test target already links the runtime containing the
Domain parser. Keep the explicit six-format allowlist and existing fallback;
the default parser overload would add seconds formats. Calendar projection
parsing is deferred because its malformed input is not directly injectable
through the existing public test seam. F702 is selected in Batch 177, with its
acceptance matrix recorded before implementation in the Phase 2 progress log.

F702 Speaking Evaluation report-folder time parsing is accepted and committed
as `a8ca0f889932ab59e6ef47584a298dae18626b3d`. The exact target CTest passed
1/1 in the existing Windows x64 Debug Ninja tree after the standard Visual
Studio build tree failed before compilation with FileTracker
`E_ACCESSDENIED`. An initial run exposed test expectations that omitted the
existing colon-to-hyphen filesystem sanitization; the matrix and assertions
were corrected, preserving production behavior. All six accepted formats,
trimmed input, malformed fallback, and zero-minute omission remain covered.

For F703, the two independent parser-consumer sweeps selected the paired
Schedule Import review display helpers. Their parser formats match, but their
failure contracts differ: compact display returns raw input, while
reconciliation HTML-escapes it. The Domain parser trims, so require exact
raw/trimmed equality before parsing and keep the single `h:mm AP` allowlist.
F703 is selected in Batch 178; its matrix is recorded before implementation
in the Phase 2 progress log.

F703 is accepted and committed as
`aedb61b51fd3c7de938bee8dfb2124fd9c0c5f1c`. The Windows x64 Debug Ninja
build passed for the product and Schedule Import dialog test target; its exact
CTest passed 1/1. Direct compact and public `classDifferences` cases cover
spaced conversion, raw padded/unsupported fallback, and HTML escaping.

F704 is accepted and committed as
`b665f09240470e78b08df7686fb4337a1bce052b`. `ClassMngr` and
`ClassMngrInitialSetupWizardClassCreateSaveParityTests` built in the existing
Windows x64 Debug Ninja tree under VS 2026 x64 Developer; the exact CTest
passed 1/1. Public wizard-flow cases reject padded end and malformed start
values, retain the blank class after failure, and confirm no details or
schedule writes. No full suite ran.

F705 is accepted and committed as
`102a47332711ca680f4968ba9b58979d8b0ad9cb`. `ClassMngr` and
`ClassMngrScheduleImportTests` built in the Windows x64 Debug Ninja tree
under the VS 2026 x64 Developer environment; exact CTest passed 1/1 after
correcting a test-fixture encoding issue. Public apply tests cover canonical
verbatim persistence, whitespace/AM-PM/seconds/malformed rejection with
rollback, and existing Qt `HH:mm` behavior for a one-digit hour. No full
suite ran.

F706 is accepted and committed as
`6b536764c36f7baa96da14c912d78f63d8d8eca7`. `ClassMngr` and
`ClassMngrCalendarEventRepositoryTests` built in the Windows x64 Debug Ninja
tree; exact CTest passed 1/1. Canonical times round-trip, padded/malformed
values leave only the affected `QTime` invalid, and one-digit input preserves
Qt `HH:mm` behavior through `getCalendarEvent`. No full suite ran.

F708 is accepted and committed as
`8c58fd0f07867ba2608a1f10a8ba3012422b35cf`. `ClassMngr` and
`ClassMngrDialogShellTests` built in the Windows x64 Debug Ninja tree under
VS 2026 x64 Developer; exact CTest passed 1/1. Padded and malformed start/end
draft cases confirm invalid-time defaults and canonical `eventData()` output;
existing all-day/unconfirmed behavior remains covered. No full suite ran.

F710 is selected from Batch 178 for the Excel-only `row.timeLabel` parser in
`paintSchedule`. Migrate only to the `PaddedHourMinute24Hour` Domain format
with a raw-whitespace guard. Preserve the even-hour yellow, odd/invalid gray
background rule, non-Excel palette behavior, and separate range-label
formatting. Extend the focused `ClassMngrSchedulePrintPdfTests` through its
existing service test seam; runtime already links the parser. F707 is deferred
because its helper chain has no observed app caller; F709 is deferred because
its fixture does not readily allow malformed raw times. The F710 matrix is
recorded before implementation in the Phase 2 progress log.

## Phase 2 Schedule Print Excel time-label parsing - 2026-10-12

F710 is accepted and committed as
`276ac0dd53e38eb6d021e020013eb7fbf57376cb`. `ClassMngr` and
`ClassMngrSchedulePrintPdfTests` built in the Windows x64 Debug Ninja tree;
the exact CTest passed 1/1. Rendered PDF checks preserve gray for 09:00,
yellow for 10:00, and gray for trailing-space and malformed labels. No full
suite ran.

F711 is selected in Batch 178 for the four Calendar Event port
`legacyTime` helpers (single save, import-save, series-create, and
series-edit). Use the explicit `PaddedHourMinute24Hour` Domain format while
preserving exact canonical `HH:mm` with raw-equals-trimmed and round-trip
checks. The public port test target verifies canonical conversion; malformed
and padded inputs are rejected by request validation before the private
helpers, so they must be described as boundary validation coverage. Preserve
optional-time absence/clear behavior, error mapping, import and series save
ordering, and transactions. The acceptance matrix is recorded in the Phase 2
progress log before implementation. F707 and F709 remain deferred for their
documented missing app callsite and raw-input fixture constraints. Phase 2
remains In Progress with Gates 1 and 2 Partial.

## Phase 2 Calendar Event port time parsing - 2026-10-12

F711 is accepted and committed as
`147715182c75f2ed874cece287a4b8ac496ec5f2`. `ClassMngr` and
`ClassMngrNextPlatformApplicationServicesCalendarEventPortTests` built in the
Windows x64 Debug Ninja tree under the VS x64 Developer environment. The exact
registered CTest passed 1/1. Eight public-boundary cases reject padded starts
and malformed ends across save, import-save, series-create, and series-edit.
They confirm request-validation errors, trigger-guarded no-save behavior, and
preservation of the seeded row and row count. Existing canonical conversion
coverage remains. No full suite ran.

F712 is selected in Batch 178 for the paired input parsing loops in the Next
Sub Prep schedule-summary port. Replace only the duplicated eight-format
parse loops with the default Domain display-time parser, which keeps the same
format set and trimming behavior. Preserve meeting-summary invalid-time
omission and `N/A`, unknown navigation ordering, compact valid navigation
formatting, and the malformed-text fallback that can retain nonblank input.
The public SQL-backed port fixture can inject raw values and assert
`meetingText`, navigation text, and ordering; no CMake change is expected.
The acceptance matrix is recorded in the Phase 2 progress log before
implementation. F707 and F709 remain deferred for their documented callsite
and malformed-input seam constraints. Phase 2 remains In Progress with Gates
1 and 2 Partial.

## Phase 2 Next Sub Prep schedule-summary parsing - 2026-10-12

F712 is accepted and committed as
`c38447fda31bb93ab47b04250a3a007ca5c97045`. `ClassMngr` and
`ClassMngrNextPlatformApplicationServicesSubPrepPrintSourcePortTests` built
in the Windows x64 Debug Ninja tree under the VS x64 Developer environment.
The exact registered CTest passed 1/1. SQL-backed public-port cases cover
canonical 24-hour, alternate AM/PM, trimmed valid, and malformed raw values,
preserving summary omission/`N/A`, navigation fallback, and unknown order. An
initial focused failure was fixture validation (`student_name.english.too_long`);
valid fixture names fixed it. The direct new case then passed, and the exact
CTest passed. No full suite ran.

F713 is selected in Batch 179 for the strict schedule-slot start-minute parser
`scheduleStartMinute` in `schedule_widget.cpp`. Reuse the Domain parser with
the explicit unpadded and padded 24-hour formats while preserving its ASCII
digit shape, range checks, and no-whitespace acceptance. Invalid cell labels
must continue warning without saving. The public preview-model/cell-click
test seam covers persistence and the invalid-input path. Add the parser source
to the focused Schedule Widget test target because it lacks the runtime link.
The acceptance matrix is recorded in the Phase 2 progress log before
implementation. F707 and F709 remain deferred for their documented missing
app callsite and malformed-input fixture constraints. Phase 2 remains In
Progress with Gates 1 and 2 Partial.

## Phase 2 Schedule Widget slot-time parsing - 2026-10-12

F713 is accepted and committed as
`141e537577229cf74ab755d884a34e616ffcc744`. `ClassMngr` and
`ClassMngrScheduleWidgetTests` built in the Windows x64 Debug Ninja tree under
the VS x64 Developer environment; the exact registered CTest passed 1/1.
Public click coverage verifies `9:00` and `09:00` save as 09:00 (540
minutes). Whitespace, seconds, AM/PM, malformed, and full-width-digit values
produce a warning, no save, and unchanged preview state. CMake regeneration
took about 220 seconds and emitted object-path length warnings; build/test
passed. No full suite ran.

F714 is accepted and committed as
`51918be66e6f4545e9a1341dddf6f5a70fb69b89`. `ClassMngr` and
`ClassMngrClassTransferTests` built in the Windows x64 Debug Ninja tree under
the VS 2026 x64 Developer environment; the exact registered CTest passed 1/1
in 4.56 seconds. Public import-path tests preserve the outer-padded lowercase
case, exercise repeated spaces and one-digit minutes through conflict parity,
and verify malformed starts/ends return invalid-schedule errors without
SQLite changes or state mutation. The test session printed a `vswhere.exe`
recognition warning during Developer-environment initialization, then passed.
No full suite ran.

F715 is accepted and committed as
`79ddbb39f8a7f80551c353429d1acc6efae2b8d3`. `ClassMngr` and
`ClassMngrNextPlatformApplicationServicesClassDetailsScheduleConflictPortTests`
built in the Windows x64 Debug Ninja tree under the VS 2026 x64 Developer
environment; the exact registered CTest passed 1/1 in 0.24 seconds. The test
confirms stored `9:0 AM` and `10:00   AM` values parse into the two valid
conflicts, while an overlapping malformed stored row is skipped and repository
order is preserved. The fixture was changed from the validating service to
repository persistence after the first CTest attempt rejected the malformed
row during setup. The final build and test passed; CTest printed a
`vswhere.exe` recognition warning during Developer-environment initialization.
No full suite ran.

F716 is accepted in Batch 179 and committed as `6fb6120a`. The migration
updates only `ClassTabNavigationModel::dayOrder` to parse weekdays through
`ScheduleValueParser::parseWeekday`, requiring canonical text to equal the
trimmed input. This preserves trimmed, case-sensitive matching and the
`UnknownOrder` (1000) last-place fallback. The public
`ClassTabNavigation::build` tests verify padded canonical weekday order and
canonical weekdays before lowercase/unknown values. `ClassMngr` and
`ClassMngrClassTabNavigationModelTests` built in the Windows x64 Debug Ninja
tree under VS 2026 x64 Developer; the exact registered CTest passed 1/1 in
0.04 seconds. A `vswhere.exe` recognition warning printed during Developer
initialization. No full suite ran.

F717 is accepted in Batch 179 and committed as `2c2c2a2a`. The migration
updates only `SubPrepClassInformation::dayOrder` to parse through
`ScheduleValueParser::parseWeekday`, requiring canonical text to equal the
trimmed input. This preserves trim, case-sensitive ordering, and the existing
`std::numeric_limits<int>::max()` fallback. The public formatter test includes
the exact padded and lowercase spellings in `visibleDays`; padded Monday sorts
canonically but keeps fallback label `Monday`, and lowercase `monday` remains
unknown and retains that lowercase label. `ClassMngr` and
`ClassMngrSubPrepClassInformationModelTests` built in the Windows x64 Debug
Ninja tree under VS 2026 x64 Developer; the exact registered CTest passed 1/1
in 0.04 seconds. A `vswhere.exe` recognition warning printed during Developer
initialization. No full suite ran.

F718 is accepted in Batch 179 and committed as `7e8929c7`. The migration
updates only `ClassInfoRepository::dayIndex`, requiring
`ScheduleValueParser::parseWeekday` output to equal the raw input. Padded and
lowercase stored weekday rows persist but are skipped from conflict queries;
the public query still returns only canonical Monday and Tuesday conflicts in
repository order. `ClassMngr` and
`ClassMngrNextPlatformApplicationServicesClassDetailsScheduleConflictPortTests`
built in the Windows x64 Debug Ninja tree under VS 2026 x64 Developer; the
exact registered CTest passed 1/1 in 0.25 seconds. A `vswhere.exe` warning
printed during Developer initialization. No full suite ran.

F719 is accepted in Batch 179 and committed as `0b10a848`. It updates only
`ClassTransferRepository::dayIndex`, parsing through
`ScheduleValueParser::parseWeekday` while requiring canonical text to equal
the raw day. This keeps the exact, untrimmed, case-sensitive weekday grammar
and `-1` invalid result. The public `DataService::importClasses` preflight
test includes valid-time lowercase and padded weekday schedules and verifies
they are rejected before writes, with zero SQLite changes and unchanged class,
teacher, and schedule state. Existing canonical Monday/Sunday cases still
pass. `ClassMngr` and `ClassMngrClassTransferTests` built in the Windows x64
Debug Ninja tree under VS 2026 x64 Developer; the exact registered CTest
passed 1/1 in 4.50 seconds. A `vswhere.exe` warning printed during Developer
initialization. No full suite ran.

F720 is accepted in Batch 179 and committed as `3f9e6b7d`. It updates only
`ScheduleImportReviewPresentation::weekdayIndex` to reuse
`ScheduleValueParser::parseWeekday` while requiring canonical text to equal
the trimmed input. This keeps case-sensitive ordering and the
`std::numeric_limits<int>::max()` fallback. The public compact-text test
verifies padded Monday orders canonically with fallback label `Monday`, while
lowercase `monday` remains unknown and keeps label `monday`; overlap coverage
confirms lowercase candidates stay excluded. `weekdayLabel` and filtering
remain unchanged. `ClassMngr` and `ClassMngrScheduleImportDialogTests` built in
the Windows x64 Debug Ninja tree under VS 2026 x64 Developer; the exact
registered CTest passed 1/1 in 2.22 seconds. A `vswhere.exe` warning printed
during Developer initialization. No full suite ran.

F721 is accepted and committed as `ad19bacae399316361a5b362734ef2f3a1a92e74`.
The typed candidate route rejects malformed weekday spellings during plan
eligibility before reaching the repository writer, so its exact public result
remains `InvalidMeetingWeekday`; malformed times remain
`InvalidProjectedTime`. Intensive slot-state values reach `dayIndex` directly,
and the rollback case confirms invalid padded/lowercase days preserve the full
snapshot including `intensive_slot_states`. This distinction keeps acceptance
tests aligned with the public validation boundary. The focused
`ClassMngrScheduleImportTests` CTest passed 1/1 after the final exact error
assertion; no full suite ran.

F722 is accepted and committed as
`671b2cac90641874ffa22e1e0e5ef29a1e5a8ea7`. The review dialog now reuses the
weekday parser while requiring canonical text to equal raw `time.day`; this
retains the `-1` result for padded, lowercase, and unknown labels. Its public
test verifies both valid-time malformed weekdays keep the review invalid and
Import disabled while retaining malformed-time coverage. The focused dialog
CTest passed 1/1; no full suite ran.

F723 is accepted and committed as `ad80828cc0acf2290aa4ba8627f6b060bf314060`.
Its public test preserves the setup wizard's create-before-schedule-validation
behavior: malformed weekdays keep the wizard on ClassTimesPage, show the
exact warning, leave one blank class row, and save no details or schedules.
The focused wizard CTest passed 1/1; no full suite ran.

F724 is accepted and committed as `93e1bb7459b147c9d27dfed9c28b9437d6e89ef5`.
The Application policy remains Qt-free by calling the generic Domain weekday
parser after its existing trim and with its existing ASCII case-insensitive
comparator. The padded lowercase valid and padded invalid cases preserve
canonicalization and trimmed error details. Its focused CTest passed 1/1; no
full suite ran.

F725 is accepted and committed as
`834aa1c29375929112a39bab8ad986c2ba12f75c`. The Qt-free Application policy
now delegates strict 24-hour parsing to `ScheduleKeyRules::parseTime` after
trimming and preserves its minute conversion and display output; the
12-hour AM/PM branch is unchanged. Boundary cases verify `00:00` ->
`12:00 AM` and `23:59` -> `11:59 PM`; existing normal and malformed cases
remain. The focused policy CTest passed 1/1 after both targets built. No full
suite ran.

F726 is accepted and committed as
`feea6f5ebf1b917d55fc1b8b7b9edb65728dcaf8`. The Sub Prep summary port reuses
`ScheduleValueParser::parseWeekday` with exact canonical-text matching. The
SQL-backed public test verifies Monday-through-Sunday summary and navigation
ordering after reverse insertion and confirms Monday navigation order/time
0/555; malformed raw weekdays cannot reach this helper through the port's
selected-day SQL filter. Its focused CTest passed 1/1. No full suite ran.

F727 is accepted and committed as
`85f5b5ce22c13b93c75a80766f18968d33687e4f`. Sub Prep page weekday mapping now
uses `ScheduleValueParser::parseWeekday` with exact canonical-text matching
and explicit mapping to `SubPrepWeekday`. The page test injects `monday`,
` Monday `, `Tuesday`, `Monday`, `Tuesday` and confirms only Tuesday then
Monday reach the summary request, preserving first-seen order and
deduplication. `ClassMngr` and `ClassMngrSubPrepPageTests` built; the exact
registered CTest passed 1/1. No full suite ran.

F728 is accepted and committed as
`128de4d1670a78cd259630c013747abb005b2aae`. Schedule Import's
`scheduleImportWeekday` uses `ScheduleValueParser::parseWeekday` with exact
canonical-text equality and explicit Monday-Friday mapping; weekends and
invalid values remain rejected. Public meeting-pattern coverage asserts the
exact generic error for lowercase and padded weekdays while retaining
canonical, duplicate, and Saturday cases. `ClassMngr` and
`ClassMngrScheduleImportTests` built; the exact registered CTest passed 1/1.
No full suite ran.

F729 is accepted and committed as
`cce4f011244b8e7659cfe504182d5eebbb7760d8`. Schedule Import day grouping now
uses `ScheduleValueParser::parseWeekday` with the parser's built-in trim and
case-insensitive matching, preserving M/W/F group 1 and T/Th group 2.
Weekends, invalid or empty inputs, and mixed groups remain incompatible, and
the empty-existing-times class-option fallback remains intact. The focused
test covers padded/mixed-case compatible rows plus mixed-group, Saturday,
Sunday, unknown, and empty-candidate rejection. `ClassMngr` and
`ClassMngrScheduleImportTests` built; the exact CTest passed 1/1. No full
suite ran.

F730 is accepted in Batch 179 and committed as
`ffcc98b426844fbc46267fd90f7f511d5b13b2d3`. The Classes page weekend filter
uses the shared weekday parser across regular and intensive rows. Reset-safe
test controls cover padded/mixed-case weekends, weekdays, unknown values, and
no-time rows in the separate data-driven
`weekendFilterUsesRegularAndIntensiveScheduleRows` slot; keeping it separate
preserves the existing filter-interaction sequence. `ClassMngr` and
`ClassMngrClassesPageTests` built, the sole matching CTest registration passed
1/1, and no full suite ran.

F731 is accepted in Batch 179 and committed as
`69fb384063c8d76f092ddd54876777adfeaf9313`. `ClassTabNavigationModel::dayCode`
uses `ScheduleValueParser::parseWeekday` and maps labels only when parsed
canonical text equals the trimmed input. Lowercase and unknown labels retain
their trimmed fallback. Existing seven-day and eight time-format assertions
remain; added public model cases cover padded Monday, lowercase monday, and
padded unknown Funday labels. The focused model CTest passed 1/1 after both
targets built; no full suite ran.

F732 is accepted in Batch 179 and committed as
`00e4a17e45d376f61c3d113b8bc1436110224d29`. `ScheduleWidget::scheduleWeekday`
uses the shared weekday parser with raw canonical-text equality, preserving
exact, case-sensitive, unpadded input. The public click-save test covers all
seven canonical days and rejects padded, lowercase, unknown, and empty labels
with warning, no save, and preview retention. `ClassMngr` and
`ClassMngrScheduleWidgetTests` built; the one registered CTest passed 1/1. No
full suite ran.

F733 is accepted in Batch 179 and committed as
`6cf69d4f519b0c5be49471676ecd54f2ed9541b4`. Schedule table weekday headers
use the shared parser with exact raw canonical-text matching, preserve the
`ScheduleWidget` translation context, and leave padded, lowercase, unknown,
and empty labels unchanged. The public renderer test covers all seven
canonical translations and those raw fallbacks. `ClassMngr` and
`ClassMngrScheduleWidgetTests` built; the focused CTest passed 1/1. No full
suite ran.

F734 is accepted in Batch 179 and committed as
`bfee9ab989aa9fb41c5303c1ab0bff4e9952929b`. `isScheduleWeekendDay` uses the
shared parser with raw canonical-text equality, so only exact Saturday/Sunday
remain weekend days. Coverage includes all weekdays plus padded/lowercase
weekend, unknown, and empty labels through default-slot state and toggling.
The exact focused CTest passed 1/1 after both targets built; no full suite ran.

F735 is accepted in Batch 179 and committed as
`07037b80ae8d35a2e05968af1171c793b030300f`. The Sub Prep class-information
weekday abbreviation helper now uses the shared parser with exact raw
canonical-text equality, preserving its seven labels, translation context,
and trimmed fallback. New direct formatter assertions cover Saturday,
Sunday, padded unknown, and empty weekday (` 4pm`); existing Monday-Friday
and padded/lowercase coverage remains. The exact focused CTest passed 1/1
after both targets rebuilt; no full suite ran.

F736 is accepted in Batch 179 and committed as
`13928d509ac62a95654df715a867a54abfbed128`. Schedule Import Review weekday
labels now use the shared parser with raw canonical-text equality, preserving
the seven translated labels and trimmed fallback. The focused formatter test
covers Monday-Sunday plus padded canonical, lowercase, padded unknown, and
empty fallback labels. `ClassMngr` and `ClassMngrScheduleImportDialogTests`
rebuilt; exactly one CTest registration was found and the exact test passed
1/1 in 2.29s. No full suite ran.

F737 is accepted and committed as
`630e6caaae22bd0005f8a87309bef00fd716c785`. The Schedule Import domain
weekday display-name helper uses the shared parser only when parsed canonical
text equals the original input, retaining all seven translation outputs and
exact raw fallback text. `ClassMngr` and `ClassMngrScheduleImportTests` built;
the exact target had one CTest registration and passed 1/1. The scoped diff
check passed; no full suite ran.

The F709 fixture question was revisited before selecting the next slice. A raw
SQL update reaches the repository as stored text, but `parseStoredDisplayTime`
converts malformed values to invalid `QTime`s; projection then omits both
times before the page helper can parse them. F709 remains deferred until a
focused projection-string injection seam is available.

F738 is accepted in Batch 179 and committed as
`3d6ca7193d757ef9105b4cc225cbb9472c12295c`. My Classes `dayAbbreviation`
uses the shared weekday parser only for exact canonical input, preserving
translated labels and the trimmed fallback. The UI fixture verifies
Monday-Sunday, padded canonical/lowercase/unknown fallbacks, and empty-day
`N/A` while retaining the typed-read, teacher, notes, and intensive coverage.
The exact `ClassMngrMyClassesPageTests` CTest passed 1/1 after its changed
source was rebuilt; `ClassMngr` was already up to date. The first attempt
refreshed after a second repository save and failed to find one tab because
the old one is removed through `deleteLater`; preloading the rows before page
construction fixed the fixture. Scoped diff check passed; no full suite ran.

F739 is accepted in Batch 179 and committed as
`61e244f7f03668a8a6bc0b9af9e7ae395c1f06ef`. The Qt-free Application
recurrence contract now computes the latest same-weekday date in the input
year; the dialog only handles ISO/QDate conversion and preserves its existing
fallback and update conditions. Its app-less and dialog tests cover all
weekdays, leap/non-leap years, supported range limits, malformed dates, the
constructor and start-date defaults, and preservation of a user-selected end
date when recurrence is enabled. `ClassMngr` and the two focused targets built
incrementally; one exact CTest registration per target was confirmed, and
both CTests passed (2/2, 0.57s total). Scoped diff check passed; no full suite
ran.

F740 is selected in Batch 179 to share Qt-free Gregorian date conversion
across Calendar repeat-occurrence and series-edit planners. Its pre-code
acceptance matrix is recorded in the Phase 2 progress log. The series-create
page acceptance gap was not selected because it has no production/core change
to justify a test-only slice; birthday parser sharing has lower value and
intentionally different whitespace boundaries. F707 and F709 remain deferred;
Phase 2 remains In Progress with Gates 1 and 2 Partial.

## F740 Calendar Gregorian date conversion - accepted - 2026-10-12

F740 is accepted and committed as
`9d61d6aef53ce0893e3ffc069338f1ba1a11e3df`. `ClassMngr` and
`ClassMngrNextApplicationCalendarEventTests` built in the existing Windows x64
Debug Ninja tree under the VS 2026 x64 Developer environment. Exact CTest
registration #246 (count 1) passed 1/1 in 0.29 seconds; no full suite ran.
The scoped diff check passed. CMake reconfigured after detecting the header;
nonblocking warnings included `vswhere.exe`, optional Vulkan, long paths for
unrelated targets, and LF/CRLF line endings.

F741 is selected in Batch 179 to reuse `ScheduleKeyRules::parseWeekday` in
`ClassDetailsSaveWorkflow`, preserving Qt whitespace trimming,
ASCII-insensitive matching, and strict raw-time behavior. Its existing
workflow focused test is recorded in the Phase 2 progress log. F707 and F709
remain deferred.

## F741 Class Details save workflow weekday-rule reuse - accepted - 2026-10-12

F741 is accepted and committed as
`c518f0d4766538b5c584949e72a79845a7a18dfa`. In the Windows x64 Debug Ninja
tree under the VS 2026 x64 Developer environment, `ClassMngr` and
`ClassMngrNextApplicationClassDetailsSaveUseCaseTests` built. Exact CTest
registration #213 (count 1) passed 1/1 in 0.03 seconds (0.04 seconds total).
No full suite ran; the scoped diff check passed. Only nonblocking
`vswhere.exe` and LF/CRLF warnings occurred.

F742 is selected in Batch 179 to use `Domain::calendarEventTypeFromName` in
Sub Prep interval filtering after existing trimming, preserving exact type,
case, and output behavior. Its existing focused test is recorded in the Phase
2 progress log. F707 and F709 remain deferred.

## F742 Sub Prep calendar interval event-type classification - accepted - 2026-10-12

F742 is accepted and committed as
`e8487f180550e03f62c4efa5c098baaf0ea6f473`. It reuses Domain event-type
classification after trimming, preserving the exact-case Vacation/Holiday
filter and trimmed output. Existing tests were reused unchanged. In the
Windows x64 Debug Ninja tree under VS 2026 x64 Developer, `ClassMngr` and
`ClassMngrNextApplicationSubPrepCalendarEventIntervalsQueryTests` built; the
single CTest registration #307 passed 1/1 in 0.05 seconds (0.06 total). No
full suite ran; the scoped diff check passed. Only nonblocking `vswhere` and
LF/CRLF warnings occurred.

F743 is selected to share required-field validation across Testing Class
create/update via `testing_class_required_fields_validation.h`, preserving
field and error order. Its matrix is recorded in the Phase 2 progress log.
F707 and F709 remain deferred.

## F743 Testing Class required-field validation - accepted - 2026-10-12

F743 is accepted at code commit
`893e400be3988e9bad7fbd5940e76799dc083d79`, `Phase2 - Share required field
validation across testing classes`. It shares required-field validation
between Testing Class create and details-update workflows without test edits,
preserving field and error order. Under VS 18.0 x64 Developer, Ninja/Debug in
`build/windows-x64-debug-ninja` with Hostx64/x64 MSVC toolset 14.51.36231 and
compiler 19.51.36257, `ClassMngr`,
`ClassMngrNextApplicationTestingClassCreateUseCaseTests`, and
`ClassMngrNextApplicationTestingClassDetailsUpdateUseCaseTests` built with
exit code 0. Exact CTest registrations #374 and #375
(count 1 each) passed via the exact regex, 2/2 in 0.10 seconds. Automatic
CMake reconfigure took 226 seconds; nonblocking warnings included `vswhere`,
missing Vulkan with Qt zlib fallback, and long object paths. No full suite ran.

F744 is selected to share ScheduleViewMode validity across projection and the
Sub Prep summary, print, and roster-output queries with
`isValidScheduleViewMode` adjacent to the enum. Preserve guard positions,
recoverability/codes, and the exact summary/print and roster messages. The
three existing invalid-enum tests already assert `InvalidInput` and zero
calls; extend each to assert its exact message and `recoverable=false`. Keep
the target matrix unchanged. The weekday-range alternative was not selected
because request and returned meeting paths differ in error handling and
roster lacks a direct invalid returned-weekday assertion. F744's full matrix
is in the Phase 2 progress log. F707 and F709 remain deferred.

## Phase 2 continuation - 2026-10-12

F744 was accepted and committed as
`1d8a3c4b18749d2d77e2213660d528d759048534`. Shared ScheduleViewMode validity
now serves the Sub Prep summary, print, and roster query validators without
changing their public contracts. The application target and three focused
test targets built; their unique CTest registrations passed 3/3 in 1.12
seconds. No full suite ran.

The user then requested an evaluation and optimization of project
configuration and CMake files before resuming Phase 2. The source ownership
validation contained a repeated inventory-by-owner comparison, so it now
constructs a normalized path-to-owner index once. The change was committed as
`cbfac3c1682ef99ad3558adb7da4871a87fa0020`. Two ordinary configurations
passed in 40.942 and 30.165 seconds and preserved all 416 CTest names and the
same sorted-name SHA-256. The prior 226-second observation was not attributed
to this loop, and no build or tests ran for the optimization.

F745 is now selected to share the valid weekday range across Sub Prep summary,
print, and roster request/returned-meeting paths. The Phase 2 progress log
records exact ordering, errors, test cases, and verification targets before
implementation. F707 and F709 remain deferred, the formal Phase 2 exit gate
remains Open, and the separate Phase 0 evidence gate remains incomplete.

## F745 Sub Prep weekday validity - accepted - 2026-10-12

F745 is committed as
`d813248e74a42ae138d384536d9ed5568039566f` (`Phase2 - Share Sub Prep weekday
validity`). It moved the Application-owned `SubPrepWeekday` enum into a
dedicated header and shared its 1-7 validity rule across summary, print, and
roster request validation and returned meetings, retaining their order and
caller-specific errors. `ClassMngr` and the three query targets built in the
Windows x64 Debug Ninja tree under VS 18 x64 Developer. Unique CTest
registrations #204, #205, and #237 passed 3/3 in 1.11 seconds. No full suite
ran.

F746 is accepted and committed as
`8cab6fa9e60a0a04f949fc9f28c484687507199c`. One blank-and-bounded typed-ID
rule now serves the Sub Prep print and roster queries. The tests isolate
request IDs and returned teacher, class, and teacher-reference IDs while
preserving caller-specific errors and read counts. Two query CTests passed;
no full suite ran.

F747 is accepted and committed as
`892d05dd5db4cf57dc9d7da1381b2afe6ce4d8f5`. The schedule-summary query now
uses the shared source-ID validator and retains size-limit-before-whitespace-
scan behavior. The summary, print, and roster query tests passed 3/3; no full
suite ran.

F748 is accepted and committed as
`f773cb0bea7867bc7e47912848317343a2d67e07`. Its focused test asserts that two
identical whitespace-only visible IDs report the malformed-ID error before
duplicate detection, nonrecoverably and with zero reads. CTest #204 passed;
no full suite ran.

F749 is accepted and committed as
`318f0b3a1806e21ff4eded355f981ee17fe46112`. The Sub Prep calendar-interval
query now uses `Domain::GregorianDate::fromIsoString` while retaining
`std::chrono::sys_days` comparisons. `ClassMngr` and its query test target
built; unique CTest #307 passed 1/1 in 0.05 seconds. No full suite ran.

F750 is accepted and committed as
`a129057b77c08f6fceef1bdaa0d3ea00008b8cc0`. A shared typed validator now
handles selected-day count, weekday validity, and duplicate checks for the
summary, print, and roster-output queries while preserving caller-specific
errors and validation order. `ClassMngr` and the three focused query targets
built; unique CTests #204, #205, and #237 passed 3/3 in 1.11 seconds. No full
suite ran.

F751 is accepted at `990a5469b8a2268ddb27bc46d034ce5762ec4d31`. Reusing
`Domain::GregorianDate::fromIsoString` preserves canonical date parsing while
removing the teacher-import duplicate; keep the caller's validation flag and
reject invalid input before persistence. F752 is accepted at
`1dee0b06543c053badfba56bef542417e7177efe`. Reusing
`Domain::duplicateStudentNamePairGroups` kept first-seen pair/row ordering,
but the caller still had to trim before grouping because the domain helper
groups exact values. The focused test makes issue and duplicate-row ordering
explicit. F753 is accepted at
`ef92df3a0b881bccd0fbfb52b3f88e39ac291255`; its birthday schedule now shares
the Qt-compatible whitespace predicate and filters U+0085-only names. F754
is accepted at `006593ab40e4791bc9442056eea58961430e1e6c`; using
`GregorianDate::fromComponents` removed a second Gregorian month-length table
while preserving app-level `MM-DD` parsing and trimming. F755 reuses one
canonical positive-decimal `int` rule across four class read queries, while
leaving their distinct errors and read boundaries at the callers. The focused
test audit found some error details and malformed-ID cases were implicit, so
the acceptance matrix now adds exact assertions before verification. F707/F709
remain deferred and the Phase 2 exit gate remains open.

## Phase 2 F755 acceptance and F756 selection — 2026-10-13

F755 is accepted at `ae93c500716e1c23552178b1b61d2e29e1f14439`. One shared
canonical positive-decimal `int` validator now serves four class read queries
without merging their caller-specific error or read behavior. The four exact
query CTests passed after their targets and `ClassMngr` built under VS 18.10.1
x64 Developer. The audit exposed a useful test-matrix lesson: add malformed
trailing characters and exact error/recoverability assertions where a prior
test checked only an error code.

F756 is selected in Batch 186 to apply the same helper to the three My Classes
batch queries. Its pre-implementation matrix keeps invalid/duplicate request
validation before reads, the callers' exact error strings, empty-input
behavior, and class-information's post-read returned-teacher validation.
The returned-teacher failure must stay after its one required port call. The
helper is already in the Application source inventory, so this slice should
not need a CMake change. F707 and F709 remain deferred; Phase 2's exit gate
remains open.

## Phase 2 F756 acceptance and F757 selection — 2026-10-13

F756 is accepted at `1fdabd5a4b656c68baaa0426def3e8ffe5af4b2b`. Sharing the
existing canonical positive-decimal ID helper across the three My Classes
batch queries preserved their input/duplicate checks and class-information's
post-read teacher-ID validation. `ClassMngr` and the three focused query test
targets built under VS 18.10.1 x64 Developer; each full-name CTest
registration appeared once and the three tests passed 3/3. No full suite ran.

F757 is selected in Batch 187 to extend this reuse to the single-teacher
profile and teacher-display-name batch queries. The matrix preserves the
profile's recoverable invalid-input failure before a port read, the batch's
nonrecoverable pre-read invalid/duplicate checks, and post-read canonical
returned-ID validation before membership, duplicate, and order checks. Add
trailing-text IDs and exact messages to make those contracts explicit.
F707/F709 remain deferred, and the Phase 2 exit gate remains open.

## Phase 2 F757 acceptance and F758 selection — 2026-10-13

F757 is accepted at `04e95b2a545741c3e33903ac6c3af9383e9390fa`. The single
teacher-profile query and teacher-display-name batch query now use the shared
canonical positive-decimal ID check. The profile query keeps its recoverable
invalid-request result before the read; the batch query keeps its
nonrecoverable request checks and post-read returned-ID validation order.
`ClassMngr` and both focused targets built under VS 18.10.1 x64 Developer;
their exact CTests passed 2/2. No full suite ran.

F758 is selected in Batch 188 to share the same helper across selected-class
grade, subtitle, and subtitle-batch reads. Preserve each singular or plural
invalid-ID message, the batch duplicate-ID message and precedence, and the
existing read behavior. F707/F709 remain deferred, and the Phase 2 exit gate
remains open.

## Phase 2 F758 acceptance and F759 selection — 2026-10-13

F758 is accepted at `cde4b15fdce233546923fe23b338ae5435cfe8ef`. Three
selected-class read queries now use the shared canonical-positive-decimal ID
validator. The focused tests built and passed 3/3 under VS 18.10.1 x64
Developer, with one exact CTest registration per target; no full suite ran.

F759 is selected in Batch 189 to reuse that validator in the roster
availability and column-names batch queries. Their request errors and
pre-port boundaries match, while their response checks differ and remain
query-specific. F707/F709 remain deferred; Phase 2 Gates 1/2 remain Partial
and the formal exit gate remains Open.

## Phase 2 F759 acceptance and F760 selection — 2026-10-13

F759 is accepted at `6f100bc1ad0e3cb5eb81fa2a036d5d35b0e1c932`. The two
roster batch queries now share canonical positive-decimal ID validation,
preserving exact request errors, empty-input behavior, and their distinct
response checks. The existing Visual Studio 18 x64 Debug build completed and
both exact CTests passed 2/2; no full suite ran. The restricted FileTracker
access failure was resolved by rerunning the same build outside the sandbox.

F760 is selected in Batch 189 for the remaining roster read queries. Its
matrix keeps the singular roster read's recoverable input failure distinct
from the print queries' nonrecoverable failures and preserves their
query-specific response checks. F707/F709 remain deferred; Phase 2 Gates 1/2
remain Partial and the formal exit gate remains Open.

## Phase 2 F760 acceptance and F761 selection — 2026-10-13

F760 is accepted at `8bbe55b6ae649d47fb76c1b9938065a2b4f627a2`. The three
roster read queries now reuse the shared positive-decimal ID validator while
retaining their caller-specific error/recoverability and read/result checks.
Their three focused CTests passed 3/3 in the existing Visual Studio 18 x64
Debug tree, with one registration per exact test name. The restricted build
failed at FileTracker access; the same build succeeded outside the sandbox.
No full suite ran.

F761 is selected for Initial Setup teacher-choice reads. The query validates
returned IDs after its port read; malformed IDs and duplicate IDs remain
distinct nonrecoverable Validation failures. F707/F709 remain deferred;
Phase 2 Gates 1/2 remain Partial and the formal exit gate remains Open.

## Phase 2 F761 acceptance and F762 selection — 2026-10-13

F761 is accepted at `d810ad104e8573979725ba1bde9d52121c929254`. Initial
Setup teacher choices now use the shared canonical-ID validator while
preserving separate post-read errors for malformed and duplicate IDs. The
focused CTest passed 1/1 with one exact registration in the existing Visual
Studio 18 x64 Debug tree. The sandboxed build failed at FileTracker access;
the same build succeeded outside the sandbox. No full suite ran.

F762 is selected for class-teacher assignments. Malformed returned teacher
IDs continue to become unassigned optional IDs without dropping or reordering
rows; this query returns no validation error for that case. F707/F709 remain
deferred; Phase 2 Gates 1/2 remain Partial and the formal exit gate remains
Open.

## Phase 2 F762 acceptance and F763 selection — 2026-10-13

F762 is accepted at `ff020dfd4430ca2f583e81caf40e3c85c106367f`. The
class-teacher assignments query uses shared canonical-ID validation but
continues to normalize malformed optional teacher IDs to nullopt without
failing the query or dropping rows. Its exact CTest passed 1/1 with one
registration in the existing Visual Studio 18 x64 Debug tree; the sandboxed
FileTracker failure was resolved by running the same build outside the
sandbox. No full suite ran.

F763 is selected for the Class Notes page query. Its matrix keeps invalid
request rejection before the port distinct from returned-identity validation
after one read, and preserves independent class-field and teacher-name
results. F707/F709 remain deferred; Phase 2 Gates 1/2 remain Partial and the
formal exit gate remains Open.

## Phase 2 F763 acceptance and F764 selection — 2026-10-13

F763 is accepted at `9a982bc324b100d1ee2e45a5186cdccf7c61d580`. The
Class Notes page query now shares canonical class-ID validation while
retaining exact input and returned-identity contracts. Its focused CTest
passed 1/1 with one registration in the existing Visual Studio 18 x64 Debug
tree. Sandboxed FileTracker access was denied; the same build succeeded
outside the sandbox. No full suite ran.

F764 is selected for the Classes Navigation snapshot handler. Its matrix
preserves recoverable invalid/duplicate request errors and nonrecoverable
response errors, plus empty success and raw ordered output. F707/F709 remain
deferred; Phase 2 Gates 1/2 remain Partial and the formal exit gate remains
Open.

## Phase 2 F764 acceptance and F765 selection — 2026-10-13

F764 is accepted at `80c2963e57572ff9ed74542c37e3fc5fbf7d7746`. The Classes
Navigation snapshot handler now uses the shared canonical-ID validator. Its
focused test pins request and response errors, read counts, port-error
forwarding, empty success, and ordered output. The exact CTest had one
registration and passed 1/1 in the Visual Studio 18 x64 Debug tree after the
same build succeeded outside the sandbox following FileTracker
`E_ACCESSDENIED`. No full suite ran.

F765 is selected for the schedule-editor class-info query. Its matrix pins
invalid and mismatched class IDs with exact errors and port-call behavior,
while preserving forwarded port errors and successful UTF-16 snapshot fields.
F707/F709 remain deferred; Phase 2 Gates 1/2 remain Partial and the formal
exit gate remains Open.

## Phase 2 F765 acceptance and F766 selection — 2026-10-13

F765 is accepted at `041f503a03cdcfa21012bbb5a5df3460a920743c`. The Schedule
Editor class-info query now uses the shared canonical-ID validator. Its exact
CTest had one registration (#236) and passed 1/1 in the Visual Studio 18 x64
Debug tree after the same build succeeded outside the sandbox following
FileTracker `E_ACCESSDENIED`. No full suite ran.

F766 is selected for the Schedule Builder source snapshot. Its matrix keeps
the port read first, checks invalid and duplicate returned IDs after one read,
and preserves port-error forwarding, empty success, and source output order
and fields. F707/F709 remain deferred; Phase 2 Gates 1/2 remain Partial and
the formal exit gate remains Open.

## Phase 2 F766 acceptance and F767 selection — 2026-10-13

F766 is accepted at `a96246480d4939c00873a98b11ffa1ae10763118`. The Schedule
Builder source snapshot handler now reuses the shared canonical-ID validator.
Its exact CTest registered once and passed 1/1 in the Visual Studio 18 x64
Debug tree after the same build succeeded outside the sandbox following
FileTracker `E_ACCESSDENIED`. The tests pin invalid and duplicate response
messages, nonrecoverable Validation, one read per failure, and forwarded
source errors. No full suite ran.

F767 is selected for the Schedule Import state snapshot. Its matrix preserves
the port-first read and structured failures; covers invalid/duplicate teacher
and class IDs plus invalid assignments with exact failure metadata; and keeps
`-1`, source order, and successful snapshot fields. Batch190 discovery found
four post-F768 candidate groups: Testing Class use cases, Class/Teacher Delete,
Class Analytics Dashboard, and a conditional Class Details ID-range decision.
Selection is pending. Preserve the tested leading-zero forwarding behavior in
ClassDetailsSaveUseCase. F707/F709 remain deferred; Phase 2 Gates 1/2 remain
Partial and the formal exit gate remains Open.

## Phase 2 F767 acceptance and F768 selection — 2026-10-13

F767 is accepted at `bc174c48bbf7152100320384f0b45ecff701d0ba`. The Schedule
Import state snapshot handler now shares canonical-ID validation across
teacher IDs, class IDs, and assignments without changing `-1`, port-failure,
or source-order behavior. The focused CTest registered once and passed 1/1 in
the Visual Studio 18 x64 Debug tree after the same build succeeded outside the
sandbox following FileTracker `E_ACCESSDENIED`. No full suite ran.

F768 is selected for the Speaking Evaluation single, batch, and roster-names
read queries. Consolidate their duplicated ID parser while keeping the
single/batch recoverable invalid-input behavior distinct from roster-names,
and preserve each query's read boundaries and identity/order contracts.
Batch190 selection remains pending for after F768. F707/F709 remain deferred;
Phase 2 Gates 1/2 remain Partial and the formal exit gate remains Open.

## Phase 2 F768 acceptance and F769 selection — 2026-10-13

F768 is accepted at `ff60cd80a935f00ec660efd0aa132c6d88a87778`, completing
Batch 189. The three Speaking Evaluation query targets built in the Visual
Studio 18 x64 Debug tree; each exact CTest registered once and all three
passed. The sandbox build hit FileTracker `E_ACCESSDENIED`; the same build
succeeded outside the sandbox. No full suite ran.

F769 is selected for Class and Teacher Delete ID validation. Reuse the shared
canonical-ID helper, preserve entity-specific recoverable errors and zero-port
rejection, and add trailing-text cases. The Batch190 shortlist also retains
Testing Class helper consolidation, Class Analytics Dashboard ID validation,
and a conditional Class Details range-policy assessment. Preserve the tested
leading-zero forwarding behavior in `ClassDetailsSaveUseCase`. F707/F709
remain deferred; Phase 2 Gates 1/2 remain Partial and the formal exit gate
remains Open.

## Phase 2 F769 acceptance and F770 selection — 2026-10-13

F769 is accepted at `78405abad6052396ad367aa3c0962bec8f4677da`. The Class
Delete and Teacher Delete focused CTests registered once (#378/#379) and
passed 2/2 in the Visual Studio 18 x64 Debug tree after the same build
succeeded outside the sandbox following FileTracker `E_ACCESSDENIED`. No full
suite ran.

F770 is selected for Testing Class create, details-update, and delete ID
validation. Its matrix reuses the shared helper, preserves field-specific
messages and class-before-teacher update validation, adds missing trailing-text
cases, and pins delete's exact error. F771 Class Analytics Dashboard and F772
the conditional Class Details range-policy decision remain provisional.
Preserve the tested leading-zero forwarding behavior in
`ClassDetailsSaveUseCase`. F707/F709 remain deferred; Phase 2 Gates 1/2 remain
Partial and the formal exit gate remains Open.

## Phase 2 F770 acceptance and F771 selection — 2026-10-13

F770 is accepted at `1971a3ff5a1609ee89185624c0340561907350cd`. The Testing
Class create, details-update, and delete CTests registered once (#375/#374/#377)
and passed 3/3 in the Visual Studio 18 x64 Debug tree after a successful
out-of-sandbox retry from FileTracker `E_ACCESSDENIED`. No full suite ran.

F771 is selected to consolidate the Class Analytics Dashboard ID guard. Its
matrix preserves the exact nonrecoverable error and zero reads for invalid
IDs, covers the `INT_MAX` boundary, and checks that both ports receive the
valid boundary ID unchanged. Keep existing read ordering, YTD selection, and
failure behavior. F772 remains provisional; F707/F709 remain deferred, Gates
1/2 Partial, and the formal exit gate Open.

## Phase 2 F771 acceptance and F772 selection — 2026-10-13

F771 is accepted at `b9a09f304de1d9479fd91e0007a7f7018d226500`. The dashboard
query's focused CTest registered once (#156) and passed 1/1 after its bounded
Visual Studio 18 x64 Debug build succeeded outside the sandbox following
FileTracker `E_ACCESSDENIED`. No full suite ran.

For F772, repository evidence showed that both Class Details application
queries accepted arbitrary-length positive digit strings while their concrete
platform adapters and repository APIs use `int`. The application boundary
will use the shared int-range helper so overflow fails before a port call with
the existing error metadata. Keep the independently tested `00042`
forwarding contract in `ClassDetailsSaveUseCase` intact. F707/F709 remain
deferred, Gates 1/2 Partial, and the formal exit gate Open.

## Phase 2 F772 acceptance and F773 selection — 2026-10-13

F772 is accepted at `c249709dbf7cea7d651144605ccfe6ade38226e2`. Both query
tests and the `ClassDetailsSaveUseCase` regression registered once and passed
3/3 after the bounded build succeeded outside the sandbox following
FileTracker `E_ACCESSDENIED`. No full suite ran.

Two independent Batch 191 surveys converged on the My Classes class-summary
batch reader. Its private positive-int parser already matches the shared ID
helper, but it has no direct query test; the existing class-summary CTest
covers the projection. F773 will consolidate the parser and introduce focused
coverage without changing the query behavior.

## Phase 2 F773 acceptance and F774 selection — 2026-10-13

F773 is accepted at `80fe2a2688bea4658cc495e6270b2e2da781c870`. Its dedicated
query CTest registered once (#234) and passed 1/1 after the bounded build
succeeded outside the sandbox following FileTracker `E_ACCESSDENIED`. CMake
reported that optional `WrapVulkanHeaders` was unavailable; configure and
build succeeded. No full suite ran.

F774 groups three local canonical-positive-int validators whose acceptance
semantics match the shared helper. Keep each use case's error metadata and
validation precedence, and preserve Roster Row Transfer's distinct-class
rule and read/save sequence. F707/F709 remain deferred, Gates 1/2 Partial, and
the formal exit gate Open.

## Phase 2 F774 acceptance and F775 selection — 2026-10-13

F774 is accepted at `e0481c1564a77fa0e85ae1edd3c0c9dfb5e5f8fa`. The three
existing focused CTests registered once and passed 3/3 after the bounded
build succeeded outside the sandbox following FileTracker `E_ACCESSDENIED`.
No full suite ran.

F775 strengthens only the Class Details Page query tests. The query has a
bounded opaque-ID contract distinct from the canonical positive-decimal
guards; preserve its production behavior while pinning exact invalid-ID and
mismatched-identity errors, recoverability, and read boundaries. Retain its
port-error and partial-field tests.

## Phase 2 F775 acceptance and F776 selection — 2026-10-13

F775 is accepted at `5ac1107fe87a6b1eba266c995467c61bbcd899a2`; its exact
focused CTest registered once and passed 1/1 after the bounded Debug build
succeeded outside the sandbox following FileTracker `E_ACCESSDENIED`. No full
suite ran.

F776 will check the successful reload identity in the Teacher Profile Edit
application use case itself. The concrete adapter already checks repository
identity, but the application port also needs to enforce its returned-value
contract for alternate implementations. Report a mismatch as reload failure
after the write and preserve `writeSucceeded=true` so callers know the write
completed even though the canonical reload could not be trusted.

## Phase 2 F776 acceptance and F777 selection — 2026-10-13

F776 is accepted at `a9fc10566d3c419a1f456670be3a70748d157d5c8`; its exact
Teacher Profile Edit CTest registered once and passed 1/1 after the bounded
Debug build succeeded outside the sandbox following FileTracker
`E_ACCESSDENIED`. No full suite ran.

F777 reuses an existing shared validator only for Class Details Save's
optional Teacher ID, whose local parser has the same canonical positive-int
rules. Keep the class ID validator separate because its established contract
accepts and forwards `00042`.

## Phase 2 F777 acceptance and F778 selection — 2026-10-13

F777 is accepted at `dc6d98d7da07e9d08b2f17166d7cb2c8ccbcc3e7`; the exact
target-named CTest registered once and passed 1/1 after the bounded Debug
build succeeded outside the sandbox following FileTracker `E_ACCESSDENIED`.
No full suite ran.

F778 consolidates Class Transfer Apply's canonical positive-int parser with
the shared ID helper by extracting a shared parse function that also returns
the parsed integer. Preserve the helper's accepted values and the apply
validator's existing class-before-teacher malformed-target precedence.

## Phase 2 F778 acceptance and F779 selection — 2026-10-13

F778 is accepted at `284789308c686e421c2a6c3f89811acf4371784f`; the exact
Class Transfer Apply CTest registered once (#241) and passed 1/1 after both
bounded Debug targets built on the outside-sandbox retry following FileTracker
`E_ACCESSDENIED`. No full suite ran.

F779 resolves a Phase 2 work-package placement gap: document-content
references are listed as Domain values but were declared in Application.
Independent reviews found that the passive token/path/URI value is shared by
catalog metadata and adapter-facing contracts while document bytes and viewer
objects remain Platform/UI-owned. Use a dedicated Domain header and migrate
all repository call sites, with no lasting Application alias. Keep existing
Application length/nonblank checks and Platform resource resolution intact.

## Phase 2 F779 acceptance and F780 selection — 2026-10-13

F779 is accepted at `4f8b2748a4b078f6dff74078b45909353446deb5`; its seven
focused CTests passed 7/7 after the bounded build succeeded outside the
sandbox following FileTracker `E_ACCESSDENIED`. No full suite ran. The Domain
header was added to the explicit Next Domain manifest; the existing ownership
checker already records that entire manifest, so no separate path entry was
needed.

F780 consolidates three positive-int ID parsers that share full-consumption,
positive-range, and leading-zero behavior. Keep their different error
metadata and validation order, and retain a separate canonical spelling
check for Teacher IDs and Class Transfer. Defer `DocumentFolderMetadata`
placement because its role remains an Application catalog projection and a
Domain migration would cross the wider catalog record/use-case boundary;
defer `StudentNamePairText` replacement because incomplete-row handling differs
from the Domain name-pair invariant.

## Phase 2 F780 acceptance and F781 selection — 2026-10-13

F780 is accepted at `9e549c1dd5500271435019cebf0a104401417317`; `ClassMngr`
and its four focused targets built after the bounded Visual Studio 18 x64
Debug build succeeded outside the sandbox following FileTracker
`E_ACCESSDENIED`. The four exact CTests registered once and passed 4/4. No
full suite ran.

Batch 194 compared a concrete Teacher Profile Edit input-boundary gap with a
broader Calendar repeat-frequency Domain ownership move. The lifecycle review
found no narrower uncovered 2.5/2.6 behavior. F781 selects the malformed
Teacher ID boundary: `TeacherId::fromString` accepts nonempty text, but the
production persistence adapter requires a canonical positive decimal ID.
Reject malformed present IDs at the use-case entry with the existing
`InvalidTeacherId` failure shape before policy or persistence calls. Preserve
valid save sequencing, the F776 reload-mismatch result, and all existing error
metadata. The acceptance matrix and exact target are recorded in the Phase 2
progress log. F707/F709 remain deferred, Gates 1/2 remain Partial, and the
formal exit gate remains Open.

## Phase 2 F781 acceptance and F782 selection — 2026-10-13

F781 is accepted at `6a067c32b9a70819252d69541f5de5c31fa946b6`. The use case
now rejects missing and present noncanonical `TeacherId` values before the
validation policy or persistence port and preserves the existing
`InvalidTeacherId` error kind, cause, and recoverability. `ClassMngr` and the
Teacher Profile Edit target built in the Visual Studio 18 x64 Debug tree after
the bounded build succeeded outside the sandbox following FileTracker
`E_ACCESSDENIED`; the exact CTest registered once and passed 1/1. No full suite
ran.

Batch 195 selected F782 after finding that Speaking Evaluation's validation
accepts padded positive class IDs such as `01`, while its save use case rejects
them before validation or persistence. Keep the existing validation issue
shape and its parsed numeric detail, and preserve canonical success and save
precedence. Broader Teacher Import review compaction remains deferred because
the memory benefit is unmeasured and the change crosses UI/Application models;
the document-entry ownership candidate remains deferred because the value also
contains localized display data. Lifecycle review found no new production-
backed gap. The F782 matrix is in the Phase 2 progress log. F707/F709 remain
deferred, Gates 1/2 remain Partial, and the formal exit gate remains Open.

## Phase 2 F782 acceptance and F783 selection - 2026-10-13

F782 is accepted at `06c2ec699536387446d391615fd5126a231e874f`; its exact
Speaking Evaluation CTest registered once and passed 1/1 after the bounded
Visual Studio 18 x64 Debug build succeeded outside the sandbox following
FileTracker `E_ACCESSDENIED`. No full suite ran.

Batch 196 selected the observable Calendar title parity defect: legacy
validation counts 255 UTF-16 code units, while Next write contracts and
projection bounds count UTF-8 bytes. The matrix covers draft, single save,
repeat create/edit, import, application summaries, and both Qt read adapters.
Keep the existing 4,096-event cap and bound title payloads at 765 UTF-8 bytes;
this raises the theoretical worst-case title payload by about 2.1 MB across a
full projection, so it is a bounded compatibility cost, not a memory saving.
Defer the broader repeat-series typed-ID migration, the unclear course-stage
Domain move, and unmeasured Class Transfer export copy reduction. F707/F709
remain deferred, Gates 1/2 remain Partial, and the formal exit gate remains
Open.

## Phase 2 F784 acceptance and F785 selection - 2026-10-13

F784 is accepted at `64511319ee00918b7b85ff23a81b734e8c075660`. The
incremental Visual Studio 18 Windows x64 Debug build of `ClassMngr` and
`ClassMngrCalendarPageEventMutationParityTests` succeeded after the identical
bounded retry outside the sandbox following FileTracker `E_ACCESSDENIED`.
The exact registered CTest, `ClassMngrCalendarPageEventMutationParityTests`,
passed 1/1; no full suite ran. The regression navigated four sequential months
in CurrentMonth scope, confirmed one retained month/range/event at a time,
observed eviction of the previous month's event, and confirmed it reloaded on
return. Existing Upcoming and release tests remained intact.

Batch 198 selected F785 after independent review confirmed that Calendar range
queries construct a complete `QList` before the 4,096-row projection cap is
applied. F785 will add an ordered row visitor, stop the platform adapter at
the 4,097th raw row, and keep the feature query's projection input bounded
while preserving later metadata validation and existing error precedence.
This bounds application-owned row/projection storage; it does not claim a
measured process-heap or database-driver bound. The broad contract review
found no other equally narrow slice. F707/F709 remain deferred, Gates 1/2
remain Partial, and the formal exit gate remains Open.

## Phase 2 F785 acceptance and F786 selection - 2026-10-13

F785 is accepted at commit
`3f47a158dfd7c5f6ee7b0abcd7d29d52f567b4dd`. The bounded Visual Studio 18
Windows x64 Debug build built `ClassMngr`,
`ClassMngrCalendarEventRepositoryTests`,
`ClassMngrNextPlatformApplicationServicesCalendarEventPortTests`, and
`ClassMngrCalendarEventCacheTests` after the identical outside-sandbox retry
following ZERO_CHECK FileTracker `E_ACCESSDENIED`. Each exact CTest registered
once and the three focused tests passed 3/3. No full suite ran. Coverage checks
ordered visitor stop-prefix behavior; raw-row overflow precedence and its
exact platform error; ID 0 filtering at the 4,096-summary boundary; and the
projection overflow and later metadata-error messages.

Batch 199 selected F786 because Application Calendar title validators use
byte-wise whitespace checks while both Qt dialog conversion and the Calendar
projection query treat Unicode-whitespace-only titles as blank. NBSP and
ideographic space give direct regression cases. F285 remains deferred because
its creation flow needs a product decision; the Calendar cache repeated-sort
hypothesis remains deferred until its UI-thread cost is measured. F786's
pre-implementation matrix is in the Phase 2 progress log. F707/F709 remain
deferred, Gates 1/2 remain Partial, and the formal exit gate remains Open.

## Phase 2 F783 acceptance and F784 selection - 2026-10-13

F783 is accepted at `2e846967aca80bfc160cd20ffdf88a093c15b67d`. The `ClassMngr`
and four focused Calendar targets built in the configured Visual Studio 18
x64 Debug tree after the bounded build succeeded outside the sandbox following
FileTracker `E_ACCESSDENIED`; the four exact CTests passed 4/4. No full suite
ran. The user-requested CMake source-ownership optimization was evaluated and
committed earlier in this continuation.

Batch 197 selected F784 from the lifecycle evidence that `m_loadedMonths`
accumulates every navigated month and those retained ranges keep old events in
the cache until release or invalidation. The matrix bounds Calendar navigation
to the displayed month's retained data, keeps separate Upcoming scopes intact,
and checks eviction plus reload when returning to an older month. The review
deferred typed raw-ID candidates, the co-teacher policy difference because
current Next tests explicitly expect rejection, and projection overflow's
pre-cap full materialization for a separate bounded-reader slice. F707/F709
remain deferred, Gates 1/2 remain Partial, and the formal exit gate remains
Open.

## Phase 2 Custom Website paired preference persistence - 2026-10-14

When one UI choice updates two QSettings keys, stage both values and perform
one checked sync so the visible selection changes only after success. On a
reported sync error, restore each key's previous presence and raw value and
reopen the settings object. This is a compensating-write pattern, not a
crash-safe or concurrent-write transaction; document that limit rather than
claiming strict atomicity.

## Phase 2 portable package migration - 2026-10-14

When extracting a Qt-free package contract, migrate every in-repository
consumer to its explicit portable type and remove the temporary legacy alias
once the full package is used by both apply and export paths. Keeping an alias
after all consumers have migrated obscures which boundary the contract now
represents and can make the incomplete migration look finished.

## Phase 2 selected-record read failure - 2026-10-14

When a selection change fails to load its requested record, keep the visible
selector aligned with the last successfully loaded editable record. Otherwise
the next edit/save can target a different identity than the selector names.
On admin-only screens, use the existing status area to report the failed load;
preserve explicitly tested read-only behavior where it has no write risk.

## Phase 2 roster snapshot read failure - 2026-10-14

Do not install a default empty roster as though it were a successful read.
Roster saves replace the full stored snapshot, so a failed read must remain
visible and block edits, persistence, and output until a later read succeeds.
Keep a valid empty roster distinct and available for ordinary editing and
output.

## Phase 2 persisted IDs in deletion predicates - 2026-10-14

Do not narrow a persisted owner ID before using it to delete dependent rows.
A wrapped ID can match a sibling row and erase that sibling's data while the
surrounding transaction still succeeds. Prefer a set-based delete constrained
by the owning record, and keep it inside the existing transaction so later
failures still roll back the full cascade.

## Phase 2 staged file replacement — 2026-10-14

When replacing a user-visible destination, stream to a same-directory
`QSaveFile` and commit only after the source has been fully read and the
temporary output flushed. Removing the old destination before the copy succeeds
turns source and write failures into data loss. Test exact old bytes after a
failed replacement and verify source integrity on success; report permission
semantics at the API actually tested, without implying native ACL preservation.

## Phase 2 conditional persistence guard - 2026-10-14

When a write depends on mutable persisted state, a separate read cannot
authorize the later write: another connection can change the row in between.
Put the invariant in the same conditional UPDATE or UPSERT as the mutation and
map a zero-row result to the existing conflict error. Keep preliminary reads
for persisted-value validation, and test that rejected writes preserve the
stored row as well as testing the explicit override path.

## Phase 2 persisted roster width conversion — 2026-10-14

Before narrowing persisted SQLite integers to `int`, convert to a wide signed
type and check both bounds. Scope the new rejection to the storage class that
exposes the overflow; keep SQL NULL and prior non-INTEGER conversion behavior
intact when the contract does not authorize broader validation changes. Test
the same repository logic through every public route that consumes it, since a
shared batch reader may feed multiple features with different error surfaces.

## Phase 2 class-transfer error provenance - 2026-10-14

When a typed application boundary needs to distinguish a legacy repository
failure, carry explicit failure provenance alongside the existing message.
Tag only the specific business-conflict branch; other failures can occur in
the same preflight stage and must keep their current classification. Keep the
legacy QString API as a wrapper over the detailed result so old callers retain
their messages and behavior.

## Phase 2 serialized missing-parent writes - 2026-10-14

When class existence and a full child-snapshot replacement must agree, perform
the existence check and write inside the same immediate transaction. Carry an
explicit repository-owned missing-parent tag to typed callers; keep trigger,
SQL, and transaction failures Technical, and preserve legacy wrappers and
separate service-unavailable classifications.

## Phase 2 distinguish missing rows from failed reads - 2026-10-15

When a successful lookup returns no row, carry an explicit repository failure
kind so a typed caller can return `NotFound` without parsing diagnostics. Keep
query execution and fetch failures Technical, and let a legacy wrapper forward
the same message. Exercise both the missing-row case and a separate forced
read failure through the public typed route.

## Phase 2 typed class-notes missing parent - 2026-10-15

For a typed persistence route that needs missing-parent classification, keep
the legacy Status/QString call and diagnostic stable while adding a detailed
repository result for the typed port. Hold the existence check and write in
one Immediate transaction, tag only the absent-parent case, and retain
Technical rollback behavior for trigger and SQL failures.

## Phase 2 typed Speaking Evaluation missing parent - 2026-10-15

For a legacy save API that reports a stable foreign-key diagnostic, keep the
legacy call on that path while adding an explicit detailed result for typed
callers. Run the typed existence check and writes in one Immediate transaction;
distinguish a successful no-row lookup from query/fetch and rollback failures.
Pin the legacy diagnostic with a direct repository regression.

## Phase 2 Class Details stale parent - 2026-10-15

When a typed save port performs detail and conflict reads before persistence,
check for a missing parent before those reads, then check again with the write
inside one Immediate transaction. The early check classifies stale IDs on the
direct port route; the transactional check protects the actual save. Keep the
legacy FK path available to legacy callers.

## Phase 2 Testing Class parent classification - 2026-10-15

For a typed operation on a Testing Class subtype, a missing subtype row does
not prove that its parent class is absent. Confirm the parent explicitly and
carry repository-owned provenance; preserve the established Technical result
for an existing ordinary class without the subtype row. For writes, hold the
check and mutation under one Immediate transaction so deletion cannot race the
classification.

## Phase 2 Testing Class details read snapshot - 2026-10-15

When a read must distinguish a missing parent from a missing subtype, root one
query at the parent table and LEFT JOIN the optional subtype. A null subtype key
then means the parent exists without that subtype; zero rows means the parent is
absent. This avoids a race between a subtype-rooted lookup and a second parent
existence query while preserving optional joined data and defaults.

## Phase 2 typed missing-record reads - 2026-10-15

When a repository already exposes `Found`, `Missing`, and `Failure`, use that
provenance at the typed port. Map only a successful missing-record outcome to
`NotFound`; keep query failures `Technical` without parsing their diagnostic.
Retain the legacy lookup path where its behavior is part of compatibility.

## Phase 2 SQL cursor classification - 2026-10-15

`executePrepared()` establishes that a query executed; it does not establish
that row fetching completed. When an empty cursor means a typed NotFound, check
the query's `lastError()` after `next()` returns false and classify only a clean
end-of-results as missing. Apply the same check after streamed row iteration so
a fetch failure cannot look like a successful short result.

## Phase 2 typed assignment parent classification - 2026-10-15

For a typed assignment write, classify parent absence inside the same
Immediate transaction that validates subtype/details, checks slot conflicts,
and writes the assignment. Use an explicit repository failure kind so only a
confirmed missing parent maps to `NotFound`; keep legacy missing-row messages,
subtype/details errors, conflicts, and operational failures intact.

## Phase 2 SQLite cursor-error fixture - 2026-10-15

To test a terminal fetch error after at least one row with Qt's SQLite driver,
an indexed view can stream a covering-index row before evaluating an
overflowing expression on the next row. Reproduce the behavior against the
exact production SELECT first; the regression can then assert both the
intermediate `next()` error and the repository's no-partial-success result.

When the production SELECT has `ORDER BY`, fixture indexes must also support
that ordering. Without an index matching the class-name/id order, SQLite used
a temporary sort and evaluated malformed JSON during `exec()`, before a first
row existed. Adding the per-fixture order index restored the intended
row-then-terminal-error behavior without changing the production query.

## Phase 2 unordered schedule-conflict cursor fixture - 2026-10-15

When the production SELECT has no `ORDER BY`, a cursor-error fixture must
assert the actual row sequence at runtime; SQL does not guarantee the order.
To make malformed JSON fail during fetch, store the payload in a plain backing
table and project it through a view. A virtual generated column evaluated the
malformed payload during insertion instead, before the query could reach the
terminal-cursor path.

## Phase 2 windowed schedule cursor-error fixtures - 2026-10-15

Validate cursor-failure fixtures against the exact production query. F922's
schedule query uses two `ROW_NUMBER()` windows and an outer order; the indexed
malformed-view fixture failed during `exec()` before returning a row. A
scratch SQLite interrupt after a fetched row proves SQLite behavior; it does
not exercise a repository method whose query is local to its synchronous loop.
When no deterministic database fixture or existing injection seam reaches the
branch, keep the production check local and record independent source review
instead of adding a test-only query abstraction.

## Phase 2 testing-class choices cursor limitation - 2026-10-15

For `TestingClassRepository::loadTestingClassChoices()`, the exact ordered
SELECT uses a SQLite temporary sorter. Malformed-JSON indexed-view probes
failed during `exec()` before returning a row, even after changing grade
values, adding order-related indexes, and testing a constant-grade/level
`class_info` view. Keep this limitation explicit: the focused repository and
typed-port regressions verify existing behavior, while independent source
review verifies the local post-loop `lastError()` guard. Do not claim direct
terminal-fetch-branch runtime coverage or add a test-only query seam without a
deterministic route.

## Phase 2 teacher-choice cursor fixture - 2026-10-15

The exact Initial Setup, Testing, and Class Co-Teacher teacher-choice SELECTs
can each stream a valid row before the indexed JSON-backed view reports a
terminal fetch error. Keep the regression tied to each production projection
and assert both the direct query failure and the public repository/typed-port
failure so no partial choice list escapes. The Testing typed port intentionally
marks Technical errors recoverable; preserve that port-specific contract in
assertions instead of assuming one recoverability value for every Technical
result.

## Phase 2 My Classes display-name cursor limitation - 2026-10-15

F927's exact `VALUES` CTE query orders joined rows by its requested ordinal.
SQLite used a temporary B-tree for that order and evaluated malformed JSON
during `exec()`, before a first row could be observed. Treat this as no
partial-result runtime baseline; retain the valid missing-teacher success
regression and source-review the terminal `lastError()` guard rather than
changing repository abstractions solely to force this cursor state.

## Phase 2 repeat-series edit cursor fixture - 2026-10-15

For an ordered repeat-series read, keep the filter/order keys as indexed
backing columns and project malformed JSON through a non-ordering view field.
Probe the exact SELECT to confirm it streams one valid event before the later
fetch fails. In the typed edit test, an `INSTEAD OF UPDATE` trigger with a
distinct sentinel proves the load error stopped execution before persistence;
assert the load diagnostic, absence of the sentinel, and unchanged backing
data.

## Phase 2 staff directory full-read cursor errors - 2026-10-15

For an ordered full-directory read, check `QSqlQuery::lastError()` after row
iteration before returning the snapshot. A matching SQLite order index and an
exact-query probe can establish that malformed projected JSON fails only
after a valid first row; then assert both repository failure and typed
Technical failure without a partial result.

## Phase 2 ordered-query terminal error testability - 2026-10-15

An index lookup does not prove an ordered query can stream rows. Probe and
explain the exact production SQL: a temporary `ORDER BY` B-tree may evaluate a
malformed projected value during `exec()` before the first row, while a plain
backing table with `id INTEGER PRIMARY KEY` and a JSON-extracting view can
stream a valid prefix before a malformed later row. Use direct cursor
preflight assertions to prove which behavior the exact query has. If the
terminal-error branch still requires SQLite-native callbacks or a custom
driver solely for coverage, prefer source review over a production seam.

## Phase 2 shared class-info reader terminal errors - 2026-10-15

F935's clean missing `class_info` row remains a valid default result, so the
first-row `next()` failure must be paired with `lastError().isValid()` before
returning an error. Qt 6.12 QSQLITE evaluates malformed class-info JSON during
`exec()`, which exercises the existing execute failure path rather than this
new first-row branch; source review covers that guard without adding a driver
or callback seam.

For the regular and intensive schedule loops, a plain backing table with
`id INTEGER PRIMARY KEY` and a JSON-extracting view let the exact ordered
production query stream one valid row before malformed JSON fails on the next
fetch. Permanent DataService tests preflight each exact query and assert the
whole class-info read fails rather than returning its valid prefix. Preserve
both the successful clean-default coverage and the explicit baseline failure
in Schedule Import CTest #33: it reproduced against F934 and uses a separate
typed state reader outside F935.

## Phase 2 Class Transfer navigation schedule baseline - 2026-10-15

After F935, the remaining legacy Class Transfer gap is the regular and
intensive schedule loop in `ClassInfoRepository::loadClassesNavigationRecords()`;
scalar export now uses F935's guarded shared reader, and the batch/export path
already checks its cursor. The legacy navigation reader serves both import
preview and schedule preflight.

For its exact requested-CTE/join/order schedule query, SQLite uses a temporary
`ORDER BY` B-tree. The malformed-JSON row fails during `exec()` before the
first row, so the valid-prefix view fixture cannot directly reach the terminal
`next()` branch. Both public Class Transfer paths returned the execution error
and left classes, teachers, and `total_changes()` unchanged in the pre-F936
baseline. Prefer source review of the adjacent parent-aware guard over adding
a query seam or custom driver solely to force this state. Keep CTest #26's
unrelated baseline label failure visible when reporting focused results.

F936 adds the terminal-error check after the shared legacy navigation schedule
loop, so one guard protects regular and intensive reads. Independent source
review and sequential Debug builds passed; the existing public preview and
preflight SQL-failure slots also passed. CTest #26 retained the same
preimplementation teacher-label failure (60 passed, 1 failed). No test file
changed and no full suite ran. Two independent reviews found no Deferred item
actionable after F936.

## Phase 2 Calendar next-event first-fetch baseline - 2026-10-15

F937's aggregate `MIN(start_date)` query returns a first-fetch failure from
`QSqlQuery::exec()` with the installed Qt 6.12.0 QSQLITE driver when the view
contains malformed JSON. `SqlQueryUtils::executePrepared()` already turns that
into the repository's contextual error, so adding another guard after
`query.next()` would be redundant for the observed route. The existing
no-event result remains successful with an invalid `QDate`; focused repository
and cache CTests #22/#23 passed. No source or permanent test change was needed.

## Phase 2 shared application-setting first-row baseline - 2026-10-15

F938's exact `SELECT value FROM app_settings WHERE key=?` also fails during
`exec()` on a malformed-JSON-backed view under installed Qt 6.12.0 QSQLITE.
The existing `SqlQueryUtils::executePrepared()` path returns the contextual
setting error, while the clean missing-key default remains covered. Confirm the
exact query and caller path before adding a first-row cursor guard; an already
reported execution failure is not evidence that the post-exec `next()` branch
is missing.

## Phase 2 Sub Prep roster output cursor checks - 2026-10-15

For row-accumulating SQL reads, inspect the cursor's terminal error after the
loop and before using or returning the accumulated projection. F939's public
port tests establish that QSQLITE can return a valid roster prefix before a
later malformed-JSON fetch fails; the port must report the contextual
Technical error rather than expose that prefix. SQL operation labels reused by
F939 predated the slice, so translation notices alone did not justify expanding
its source/test scope.

## Phase 2 Sub Prep summary cursor review - 2026-10-15

F940's live schedule-summary query already checks terminal cursor state before
returning accumulated schedules. Its separate roster-count aggregation keeps a
documented zero-count fallback and explicitly clears any prefix when row data
or terminal cursor state is invalid. The malformed-JSON probe failed during
`exec()` before returning rows, so this installed QSQLITE query shape did not
provide runtime evidence for the late-fetch branch. Keep that limit explicit
and rely on source review rather than introducing a test seam or custom driver.

## Phase 2 legacy Speaking Evaluation cursor-failure baseline - 2026-10-15

F941 targets legacy `SpeakingEvalRepository::loadSpeakingEval()` on the opt-in
`--startup-performance-speaking-evaluation-lifecycle` route. The exact ordered
score-row query, backed by an indexed JSON view, returned a valid first row and
then `false` from `next()` with a valid `lastError()`. The public
`DataService::loadSpeakingEval()` baseline nevertheless returned success with
that one-row prefix. A focused temporary QtTest slot passed, CTest #24 passed
in Debug, and the restored-source target rebuilt successfully with
`/p:TrackFileAccess=false`; the source hash matches its saved pre-probe hash and
the temporary slot is absent from generated MOC. The header-query first-fetch
failure was not reproduced and remains source-review-only. F941 acceptance
preserves the API, row mapping and validation, clean missing-evaluation
success, and the normal typed `loadSpeakingEvalDetailed()` path while adding
contextual checks for the header first-fetch and score-row terminal error. No
custom driver or test seam is warranted. Implementation has not started.

## Phase 2 legacy Speaking Evaluation cursor handling - 2026-10-15

F941 is accepted at source/test commit `1f6f8442`. The legacy reader now
reports contextual failure on a header-query first-fetch error and on a
terminal score-row fetch error, preventing a valid prefix from escaping as
success. The public API, row mapping/validation, clean missing-evaluation
behavior, and typed detailed route remain unchanged. A permanent lifecycle
regression proves the indexed JSON-view query returns one valid row before a
malformed-JSON terminal fetch error, then verifies the public call fails with
context. Independent Debug builds of `ClassMngr` and
`ClassMngrDataServiceLifecycleTests` passed with
`/p:TrackFileAccess=false`; independent CTest #24 passed 1/1. The header
first-fetch error remains source-reviewed only. Two independent post-F941
audits found none of the 13 official Deferred candidates actionable, resolved,
superseded, or otherwise changed; all remain deferred. F942 is next in Batch309.
No full suite ran.

## F942 baseline and acceptance - 2026-10-15

The exact ordered legacy teacher query returned one valid row, then a terminal
malformed-JSON fetch error. In a temporary public lifecycle probe,
`DataService::getAllTeachers()` nevertheless returned that one-row prefix as
success. The probe edit was restored byte-for-byte (SHA-256
`06BF84FE41249AC449239F53E815C46850BA00D83FCFA79E5B50C8A462D99A2C`); the
restored Debug `ClassMngrDataServiceLifecycleTests` target rebuilt and exact
CTest #24 passed 1/1. No full suite ran.

Caller review found the active Schedule Import dialog uses the typed
`loadScheduleImportTeacherRecords()` snapshot path, which already rejects
terminal fetch errors. The legacy `ScheduleImportRepository::preview()` has no
in-tree production caller. The public legacy full-list API is also exercised by
an opt-in startup-performance Class Transfer lifecycle, which checks the
result and metrics only. F942 is accepted narrowly: reject terminal cursor
errors after the `getAllTeachers()` loop with the contextual SQL error, while
preserving the API, query and ordering, ID validation/mapping, and clean empty
success. Leave the typed Schedule Import UI unchanged and add the permanent
regression to the existing lifecycle test. Implementation and independent
verification were pending at this acceptance entry; the Phase 2 plan records
the acceptance.

## F942 accepted; F943 next in Batch309 - 2026-10-15

F942 is accepted at source/test commit `200e5a85`, following acceptance commit
`3e03a5c8`. The legacy full-teacher-list reader now checks the terminal SQL
cursor error after iteration and returns the contextual failure instead of
the valid prefix. The permanent lifecycle regression preflights the exact
ordered query against the indexed JSON view, confirms one teacher row then a
malformed-JSON fetch error, and verifies the public legacy API reports failure
with context. Existing query/order, teacher-ID validation/mapping, clean empty
success, and typed Schedule Import snapshot behavior remain unchanged.

Independent sequential Debug builds of `ClassMngr` and
`ClassMngrDataServiceLifecycleTests` passed in `build/windows-x64-debug` with
`/p:TrackFileAccess=false`; exact CTest #24 passed 1/1, and `git diff --check`
passed. Two independent post-implementation reviews checked all 13 official
Deferred candidates: none became actionable, resolved, superseded, or changed,
so all remain unchanged. No full suite ran. F943 is next in Batch309; begin
Batch310 discovery when F944, the second-last Batch309 slice, starts. Gates
1/2 remain Partial and the formal Phase 2 exit gate is Open.

## F943 baseline and acceptance - 2026-10-15

The two target methods, `CalendarEventRepository::loadCalendarEventsForDate()`
and `loadUpcomingCalendarEvents()`, append query rows and return their lists
without checking terminal `lastError()`. Repository/source review found no
in-tree production callers beyond DataService and CalendarService forwarding
definitions. The current Calendar Page uses typed cached/range projections;
`visitCalendarEventsInRange()` checks terminal query errors. F943 is accepted
as public repository API hardening for both legacy list methods; this does not
establish current Calendar Page impact.

A temporary indexed JSON-view probe was attempted for both exact SELECT
shapes, but the probe produced no observable execution results, so it does not
prove either late-fetch state. The temporary test source was restored
byte-for-byte (SHA-256
`1CAA2D00909D16275C8AB4B8603E0BA7266E19E37299A534798C522D135F661C`); after
refreshing AutoMoc from the restored source, the standard Debug repository
target rebuilt and exact CTest #22 passed 1/1. No permanent test or custom SQL
seam is accepted for this source-review-only branch.

Acceptance requires a contextual terminal-error check after each list loop,
with the existing date or `fromDate`/limit identity, while preserving public
APIs, SQL/bindings/order/limit, event mapping, invalid-input behavior, and clean
empty success. Leave the live typed Calendar Page range path unchanged. The
accepted focused verification is sequential Debug builds of `ClassMngr`,
`ClassMngrCalendarEventRepositoryTests`, and
`ClassMngrDataServiceLifecycleTests`, followed by exact CTests #22 and #24,
source review and `git diff --check`; no full suite. Implementation and its
independent verification remain pending.

## F943 accepted; F944 starts - 2026-10-15

F943 completed at implementation commit `b621d3d4`. The two public calendar
list methods now report contextual terminal cursor failures. The late-fetch
probe remained inconclusive, so no runtime partial-result defect is claimed.
Independent sequential Debug builds of `ClassMngr`,
`ClassMngrCalendarEventRepositoryTests`, and
`ClassMngrDataServiceLifecycleTests` passed; exact CTests #22 and #24 passed
2/2. Two independent audits reviewed the exact 13 official Deferred entries
and found none actionable, resolved, superseded, or materially changed.

## F944 baseline and acceptance - 2026-10-16

`TestingClassRepository::loadTestingClasses()` returns accumulated rows without
a post-loop `lastError()` check. The active Schedule Assignment dialog uses
the typed `loadTestingClassChoices()` path, which already checks terminal
errors; no in-tree production caller of the legacy `DataService`/
`ScheduleService` list forwarders was found. The exact ordered-list
malformed-JSON probe failed in `exec()` before the first row because SQLite's
temporary ORDER BY sorter evaluates the malformed row before returning a
result. The exploratory regression was removed, the test source matched HEAD,
and the repository target plus exact CTest passed after cleanup. No partial
list runtime defect is claimed, and no custom seam or permanent late-fetch
test is accepted.

F944 is accepted narrowly: after the `loadTestingClasses()` row loop, check
`query.lastError()` and return the contextual `Loading testing classes`
failure, preserving the API, SQL/order, row mapping and ID validation,
defaults, and clean-empty success. Leave the guarded typed chooser unchanged.
Verification is sequential Debug builds of `ClassMngr`,
`ClassMngrTestingClassRepositoryTests`, and
`ClassMngrTestingClassesPageCancelFailureParityTests`, followed by only the
matching CTests, source review, and `git diff --check`. No full suite. F945
remains queued; Batch310 discovery is underway, with the Campus repository
lead conditional on a reproducible pre-fix baseline. Gates 1/2 remain Partial
and the formal Phase 2 exit gate remains Open.

## F944 implementation outcome - 2026-10-16

F944 completed at source/test commit `17bc41ee`. Its post-loop cursor guard
prevents `loadTestingClasses()` from returning an accumulated list after a
terminal SQL fetch error; the direct clean-empty regression passed. The
repository CTest #21 passed. Page-parity CTest #44 failed before and after
temporarily removing the guard. The post-change direct QtTest reported the
existing F146 `createPort.callCount` mismatch (0 vs 1); do not attribute that
failure to F944. The exact ordered malformed-JSON query fails during `exec()`
before yielding a row, so no runtime partial-list defect is established. Two
independent audits found all 13 official Deferred candidates unchanged. F945
is current and its exact legacy-query pre-fix baseline is underway.

## F945 baseline and acceptance - 2026-10-16

The exact ordered `loadTestingAssignments()` SELECT streamed Monday 09:00,
then returned `false` from `next()` with a valid, nonempty cursor error caused
by the indexed view's overflow expression. Before any production change, the
public repository method returned success with that one-row prefix (empty
room, class ID `-1`, PlainTesting). The temporary probe was removed; the test
file was restored to SHA-256
`E455301E92F560E5159C085C542C31865F3B2D941510607DE3AFB5D1602D906C`. The
restored Debug repository target rebuilt and exact CTest passed 1/1.

Accept F945 narrowly: after the legacy assignment-list loop, check terminal
`lastError()` and return the existing contextual `Loading testing blocks`
failure. Preserve the API, SQL/order, row mapping and class-ID validation,
kind selection, clean-empty success, wrappers, and typed display-record path.
Extend the existing indexed-view fixture to preflight the exact legacy SELECT
and verify the public list method fails contextually rather than returning the
prefix. No seam or custom driver is needed. Build `ClassMngr` and
`ClassMngrTestingBlockRepositoryTests` sequentially in the standard Debug
folder, run only the matching CTest, review the source, and check the diff. No
full suite. The typed Schedule UI path remains unchanged; the legacy wrappers
have no other in-tree caller found by the Explorer. Post-F945 Deferred audits
remain pending; the separate Campus lead remains unselected.

## F945 implementation outcome and Deferred review - 2026-10-16

F945 completed at source/test commit `273654e0`. The legacy
`loadTestingAssignments()` now checks `lastError()` after iteration and
returns contextual `Loading testing blocks` failure instead of its valid
prefix. Its permanent indexed-view regression preflights the exact ordered
SELECT and checks both cursor detail and context; the existing typed display
failure assertion remains. The typed Schedule UI route is unchanged.

Independent sequential Debug builds of `ClassMngr` and
`ClassMngrTestingBlockRepositoryTests` passed in `build/windows-x64-debug`
with `/p:TrackFileAccess=false`. Exact CTest #20 passed 1/1, source review
passed, and `git diff --check` passed. No full suite ran. Two independent
post-commit audits found all 13 official Deferred entries unchanged and none
actionable, resolved, superseded, or materially changed. The separate Batch310
Campus lead remains conditional; its exact production-query baseline is
underway.

## F946 Campus list baseline and acceptance - 2026-10-16

The exact `SELECT * FROM campuses ORDER BY name` preflight streamed valid row
id 1 (`A Alpha Campus`), then `next()` returned false with valid, nonempty
cursor error `malformed JSON Unable to fetch row`. Before any production
change, `DataService::getAllCampuses()` returned success with that one-row
prefix. The temporary test was removed and the file restored to SHA-256
`5E77045D92B5C24C3C8D0B1C8C543DA2EDEB9C8A37C53BB73C30561962427543`.
The focused lifecycle target built and its exact CTest passed during the
baseline and after restoration. A post-restore build first found a stale MOC
reference to the temporary slot; refreshing the restored source timestamp
regenerated MOC and the rebuild passed.

Accept F946 narrowly: after `getAllCampuses()` iteration, check terminal
`lastError()` and return contextual `Loading campuses` failure. Preserve its
API, SQL/order, field mapping and campus-ID validation/bounds, clean-empty
success, DataService forwarding, and unrelated JSON/UI routes. Add a permanent
regression in the existing lifecycle target that preflights the exact ordered
SELECT and requires the public method to fail with both cursor detail and
context rather than return its prefix. No custom driver or seam. Build
`ClassMngr` and `ClassMngrDataServiceLifecycleTests` sequentially in the
standard Debug folder, run only CTest #24, review source, and check the diff.
F946 completed at source commit `9fc0f7c9`. Independent sequential Debug
builds of `ClassMngr` and `ClassMngrDataServiceLifecycleTests` passed with
`/p:TrackFileAccess=false`; exact CTest #24 passed 1/1, and source review plus
`git diff --check` passed. Two independent post-commit audits found all 13
official Deferred entries unchanged and none actionable, resolved, superseded,
or materially changed. No full suite ran.

## Phase 2 Sub Prep teacher first-fetch baseline limitation - 2026-10-16

The malformed-JSON probe for the Sub Prep single-teacher query prepared but
failed during `exec()` with `malformed JSON Unable to fetch row`; `next()` was
not called. This installed QSQLITE query shape therefore did not reproduce the
proposed first-fetch error or public partial-success path. Do not claim that
behavior from source inspection alone or add a custom driver solely to force
it. The temporary probe was removed and both test-area files were restored to
their HEAD hashes; no production source changed.

## F947 Co-Teacher persisted identity and F948 subtitle parity - 2026-10-16

F947 closes the Co-Teacher page's malformed stored `teacher_id` mismatch.
Repository-originated invalid stored identity now maps to nonrecoverable
Validation in `classFields`, while caller-supplied invalid ClassIds keep the
early InvalidInput result. The regression pins the exact repository message
and verifies teacher display remains an independent recoverable NotFound.
Independent sequential Debug builds of `ClassMngr` and the focused Co-Teacher
read-port test target passed; CTest #334 passed 1/1. Commits: documentation
`c2d41335`, code and test `ec6eae8f`. No full suite ran.

Two post-slice audits found the exact 13 official Deferred entries unchanged.
Batch313 produced no distinct candidate. Batch314 selected F948 for the
single/batch Selected Class Subtitle paths: both repository loaders reject the
same malformed persisted teacher ID, but one adapter reports InvalidInput
and the other Technical. The accepted scope classifies that local shared
failure as Validation in both paths, preserving separate caller validation,
missing-parent, SQL/cursor, unassigned, and independent teacher behavior.
Class Notes and Testing Class are excluded because their accepted routes do
not establish a global corruption-classification policy. F948 acceptance is
recorded in the Phase 2 plan; implementation is next.

## F948 implementation and Batch315 review - 2026-10-16

F948 completed at source/test commit `236cea99`. Single and batch Selected
Class Subtitle reads now classify their shared malformed persisted
`class_info.teacher_id` failure as nonrecoverable Validation, retaining the
route-specific repository diagnostic. Other class repository failures remain
Technical. The public regressions verify successful outer snapshots and empty
independent teacher components; the batch case also checks the requested ID
order and confirms that no teacher lookup follows the failed class projection.
Independent sequential Debug builds of `ClassMngr` and both focused subtitle
read-port targets passed; CTests #329 and #330 passed 1/1 each. Acceptance docs
are in commit `271c35d0`. No full suite ran.

Two Batch315 scans found no distinct candidate, and both confirmed the 13
official Deferred entries were unchanged. The application scan rechecked
historical Calendar Import skipped-count leads and found no reopening basis;
the repository scan excluded already covered class-teacher-ID and parent-
provenance routes. This local subtitle decision does not define a global
classification policy. Phase 2 remains in progress with Gates 1/2 Partial and
the formal exit gate Open.

Batch316 source discovery began in two separate areas: Qt-free domain and
application contracts, and other feature port/repository boundaries. Both
scans exclude the recently completed slices and known rejected leads.

Batch316 completed without a distinct candidate. The CalendarEventTimeStatus
cast lead has no production path and is already rejected in Phase 2 history.
Roster and Selected Class Grade parent provenance are covered, while GS Team
and Native English ID/cursor cases were resolved earlier. Batch317 now checks
persisted identity-conversion boundaries and typed write contracts.

## F949 Calendar Event Save ID precedence — 2026-10-16

Keep update-ID parsing adapter-local: `CalendarEventSaveRequest` accepts an
opaque bounded string so other application ports are not coupled to the legacy
integer key. In the legacy-backed save adapter, validate dates first, then
classify an invalid numeric update ID before checking session availability.
This keeps InvalidInput stable across session states while valid requests with
an unavailable session remain NotFound.

## Batch318 Class Details classification decision — 2026-10-16

F889 explicitly preserves Technical for malformed Class Details data.
F947/F948 added Validation handling only to their own routes and do not change
that contract. A later Class Details mapping change must first reopen F889's
accepted rule rather than infer a project-wide policy from neighboring ports.

## F951 Campus Create collision contract - 2026-10-16

Carry Create/Update intent through the typed Campus save boundary. A blank
persisted ID identifies a new draft; after slug derivation, repository code
cannot safely infer whether an occupied path is a legitimate update or a
collision. Reject an occupied Create destination as Conflict, preserve the
existing JSON and dirty draft, and keep Update under its retained ID so
renames continue to work. Do not generate alternate IDs or change slug
normalization.

## F952 Calendar repeat-series identity validation - 2026-10-16

The repeat-series Create and Edit request contracts both normalize IDs with
Qt trimming in their legacy-backed adapter, so request-level blank checks
must recognize the same Unicode whitespace set before persistence. Use the
existing UTF-8-aware blank helper in these two contracts while preserving
their byte limits, diagnostics, validation order, padded-ID trimming, and
malformed-UTF-8 behavior. Keep this rule local to repeat-series IDs; it does
not establish a global text-whitespace policy.

## F953 directory save identity validation - 2026-10-16

The GS Team and Native English save requests define an absent optional row ID
as insert, but a present nonpositive ID previously flowed through the legacy
`-1` sentinel and became an insert. Repeated positive row IDs could update the
same record in sequence, while nonpositive delete IDs were silently skipped.
Validate these identities in both application policies before the port call:
reject present IDs at or below zero, duplicate positive row IDs, and
nonpositive delete IDs. Keep duplicate positive deletions allowed, preserve
the legacy sentinel only for absent IDs, and leave repository and UI behavior
unchanged.

## F954 Speaking Evaluation query name validation - 2026-10-16

The single Speaking Evaluation query rejected only an exact-empty name before
calling its port. The repository then treated whitespace-only text as a
recoverable Technical failure, while the shared query validation helper
already classifies invalid required inputs as recoverable InvalidInput. Use
`trimQtWhitespace(name).empty()` in the single-query guard and keep that
recoverability and existing diagnostic. Do not normalize nonblank padded
names or extend the check to batch queries, whose per-item fallback depends on
separate validation and outer-result behavior.

## F955 Campus Dashboard selected-campus read blank-ID validation - 2026-10-16

Batch323 source scans found that the selected-campus application query checks
UTF-8 input one byte at a time with `std::isspace`, while the platform
repository later applies `QString::trimmed()` to construct a lookup ID. A
Unicode-whitespace-only request can therefore pass the query and map to the
`campus.json` filename fallback if that file exists. Use the shared
`Application::isBlankUtf8Text()` helper in this query before typed-ID
construction; preserve its existing nonrecoverable `InvalidInput` diagnostic
and reject before the port. Cover U+00A0 and U+3000 in the existing app-less
test, and keep exact nonblank ID forwarding plus adapter, repository, UI, and
project-wide campus-ID policy unchanged. A separate Class Details adapter
validation-order lead was not selected because normal callers validate the
TeacherId in the use case first.

## F955 complete - 2026-10-16

F955 is complete at source/test commit `0df727c2`, following acceptance-docs
commit `bc020f3f`. The selected-campus read query now rejects Unicode
whitespace-only IDs with the existing nonrecoverable `InvalidInput` before
the port by using the shared UTF-8 Qt-whitespace helper. Exact nonblank ID
forwarding and all adapter, repository, UI, and global campus-ID behavior
remain unchanged.

The independent Tester rebuilt
`ClassMngrNextApplicationCampusDashboardSelectedCampusReadQueryTests` in the
standard Windows x64 Debug folder with `/p:TrackFileAccess=false`; exact CTest
#160 passed 1/1. `git diff --check` passed with only line-ending normalization
warnings; no full suite ran. Two independent audits confirmed all 13 official
Deferred entries remain unchanged and none is actionable, resolved, or
superseded. Batch324 discovery is underway.

## F956 ScheduleViewProjection display-text whitespace - accepted - 2026-10-16

Batch324's application-contract scan found that the public
`ScheduleViewProjection` validation boundary treats only ASCII byte-wise
whitespace as blank for required and nonempty optional display text. Accept
use of the shared `Application::isBlankUtf8Text()` helper only in the
required/optional display-text validators. Keep typed identifier validation
unchanged, preserve empty optional text, exact nonblank text, existing byte
limits, malformed-UTF-8 handling, and existing `InvalidInput` error paths.
Add U+00A0 and U+3000 regressions for all six display-text fields in the
existing app-less test, asserting nonrecoverable `InvalidInput`. The review
found no production callsite for projection creation or validation, so this is
API-level contract hardening, not a claim about an existing UI defect. The
complementary platform-read scan found no other actionable candidate.

## F956 complete - 2026-10-16

F956 is complete at source/test commit `2d3bda62`, following acceptance docs
commit `b9d3516c` and active-row correction `009dc213`. The projection now
uses the shared UTF-8 Qt-whitespace helper only for required and optional
display text. Typed-ID blankness, empty optional text, limits, exact nonblank
values, malformed-UTF-8 behavior, and diagnostic paths remain unchanged.

The independent Tester rebuilt
`ClassMngrNextApplicationScheduleViewTests` in the standard Windows x64 Debug
folder with `/p:TrackFileAccess=false`; the exact CTest passed 1/1. The diff
check passed with only line-ending notices. No full suite ran. Two
independent audits confirmed all 13 official Deferred entries remain
unchanged and none is actionable, resolved, or superseded. Batch325 later
closed without a candidate.

## F957 and F958 complete; Batch329 closed; F959 accepted - 2026-10-16

F957 completed at source/test commit `a14de63f`, after acceptance docs commit
`683bdacc`. The independent Tester rebuilt
`ClassMngrNextApplicationRosterRowTransferUseCaseTests` in standard Debug with
`/p:TrackFileAccess=false`; exact CTest #170 passed 1/1. No full suite ran.
Two fresh post-commit audits found all 13 official Deferred entries unchanged.

Batch328's typed read/result and non-class command scans found no other
candidate. Its class/teacher/schedule scan selected F958 after finding that
regular and intensive conflict prechecks occur before the typed repository's
`BEGIN IMMEDIATE` transaction. Separate writable sessions can pass stale
prechecks; the path is reachable by code inspection but was not runtime
reproduced. F958 added in-transaction rechecks before writes to typed Class
Details saves. It preserves Technical classification and the existing
`Class schedule conflict: ...` format, leaves port preflight and legacy save
paths unchanged, and makes no profile-wide concurrency guarantee.

F958 completed at source/test commit `305a0553` after acceptance docs commit
`8f935055`. The independent Tester sequentially rebuilt `ClassMngr` and
`ClassMngrNextPlatformApplicationServicesClassDetailsSavePortTests` in
standard Debug with `/p:TrackFileAccess=false`; exact CTest #315 passed 1/1 and
`git diff --check` passed. The first test fixture used invalid grade/book
values; after retaining valid grade, level, and book values, the final focused
run passed. No full suite ran.

Two fresh independent post-commit audits reviewed all 13 official Deferred
entries; none is actionable, resolved, or superseded. Batch328 is closed.

Batch329 closed after three bounded discovery angles. The Schedule Testing
angle found no uncovered contract. The Testing Class delete-race lead was
rejected because the ID-scoped cascade remains transactional and completes the
requested final state after a concurrent delete; no conflicting result contract
or deterministic synchronization seam exists.

F959 is accepted for Application-boundary hardening in teacher-import plan
validation. The use case validates duplicate Korean identities from
adapter-supplied `validationKey` strings, then derives matching identity from
`teacherKr`. The current legacy adapter derives both from the same Hangul-only
domain key, so current UI imports already follow the expected mapping. A direct
caller can nevertheless provide distinct, mirrored validation keys for names
that derive to the same `KoreanTeacherKey`. F959 will detect missing or
duplicate derived identities before persistence, after the existing request,
review, and source-date checks and before downstream namespaces. An app-less
regression will assert `DuplicateKoreanTeacherName` and zero persistence calls;
no separate platform test is required because the adapter mapping and
repository duplicate behavior already have coverage. The F959 acceptance
checkpoint is being recorded before implementation. All 13 official Deferred
entries remain unchanged. Gates 1/2 remain Partial; Phase 2 exit remains Open.

## Calendar day-span policy width - 2026-10-16

When deriving bounded week counts from `QDate::daysTo()`, preserve its full
64-bit result through both the distance and quotient checks. Check the
53-week bound before narrowing to the schedule's `int` field; a large aligned
span can otherwise wrap into a small valid count. Keep an app-less regression
whose aligned input would narrow to a valid week count in 32-bit arithmetic.

## Sub Prep summary and navigation boundaries - 2026-10-16

F1012 moves only selected-day `meetingText` grouping into Qt-free Application,
using canonical weekday and full seconds-of-day facts. Keep raw parsing and
labels at the Platform edge. Navigation metadata is a separate full-week
selection rule: regular wins whenever its record exists; intensive is a
fallback only for Intensive mode, followed by the selected-mode record. Do not
merge navigation metadata with selected-day meeting text.

## F1013 closeout and F1014 selection - 2026-10-16

F1013 completed at source commit `fa63e499ab87bdb15763369d46b650ed6e972d44`.
The app-less policy selects one whole navigation metadata value by record
presence: Regular first, then Intensive only for Intensive requests, then the
selected-mode summary. Platform reads, formatting, parsing, selected-day
`meetingText`, and selected-mode teacher label remain at the adapter. The
focused app-less test and both named platform slots passed after three serial
Debug builds; no full suite ran. Two independent audits found no change to the
13 official Deferred entries.

Batch387 compared first-visible class-selection fallback with extracting the
class-information row ordering tuple. F1014 selects the former because it
extends the existing Application selection-state contract with a narrow rule:
retain the current class if it is among the ordered visible IDs, else use the
first supplied ID or no selection for an empty list. The list model must
continue to own grade filtering, row ordering, locale comparison, and label
construction; deriving fallback from summary projection order could change the
selected class.

## F1014 closeout and F1015 selection - 2026-10-16

F1014 completed at source commit `d9ea2c9ac16c306eb86676b478aacd94b1dc3f05`.
The Application policy retains a selected class present in the ordered visible
IDs, falls back to the first supplied ID when missing, and returns no
selection for an empty list. The page supplies model row order and keeps grade
filtering, sorting, and label construction. Independent Debug builds of four
targets passed; the app-less test passed 1/1 and five named page slots each
passed 3/3. The build retries used `/p:TrackFileAccess=false` after FileTracker
denied ordinary access. Optional Vulkan, MSB8064, and duplicate-definition /
LNK4088 warnings were nonfatal. No full suite ran. Two independent audits
found all 13 official Deferred entries unchanged.

Batch388 selected F1015, a pure Application reducer for the navigation
day/time order tuple. This is a follow-on to F1013, which kept the
`navigationScheduleOrder` helper at the Platform edge. Keep that helper as the
raw parser and fact mapper; move only the ordering calculation. A canonical
weekday remains in the facts when its time is invalid so it can establish the
earliest day while time order stays unknown if no valid time exists for that
day. Discard seconds at the Platform parser boundary and preserve the existing
unknown-order sentinel and full-schedule input.

## F1015 closeout and F1016 selection - 2026-10-16

F1015 completed at source commit
`10d46c5fa15ac3589a42595415a767b8bb29710`. Application now owns the pure
earliest-canonical-day and earliest-valid-minute reduction over resolved
facts. Platform still recognizes days, parses times, truncates seconds,
formats labels, and builds selected-day meeting text. The focused app-less
test passed 1/1 after the numeric-guard cases were added; three named platform
slots each passed 3/3. Serial Debug builds passed after FileTracker required
the `/p:TrackFileAccess=false` retry. No full suite ran.

Two post-F1015 audits found no actionable, resolved, or superseded item among
the 13 official Deferred entries. F626 has feature-level Sub Prep release and
re-entry coverage for a retained page, but no matched owner-specific
packaged Release retained-byte attribution or PageManager eviction/recreation
contract. Distinguish lifecycle parity from memory attribution when updating
the defer rationale.

Batch389 compared the setup-specific Initial Setup identity threshold with
Sub Prep visible-row ordering, Teacher Info preferred-name selection, and
other feature ordering/grouping policies. Choose F1016 for the Qt-free
two-of-three teacher identity rule because it is a bounded Application
contract and can preserve the exact wizard prompt and preflight order. Keep
the gate separate from shared `TeacherCreate` validation and F285's unresolved
blank-draft behavior. Keep Sub Prep visible-row ordering next: it is a strong
Application seam, but exact Qt locale collation and the resulting
first-visible selection fallback make its parity boundary wider.

## F1016 closeout and F1017 continuation - 2026-10-17

F1016 completed at source commit
`40bb34603a57471e891b64052005dc73966e41f8`. The new Qt-free Application
policy receives trimmed field-presence facts and returns completeness,
additional fields required, and missing-field membership. The Initial Setup
wizard continues to own trimming, translations, prompt construction, and
English/Korean/Preferred Spelling display order; the gate remains before setup
lookup and `TeacherCreateUseCase`. Focused Debug builds passed for `ClassMngr`,
the policy target, and the wizard parity target. The app-less and exact
Initial Setup parity CTest selectors each passed 1/1. FileTracker required an
elevated serial retry with `/p:TrackFileAccess=false`; configure reported
optional missing Vulkan headers and build output reported MSB8064 for an
existing generated dependency. No full suite ran.

Two independent audits of the 13 official Deferred entries found no item
actionable, resolved, or superseded after F1016. F626's existing rationale
already reflects F621/F622/F1014 lifecycle evidence and the still-missing
owner-specific Release retained-byte attribution and safe PageManager
eviction/recreation contract. Continue with F1017, Sub Prep visible-row
ordering, as selected in Batch389. The current model computes configured-level
rank and base labels at the feature edge; Application can own tuple ordering
over those prepared facts while the model injects `QString::localeAwareCompare`.
The resulting model order continues to drive F1014's first-visible fallback.
This corrects the earlier batch note that described the level rank as
adapter-supplied.

## F1017 closeout and F1018 selection - 2026-10-17

F1017 completed at source commit
`bd94f54422fa7053a94bf5799471aef6e6f203db`. The new Qt-free Application
policy orders prepared Sub Prep row facts by configured-level rank,
navigation day/minute, base label through the feature-injected
`QString::localeAwareCompare`, and class ID. Numeric unknown time 1000 retains
its literal position before valid minute 1020. The model keeps filtering,
rank and label construction; F1014's page policy still retains a visible
selection or selects the first sorted row after the previous selection
disappears. Focused Debug builds passed for `ClassMngr`, the policy target,
and the model/page targets; all three exact CTest selectors passed. FileTracker
required an elevated retry after `/p:TrackFileAccess=false` retries. Configure
reported optional missing Vulkan headers; build output included MSB8064 and
duplicate-symbol/`/FORCE` page-link notices. No full suite ran.

Two independent audits found no actionable, resolved, or superseded item
among the 13 official Deferred entries. F1017's regression verifies only
in-place selection fallback and detail loading, not memory attribution or a
PageManager eviction/recreation contract; F626 remains deferred. Accept F1018,
Teacher Info preferred-name load/edit precedence, next. Its boundary is a
Qt-free selector over the already ordered candidate choices and stored/current
names, while candidate construction and UI prompting remain at existing
boundaries.

## F1018 closeout and F1019 boundary review - 2026-10-17

F1018 completed at source commit
`a6a69b4fcc420acab7160da1cf9c28112c457513`. The Application policy returns an
optional exact, case-sensitive choice index. Load prefers the stored name;
edit prefers the current selection, then stored name; both fall back to the
first choice, with no selection for an empty list. `Teacher::preferredNameChoices()`
and the Teacher Info prompt/dialog boundaries remain unchanged. Serial Debug
builds passed for `ClassMngr`, the policy target, and the Teacher Info page
tests; both focused CTest selectors passed. FileTracker required elevated
access; optional Vulkan and existing generated-dependency/duplicate-link
warnings were nonfatal. No full suite ran.

Two independent audits found none of the 13 official Deferred entries
actionable, resolved, or superseded after F1018. Candidate review found that
F1019's raw-schedule sort lives in a model shared by Classes, My Classes, and
Speaking Evaluation; it also has regular/intensive preference and an unknown
weekday/time interaction where sentinel 1000 can equal a valid 16:40 minute.
Keep F1019 active for a later slice with those boundaries explicit. Select
F1020, Testing Classes list ordering, next because it is a page-local policy
over prepared ranks/text keys, does not change the shared query DTO, and keeps
selection keyed by class ID.

## F1020 closeout and F1019 acceptance - 2026-10-17

F1020 completed at source commit
`6aa20a7ecfbcbd87b8e9d408a93b5b03a1b38848`. Its Qt-free policy compares
prepared grade/level ranks and labels with a page-injected comparator; rank
resolution, locale comparison, and class-ID selection remain in the page.
Focused Debug builds passed for `ClassMngr`, the app-less policy target, and
the page target. The exact app-less CTest passed 1/1; the named page QtTest
`testingClassOrderingUsesRanksLocaleTextAndPreservesSelection` passed 3/3.
FileTracker required elevated workspace access; configure reported optional
missing Vulkan headers, and the page-test link emitted existing duplicate
symbol/`/FORCE` notices. No full suite ran. Two independent post-commit audits
found all 13 official Deferred entries unchanged and needing no rationale
updates.

Accept F1019 next as a Qt-free ordering policy over prepared Class Tab facts:
grade and level ranks, earliest recognized day, earliest start minute, base
label, and numeric class ID, with the feature's locale-aware comparator
injected. Keep `ScheduleValueParser`, regular-list precedence over intensive,
source fallback, and labels at the shared model boundary. Unlike F1015, Class
Tab preserves a valid minute when no weekday is recognized, so day sentinel
1000 may tie a valid 16:40 minute. Preserve seconds truncation, malformed but
nonempty regular-list precedence, selection restoration, and first-tab
fallback behavior. The focused slice should cover these contracts and must not
change unrelated Deferred entries. Gates 1/2 remain Partial; Phase 2 exit
remains Open.

## F1019 closeout and F1021 acceptance - 2026-10-17

F1019 completed at source commit
`85849c85574b1478c15ab8b3b8c9e281e93401a`. The Qt-free policy compares
prepared Class Tab rank, schedule, label, and ID facts; the model retains
parsing, locale comparison, and source/label behavior. Nonempty Regular rows
provide ordering facts, while the existing label builder may still display
Intensive when Regular has no displayable time. Unknown weekday with a valid
time and the 1000/16:40 collision, malformed Regular input, seconds handling,
label behavior, default selection, and selected-ID restoration have focused
coverage. All 13 selected model methods passed (QtTest 15/15 including setup
and cleanup), policy CTest passed 1/1, and two page selectors passed (QtTest
4/4 including setup and cleanup). Independent source review confirmed exact
ties remain unordered by `std::sort`; the policy treats identical facts as
equivalent in both comparator directions. Two independent post-commit audits
found all 13 official Deferred entries unchanged and needing no rationale
updates. FileTracker required elevated workspace access during initial build;
optional Vulkan-header, long object-path, and existing page-test warnings were
nonfatal. No full suite ran.

Accept F1021 next as a Qt-free policy shared by the feature analytics service
and Application class analytics query. Canonical score inputs map to 1–5, so
produced averages are in [1,5]; average rounding remains positive half-up to
three decimals. Grade conversion operates on the rounded thousandths and
advances when the fractional thousandths are at least 400, preserving clamps
at 0 and 5. This fixes the floating-point boundary where 2.400 currently
subtracts to approximately 0.3999999999999999 and remains grade 2 despite the
existing >=0.4 rule. Pin 2.399 versus 2.400, the 2.3995 half-thousandth, and
score bounds; preserve aggregation, canonical mappings, YTD eligibility, and
feature-owned `QLocale` formatting. F1022, Sub Prep print grouping and order,
remains the next candidate after F1021 because it crosses source mapping,
locale ordering, schedule parsing, and PDF rendering. Gates 1/2 remain Partial;
Phase 2 exit remains Open.

## F1021 closeout and F1022 acceptance - 2026-10-17

F1021 completed at code commit
`4d13f0e04903d751168936376d65d0258c44d937`; the accepted `[0,5]` helper range
comment is in `5a86ee39d7b8b8b7f3e35b3c7968e3fff989a7a4`. The shared Qt-free
policy rounds positive averages half-up to thousandths and computes grade
advancement from that integer representation. Exact 2.400 now advances at the
existing 400-thousandths boundary, fixing binary subtraction that previously
left it at grade 2. Feature `QLocale` formatting, canonical mappings, score
filtering, aggregates, and YTD eligibility remain in existing consumers.
Independent source review confirmed both paths use the policy. The focused
Speaking Analytics, Application analytics query, and Class Analytics page
parity CTest registrations passed 3/3 in Debug Ninja/MSVC/Qt 6.12; Ninja found
the targets up to date, so this run performed no recompilation. The focused
tests cover both consumer outputs at 2.400, half-thousandth rounding, clamps,
partial scores, and YTD eligibility. No full suite ran. Two independent
post-commit audits found all 13 official Deferred entries unchanged, including
the Analytics allocation-cap/sparse-representation and Speaking Evaluation
row-limit items.

Accept F1022 next as a Qt-free policy that groups and orders prepared teacher
and class facts by returning indexes into the original facts. Feature code
continues to filter invalid, hidden, unassigned, and duplicate rows before
ordering; duplicate class IDs keep first-occurrence behavior. It prepares
trimmed teacher sort keys and locale-comparison callbacks, configured grade
and level ranks, and the current selected-mode earliest visible valid meeting
key (weekday rank, then start minute; seconds do not affect this order). The
policy preserves English-name-present first, English then Korean locale order,
teacher ID, followed by class grade rank, level rank, first meeting day/minute,
and class ID. Leave `ScheduleValueParser`, meeting labels and exact-time
grouping, class/teacher labels and label deduplication, renderer construction,
first-class section colors, and pagination in the feature layer. Cover ordered
groups and rows, unknown ranks/meetings, mode/day filtering, duplicate label
details, and relevant PDF color/page-break behavior. Keep typed-source order
and validation unchanged. Gates 1/2 remain Partial; Phase 2 exit remains Open.

## F1022 closeout and F1023 acceptance - 2026-10-17

F1022 completed at source commit
`fd793132da5860714be6801c956ea167f168c20d`. The policy orders prepared Sub
Prep teacher/class facts while filtering, schedule parsing, labels, meeting
formatting, exact-time grouping, and PDF rendering remain in the feature. The
independent Tester built the affected model and mapper targets; the policy,
model, mapper, PDF, and source-query CTest registrations passed 5/5. No full
suite ran. Two independent post-commit audits found all 13 official Deferred
entries unchanged. F614 remains blocked on owner-specific memory measurement;
F707 still lacks a live Sidebar helper callsite. Keep all Deferred entries and
their rationales unchanged.

Accept F1023 as a shared Qt-free `BirthdayMonthDay` value created from valid
month/day components checked against leap year 2000. Replace the scheduler's
untyped pair and share this value with the save-validation path, while each
Application parser retains its own trimming and syntax behavior: Qt-compatible
Unicode trimming with exact ASCII `MM-dd` for save validation, ASCII-only trim
for upcoming scheduling. Preserve raw stored/draft/read birthday strings,
February 29 scheduling in non-leap years, sorting, week bucketing, and
first-invalid-row behavior. Add value semantics and boundary coverage, then
build and run only the domain-contract, upcoming-schedule, Native English
save, and GS Team save CTests. No database, UI, or profile-field migration is
part of the slice. Batch389 is closed; Batch390 starts with F1023. Gates 1/2
remain Partial and Phase 2 exit remains Open.

## F1023 closeout and F1024 acceptance - 2026-10-17

F1023 completed at source commit
`5cb82bf04591608a6f9f8db5cff88dbbbcaf1baf`. The new immutable Qt-free
`Domain::BirthdayMonthDay` represents valid recurring month/day values,
including February 29 against leap year 2000. The save-validation parser keeps
Qt-compatible Unicode trimming and exact ASCII `MM-dd`; upcoming scheduling
keeps ASCII-only trimming and now uses the typed value instead of an integer
pair. Raw stored, read, and draft birthday strings remain unchanged. The
independent Tester built and linked `ClassMngr` and the GS Team save target;
the Domain Contract, Upcoming Birthday, Native English save, and GS Team save
CTest registrations passed 4/4. Three targets were up to date; no full suite
ran.

Two independent post-commit audits found all 13 official Deferred entries
unchanged and needing no rationale updates. F1023 does not affect F285's blank
draft contract, F614/F618/F626 memory evidence, or any other listed blocker.
Keep all 13 entries and existing rationales.

Accept F1024 as the next Batch391 slice. Change only
`UpcomingBirthdayOccurrence::date` to `Domain::GregorianDate`; keep the
unvalidated `UpcomingBirthdayDate` reference input so invalid reference dates
still return an empty schedule. The Application retains ASCII-trimmed birthday
parsing, occurrence ordering, week buckets, 1..9999 cap, and February 29 to
February 28 in non-leap years, including year 9999. Check chrono conversion
explicitly; assert the invariant in Debug and fail closed in Release if the
domain constructor unexpectedly rejects a generated date. The feature adapter
uses the domain accessors to produce the same `QDate` and display text. Preserve
rollover, sorting, leap-day, invalid-reference, and maximum-date tests; add
invalid reference years 0/10000 and February 29 at year 9999. Verify only
`NextApplicationUpcomingBirthdayScheduleUseCaseOrdering`,
`UpcomingBirthdaysLocaleAwareOrderingTests`, and the existing focused
`UpcomingBirthdaysLeapDayFallbackBehavior` CTest. Gates 1/2 remain Partial;
Phase 2 exit remains Open.

## Shared Class Analytics ranking policy - 2026-10-17

- When two consumers sort the same rounded scores, compare the canonical
  integer score key and keep each consumer's locale-aware name comparison at
  its boundary. The parity argument depends on the verified input range and
  rounding grid; do not generalize fuzzy/exact comparison equivalence to
  arbitrary floating-point inputs.
- Do not add a tertiary key or stable-order promise when the existing
  `std::sort` paths define order only by score and name.
- Review temporary storage against roster cardinality before accepting a
  projection change. The final policy sorts each source range in place and
  avoids score-key, index, and duplicate-rank arrays; this does not resolve
  the separate deferred roster-materialization question.

## F1026 closeout and F1027 acceptance - 2026-10-17

F1026 is committed as `41c38975`. Its focused Debug build and exact policy,
Next dashboard-query, and Speaking Analytics CTests passed 3/3 after adding
coverage for the exact `<1e-9` boundary. Record the initial missing Debug test
configuration and corrected rerun accurately; no full suite ran.

Two independent audits reviewed all 13 entries in the Phase 2 plan's official
Deferred list after F1026. None became actionable, resolved, or superseded.
Class Analytics roster-cap/sparse-representation remains deferred because
F1026 changes criterion selection, not roster materialization, and supplies no
measurement or product cap policy. Batch395 and Batch396 discovery shortfalls
also produced no slice. Batch397 compared workspace lifecycle, setup, update,
and document handoff against earlier reviews; its independent workspace lane
found a distinct normal-create failure-atomicity gap. Batch371 had explicitly
excluded the normal create-workspace failure contract.

Accept F1027 to preserve an existing selected `.tps` when normal New Teacher
Profile creation fails after SQLite open or schema initialization. Keep
successful replacement, current-file selection, and no-database failure state
as today. Exercise a reachable open failure with a blocking `<target>-journal`
directory; assert original bytes return at the selected path, the controller
has no open workspace, and failure is reported. If rollback cannot restore the
target, retain and disclose the recovery copy. Keep Initial Setup behavior
unchanged. Gates 1/2 remain Partial and the Phase 2 exit gate remains Open.

## F1027 closeout and F1028 acceptance - 2026-10-17

F1027 completed at source commit `95fd9e97`. The scoped FileController
workspace-lifecycle CTest passed 1/1 in the standard Debug tree; no full suite
ran. Two independent post-commit reviews found all 13 official Deferred
entries unchanged.

Batch398's score-import read-failure message is covered by F217's explicit
preserved behavior and test. Batch399 found no eligible candidate. In
Batch400, reject `AcademicCalendarSchedule::termAt` exact-boundary coverage as
test-only and cross-year discontinuous persisted JSON as unsupported malformed
settings. Accept F1028 for the Campus Dashboard's reserved `Default` identity:
the repository excludes that ID/name from list results and rejects lookup by
ID `default`, but Create can persist it when the destination is free and Update
can rename a normal ID to that display name. Reject these saves before mutation
with typed invalid-input feedback, preserve the current draft on failure, and
retain F951's normalized-path conflict and ordinary rename contracts. Keep the
Phase 2 Deferred list and gates unchanged.

## F1028 closeout and Batch401 shortfall - 2026-10-17

F1028 completed at source commit `40cfa3f7`. The Campus Dashboard now rejects
the repository's reserved `default` identity at the Qt-free Application
boundary before Create or Update mutates storage. The independent Tester
reviewed the committed change and reported all three focused Debug CTests
passing; no full suite ran. The successful target build was incremental, with
the relevant C++ objects already current, after an elevated retry for Visual
Studio FileTracker access.

Two independent post-commit reviews found all 13 official Deferred entries
unchanged. Batch401 found no eligible slice in the direct legacy-facade/UI
boundary or Application import-use-case scans. Continue discovery in Batch402;
Gates 1/2 remain Partial, F1007 awaits policy reconciliation, and Phase 2
remains open.

## F1029 accepted - 2026-10-17

Batch402 through Batch404 found no eligible source slice. Batch405's
independent reviews identified a mismatch in the public `FeatureService`
contract: some operations use a separate legacy `DataService` when a bound
session is unavailable, despite `isAvailable()` reporting the session state.
Existing lifecycle tests already establish fail-closed behavior for several
services under that hybrid construction, while normal `ApplicationServices`
wiring does not expose a current UI failure.

Accept F1029 to make any non-null bound session authoritative across all
descendant operations. Missing repositories must fail without using a separate
`DataService`; DataService-only construction and behavior remain unchanged.
Cover a failing TeacherService read and mutation with an open legacy database,
assert no legacy mutation, and retain legacy-only operation. The acceptance is
in plan commit `0a21e8a9`; implementation and focused lifecycle verification
are underway. All 13 official Deferred entries remain unchanged; Gates 1/2 are
Partial, F1007 awaits policy reconciliation, and Phase 2 remains open.

## F1029 closeout - 2026-10-17

F1029 completed at source commit `c49c0739`. The shared FeatureService fallback
accessor now returns no legacy service when a session is bound. Its lifecycle
regression covers a closed session beside a separate open legacy database,
failed TeacherService read and update, unchanged legacy data, and continued
legacy-only operation. The implementer and independent Tester built the
standard Debug targets; `ClassMngrDataServiceLifecycleTests` passed 1/1. The
independent build found the objects already current after an elevated retry
for Visual Studio FileTracker access. No full suite ran.

Two independent post-commit audits found all 13 official Deferred entries
unchanged; none is actionable, resolved, or superseded. Batch406 Heavy-route
discovery is underway. Gates 1/2 remain Partial, F1007 awaits policy
reconciliation, and Phase 2 remains open.

## F1030 accepted - 2026-10-17

Batch406 found a mismatch between public Application boundaries: the document
catalog rejects Unicode whitespace-only content references, while
`DocumentContentSession::request` checks UTF-8 bytes with `std::isspace` and
accepts NBSP-only or ideographic-space-only text. The request then occupies
the session in `Requested`. Normal catalog rows do not expose this input, but
the public session API and direct viewer descriptor can reach the boundary.
An independent review confirmed a whitespace-only request can block a later
request until release.

Accept F1030 to use the existing Qt-compatible UTF-8 blankness helper in the
session reference validator. Extend the existing invalid-reference lifecycle
test for U+00A0 and U+3000, verifying nonrecoverable InvalidInput and no
snapshot mutation. Preserve ASCII and empty rejection, the 4096-byte limit,
exact-limit acceptance, byte-preserving nonblank references, and malformed
UTF-8-as-nonblank behavior. The 13 official Deferred entries remain unchanged
under the post-F1029 audit; Gates 1/2 remain Partial, F1007 awaits policy
reconciliation, and Phase 2 remains open.

## F1030 closeout - 2026-10-17

F1030 completed at source commit `e2c5e65e`. `DocumentContentSession` now
uses the shared Qt-compatible UTF-8 blankness helper, aligning the public
request boundary with document catalog projection. The focused CTests
`ClassMngrNextApplicationDocumentContentTests` and
`ClassMngrNextApplicationDocumentCatalogTests` passed 2/2. The independent
Tester confirmed the Debug targets; test objects were already current in its
build. No full suite ran. The implementer recompiled the content and catalog
test translation units. Build required an elevated retry after Visual Studio
FileTracker access denial and emitted the existing MSB8064 missing
`teacher_import_plan_mapper.h` dependency warning.

Two independent post-commit audits found all 13 official Deferred entries
unchanged; none became actionable, resolved, or superseded. The independent
Tester noted that existing empty/ASCII invalid-reference assertions do not
explicitly check recoverability, though all invalid cases use the shared
nonrecoverable `invalidInput` helper; the new Unicode cases assert it. Batch407
Heavy-route discovery is underway. Gates 1/2 remain Partial, F1007 awaits
policy reconciliation, and Phase 2 remains open.

## Batch407 discovery shortfall - 2026-10-17

Two independent scans found no eligible production change. Stateful
Application transitions in WorkspaceCoordinator,
SubPrepClassInformationState, and ReportJobCoordinator already preserve prior
state on failure and filter stale events with focused tests. My Classes,
teacher display-name, class-teacher assignment, roster, and directory
projections preserve row counts and order with existing coverage. No files or
tests changed. The post-F1030 audits still find all 13 official Deferred
entries unchanged. Batch408 discovery is underway; Gates 1/2 remain Partial,
F1007 awaits policy reconciliation, and Phase 2 remains open.

## F1031 closeout - 2026-10-17

F1031 completed at source commit `d5bcff97`. Testing Classes details update
now returns recoverable `NotFound` for an unavailable session. Its focused
test also asserts that a deleted parent remains nonrecoverable and preserves
the typed detailed-repository diagnostic; this message differs from the
separate legacy update message, so the change leaves both boundaries intact.
The independent Debug build and
`ClassMngrNextPlatformApplicationServicesTestingClassDetailsUpdatePortTests`
passed; CTest passed 1/1 after an elevated retry for Visual Studio FileTracker
access denial. No full suite ran.

Two independent post-commit reviews checked the exact 13 official Deferred
entries. All remain unchanged and unresolved; no entry became actionable,
resolved, or superseded. The memory and WPR items still lack their required
matched evidence, the macOS Phase 0 runner is not exposed in this Windows
session, and the product-policy, callsite, and injection-seam triggers remain
unmet.

## F1032 accepted - 2026-10-17

Batch409 found that the Class Details Save, Class Notes Save, and Co-Teacher
Assignment adapters classify an unavailable session as nonrecoverable
`NotFound`, unlike adjacent class create/delete results and F1031. The public
result metadata is observable, though current feature pages do not branch on
the recoverability flag. Accept F1032 to mark only these unavailable-session
results recoverable. Preserve missing-entity `NotFound` results and their
diagnostics, and keep the Details Validation Context query's recoverable
missing-context fallback unchanged. Gates 1/2 remain Partial, F1007 awaits
policy reconciliation, and Phase 2 remains open.

## F1032 closeout - 2026-10-17

F1032 completed at source commit `74229928`. Class Details Save, Class Notes
Save, and Co-Teacher Assignment now mark unavailable-session `NotFound`
recoverable. Their missing-entity results remain nonrecoverable with their
existing diagnostics; the Details Validation Context query fallback did not
change. The Class Details Save regression asserts its typed parent-missing
diagnostic directly.

The independent Tester reviewed the six-file diff and built `ClassMngr` plus
the Class Details Save, Class Notes Save, and Co-Teacher Assignment port test
targets in the reused Debug tree. The matching three CTests passed 3/3. The
Executor rebuilt changed test sources; the Tester reused those outputs after
an elevated Visual Studio FileTracker retry. No full suite ran.

Two independent post-commit audits checked the exact 13 official Deferred
entries. All remain unchanged and unresolved; none became actionable,
resolved, or superseded. Batch410 discovery is underway. Gates 1/2 remain
Partial, F1007 awaits policy reconciliation, and Phase 2 remains open.

## F1033 accepted - 2026-10-17

Batch410 found that Initial Setup cancellation can retain both the original
profile and incomplete setup profile after restoration and move-back both
fail, but the controller warning names only the original backup. The incomplete
profile's UUID-named recovery path is needed to locate that retained artifact.
The result currently assigns the recovery path before attempting the move, so
it can also report a destination where no file remains. Two independent reviews
confirmed the issue and recommended keeping the cleanup-failure `Canceled`
case separate.

Accept F1033 to make the incomplete-recovery field describe an artifact that
is actually retained there, and show both labeled recovery paths after the
double-move failure. Clear the field if the initial move fails or the
incomplete profile is moved back. Preserve existing cancellation/file-move
behavior and the separate successful-restore cleanup-failure outcome. Gates
1/2 remain Partial, F1007 awaits policy reconciliation, and Phase 2 remains
open.

## F1033 closeout - 2026-10-17

F1033 completed at source commit `725a654f`. Initial Setup cancellation now
reports the incomplete recovery path only while that profile remains there.
When both the original and incomplete profiles are retained, the controller
warning labels and shows both paths; the original-only warning keeps its
existing wording. The separate successful-restore cleanup-failure result stays
unchanged.

The focused lifecycle and controller tests directly assert the reported paths
and retained files. The independent Tester built `ClassMngr` and both focused
test targets, then passed both matching CTests. Visual Studio FileTracker
`E_ACCESSDENIED` blocked ordinary and non-tracking build attempts; an elevated
retry succeeded. No full suite ran.

Two independent post-commit audits checked the exact 13 official Deferred
entries. All remain unchanged and unresolved, with none newly actionable or
superseded. The WPR candidates still lack an enabled Administrator token for
capture, the macOS runner is not exposed in this Windows session, and the
remaining policy/evidence/callsite/injection triggers remain unmet.

## F1034 accepted - 2026-10-17

Batch411 found that the Speaking Evaluation save adapter marks an unavailable
database session as `NotFound, recoverable=false`, while its read adapters mark
the same condition recoverable. This is an observable result-metadata mismatch
and does not establish a current UI defect. Accept F1034 to mark only a null or
closed session as `NotFound, recoverable=true`. Preserve invalid input,
repository technical failures, and the typed missing-parent diagnostic and
recoverability. Test both null-service and closed-session results directly.
This candidate is separate from the deferred Dense Speaking Evaluation
row-limit policy. Gates 1/2 remain Partial, F1007 awaits policy reconciliation,
and Phase 2 remains open.

## F1034 closeout - 2026-10-17

F1034 completed at source commit `86200e26`. Speaking Evaluation save now
reports unavailable database sessions as recoverable `NotFound` while
preserving the existing message and all other save failure mappings. Tests
cover null services and a captured closed session through the save use case,
the exact typed missing-parent diagnostic, and noncanonical class ID rejection
as nonrecoverable `InvalidInput`.

The independent Tester built `ClassMngr` and the Speaking Evaluation save
adapter test target. Its focused CTest passed 1/1 after an elevated Visual
Studio FileTracker retry. No full suite ran. Two independent post-commit audits
checked the exact 13 official Deferred entries; all remain unchanged and
unresolved.

## F1035 accepted - 2026-10-17

Batch412 found that malformed or wrong-root directions/housing JSON in a
Campus Dashboard snapshot is converted to an empty object or array before the
repository update, allowing existing data to be replaced silently. The typed
UI producer emits valid JSON; this is a public save-contract gap, not a claim
of a current UI defect. Accept F1035 to validate both directions fields as
JSON objects and housing as a JSON array before Create or Update writes.
Return nonrecoverable `InvalidInput` with field-specific diagnostics and leave
files unchanged on rejection. Preserve valid empty `{}`/`[]`, recognized
nested direction forms, and nested/custom housing values. Do not broaden the
legacy codec's normalization of arbitrary directions fields. Preserve
reserved-identity validation precedence. Gates 1/2 remain Partial, F1007
awaits policy reconciliation, and Phase 2 remains open.

## F1035 closeout - 2026-10-17

F1035 completed at source commit `a501998f`. The Campus Dashboard adapter
validates directions JSON as objects and housing JSON as an array before
Create or Update writes, after reserved-identity validation. Invalid fields
return nonrecoverable `InvalidInput` with field-specific diagnostics; rejected
Create leaves no file and rejected Update preserves the exact original bytes.
Valid empty roots are exercised through both intents and compared against raw
repository round-trip baselines so current `CampusJsonCodec` normalization
remains intact. Existing nested/custom round-trip coverage remains.

The independent Tester built `ClassMngr` and
`ClassMngrNextPlatformCampusDashboardCampusRepositoryAdapterTests`; the
matching CTest passed 1/1 after an elevated Visual Studio FileTracker retry.
No full suite ran. Two independent post-commit audits checked the exact 13
official Deferred entries; all remain unchanged and unresolved.

## F1036 accepted - 2026-10-17

Batch413 found that Calendar single-event Save reports unavailable database
sessions as `NotFound, recoverable=false`, unlike the save availability policy
established by F1034. Two independent reviews confirmed the adapter and live
use-case path. Accept F1036 to return `NotFound, recoverable=true` only for
unavailable/closed-session save failures, preserving the existing message and
all other mappings. Keep invalid input, a missing event, and technical errors
nonrecoverable. Verify through the use case for unavailable-session cases and
retain focused failure regressions. The dialog currently closes before saving
and discards its draft after failure; this metadata slice does not change that
UI behavior. Other Calendar writes and draft retention are separate scope.
Gates 1/2 remain Partial, F1007 awaits policy reconciliation, and Phase 2
remains open.

## F1036 closeout - 2026-10-17

F1036 completed at source commit `f3124488`. Calendar single-event Save now
returns `NotFound, recoverable=true` for an unavailable session before the
save and when a failed repository write detects a closed session. The existing
unavailable message is unchanged; invalid input, missing-event, and technical
failures remain nonrecoverable.

The unavailable-session cases are exercised through
`CalendarEventSaveUseCase::execute()` with exact code, message, and
recoverability assertions. The independent Tester built `ClassMngr` and
`ClassMngrNextPlatformApplicationServicesCalendarEventPortTests`; the matching
CTest passed 1/1 after an elevated Visual Studio FileTracker retry. No full
suite ran. The test does not deterministically close a session during a failed
repository write; the source branch uses the same dedicated helper. The UI
still closes the dialog after failed save and discards its draft.

Two independent post-commit audits checked the exact 13 official Deferred
entries; all remain unchanged and unresolved, with none newly actionable or
superseded. Gates 1/2 remain Partial, F1007 awaits policy reconciliation, and
Phase 2 remains open.

## F1037 accepted - 2026-10-17

Batch414 scans found no supported candidate in the class/roster, workspace,
setup, class-notes, directory, and preference boundaries they reviewed.
Batch415 surfaced the remaining Calendar mutation ports, whose unavailable-
session `NotFound` results remain nonrecoverable. The F1031/F1032 history
establishes the matching recoverable metadata convention for unavailable
mutation sessions. Two independent reviews confirmed Calendar import queries
existing signatures before it reaches the save port; that query also returns
nonrecoverable `NotFound` when the session closes. A save-only change would
leave that user operation with a nonrecoverable query failure.

Accept F1037 to mark only absent/closed-session failures recoverable across
the remaining series create/edit/delete, single-event delete, delete-all, and
import-save adapters, plus the import signature-query adapter. Preserve
operation-specific messages and leave validation, missing-entity,
open-session repository, and technical failures unchanged and nonrecoverable.
The import UI preflight and all UI draft behavior remain outside this metadata
change. Extend focused platform tests for the unavailable-session cases while
retaining other failure classifications. Add an import use-case assertion
that the recoverable signature-query result propagates without reaching save.
Gates 1/2 remain Partial, F1007 awaits policy reconciliation, and Phase 2
remains open.

## F1037 closeout - 2026-10-17

F1037 completed at source commit `eb4da0c9`. The remaining Calendar series,
delete, and import adapters now return `NotFound, recoverable=true` only for
unavailable or closed sessions, preserving operation-specific messages. The
import use-case test confirms a recoverable signature-query failure reaches
the caller without invoking save. Generic failure helpers and all other
failure mappings remain unchanged.

The independent Tester built `ClassMngr`,
`ClassMngrNextPlatformApplicationServicesCalendarEventPortTests`, and
`ClassMngrNextApplicationCalendarEventImportUseCaseTests`; the matching CTests
passed 2/2 after an elevated Visual Studio FileTracker retry. No full suite
ran. The executor's elevated build emitted a nonfatal `MSB8064` for missing
dependency path `src/next/application/teacher_import_plan_mapper.h`, but the
independent build and tests succeeded. The tests do not trigger a session
closing during a repository call; source review confirms those branches use
the same helper.

Two independent post-commit audits checked the exact 13 official Deferred
entries; all remain unchanged and unresolved. Gates 1/2 remain Partial, F1007
awaits policy reconciliation, and Phase 2 remains open.

## Batch417-Batch419 discovery - 2026-10-17

The My Classes assigned-teacher fallback is intentional parity behavior, not
a new defect: F913 and the existing regression test explicitly preserve the
silent Unassigned presentation for profile failures. Speaking Evaluation's
blank-grid fallback is likewise explicitly tested and remains policy-bound.
Check prior accepted criteria and fallback tests before promoting a UI
failure-state difference to a slice.

Batch418 found no supported candidate. In Batch419, cross-checking the Roster
Save adapter's `recoverable` field against sibling mutation decisions supports
changing only its unavailable-session `NotFound` metadata. Keep the generic
failure helper unchanged because missing-parent and repository failures share
it but have different retry meaning. The UI currently retains the edit after
failure, so this is a typed result-contract correction, not a claimed UI fix.

## F1038 closeout - 2026-10-17

F1038 completed at source commit `586a03f3`. The Roster Save adapter returns
`NotFound,recoverable=true` only for an unavailable session and preserves the
existing diagnostic. Generic failure behavior and the separate row-transfer
save contract remain unchanged; the focused tests assert recoverable
unavailability and nonrecoverable missing parent.

The executor and independent Tester each built `ClassMngr` and
`ClassMngrNextPlatformApplicationServicesRosterSavePortTests`; the matching
CTest passed 1/1 for both. The independent Debug build required escalation
after the normal MSBuild FileTracker attempt returned `E_ACCESSDENIED`. No
full suite ran.

Two independent post-implementation audits checked all 13 official Deferred
entries and found none changed, actionable, resolved, or superseded. Batch419
is closed. Batch420 discovery is the continuation point; Gates 1/2 remain
Partial, F1007 awaits policy reconciliation, and Phase 2 remains open.

## Batch421 and F1039 closeout - 2026-10-17

Batch421 rejected Workspace Save's ignored `QSqlDatabase::commit()` result.
The review found no production transaction spanning Save, and treating every
false return as failure would conflate an ordinary no-active-transaction save
with an unsuccessful pending commit. This was the same unresolved ownership
contract identified in Batch371. The candidate does not match an official
Deferred entry.

Accept and complete F1039 under F680's unqualified language QAction failure
invariant. `LanguageService` now loads a replacement translator separately and
only replaces the active translator after installation succeeds. The QAction
path stages locale loading before persistence, persists before installation,
and commits action/typed state after application. If installation fails, the
exact prior raw setting is restored; if that restoration also fails, one
diagnostic reports both failures while the old visible language/action state
remains active. Programmatic `OptionState::set()` retains its previous order,
commit, and callback behavior.

Source commit: `2a66e3f2`. The implementation extends the existing
LanguageService, LanguagePreferencePort, and MainWindow document-catalog parity
targets. Deterministic coverage includes load and install failure; absent,
invalid, and valid raw-setting restoration; rollback failure; one diagnostic;
active translator, font, and translated UI preservation; successful retry;
and unchanged programmatic state behavior. The executor built `ClassMngr` plus
the three targets and passed their exact CTests 3/3. Independent verification
rebuilt the same targets using Debug Ninja/MSVC and passed 3/3. No full suite
ran.

The independent post-F1039 audit confirmed all 13 official Deferred entries
remain unresolved and unchanged. F579/F598 future memory captures should use a
build including F1039, but remain blocked on elevated capture access. Batch421
is closed; Batch422 discovery is active. Gates 1/2 remain Partial, F1007
remains pending policy reconciliation, and Phase 2 remains open.

## Batch422 discovery shortfall - 2026-10-17

Three independent read-only scans found no eligible source slice. The
Schedule Testing Assignment read/save recoverability mismatch is explicitly
covered by closed-session save tests, and slot-state read/save mappings agree.
Non-language preference actions already persist before committing state or
restore selection on failure. The PowerPoint notice is a documented macOS
legacy void write with unobservable persistence failure. Reviewed application
use cases either propagate failures or preserve explicit tested behavior;
F971 specifically excludes broader ImportJob pump error reporting. No
official Deferred item changed. Batch422 is closed as a discovery shortfall;
Batch423 discovery is the continuation point. Gates 1/2 remain Partial, F1007
remains pending policy reconciliation, and Phase 2 remains open.

## Batch423 discovery shortfall - 2026-10-17

Two independent read-only lanes found no eligible slice. The read/query scan
confirmed malformed Teacher Import dates map to absence under an explicit
adapter test; Class Details partial snapshots, My Classes batch completeness,
and Campus Dashboard malformed-record handling also match tests. The Qt-free
boundary scan found no Qt/UI/legacy UI dependencies in `src/next/domain` or
`src/next/application`; CMake layer assertions and app-less contract tests
already enforce that architecture gate. No official Deferred entry changed.
Batch423 is closed as a discovery shortfall; Batch424 is the continuation
point. Gates 1/2 remain Partial, F1007 remains pending policy reconciliation,
and Phase 2 remains open.

## F1040 and Batch424 closeout - 2026-10-17

Batch424 accepted one supported defect: a technical Staff Directory read
failure cleared the current model before the query succeeded, losing visible
rows and edits while leaving the page dirty. F1040 stages Native English and
GS Team rows and applies them only after success. Technical failures retain
the last displayed rows and pending edits/deletions, while NotFound continues
to clear database state silently.

F1040 completed at source commit `6035349b`; acceptance was committed at
`284a490c`. The executor and independent Tester built `ClassMngr` and the two
existing directory read test targets; exact focused CTests passed 2/2. No full
suite ran. Batch424's platform-adapter lane found only default materialization
and explicitly best-effort tested migration writes; its application-contract
lane found no additional supported slice.

Two independent audits rechecked all 13 official Deferred entries after
F1040. None became actionable, resolved, or superseded. The Windows process is
not Administrator, so F579/F598 capture prerequisites remain blocked; the
macOS universal Phase 0 runner required by F629 is still not exposed. Other
evidence, seam, and policy triggers remain unchanged. Batch424 is closed and
Batch425 discovery is active. Gates 1/2 remain Partial, F1007 remains pending
policy reconciliation, and Phase 2 remains open.

## F1041 closeout, Deferred audit, and F1042 acceptance - 2026-10-17

F1041 closes the Sidebar selection mismatch when catalog document resource
resolution fails before viewer loading. The stable-key selection is restored
to the document still displayed. Its same-manager regression keeps a valid PDF
lease active while attempting a missing resource, verifies the selected key and
loaded document remain aligned, then releases the original viewer and confirms
the pack unmounts. The initial fixture failed earlier at pack acquisition; it
was replaced with a fixture that reaches the intended missing-content branch.
The existing F393 missing-content contract remains unchanged. Focused Debug
build and CTest passed 1/1; independent verification repeated the check. No
full suite ran. Source commit: `953d9a913368a7718d1fd43242f8c81f11365c58`.

Two independent post-F1041 audits reviewed all 13 official Phase 2 Deferred
entries and found none newly actionable, resolved, or superseded. F1042 is
accepted for Batch425: report a failed requested folder open after successful
Sub Prep package generation, while preserving the generated package, path
fields, and existing print failure/cancel behavior. The implementation will
use a request-scoped opener seam with the desktop opener as its default and
focused deterministic service and page regressions. Batch425 remains active;
Gates 1/2 remain Partial, F1007 remains pending policy reconciliation, and
Phase 2 remains open.

## F1042 closeout and Batch426 start - 2026-10-17

F1042 completed at source commit
`b44d1fcee02d25b47b14dafde30fd74a9e4452ce`. A failed requested folder open
after successful Sub Prep package creation now returns a user-visible failure
result with the existing localized text while preserving `folderCreated`,
`outputDirectory`, `documentPaths`, and generated PDFs. The opener is an
optional request-scoped callback defaulting to `QDesktopServices::openUrl`.
Tests cover false and true opener results, disabled auto-open, page warning
message/path, and printer-failure precedence with preserved paths and files.
Executor and independent verification built `ClassMngr` and both focused
targets and passed both matching Debug CTests (2/2); `git diff --check` passed.
The build first hit sandbox FileTracker access denial, then passed through the
approved elevated route. No full suite ran.

Two independent audits reviewed all 13 official Phase 2 Deferred entries
after F1042. None became actionable, resolved, or superseded, so the Deferred
list remains unchanged. Batch425 is closed and Batch426 discovery is active.
Gates 1/2 remain Partial, F1007 remains pending policy reconciliation, and
Phase 2 remains open.

## Batch426 discovery shortfall - 2026-10-17

Three independent read-only lanes examined Next application contracts,
platform adapters, and domain invariants. They found no new production
mismatch. Reviewed Calendar Import projections and result validation,
Document Catalog session propagation, update adapter results, date/timing
validation, and name trimming align with their contracts and tests. The roster
score-import per-item failure lead is already deferred under F298. The
post-F1042 audit still found all 13 official Deferred entries unresolved and
unchanged. Batch426 is closed as a discovery shortfall; Batch427 is the
continuation point. Gates 1/2 remain Partial, F1007 remains pending policy
reconciliation, and Phase 2 remains open.

## F1043 accepted before implementation - 2026-10-17

Batch427 accepted F1043 as a typed result-contract correction. The Row
Transfer save adapter returns `NotFound` and the same unavailable-service
message as Roster Save, but currently marks the result nonrecoverable. F1038
established `recoverable=true` for this unavailable-session condition and
explicitly excluded the separate Row Transfer contract. The use case passes
the result through; the current UI does not read the flag and preserves the
source row and dirty state on all failures, so no user-visible repair is
claimed. Change only the unavailable-service result to recoverable; preserve
invalid-ID and technical mappings, message/code, and atomic persistence. Add a
focused adapter regression. Batch427's other two lanes found no candidate.

## F1043 complete and Deferred audit - 2026-10-17

F1043 source/test commit `b5fd1823879734d5bda12e87c75d0c233fc50274` aligns
Row Transfer's unavailable-service result metadata with the Roster Save
contract: same `NotFound` and message, now recoverable. The focused adapter
test exercises a closed database while `dataService()` remains available but
closed. Independent verification passed the matching Debug CTest (1/1) and
`git diff --check`; no full suite ran. Two independent audits of all 13
official Deferred entries found none actionable, resolved, or superseded.
F629 now records that public hosted ARM64 macOS labels exist but publish only
14 GB SSD, below the Phase 0 script's 18 GiB free-space preflight; this does
not establish a suitable runner or complete matrix. Batch427 is closed and
Batch428 is the continuation point.

## F1044 accepted before implementation - 2026-10-17

Batch428 accepted a visible catalog-navigation mismatch: after document
resources preflight successfully, canceling the unsaved-changes prompt leaves
Sidebar selection on the requested document while the dirty source page stays
displayed. The adjacent resource-resolution failure already restores prior
selection. F1041 covers that failure path, while the existing F393 cancellation
test covers dirty-state preservation, no viewer creation, and preflight lease
release but omits selection. F1044 is limited to restoring the prior Sidebar
selection on the cancel return and asserting the pre-click selected keys in
that test. Preserve prompt, page, viewer, warning, and lease outcomes.

## F1044 complete and Deferred audit - 2026-10-17

F1044 source/test commit `8dc894ca9b60bca158ac41211c3ec10be5f49080` restores
prior Sidebar selection when catalog navigation is canceled after resource
preflight and the unsaved-change prompt. Independent verification passed the
Ninja Debug build for `ClassMngr` and
`ClassMngrDocumentCatalogNavigationParityTests`, the matching CTest (1/1), and
`git diff --check`; no full suite ran. The first regression run exposed a
snapshot taken before the Sidebar was shown and its event filter captured the
prior selection. Moving the snapshot to immediately before the click fixed the
test setup while retaining route-selected and post-cancel restoration checks.

Two independent post-F1044 audits found all 13 official Deferred entries
unresolved and not newly actionable. GitHub standard and larger ARM64 macOS
runner specifications publish 14 GB SSD, below Phase 0's 18 GiB free-space
preflight; F629 remains deferred without a fitting runner or 24-route matrix.
Batch428 is closed and Batch429 is the continuation point.

## F1045 accepted before implementation - 2026-10-17

Batch429 accepted a generated-path collision in Speaking Evaluation batch
export. `targetFilePaths()` compares case-sensitive strings while student
filenames preserve case, so case-only names can pass preflight and later alias
on common case-insensitive destinations or when a ZIP is extracted there. The
service then fails later during staged output commit; no overwrite is claimed.
F1045 applies a platform-independent case-folded path key while preserving
output casing, rejecting the collision before staging. Test archive-only and
archive-plus-individual-PDF modes for failure with no published output. The
separate bounded-job queue concern is not actionable without a live production
caller or terminal-delivery contract; it was not accepted.


## Phase 2 universal macOS build repair - 2026-10-18

A fresh universal build exposed five project warning types that incremental
and prior Windows evidence could not reveal: deprecated UTF-8 filesystem path
construction, deprecated Qt UTC conversion, and non-exhaustive Schedule
Import error-message switches. Keep platform path encodings explicit, preserve
UTC with QTimeZone::utc(), map known enum cases instead of suppressing switch
warnings, and test a user-facing issue message when making it specific.
Distinguish CMake's compiler probes from project compiler diagnostics; the
earlier probe warning did not reproduce in the fresh configure. The cleanup
commit and exact macOS build/test evidence are in the Phase 2 progress log.

## F629 macOS universal matrix attempt - 2026-10-19

Commit `3ab4fa3a` updates the Sub Prep memory-snapshot assertion to expect the
native platform while keeping the Windows-only `commitBytes` check. The clean
current-source macOS universal run attempted all 24 routes: 23 completed and
`output-sub-prep` failed the existing strict page-by-page semantic comparison.
The signed package audit passed for 116 Mach-O files with arm64 and x86_64
slices and a 14.4 deployment target; runner self-check and signature checks
passed. The runner's 18 GiB requirement is a free-space preflight reserve for
isolated universal builds and evidence, not a measured per-slice consumption;
the run began with about 56 GiB available.

The generated Sub Prep PDF puts Teachers 18-20 on page 9 and Teacher 21 on page
10; the Windows-validated reference puts Teacher 18 on page 9 and Teachers
19-21 on page 10. Temporary tracing shows the Mac renderer adds breaks before
Teachers 18 and 21, but does not establish the Windows renderer's decisions.
No teacher-specific break or weakened parity assertion was added. The output
route's failure leaves F629 and the combined Phase 0 exit gate open. Evidence
roots are `/private/tmp/classmngr-f629-macos-universal-20261019-run3` and
`/private/tmp/classmngr-f629-subprep-pagination-trace-20261019`. F1087 is next;
push remains deferred until Batch473 closes.

## F1087 preference-read failure - 2026-10-19

Commit `7ec8ba7a` changes the Middle School Analytics visibility preference
read to `Result<bool>`. Technical repository errors propagate without a false
fallback write, while missing, invalid, and unavailable settings keep their
existing defaults and QVariant coercion. ClassesPage and Preferences preserve
the known in-memory visibility after a technical read failure. Focused port and
MainWindow failure CTests passed 2/2, including the existing save-failure
rollback/retry test; `git diff --check` passed. The table-drop read-failure
test cannot observe write attempts while the table is absent; the adapter's
technical-error branch returns before writing. F629 remains open, F1088 is
next, and Batch473 push remains deferred until the batch closes.

## F1088 evaluation policy read failure - 2026-10-19

Commit `53c43e75` makes Evaluation default policy reads return a typed result.
Technical reads do not materialize `All`; missing, invalid, unavailable, and
unsupported-value behavior remains intact. Preferences shows a diagnostic and
disables policy edits when the stored value is unknown, then restores the last
known choice after a failed save/reload. Class Analytics skips automatic term
selection when policy loading fails. Focused port, selection integration, and
MainWindow failure CTests passed 3/3, including save-failure rollback/retry;
`git diff --check` passed. SQLite's missing-table fault gives a generic
diagnostic and cannot count attempted writes while absent, but the adapter
returns before its fallback write. F629 remains open; F1089 is next, and push
remains deferred until Batch473 closes.

## F1089 personal signature preference read failure - 2026-10-19

Commit `15c5d035` makes the signature preference bundle return a typed
Technical error if mode, typed text, or font cannot be read. Missing or invalid
settings still use existing defaults. My Details preserves its visible
signature controls, tracks the bundle as unknown, and blocks aggregate saves
until it reloads successfully. Initial Setup warns and returns before its
aggregate save when the bundle read fails.

Independent verification built `ClassMngr`, the signature-preference port,
My Workspace, and Initial Setup test targets. Focused port and My Details
failure/retry CTests passed 2/2, including per-preference read failures;
`git diff --check` passed. The new Initial Setup regression compiled but did
not reach assertions because the macOS Debug test executable aborts in Qt's
QWizard page/pixmap path with `NSBundle initWithURL: nil URL argument`. An
existing Initial Setup wizard test aborts through the same helper/path. The
Release app-bundle attempt also aborted before QtTest because macOS pasteboard
and XPC services were unavailable. Record Initial Setup runtime behavior as
unverified; no product failure was reproduced. No full suite ran.

F629 had already run with approximately 56 GiB available. Its remaining issue
is the existing strict PDF semantic parity mismatch on `output-sub-prep` pages
9-10, so additional free disk space does not resolve the open gate. F629 and
the combined Phase 0 exit gate remain open. F1090 is the next recorded
Batch473 candidate; the explicit list remains F1086-F1090 plus reactivated
F629. Batch473 push remains deferred until the batch closes. Gates 1/2 remain
Partial, F1007 remains pending policy reconciliation, and Phase 2 remains
Open.

## F1090 Sub Prep Zoom preference read failure - 2026-10-19

Commit `f78791a9` makes the Sub Prep Zoom preferences port propagate Technical
errors for primary and required legacy reads. It prevents legacy fallback after
a technical primary read and stages legacy migrations until all three values
have been read. Existing primary precedence, missing defaults, legacy fallback
and migration, UTF-8/whitespace, and best-effort migration-save behavior remain
intact. My Details guards aggregate saves until the Zoom bundle reloads;
Initial Setup warns and returns before aggregate save; Sub Prep preserves its
read-only Zoom fields and displays the read diagnostic.

Independent verification built all four affected test targets. The preference
port CTest passed 10/10 and My Details CTest passed. Direct Sub Prep Zoom,
F1079 read-failure/reload, save-failure rollback/retry, and unavailable-save
cases passed. The new Initial Setup Zoom case passed through the actual
`initializePage()`/`validatePage()` path without showing the wizard. The full
Sub Prep class hung at the existing `unavailablePreferenceLoadsPreservePageValues`
case and was interrupted after 104 seconds. The full Initial Setup class
aborted in the existing Qt/macOS QWizard page/pixmap path with
`NSBundle initWithURL: nil URL argument`; an existing wizard case reproduces
the same abort. Wizard navigation/display remains unverified, and no full
suite ran. `git diff --check` passed.

F629 remains open after its 23/24 macOS routes, with the strict Sub Prep PDF
page-parity mismatch on pages 9-10. The earlier run had about 56 GiB free, so
the 18 GiB preflight reserve is not the blocker. F629 is selected for a fresh
current-source matrix and parity investigation. Batch473 remains active with
F1086-F1090 complete and F629 unaccepted. Push is deferred until the batch
closes; Gates 1/2 remain Partial, F1007 remains pending policy reconciliation,
and the Phase 2 exit gate remains Open.

## F629 macOS universal current-source revalidation - 2026-10-19

After F1090, a fresh universal Release/Debug build and package audit ran from
clean source commit `667ff54e` in
`/private/tmp/classmngr-f629-macos-universal-20261019-run4`. The build and
116-Mach-O arm64/x86_64 package audit passed, as did signature and runner
self-checks. The initial sandboxed route execution failed both Calendar Import
routes because `QTcpServer::listen(QHostAddress::LocalHost)` was denied with
`Unknown error`; the Sub Prep output route also failed strict PDF parity.

A fresh all-route run in
`/private/tmp/classmngr-f629-macos-universal-20261019-run5` reused the audited
current-source app and harness and ran with loopback access. All 24 routes were
attempted; 23 passed and only `output-sub-prep` failed. The generated and
reference PDFs have the same page count and page dimensions. Generated page 9
contains Teachers 18-20 and page 10 contains Teacher 21; the reference places
Teacher 18 alone on page 9 and Teachers 19-21 on page 10. The strict
page-by-page semantic comparator remains unchanged. This confirms a pagination
layout mismatch but does not establish Windows layout decisions; no renderer
fix or acceptance is claimed. F629 and the combined Phase 0 gate remain open.

The Mac reported approximately 48 GiB free before the build and 44 GiB after
the run. The 18 GiB figure is the runner's preflight minimum, not observed
consumption. Batch473 remains active with F1086-F1090 complete and reactivated
F629 open/unaccepted; the list of five discovered slices remains F1086-F1090.
Push remains deferred until Batch473 closes. Gates 1/2 remain Partial, F1007
is pending policy reconciliation, and the Phase 2 exit gate remains Open.

## F629 Windows parity evidence and design-metrics experiment - 2026-10-19

The clean source-bound Windows x64 run at `07aa1f00` used the same fixture as
Mac run5 at `667ff54e` and matched all 12 Sub Prep pages and all five roster
pages. Production/test sources are unchanged between commits, establishing a
platform-dependent output difference. The semantic-only historical reference
remains non-authoritative for product pagination.

Testing `QTextDocument::setUseDesignMetrics(true)` on both Sub Prep PDF
documents did not change Mac's page assignments: pages 9-10 still group
Teachers 18-20 and Teacher 21, while all roster pages match. The focused retry
reached the unchanged strict comparator and failed only Sub Prep parity. The
candidate was removed; it does not justify accepting the Mac output or
weakening the comparison. The first invocation also exposed an existing settle
checkpoint timing failure before parity, so a route failure must be separated
from an output parity result. Evidence is retained under
`/private/tmp/classmngr-f629-design-metrics-20261019-run1`.

Next compare per-card geometry, wrapping, and break decisions across the
source-bound Windows and Mac outputs before choosing a renderer fix. F629 and
Batch473 remain open; push stays deferred until Batch473 closes.


## F629 opt-in Mac pagination trace - 2026-10-19

A temporary opt-in trace was added to the Sub Prep PDF renderer. It records
Qt/writer/font metadata, per-pass teacher-card bounds and page spans, inserted
break sets, the Sub Notes decision, and final card assignments. It is enabled
only by `CLASSMNGR_SUB_PREP_PAGINATION_TRACE_PATH` and emits no teacher or class
text. The trace patch SHA-256 is
`a9a6f59e81cbe2d1d6c473b4bba74b2f3c7926cde2ef317b6f8c7cadcd4c1387`.

The Mac universal Release configure/build/install and signature check passed.
The focused route reached the strict page-parity assertion. Its trace shows
three layout passes; on pass 1, group index 20 (Teacher 21) spans pages 8-9 and
is added to the manual break set. The final break before Teacher 21 preserves
the Mac assignment of Teachers 18-20 on page 9 and Teacher 21 on page 10. The
trace is at
`/private/tmp/classmngr-f629-layout-diagnostics-20261019-run1/output/sub-prep/sub-prep-pagination-trace.json`
with SHA-256
`38ce3cf811c7624bc630d32b8b1c3aaa3e79ed5edfcd3b30bc488d8736476773`.

The supplied Windows route artifacts contain no internal pagination trace. A
one-route Windows wrapper and source patch are ready for the same fixture but
must be run on Windows x64 from source `07aa1f00`. Its strict parity assertion
may fail after writing the requested trace. No functional renderer fix is
selected until the Windows per-card bounds and break sets can be compared.
F629 remains open and Batch473 push remains deferred.

## Phase 2 Batch473 close and F1091 start - 2026-10-19

F629's macOS universal matrix is now complete in source commit `31a71e90`.
Run8 used a clean temporary source snapshot with the pagination and precise
settle-timer changes, built and signed the universal Release app, passed the
93-file package audit, and completed all 24 routes. The strict Sub Prep output
route matches all 12 pages, and the roster output matches all five. The full
Phase 0 combined gate still needs Windows x64 matrix evidence; this result
closes only F629's macOS route-matrix slice.

I started Batch474 at F1091. The existing signature-image adapter converts a
technical settings read error into empty bytes, while Initial Setup and My
Details include those bytes in aggregate personal-information saves. A
key-specific SQLite-view fault seam exists in the current UI test setup, so
the preservation and retry behavior can be exercised without making other
preference reads fail. F1092-F1094 remain provisional.

## Phase 2 F1091 complete; F1092 active - 2026-10-19

F1091 is implemented and committed at `cd2e7a68`. The signature-image port
now returns a structured error for settings read failures. Initial Setup keeps
its draft and blocks aggregate save until retry succeeds; My Details keeps the
loaded image and blocks save until the image is known; Speaking Evaluation
retains its empty-image fallback. Focused verification and known broader test
limitations are recorded in the Phase 2 progress log.

I am starting F1092 with reproduction only. Its current risk depends on whether
a real QSettings read error can be produced and whether toggling one sidebar
preference then overwrites the other unknown value. No F1092 code change is
planned until both parts are demonstrated.

## Phase 2 F1092 complete; F1093 active - 2026-10-19

F1092 is complete at source commit `ec07d16e`. A macOS QSettings probe
reproduced an unreadable settings file returning enabled defaults and a later
paired write truncating the file. The port now returns a recoverable technical
read error; ActionRegistry retries the read before saving, merges only the
requested toggle with the recovered pair, and updates the companion Sidebar
behavior. The real port and MainWindow parity CTests passed after building
`ClassMngr` and both existing targets.

F1093 is selected to define and reproduce Class Visibility behavior after a
technical preference-read error. The required next-batch discovery pass found
no additional eligible candidates and no newly met Deferred triggers.

## Phase 2 F1093 complete; F1094 selected - 2026-10-19

F1093 is complete at source/test commit `45c9aba9`. The Class Visibility port
now returns a structured result for repository reads; technical failures
surface as recoverable errors and do not materialize `active_schedule`.
ClassesPage and SpeakingEvalPage retain their currently applied class scope
after a failed read and adopt the recovered value when it becomes readable.
Navigation Preferences also restores its last saved radio selection when a
user-triggered save fails and the subsequent read fails.

The incremental macOS Debug build covered `ClassMngr` and the four existing
Class Visibility-dependent test targets. Port and MainWindow CTests passed
2/2; focused ClassesPage and SpeakingEvalPage regressions passed. The full
ClassesPage target had 8 unrelated failures (40 passing cases), which are
recorded with their test names in the Phase 2 progress log. `git diff --check`
passed and no full application suite ran. I am continuing Batch474 with F1094,
which covers technical read failures in the two Classes page reset preferences;
its behavior and acceptance are next to be reproduced and recorded.

## Phase 2 F1094 complete; Batch475 selected - 2026-10-19

Repository read failures must remain distinct from missing or invalid
preferences all the way into the UI decision that mutates in-memory state.
F1094 confirmed that each independent reset policy can fail separately: the
successful sibling still applies, the failed preference and its page state
remain intact, and no fallback is written. For radio groups with callbacks on
both choices, last-known rollback state must be shared by those callbacks so a
later double failure restores the latest successful choice.

F1094 is committed at source/test commit `5c4201ae`. Focused macOS arm64 build
and regressions passed; Windows x64 was unavailable and no full suite ran.
Batch474 was pushed to `origin/Qt-Rewrite` at `fbcbb6c9`. Batch475 begins with
F1095, an Application contract gap where an existing Calendar event time-status
domain enum is still exposed as strings. Keep persisted canonical names and
legacy text normalization at the boundary; do not impose save-only all-day
validation on read projections, because existing rows may contain valid
non-Timed status alongside an all-day flag.

## 2026-10-19 - F1098 complete; Batch478 discovered

F1098 gives repeat-series identity its own `CalendarEventSeriesId` and carries
that type through the Calendar Application contracts and existing UI/Platform
boundaries. The change preserves the distinct legacy trim rules for projection,
create, delete, and edit, as well as event ordering and the stored text/schema.
Focused macOS arm64 verification passed five existing Calendar CTests after
building `ClassMngr` and their targets; no full suite ran.

Batch477 is complete at source/test commit `fb92cdd`; the operational document
closeout is prepared but Git staging and push are blocked because the automatic
approval reviewer twice reported model capacity exhaustion. Batch478's five
candidate list is in `00-Start-Here.md` and the Phase 2 plan. F1099 is selected
next after closeout; F1101 remains a low-confidence contract decision, and
F1103 stays deferred pending parity/policy reconciliation. The Windows x64
evidence for the combined Phase 0 gate is still unavailable.

## 2026-10-19 - F1099 Calendar event-by-ID request

F1099 completed at source/test commit `a942daab`, following acceptance commit
`2721941c`. The event-by-ID request now carries an optional typed
`CalendarEventId`; CalendarPage constructs it at the QString boundary and the
Application use case forwards the exact value without reparsing. The
nonrecoverable invalid-input result, validation bounds, opaque ID text,
Platform canonical-decimal behavior, and returned-summary mismatch check were
preserved.

The incremental macOS Debug build passed for `ClassMngr` and the Application,
Platform, and Calendar Page mutation parity targets. Their focused CTests
passed 3/3; `git diff --check` passed. No full suite ran. F1100 is selected as
the next Batch478 candidate. Windows x64 evidence remains unavailable.

## 2026-10-19 - F1100 Sub Prep ordering identity

F1100 completed at source/test commit `820f54a2`, after acceptance commit
`a49536c4`. Keeping `Domain::ClassId` in the Qt-free ordering fact preserves
the lexical tie-break because `TypedId` orders its underlying string. The
existing tuple priority, literal sentinels, stable ties, UI-owned label/rank
work, and sorted-first selection fallback remain unchanged.

The incremental macOS build passed for `ClassMngr` and the ordering policy,
model, and page targets. Policy CTest passed 1/1; model CTest passed 1/1
(QtTest 7/7). In the page target, the F1017 fallback case passed, while a
warning-count assertion failed and a later case stalled. Both issues
reproduced with pre-F1100 production code, so they were documented as
existing page-target limitations rather than attributed to the typed-ID
change. No full suite ran. F1101 is next for reassessment.

## 2026-10-19 - F1101 typed campus metadata

F1101 completed at source/test commit `cd64b46becee89c10faec37194482615fe1876d5`.
`Domain::CampusId` can replace the feature metadata ID strings while preserving
exact repository bytes; construct it at the Platform adapter and unwrap it
only where existing UI code performs string matching or projection. Tests
need a distinct Calendar ID alias, since case-only overlap with a display name
would not establish that the ID alias remains active. The Campus Dashboard
dirty refresh has two separate cases: a present selected ID saves and reloads
the draft, while a missing ID preserves it.

The incremental macOS build and focused contract, adapter, and named UI checks
passed. No full suite ran. F1102 is next for reassessment, which also triggers
the required next-batch discovery.

## 2026-10-19 - F1102 validation identity boundary

F1102 is accepted to type both Class Details validation identities while
keeping the validation-context teacher snapshot numeric. `TypedId::fromString`
only rejects empty text, so the validation policy must continue parsing and
checking values; `-1` remains the literal unassigned-teacher sentinel, and
teacher diagnostics must preserve 64-bit values. Keep the save workflow's
context-failure fallback unchanged under deferred F1103.

The next-batch review found five distinct candidates. The Schedule testing
assignment read, Campus Dashboard selected-campus read, Co-Teacher assignment
entry, Sub Prep print ordering, and Sub Prep selected-class policy boundaries
are queued for Batch479. No implementation or tests have started for F1102.

## 2026-10-19 - F1102 complete

F1102 completed at source/test commit
`b5e5a1628b7e0fc7606a4b314b90e03719750171`. Typed IDs now cross the Class
Details validation input and normalized result, while the policy still parses
and validates their values. Keeping `-1` as the literal TeacherId sentinel
allowed the validation-context snapshot and its F1103 fallback to stay
unchanged. Wide IDs and numeric invalid-value diagnostics remain covered.

Focused verification passed on macOS; no full suite ran. Batch478 is resolved
with F1103 deferred, and its closeout was pushed to `origin/Qt-Rewrite` at
`5877b296c0c9a032adeeeb9cbfb807e19765e40a`. F1104 is next for Batch479
acceptance reassessment.

## 2026-10-19 - F1104 accepted

F1104 types the Schedule testing-assignment read row's class identity as
`Domain::ClassId`. Keep the query and legacy persistence/UI records unchanged;
convert at the Platform and Schedule widget boundaries. Since `TypedId` only
rejects empty text, retain the handler's numeric int-range validation, exact
`-1` unassigned sentinel, and existing error for zero, other negatives, and
invalid values. This keeps a small typed application contract without
expanding the slice into legacy models.

## 2026-10-20 - F1104 complete

F1104 completed at source/test commit
`ddcb8bbb4110f14e7f601be9845b159122c11fee`. Focused Application and Platform
read tests passed 8/8 and 6/6; unassigned and assigned Schedule widget cases
passed 3/3 each. The strict literal `-1` check preserves the sentinel after
typing the ID; `-01` remains invalid. The broader widget interaction run
stalled in a modal case and was interrupted, so no full widget suite result is
claimed. F1105 is next for reassessment in Batch479.

## 2026-10-20 - F1105 accepted

F1105 types the selected-campus read request as `Domain::CampusId`. Keep the
page's empty-selection guard and its explicit `QString::toUtf8()` boundary;
the query still applies Qt-compatible whitespace checks and a 256-byte limit
to the typed value. Empty IDs cannot be constructed, so the existing page
guard preserves that case. Keep exact result-ID matching and do not add
normalization or new UTF-8 rejection.

## 2026-10-20 - F1105 complete

F1105 completed at source/test commit
`1d86cc57f1884915880dce544fd453743aadf4bb`, following acceptance commit
`c4e933fd8d8f1b5e456cedbcdddadddc3190ff8c`. The Application query and
focused page boundary tests passed. The UTF-8 byte limit and exact ID matching
remain on the typed value; conversion stays explicit at the Qt boundary.
F1106 is next for reassessment in Batch479.

## 2026-10-20 - F1106 accepted

Type both Co-Teacher assignment IDs at the use-case entry and adapt the
legacy page's numeric values at the caller boundary. Keep the literal
`TeacherId("-1")` sentinel and map it to no assigned teacher in the typed
port request. The use case still owns integer-range validation because typed
IDs hold arbitrary nonempty text; preserve the wide `int64_t` teacher range.

## 2026-10-20 - F1106 complete

F1106 completed at source/test commit
`8a6e8174233b502815f22c4ff3df55029986cc40`, following acceptance commit
`fdc95c7c1aaef206c6650150405fb5d63a09c781`. The page now converts legacy
numeric IDs at the boundary, while the use case keeps full decimal/range
validation and the exact `-1` sentinel. Focused Application, Platform,
persistence parity, and page verification passed; no full suite ran. Updating
direct test callers kept the typed-only application entry without changing
Platform production code.

## 2026-10-20 - F1107 accepted

Type the Sub Prep print-order facts' teacher and class IDs at the Application
policy boundary. Keep existing grouping and tie-break semantics: teacher and
class IDs sort numerically after their other keys, even though `TypedId`'s
default comparison is lexical. Build these facts only from the existing
positive-int inputs; leave the renderer and persistence models unchanged.

## 2026-10-20 - F1107 complete

F1107 completed at source/test commit
`600c119cc912dd0c713c95e8acbd68639a4a85f5`, following acceptance commit
`dd1a650b9e3aa58266f16bee21dce6da80538a86`. Typed print-order facts retain
numeric ID ordering through an explicit integer comparison; malformed typed
text has a deterministic fallback without throwing. Focused policy and model
tests passed 2/2; no full suite ran.

## 2026-10-20 - F1108 accepted

Keep selected-class identities typed across the Sub Prep Application policy,
with the existing integer dialog/service API as the legacy edge. Since
`TypedId` accepts arbitrary nonempty text, explicitly parse full base-10 `int`
values, preserve the positive-only rule and numeric deduplication, and return
canonical decimal IDs. Invalid, nonpositive, or out-of-range values are
skipped without throwing; preserve traversal order, exact day matching, and
both schedule entry kinds.

## 2026-10-20 - F1108 complete

F1108 completed at source/test commit
`ef431808732e3d5e385a7a509574a70224083379`, following acceptance commit
`98b22b7fc3379d454010ac031fd4c115a3a3237b`. The policy keeps class IDs
typed through selection while the feature adapter preserves its legacy
integer API. Parsing through `int` retains the existing positive and numeric
identity rules; returning canonical IDs prevents text aliases from leaking
past the policy. Focused policy and service projection tests passed; no full
suite ran. Batch479 closeout was pushed to `origin/Qt-Rewrite` at
`8a2f11318b54425c58bfadc83fa1526af1d69091`; the remote matched.

## 2026-10-20 - F1109 accepted

Type the Class Tab ordering fact's class ID, adapting the existing integer
feature model at the Application boundary. Preserve the full signed numeric
tie-break after grade, level, schedule day, start minute, and injected
locale-aware label comparison. Keep the `-1` default and exact-tie behavior.
Because typed IDs allow arbitrary text, compare full `int32_t` parses
numerically and order malformed/out-of-range values deterministically, while
keeping UI and persistence models integer-based.

## 2026-10-20 - F1109 complete

F1109 completed at source/test commit `d39a2cb1`, following acceptance commit
`1fb1ef6d`. The ordering fact carries `Domain::ClassId` while the feature
boundary remains integer-based. Preserve signed numeric tie-break behavior by
fully parsing to int32; compare numeric aliases lexically and use deterministic
lexical ordering for malformed or out-of-range typed text. The focused policy
and feature-model CTests passed 2/2; no full suite ran.

## 2026-10-20 - F1110 accepted

Type roster-transfer eligibility IDs with `Domain::ClassId`, but validate the
wrapped text as a canonical positive decimal int before eligibility or any
candidate metadata read. A typed wrapper alone does not preserve the old
positive-int contract. Keep integer UI/action state at the feature edge,
retain typed class-list IDs through the Application pre-read guard, and
preserve grade trimming, case-sensitive matching, candidate order, and
duplicates.

## 2026-10-20 - F1110 complete

F1110 completed at source/test commit `0a7bb774`, following acceptance commit
`4b79475d`. The roster-transfer policy carries typed class IDs but validates
canonical positive decimal ints before eligibility; `TypedId` alone would
accept invalid text and weaken the old positive-ID guard. The feature keeps
snapshot IDs typed through the pre-read and batch-read path, while the
existing menu/action edge remains integer-based. Focused policy and menu
CTests passed 2/2; no full suite ran.

## 2026-10-20 - F1111 accepted

Teacher Import review-group strings are transient correlation keys, not
Domain entity IDs. Use an Application value type while allowing empty keys to
reach F44, which owns the established structured validation and its error
ordering. Preserve UTF-8 bytes and exact equality at the legacy adapters; do
not trim or normalize the source level text.

## 2026-10-20 - F1111 complete

F1111 completed at source/test commit `4a9dfd44`, following acceptance commit
`5515158a`. Focused Application, use-case, repository-adapter, and dialog
verification passed. The UI parser only emits its supported ASCII level
markers, so arbitrary Unicode cannot reach its private projection; the
existing dialog flow covers supported levels, while UTF-8 exactness is tested
at the resolver, use-case, and data adapter. No production seam was added for
an unreachable UI input. No full suite ran.

## 2026-10-20 - F1112 accepted

Schedule Import review correlation keys are an exact Application contract,
separate from F84's Hangul-normalized matching key. Use an opaque value type on
the review-decision candidate, resolution, and issue fields; preserve empty
values, direct arbitrary Unicode keys, exact grouping, and existing validation
and issue order. Limit this slice to the review validator and its feature and
apply-review adapters. Apply-request and state-validation keys are distinct
contracts and remain unchanged.

## 2026-10-20 - F1112 complete

F1112 completed at source/test commit `9110a8c8`, following acceptance commit
`17aadcb1`. Focused review-decision, apply-review projection, and plan
validation CTests passed 3/3, and the dialog feature-adapter selector passed.
Exact Unicode bytes, distinct keys, issue payload and order, first-seen
candidate order, room aggregation, default-empty behavior, and supplementary
UTF-16 conversion are covered. The full suite and Windows were not run.

## 2026-10-20 - F1113 accepted

Class Transfer package class keys and teacher keys are separate opaque
Application identities. Keep them as distinct value types to prevent
cross-role use, while leaving construction permissive and preserving the
existing path-specific validation and fallback behavior. In particular,
projection creation, preview matching, review validation, and the repository
and dialog apply adapters do not share one blank-key rule. Keep portable
package serialization, legacy models, and database persistence outside this
slice.

## 2026-10-20 - F1113 complete

F1113 completed at source/test commit `d2e81f6c`, following acceptance commit
`67cd2da0`. Separate class and teacher key types preserve exact package-key
bytes while preventing cross-role use. Projection validation, preview's
unknown/absent-teacher fallback, review's empty-only rule and first duplicate
candidate, and adapter-specific blank normalization remained distinct.
Focused macOS checks passed; the full suite and Windows were not run.

## 2026-10-20 - F1114 accepted

F1114 replaces the generic import-review source-key alias with an opaque
Application value type across indexes, decisions, and diagnostics. The key
retains exact bytes, default-empty behavior, equality/order, and the owning
validator's current blank and 256-byte rules. Diagnostic category remains
separate; existing entity IDs, validation outcomes, error precedence, and
collection order stay in scope for preservation.

## 2026-10-20 - F1114 complete

F1114 completed at source/test commit `124d6b82`, following acceptance commit
`824ad280`. The typed `ImportSourceKey` now covers match indexes, both
decision types, and diagnostics. Focused macOS build and CTest passed 1/1;
tests cover exact byte retention including NUL and non-ASCII bytes, the
whitespace and 256-byte boundaries, typed APIs, and input order. The full
suite and Windows were not run. Batch482 was pushed without force to
`origin/Qt-Rewrite`; remote SHA `d973d82f3a93f4fde94b0a10fc3d5943439f591f`
matched local HEAD, and the worktree was clean and up to date. Batch483 is
active with F1115 next for acceptance review.

## 2026-10-20 - F1115 accepted

Type the Next Application personal-signature font choice while preserving
the existing four persisted values, setting key, default, and fallback to
choice 0 for invalid values. Keep the Application contract Qt-free and map
between it and the existing renderer enum at the adapter boundary. The
legacy repository integer and database setting schema remain unchanged.

## 2026-10-20 - F1115 complete

F1115 completed at source/test commit `a455d24c`, following acceptance commit
`e10d9e11`. The Application choice covers the four persisted font values,
and the adapters preserve exact storage mappings and invalid-value fallback.
Three focused CTests passed 3/3, and the new Initial Setup four-value
selector passed. The broader Initial Setup target aborted in its existing
keyboard-availability test with a Qt/macOS `NSBundle initWithURL:` exception.
No full suite or Windows run occurred. Batch484 discovery has started while
F1116 is next for acceptance.

## 2026-10-20 - F1116 accepted

Type the finite set of Speaking Evaluation Application validation keys as a
closed enum and map them explicitly back to the existing UI keys. Keep the
shared `validation.length.out_of_bounds` key and issue order, location,
severity, and arguments unchanged; the adapter boundary is where the typed
codes become UI strings.

## 2026-10-20 - Batch484 early discovery

Started discovery when F1116 was the second-last Batch483 candidate. Two
independent scans returned ten distinct provisional candidates across
Application/domain and adapter surfaces. The list is recorded in the Phase 2
progress log; Batch484 remains provisional until Batch483 closes.

## 2026-10-20 - F1116 complete

F1116 completed at source/test commit `edd09fdf`, following acceptance
`f744a03b`. The closed Application code enum maps through the UI adapter to
the same 14 string keys, with issue order and payload preserved. Both focused
targets built and both CTests passed 2/2. The first test run caught an
expectation mismatch: malformed matrix shape is rejected as existing
`InvalidInput` before validation-code reporting. The test now asserts that
contract and separately checks the new row/cell overflow codes.

## 2026-10-20 - F1117 accepted

Add an Application-owned `CalendarEventDatabasePath` value to type the two
Calendar query request fields. Keep it as an owning UTF-8 byte value with no
new normalization or path validation; preserve the bytes produced by the
existing `QString::toUtf8()` conversion and leave workspace location and event
identity contracts separate.

## 2026-10-20 - F1117 complete

F1117 completed at source/test commit `98018322`, following acceptance
`3addf82e`. The owning Application path value preserves the cache's UTF-8
bytes in both query requests; the adapter decodes the same bytes for SQLite.
Both focused targets built and both CTests passed 2/2. The focused target
needed a test fixture update to construct its existing optional
`CalendarEventSeriesId` using `fromString`; the intended series identity was
preserved.

## 2026-10-20 - Batch483 push receipt

Pushed Batch483 closeout commit `0f47ad3241c727002c2cdb68a81c38145141dc03`
to `origin/Qt-Rewrite`. `git ls-remote` returned the same SHA, and the local
worktree was clean after the push. Batch484 is active with F1118 next for
acceptance.

## 2026-10-20 - F1118 accepted

Type the planner-generated repeat-series occurrence update dates as
`GregorianDate`, retaining valid dates across the Application boundary and
converting to Qt in the platform adapter. Keep untrusted request text raw so
validation retains its current `InvalidInput` behavior, and keep persisted
snapshot text raw so corrupt stored dates still produce `Technical` failures
before persistence. This avoids a wrapper with mutable raw text and parsed
state that could drift out of sync.

## 2026-10-20 - F1118 complete

F1118 completed at source/test commit `f3f0b46e`, following acceptance
`3039bf25`. The Application plan now carries its already-valid generated
repeat-series dates as `GregorianDate` through the platform adapter, where
they convert directly to `QDate`. Request and persisted snapshot strings
remain unchanged so malformed request and corrupt-database error behavior is
preserved. Both focused Application and platform CTests passed (2/2); no full
suite, page-parity, or Windows run occurred.

## 2026-10-20 - F1119 accepted

Keep Schedule Import state correlation keys as opaque UTF-8 values using the
existing `ScheduleImportReviewTeacherKey`; type the apply records separately
with an opaque UTF-16 value. Do not use `KoreanTeacherKey` for either
correlation contract: it filters to Hangul code units, while state keys allow
arbitrary exact values and apply validation must retain malformed raw payloads
for its existing diagnostics. Leave Hangul-only filtering and name matching
at their existing parser/validation edges.

## 2026-10-20 - F1119 complete

F1119 completed at source/test commit `4f19554d`, following acceptance
`011d807e`. State keys use the existing exact UTF-8 wrapper; apply keys use a
separate opaque UTF-16 wrapper so their native payloads remain intact. The
first broad build found missed `.value()` conversions in the eligibility
adapter; explicit boundary accesses fixed the compile errors. Test fixtures
were updated without changing assertions, and the focused suite passed 9/9.
No full-suite run occurred.

## 2026-10-20 - F1120 accepted

Use the existing opaque exact-byte `ImportSourceKey` for Teacher Import's
UTF-8 source-validation fields across the validator, use-case request, source
records, and review candidate lists. Keep the wrapper permissive so current
empty-key validation and malformed-byte representability remain at their
owners. Preserve adapter normalization, per-source vector alignment, order,
duplicate namespaces, and error precedence. Leave the native-English
name-policy's UTF-16 derived values unchanged.

## 2026-10-20 - F1120 complete

F1120 completed at source/test commit `1e9263a3`, following acceptance
`fd5f8d63`. The existing `ImportSourceKey` type now marks all accepted
UTF-8 Teacher Import validation fields without changing normalization or
validation ownership. The tester built `ClassMngr` and ran six focused CTests
successfully. The dialog ran with Qt offscreen; its optional external sample
case remained skipped because no sample path was configured. No full-suite
run occurred.

## 2026-10-20 - F1121 accepted

Type only `CampusSummary::key` as an opaque `CampusDirectoryKey` that
preserves exact bytes and permits empty or arbitrary-byte values until
projection validation. Preserve the 64-byte limit, bytewise blank handling,
exact key uniqueness and lookups, vector order, first-failure order, and
existing `InvalidInput` behavior. Keep the `code()` and `shortCode()` aliases
on the same typed key; leave other campus identifiers, metadata, adapters,
and similarly named code fields unchanged. Cover the UTF-8 64-byte and
65-byte boundaries in the focused Application test target. F629 and both
phase gates remain open.

## 2026-10-20 - F1136 accepted

Skipped-update persistence carries raw text for a reason: numeric version
comparison controls stale cleanup, but automatic suppression uses literal
text equality. Keep both semantics by typing only the stored spelling as an
exact-byte Application value; retain the adapter's existing trimming and
blank-to-missing boundary. `Version::parse` accepting `01.2.3` as numeric
`1.2.3` must not make those spellings suppress each other. The controller's
prompt suppression flag and write/clear recovery remain independent.

## 2026-10-20 - F1121 complete

F1121 completed at source/test commit `dbef700b`, following acceptance
`57533c95`. `CampusSummary::key` now uses a permissive opaque
`CampusDirectoryKey`; the projection retains byte-counted 64-byte validation,
bytewise blank handling, exact uniqueness/lookups, order, and errors. Focused
macOS verification passed 1/1, including multibyte boundaries and raw byte
preservation. Windows and full-suite verification were not run.

## 2026-10-20 - F1122 accepted

Type Teacher Profile validation issue codes, field identifiers, and argument
keys as three distinct opaque values. Keep them permissive so empty or
unknown diagnostics and duplicate argument keys remain representable. Keep
issue/argument order, current severity and failure behavior, argument count,
64-byte key and 256 UTF-16 code-unit limits, and Qt conversion/mapping at the
existing adapter. Leave `TeacherId`, profile fields, legacy validation logic,
and persistence unchanged.

## 2026-10-20 - F1122 complete

F1122 completed at source/test commit `93f38196`, following acceptance
`4f9df35d`. Distinct opaque values now type Teacher Profile issue codes,
field names, and argument keys; the Qt adapter remains the conversion owner.
Focused Application and UI verification passed 3/3, including ordering,
limits, and empty, duplicate, unknown, and arbitrary-byte values. Windows
and full-suite verification were not run.

## 2026-10-20 - F1123 accepted

Type only Document Catalog folder paths, folder parent paths, and document
paths as one opaque `DocumentCatalogPath`. Keep raw path bytes unchanged and
validation at the projection; preserve empty root parents, the 4,096-byte
limit, exact hierarchy matching, failure order, and catalog vector order.
Leave filesystem parsing/normalization and document-content references with
their existing owners.

## 2026-10-20 - F1123 complete

F1123 completed at source/test commit `e21fb087`, following acceptance
`6f147f8d`. The Document Catalog projection now uses `DocumentCatalogPath`
for folder paths, parent paths, and document paths; validation, hierarchy,
platform conversion, and sidebar behavior remain intact. Focused Application,
platform, sidebar, and navigation verification passed 4/4. Windows and
full-suite verification were not run.

## 2026-10-20 - F1124 accepted

Type `RosterSaveIssue.code` with a dedicated closed `RosterSaveIssueCode`
enum and explicit mappings to the existing 15 dotted keys. Preserve issue
order, serialized error text, warning behavior, and UI suffix/substring
matching. Keep it separate from the Speaking Evaluation code enum in F1116;
leave issue fields, argument keys, and identifiers unchanged.

## 2026-10-20 - F1124 complete

F1124 completed at source/test commit `812692c6`, following acceptance
`241af2eb`. Roster Save codes now use a distinct closed enum with explicit
keys, while the existing Qt adapter emits the same dotted strings for UI
matching. Focused Application, platform, model, editor, and transfer tests
passed 5/5. Windows and full-suite verification were not run.

## 2026-10-20 - F1125 accepted

Type the raw upcoming-birthday `MM-dd` input as a permissive
`UpcomingBirthdayMonthDayInput`; keep invalid text representable so the
existing parser can skip it. Preserve Qt/ASCII trimming boundaries, leap-day
fallback, occurrence bucketing and ordering. Leave the reference-date triple,
directory snapshot strings, and validated `BirthdayMonthDay` unchanged.

## 2026-10-20 - F1125 complete

F1125 completed at source/test commit `7775df86`, following acceptance
`5c427479`. The upcoming-birthday candidate now carries permissive opaque
month/day input, preserving arbitrary bytes for the existing parser to skip.
Focused macOS Application and feature targets built; the three relevant CTests
and direct edge-case selectors passed. Windows and full-suite verification
were not run.

## 2026-10-20 - F1126 accepted

Use one closed `ExcelImportTimeoutChoice` across the Application preference
value and stored user-preference snapshot, with explicit seconds conversion at
platform, UI, and legacy numeric boundaries. Keep unsupported integer inputs
rejected by Application setters and writes, and preserve 120-second fallback,
the four supported values, persistence key, and save-failure recovery.

## 2026-10-20 - F1126 complete

F1126 completed at source/test commit `a87bb612`, following acceptance
`a281a774`. The four-value `ExcelImportTimeoutChoice` now types both the
Application port preferences and stored user-preference snapshot, with
seconds conversion at persistence and UI boundaries. Focused Application,
platform, menu, and legacy settings tests passed 4/4. Windows and the full
suite were not run.

## 2026-10-20 - F1127 accepted

Type only the Application startup/manual update artifact platform keys as
permissive UTF-8 values. Preserve arbitrary bytes, aliases, exact-case keys,
and unknown architecture-derived values through the existing adapters; leave
OS detection, archive matching, and downloader persistence unchanged.

## 2026-10-20 - F1127 complete

F1127 completed at source/test commit `6021d04a`, following acceptance
`a080d89a`. The startup and manual Application artifacts now carry a
permissive `UpdateArtifactPlatformKey`; existing adapters preserve the
platform bytes across Qt conversions. Focused Application, controller, and
updater compatibility CTests passed. Windows and the full suite were not run.

## 2026-10-20 - F1128 complete

Reused `CourseGradeBand` for Speaking Evaluation's E4-E6 result and eligibility
contract, while preserving its broader M1-M3/Other values as unsupported. Keep
the feature's permissive grade parser separate from `Course::gradeBandForName`,
whose exact uppercase catalog parsing accepts a different input contract.
When the macOS application link reported broad missing symbols despite compiled
objects defining them, the existing generated build tree was inconsistent;
clearing and reconfiguring the same preset restored the archive and link. This
avoided an unnecessary source or CMake change.

## 2026-10-20 - F1129 complete

The raw teacher identity in the Class Details validation context has distinct
Application semantics from the downstream `Domain::TeacherId`: it preserves
the `-1` fallback, explicit `-2`, and wide signed values before the save
workflow applies its existing conversion and validation. A permissive
`ClassDetailsValidationContextTeacherId` makes that boundary explicit without
moving or weakening downstream validation.

For F1130, `Domain::ScheduleTime` is not reusable for a standalone schedule
slot start minute: it requires a weekday interval with an end after the start,
so it cannot represent 23:59. Use a dedicated permissive Application wrapper
and retain the existing request validator as the range and error-order
boundary.

F1130 verification confirmed why construction stays permissive: invalid raw
minutes must still reach the save request's established validator so weekday,
minute, and state failures keep their observable precedence. The UI can parse
directly into the wrapper, while the Platform adapter unwraps only when
formatting the legacy `HH:mm` value.

For F1131, exact seconds-of-day are the grouping key, but the current Sub Prep
summary converts the group back to `QTime` and formats a compact label without
seconds. Keep the typed value across both Application fact and result, preserve
invalid-fact skipping at the policy boundary, and leave the separate
minute-based navigation-order contract unchanged.

F1131 verification pins these as separate contracts: two meeting times that
differ by seconds remain separate and ordered in Application, compact display
labels continue omitting seconds, and navigation still reduces its own time
to minutes.

F1132 keeps three date boundaries distinct: a raw import request must remain
representable until Application validation rejects malformed input; the read
query validates raw port strings before returning `GregorianDate`; and the
transaction snapshot can store `optional<GregorianDate>` because its Platform
adapter already maps missing or malformed settings to absence. This retains
the malformed-port error while typing validated latest-date state.

## 2026-10-20 - F1132 complete

F1132 completed at source/test commit
`ab07b25a93358448408c0cac4c39fd76ef23279a`, following acceptance `32a23569`.
The query and transactional snapshot now use `GregorianDate`; raw request and
port strings remain at the validation boundaries. The focused macOS build and
four CTests passed. Tests preserve malformed-port errors, malformed setting
absence, invalid-request rejection before persistence, and equal/older/newer
date policy. The full suite and Windows verification were not run.

## 2026-10-20 - F1133 accepted

The F1133 boundary is the raw UTF-8 directory value carried by the file-dialog
preference and last-database-directory ports. Use a dedicated permissive
`DirectoryPreferencePath` with an empty value; leave path selection, fallback,
and normalization in `QtFileDialogService` and `FileController`. Keep
`WorkspaceLocation` scoped to workspace file paths and leave F688/F689 checked
persistence behavior unchanged.

## 2026-10-20 - F1133 complete

F1133 completed at source/test commit `7800f471`, following acceptance
`693f9494`. Both remembered-directory ports now carry a permissive
`DirectoryPreferencePath` that preserves exact UTF-8 bytes and represents an
unset value as empty. Path selection, fallback, and canonicalization remain in
their existing owners; the existing checked persistence behavior is covered
by focused tests.

The macOS build of `ClassMngr` and four focused targets passed; all four
focused CTests and `git diff --check` passed. The full suite and Windows
verification were not run. Batch485 now has six complete slices and four
discovered, with F1134 next. The batch remains unpushed, and F629 and both
phase gates remain open.

## 2026-10-20 - F1134 accepted

Class Transfer export correlation keys are UTF-16 code-unit values because the
portable package preserves Qt text, while apply-side class and teacher keys
are UTF-8 `std::string` values with separate behavior. Type only the export
keys and keep payload, source IDs, key generation, correspondence, JSON
serialization, legacy package mapping, and apply semantics intact. Generated
class keys follow selected order; generated teacher keys reuse the first
reference for each typed teacher identity.

## 2026-10-20 - F1134 complete

F1134 completed at source/test commit
`d0d51ffcda20b55340acd2792a040bc929787083`, following acceptance `edc9bb9b`.
Dedicated UTF-16 value types now identify Class Transfer export class and
teacher keys in the portable package; exact code units survive legacy package
conversion. JSON field names and output, key generation/correspondence, and
separate UTF-8 apply-key behavior remain intact.

The existing macOS Debug tree built `ClassMngr` and three focused targets;
their CTests passed 3/3, and `git diff --check` passed. The full suite and
Windows were not run. Batch485 now has seven complete slices and three
discovered, with F1135 next. The batch remains unpushed; F629 and both phase
gates remain open.

## 2026-10-20 - F1135 accepted

Class Analytics rounded averages have fixed thousandth precision; encode that
scale in an Application value instead of carrying rounded averages as doubles.
Keep raw score parsing and weighted accumulation unchanged, and preserve the
positive half-up conversion into thousandths. Grade advancement uses the
already rounded value at 400 thousandths; ranking compares those same values
before the existing locale-aware name tie-break. UI formatting continues to
use the active locale, while grade and chart bounds remain at their current
owners.

## 2026-10-20 - F1135 complete

F1135 completed at source/test commit
`f88316206a36891e911ede1ff403ec79a6817a13`, following acceptance
`305c8c413cfd7f55191d748734f93e486728d28f`. Class Analytics output averages
now carry integer thousandths, and UI conversion occurs at its adapter. The
focused test exposed a floating representation edge when the class mean was
exactly halfway between 2399 and 2400 thousandths; integer half-up averaging
of the already-rounded student values preserves the intended result for both
class and YTD means.

The five focused macOS CTests passed, including page parity and locale display;
the full suite and Windows were not run. Batch485 has eight complete slices
and two discovered, with F1136 next. The batch remains unpushed; F629 and both
phase gates remain open.

## 2026-10-20 - F1136 complete

F1136 completed at source/test commit
`98ed18944ad2f3f82b7c83c03c5f48f475129efb`, following acceptance
`6b456bff16c940d924f7baea94dea591d8c49347`. Keep stored version text and its
numeric parse as separate concerns: `01.2.3` parses as version 1.2.3 but does
not match canonical text `1.2.3` for prompt suppression. The value type owns
exact bytes, while trimming and blank-to-missing behavior remain in the
settings adapter.

The focused macOS build and three CTests passed. A sandbox loopback bind
failure was resolved by rerunning the same CTest outside the sandbox;
`git diff --check` passed. The full suite and Windows were not run. Batch485
has nine complete slices, with F1137 next; the batch remains unpushed. F629 and
both phase gates remain open.

## 2026-10-20 - F1137 accepted

`Course` already guarantees a valid catalog pair through its private
constructor and exact `fromNames()` lookup, but its stored identity is still
the pair of catalog string views. F1137 will encode the 25 pairs as a closed
`CourseCatalogIdentity` stored by `Course`, while preserving canonical string
access, exact matching, ordering, and weekly-day policy. Keep this identity
separate from `CourseGradeBand`: the latter classifies grades and includes
`Other`, while `CourseCatalogIdentity` distinguishes full catalog pairs such
as M1/Major and M2/Major. Schedule Import continues to validate its raw
string candidates through `Course::fromNames()`.

## 2026-10-20 - F1137 complete

F1137 completed at source/test commit
`dcdc9be831b7c4b19e9c6fcbfea0d501c0ab91d4`, following acceptance
`aca313bd7973fcfa1bc8fd392eca33e5461d81e0`. `Course` now stores and exposes a
closed `CourseCatalogIdentity` enum, separating full grade/level identity from
the coarser grade classification. Existing exact catalog names/order and
weekly-day policy remain unchanged. The focused Domain contract and Schedule
Import plan-validation tests passed 2/2 on macOS; no full suite or Windows run.
Batch485 was pushed to `origin/Qt-Rewrite` at
`192f676ae6736553c6fd4bed4788b71fdc5e5d96` after its documentation closeout.

## 2026-10-20 - F1138 accepted

Use `Domain::CalendarEventType` for the event identity in the Application
calendar color-preference port. Keep normalization in the existing Qt UI
helper and preserve the exact six canonical names (unknown names map to
`Other`) when forming the legacy preference keys. Leave color payload text
opaque and retain invalid stored-color handling in the UI. Platform must map
typed enum values to exact key suffixes without relying on their ordinal.
Batch486 begins with F1138 accepted after two independent bounded scans found
six distinct candidates; F1139-F1143 remain discovered.

## 2026-10-20 - F1138 complete

F1138 completed at source/test commit
`fd3c0462b2843b9ed7633f9e6e24fcff919dec57`. The Application color-preference
port now accepts `Domain::CalendarEventType`; Platform maps every value to its
canonical key suffix, with invalid enum casts using the `Other` key. Existing
UI normalization, opaque color text, color fallback, and picker save/retry
behavior remain unchanged.

The macOS arm64/x86_64 Debug tree built `ClassMngr` and the three affected
targets. The Domain and Platform focused CTests passed 2/2; the selected UI
case `eventTypeColorPickerFailureResyncsAndRetries` passed. `git diff --check`
passed. Full-suite and Windows verification were not run. Batch486 has one
complete slice and five discovered, with F1139 next; F629 and both phase gates
remain open.

## 2026-10-20 - F1139 accepted

Type the campus-code elements returned by the calendar-import query port as a
distinct owning Application value preserving the adapter's UTF-8 text. Keep
`Application::CalendarEventCampusCode` separate because it also carries a
case-folded representation for visibility matching. The Platform adapter
continues to own repository ordering, Qt trimming, blank filtering, UTF-8
conversion, and case-sensitive first-seen duplicate removal. The service's
QString conversion and parser behavior remain unchanged. Focused adapter and
calendar-import verification is planned; implementation and verification are
pending. Batch486 has F1138 complete, F1139 accepted/in progress, and four
discovered candidates. F629 and both phase gates remain open.

## 2026-10-20 - F1139 complete

F1139 completed at source/test commit
`05c9de8cccc4929a90b72362d6a3112f7e1f8a00`. Calendar import now receives
campus codes through an owning Application value that preserves the Platform
adapter's UTF-8 bytes. Repository ordering, trimming, blank filtering,
case-sensitive duplicate removal, and service/parser behavior remain intact.

The macOS Debug build of `ClassMngr` and two focused targets passed; their
focused CTests passed 2/2. The fixture covers order, Unicode, trimming, blank
and exact duplicate removal, and case variants. `git diff --check` passed. Full
suite and Windows were not run. Batch486 now has two complete slices and four
discovered, with F1140 next; F629 and both phase gates remain open.

## 2026-10-20 - F1140 accepted

Add a Qt-free Domain value for the exact prepared personal-signature image
bytes. Keep decoding and image preparation in Platform, preserve successful
empty bytes for missing or invalid images, and preserve repository failures as
nonrecoverable `Technical` errors. Initial Setup retry/save blocking, My
Workspace preservation/save blocking, and Speaking Evaluation's empty-image
fallback remain. The separate personal-details write field is outside this
slice. Focused Platform and selected UI verification is planned; implementation
and verification are pending. Batch486 has F1138 and F1139 complete, F1140
accepted/in progress, and three discovered candidates. F629 and both phase
gates remain open.

## 2026-10-20 - F1140 complete

F1140 completed at source/test commit
`230f7a0052679864856eaff4b2eea47b4a5554e3`. The personal-signature read
contract now returns `Domain::PreparedPersonalSignatureImageBytes`, preserving
the exact prepared image bytes while keeping empty success distinct from a
repository read error. Platform still owns Base64 decoding and preparation;
Initial Setup, My Workspace, and Speaking Evaluation keep their existing
failure behavior. The separate write-side field remains unchanged.

The macOS Debug build passed for `ClassMngr` and three focused targets. The
Platform CTest passed 1/1, and both selected Initial Setup and My Workspace
read-error cases passed. `git diff --check` passed. Full suite and Windows were
not run. Batch486 now has three complete slices and three discovered, with
F1141 next; F629 and both phase gates remain open.

## 2026-10-20 - F1141 accepted

Use distinct Qt-free Application values for Sub Prep Zoom login ID and
password, preserving exact permissive UTF-8 bytes including spaces and
embedded NULs. Keep current defaults, primary/legacy precedence, read behavior,
best-effort migration, and error handling. The UI continues to trim only for
display and preserve the existing unavailable and read-error behavior. Focused
Platform and selected UI verification is planned; implementation and
verification are pending. Batch486 has F1138–F1140 complete, F1141 accepted/in
progress, and two discovered candidates. F629 and both phase gates remain
open.

The My Info page is a second consumer of the typed Zoom credentials. Preserve
its length-aware decode, exact nonblank display text (including surrounding
spaces), blank-to-`N/A` presentation, and stored values while unavailable. Its
existing My Workspace page case will cover spaced UTF-8 display and unavailable
field behavior.

Initial Setup is the third consumer: it forwards the typed values' exact
payloads into the existing personal-details save request. Preserve that path
and include `aggregateSaveComposesTypedReadsWithoutDataLoss` in focused
verification.

## 2026-10-20 - F1141 complete

F1141 completed at source/test commit `73b9a8e7`. Distinct Qt-free Application
values now carry Sub Prep Zoom login ID and password bytes through the Platform
adapter and all three consumers. The exact-value Platform checks, both selected
Sub Prep cases, and the strengthened My Workspace UTF-8 display/unavailable
case passed in the documented macOS Debug preset. The Initial Setup target
built, but its selected and registered offscreen test launches abort in the
Qt Widgets / QWizard path with an `NSBundle initWithURL: nil URL argument`
exception before assertions, in both the previous Phase 0 tree and the standard
preset tree. The cause is unresolved and no behavior result is available for
that case. `git diff --check` passed; full suite and Windows were not run.

## 2026-10-20 - Batch487 discovered

Two independent scans produced the next ten-slice candidate list, F1144–F1153,
recorded in the Phase 2 plan and progress log. Calendar event-type contracts and
signature-image save bytes appeared in both scans; the candidate list keeps
those as cohesive contract slices. Batch486 remains active with F1142 next for
acceptance and F1143 discovered. Batch487 is discovered, not active.

## 2026-10-20 - F1142 complete

`CustomColorPaletteEntry` owns the exact supplied UTF-8 text, while the
Platform boundary retains legacy read-time trimming, validation,
HexRgb canonicalization, fallback, padding, truncation, and compact-JSON writes.
The focused Platform regression confirms that noncanonical caller text is
stored verbatim and normalized only by a later read. The incremental macOS
Debug build and both focused CTests passed; full-suite and Windows verification
were not run. F1143 is accepted to type academic-calendar schedule JSON text
without moving parsing from `AcademicCalendarProvider`. Its incremental
macOS Debug build and all nine focused CTests passed, including the missing
Calendar Preferences parent CTest rerun; the full suite and Windows were not
run. Batch486 is closed locally and its push is pending. F629 and both phase
gates remain open.

## 2026-10-20 - F1146 complete

F1146 moves repeat-series edit dates from raw UI strings to typed
`Domain::GregorianDate` values before the Application port. Keep raw ISO input
in `CalendarEventSeriesEditInput` so malformed values still return the
existing structured `InvalidInput` result in the same validation order.
Persisted occurrence snapshot dates stay raw so invalid stored data continues
to report `Technical`; the selected start date remains the suffix selector.

The source/test slice completed at `fcbeadeeb61838d7829c0083715cd60556debf9e`,
following acceptance `d6e785d7c10f2938c07d93a9ee0f009cbafb764c`. The existing
macOS Debug build passed for four requested targets. Both focused Application
and Platform CTests passed (73 QtTest cases each), and the selected repeat-
series UI parity selector passed 3 entries. The first build caught three stale
string assignments in the Application test fixture; after converting those
fixtures to valid `GregorianDate` values, the same incremental build passed.
`git diff --check` passed. No full suite or Windows build ran. F1147 is next in
Batch487; F629 and both phase gates remain open. Batch486's push remains
pending exact-payload approval.

## 2026-10-20 - F1147 accepted

Use a shared exact-text `Application::CampusCode` value for Calendar Page and
Calendar Import query outputs. Keep it as an owning UTF-8 byte string with no
validation, trimming, or case folding. Calendar Page keeps the code optional,
omits only empty source values, preserves whitespace and repository order, and
does not normalize at the query boundary. Calendar Import keeps its existing
Platform trimming, blank filtering, first exact duplicate, and ordering rules.
Keep the separate normalized/case-folded `CalendarEventCampusCode`
visibility-policy type unchanged.

F1147 verification is pending. The focused gate builds `ClassMngr`, both
campus-query adapter targets, and `ClassMngrCalendarImportTests`; it runs the
two adapter CTests and Calendar Import CTest plus `git diff --check`. F629 and
both phase gates remain open; Batch486's push is pending exact-payload approval.

## 2026-10-20 - F1147 complete

F1147 completed at source/test commit
`6a89aa0f6459fc949fe4858ac164deffe619bbe5`, following acceptance
`7ebab48b47599a66079edc361146869064e05982`. A shared exact-byte
`Application::CampusCode` now serves Calendar Page and Calendar Import query
outputs. Calendar Page preserves optional nonempty codes, UTF-8, whitespace,
embedded NUL bytes, and repository order; Calendar Import keeps its existing
Platform trim, blank filtering, first exact duplicate, and ordering rules.
Calendar Page and Campus Dashboard convert the shared value at their UI
boundaries, preserving their behavior.

The incremental build passed for `ClassMngr`, the Calendar Page campus query
adapter tests, the Calendar Import campus-code adapter tests, and the Calendar
Import tests. CMake/Ninja automatically regenerated after detecting the new
header; the first compile then exposed a stale raw-string conversion in Campus
Dashboard, which was fixed to use `CampusCode::value()` under the same optional
guard before the passing retry. Focused CTests passed 3/3 (21, 5, and 6 QtTest
cases); `git diff --check` passed. No full suite or Windows build ran. F1148 is
next in Batch487; F629 and both phase gates remain open. Batch486's push is
still pending exact-payload approval.

## 2026-10-20 - F1151 complete

F1151 completed at source/test commit
`7aa21f36c553933545829bc5e6873db263c3625a`, following acceptance commit
`106ca0cf2924992a6fa62055fd6c3f27303f85cf`. Schedule Testing read rows now use
an exact owning `Application::ScheduleTestingAssignmentKey` for raw UTF-16
weekday and start-time values. The adapter preserves stored text and row
order, the widget unwraps the key into its existing U+001F lookup projection,
and the `-1` class ID sentinel and save behavior remain unchanged.

The four assigned incremental macOS targets built successfully. The focused
Application and Platform CTests passed 2/2; direct QtTest results were 9/9 and
6/6. `testingModeDisplaysAssignedTestingClassCard` and
`missingTestingClassWarnsAndSkipsOnlyThatAssignment` passed 3/3 each. The
`testingAssignmentWritesMapActionsAndReloadSuccessfulState` selector timed
out after 70.547 seconds with only `initTestCase` reported; it was interrupted
and remains unverified. No assertion failure was observed. `git diff --check`
passed. No full suite, Windows run, fresh configure, or clean build ran.

Batch487 now has eight complete slices and two discovered candidates; F1152
is next. F629 and both phase gates remain open. Batch486's push remains
pending exact-payload approval.

## 2026-10-20 - F1152 accepted and Batch488 discovered

F1152 types Class Analytics selection as an explicit All-or-exact-name value.
The UI's blank item data is All; nonblank item data carries the owning UTF-16
name, and translated display text stays outside the query contract. Keep the
existing trim-before-case-sensitive matching at query execution. Unknown exact
names remain successful empty selected/class-shape results with global YTD;
typed `ExactName("All")` remains distinct from the legacy case-insensitive
All text alias. Do not change the separate default-selection policy or its
persisted preference.

Starting F1152 triggered Batch488 discovery, as it is the second-last slice of
Batch487. Two independent scans found eight provisional candidates after F1153:
typed roster first-empty-row result, My Classes student count, selected-class
grade text, Schedule Builder source-time row, Co-Teacher schedule key,
Schedule Slot State key, Calendar series delete start date, and Calendar
series edit event type pending raw-value compatibility review. Batch487 has
eight complete slices, F1152 accepted/in progress, and F1153 discovered;
Batch488 is discovered but inactive. F629 and both phase gates remain open.

## 2026-10-20 - F1152 complete

F1152 completed at source/test commit
`d2ed97f8547ba1d67cda65361d6a4443531b9d47`, following acceptance commit
`69755eb15f6e0bc9e919d1f2dd73b2ea6db707cd`. Class Analytics evaluation
selection now distinguishes All from an exact owning name value. The UI reads
item data, and query matching retains its trim-before-exact-case behavior;
unknown exact names still yield empty selected snapshots with global YTD.

The focused Application and Platform CTests passed, and the UI parity selector
passed under Qt offscreen. A native UI launch could not find a screen, so the
selector was rerun offscreen. No full or Windows suite ran. Batch487 has nine
complete slices and F1153 is next; Batch488 remains inactive. The separate
Batch486 push is still pending exact-payload approval.

## 2026-10-20 - F1153 accepted

F1153 reuses `Domain::SpeakingEvaluationGrade` for the pure Class Analytics
grade outputs and converts to the existing Qt text DTOs at the feature
adapter. Optional grades preserve the current blank output for empty snapshots
and unscored criteria. Keep composite criterion labels, raw score text, and
numeric distributions unchanged.

Preserve the distinct conversion paths: `gradeLabel()` maps unknown numeric
values to C; `numberToGrade()` clamps to 1–5 before mapping (so 6 remains A+);
and unknown persisted score text is skipped. The focused Application and UI
parity selectors will cover those paths and the visible/empty states.

## 2026-10-20 - F1153 complete; Batch487 closed locally

F1153 completed at source/test commit
`f95e04ec0e51d9922dcf1d7488ab3a62d8e54bdc`, following acceptance commit
`07ecc351012bf94ee8f0911492e350884d1dc692`. Pure Class Analytics grade
outputs now use the existing Domain grade enum, while the feature adapter
converts them back to the current Qt text DTOs. Optional snapshot and
per-criterion grades preserve empty display behavior.

The incremental macOS Debug build and Application query CTest passed. The
visible summary/YTD and no-scored-data UI selectors passed under Qt offscreen;
the two selectors emitted non-failing font-alias and size-hint warnings.
`git diff --check` passed. No full suite or Windows run occurred. Batch487 is
complete locally; Batch488 is active with F1154 next. The push will follow the
Batch487 closeout commit, and no push receipt exists yet.

## 2026-10-20 — macOS QWizard test background lookup

In this test environment, showing a `QWizard` without an explicit
`BackgroundPixmap` can trigger Qt's lazy lookup for the macOS
`com.apple.KeyboardSetupAssistant` image; a nil LaunchServices URL then aborts
with `NSBundle initWithURL:nil` before the test's page logic runs. Setting a
transparent 1×1 `QWizard::BackgroundPixmap` in the test-only show helper avoids
the lookup. Offscreen and minimal platform selection alone did not. Keep this
workaround inside test harnesses; the focused selector and full Wizard CTest
passed with assertions intact.

## 2026-10-22 - Phase 2 closure and slice-batch records

Phase 2 Gate 1 and Gate 2 satisfy their exit criteria. User-directed decisions
now resolve the Class Details context-read failure (reject the save), legacy
schema support (reject schemas below v6), and Calendar Import's legacy event
cap behavior (remove the cap). Preserve the approved fail-closed Teacher
Import and Speaking Evaluation guards, and the documented Class Transfer
identity-free exception. No user-initiated backup/restore behavior was found.

The updated record rule keeps only the active batch and next discovered batch
in `Current-Slice-Batches.md`; phase requirements/current status stay in the
phase plan, while durable verification and gate evidence stay in its progress
log. Closed-batch archives and routine chronology were removed. Batch543
(F1316, F1317, and closeout docs) was pushed from `2d324b08` through `4f965da5`.
The incremental audit's stale-test limitations remain recorded as-is; do not
weaken tests or imply the full suite passed.

The current-state completion audit found that the legacy mapping still labeled
F1314 below-v6 rejection as in progress. Update present-tense policy statements
and add one current-status pointer while preserving dated historical gate
snapshots; do not mass-rewrite useful history. Current acceptance status belongs
in the Phase 2 plan, and focused verification belongs in its progress log.

## 2026-10-24 — Phase 3 continuation F1417–F1418 complete

This Heavy route continuation completed and pushed Batch 6/F1417 and
Batch 7/F1418. F1417 moved the roster-availability read transaction behind
`WorkspaceStore`; its source/acceptance commit is `1a42b6ad`. F1418 moved the
active `ApplicationServices::saveDatabase()` commit into
`WorkspaceStore::commit()` while preserving the void API, closed-store no-op,
and ignored commit-failure behavior; its source/acceptance commit is
`7e9760f3`. Receipt/discovery documentation commits `8b6ed541` and
`136b7236` were pushed.

F1417’s focused Application query and Platform port CTests passed 2/2 after
incremental macOS Debug builds. F1418 built `ClassMngr`, the Workspace port
test target, and the DataService lifecycle test target; independent focused
CTests passed 2/2. No full, UI, or cross-platform suite ran, and commit-failure
injection was not run. The Batch 8 complementary scans found no other
eligible slice. The DDL-shape/all-index test gap remains excluded because no
production behavior change was identified; `DataService::save()` has no
ordinary production caller. Phase 3 remains In Progress, its exit gate remains
open, and its backlog is not exhausted. The current tracker has no active
batch or candidate.

## 2026-10-24 — Phase 3 reopened after structured-error audit

F1419–F1427 are pushed at `7b4eaaf809ecdc17e4e14fae555b157c361c378d`; batches 10–17 are recorded above. F1441 is committed at `01a398599af2004305932f02c99671cc5fb0400f` and Batch 18 is pushed at `5c1bf51bb468d647227e3e0aa072a0bb9a666a2f`. Its vendored SQLite Online Backup API snapshot preserves committed WAL data, implicit rowids, and opaque tables before atomic QSaveFile replacement. Independent WorkspacePort and DataService lifecycle CTests passed 2/2. macOS verified no SQLite dynamic dependency and private helper symbols; Windows/Linux and the full suite were not run.

F1442 was verification-only, with no code or assertion changes. Under normal macOS service access, the F1349 `wizardSuccessTranscript` slot passed 3/3, the aggregate Teacher Import UI CTest passed 1/1, and Platform/Application CTests passed 2/2. The earlier restricted invocation aborted inside Qt before import; the normal-access rerun resolves that gap without a workaround.

Batch 20 contained F1442 followed by F1443. Discovery for Batch 21 began at the required second-to-last trigger. Two independent scans and bounded review found no additional candidate. F1443 is committed at `4463eda2640018c2307b093ed0db97b99b47c43d`; it adds explicit user-directed recovery for Initial Setup restart backups named `.<profile>.initial-setup-<uuid>.backup`. The flow requires candidate and destination choices, copies with no-replace semantics, retains source bytes, and preserves existing/partial targets. It never auto-restores, deletes, or overwrites. Independent `ClassMngrFileControllerWorkspaceLifecycleTests` passed 1/1 (71 Qt cases), and `git diff --check` passed. Crash artifacts were simulated rather than produced by terminating a process; no Initial Setup-specific injected I/O failure test, Windows/Linux build, or full suite was run.

F1418's void Save compatibility remains appropriate: v2 repositories own checked local transactions, and ordinary FileController Save has no pending transaction to commit. The prior independent file and source-boundary reviews passed their assigned gates; schema-v0–v5 profiles remain unsupported, and `WorkspaceStore` publicly exposes `QSqlDatabase` without compile-time boundary enforcement. Batch 20 closeout docs and F1443 were pushed at `7ae16b9620cbd02d9f4a4187c45ce9f296760987` and the prior Phase 3 completion docs at `ae5e0a1ab18e2f9a402295c9df9da1fef3bcc38c`.

A post-closeout audit found an explicit remaining §3.3 deliverable: repository errors are often opaque `QString` diagnostics rather than stable categories plus diagnostics. Phase 3 was reopened; the previous Complete status was premature. Two independent scans and a bounded review accepted 20 ordered Batch 22 slices covering the shared error contract, workspace, and public repository families. F1444 adds the data-owned error type and SQL mapping; implementation and independent focused verification passed, and it is committed locally at `fef61c849b4f845ba89a008dcee697bc380895ce` pending the Batch 22 push. F1445 types public WorkspaceStore, schema-manager, file-operation, and ApplicationServices results; DataService converts back to legacy diagnostics, `ApplicationServices::saveDatabase()` stays void, and the frequently used `DatabaseTransaction` helper remains internal. F1445 is independently verified and committed locally at `0f9b8bf6f9165d51f53e3f46af616368a46bdba0` pending the Batch 22 push. F1446 types the public Teacher Import repository result by typed error kind and preserves `TeacherImportUseCaseError` through the Next apply port; the `applyUseCase` bridge has a named consumer and removal point. Focused verification passed, including direct DataService legacy diagnostic conversion. The InvalidRequest mapper is unreachable through the existing legacy plan adapter; the aggregate macOS wizard parity executable aborted, while six isolated parity routes passed and prior normal-access wizard-success evidence remains. F1446 is committed locally at `fe3edd1e4ff890eea1f1b57c9dc3b5afcd2cfae6` pending the Batch 22 push. F1447 TestingBlock/assignment implementation is independently verified: five focused CTests passed for repository categories, legacy conversion, assignment read/save ports, and layout clear; no full suite or other platform was run. Layout-clear failures preserve diagnostics, remain non-recoverable, and leave rows intact. The legacy-boundary test covers write diagnostics, not read failures. F1447 is committed locally at ba685fbbc69d6b8564d2896671cd82ee3a0810ed pending the Batch 22 push. F1448 ClassRepository implementation and independent verification passed. All fallible public methods now use RepositoryResult/RepositoryStatus; the custom class lookup result is removed, no-row lookups map to NotFound, malformed IDs map to Validation, and positive missing-ID update/delete operations remain successful no-ops. Legacy boundaries preserve their diagnostic strings; direct ports propagate repository codes while retaining their recoverability or source-failure contracts. Nine focused CTests and four isolated ClassTransfer selectors passed, along with the new Validation propagation selector. The broad ClassTransfer test reproduced the known F1326 baseline failure (419 passed, one failed); no full suite or other platform was run. F1448 is committed locally at 28cd7f39def7cc701e02cd8b488a7f21505fc745 pending the Batch 22 push. F1449 TestingClassRepository implementation is active under the Heavy route. Main accepted precise repository category mapping, parent-versus-subtype distinctions, and legacy diagnostic preservation; duplicate-slot Conflict uses SQLite extended error code 2067 without parsing diagnostic text. Two additional surfaces, `DocumentCatalog` and DataService compatibility conversion, are reserved for Batch 23 discovery when F1462 begins. The current tracker and Phase 3 plan record this queue.


## 2026-10-24 — F1449 TestingClassRepository verified

F1449 typed all fallible `TestingClassRepository` APIs, removed the custom
detailed failure types, and preserved legacy diagnostics through DataService
and ScheduleService adapters. Its direct ports map repository codes while
retaining their recoverability and no-fallback policies. Duplicate assignment
slots become Conflict only for SQLite native extended code 2067; trigger and
foreign-key failures remain Technical. Generated-ID range Validation carries
explicit nonrecoverable metadata, while ordinary create Validation and slot
Conflict remain recoverable.

Independent macOS arm64 Qt 6.12.0 verification passed eight focused CTests
(repository 23 cases, DataService lifecycle 46, five direct ports 47 combined,
and TestingClassesPage persistence parity 5), all three page parity CTests
(Delete 3, Persistence 5, Cancel Failure 6), and ScheduleImport (96 cases, one
external-workbook case skipped because `CLASSMNGR_SCHEDULE_IMPORT_SAMPLE` was
unset). `git diff --check` passed. No full suite or other-platform build ran.
The executor's broad ScheduleWidget and TestingClassesPage runs had unresolved
current-run failures (SQLite driver/database-open errors and four roster UI
assertions); the independent Tester did not rerun them, and no same-revision
baseline was established. These are not classified as pre-existing.

F1449 is independently accepted with its exact-path commit pending; it will
remain local until Batch 22 closes. F1450 ClassInfoRepository is next after
the F1449 commit. Batch 23 discovery remains due when F1462 starts, with
`DocumentCatalog` and DataService compatibility conversion reserved for that
discovery. Phase 3 remains In Progress; its structured-error deliverable and
full exit gate are not yet complete.


## 2026-10-24 — F1449 committed; F1450 discovery started

F1449 is committed locally as `71424f7334399ec3735c23172e4627b3cefb0641`
and remains unpushed until Batch 22 closes. The worktree was clean at commit;
the branch is six commits ahead. F1450 ClassInfoRepository scope discovery is
now active under the Heavy route. Independent Explorer and Investigator
reviews are mapping its repository API, consumers, error categories, and
focused verification; implementation has not started. Batch 23 discovery
remains due when F1462 starts.


## 2026-10-24 — F1450 verified; local commit pending

F1450’s 51 fallible ClassInfoRepository APIs, visitor callbacks, and embedded
My Classes batch errors now use the shared structured contract; custom detailed
failures are removed and metrics accessors remain unchanged. Independent source
reviews found no remaining category, ID-width, transaction, or direct-port
mapping defect. Focused repository and direct-port checks passed; broader
consumer failures and timeouts remain documented in the Phase 3 progress log.

Durable decisions: error category and recoverability are separate, so callers
may annotate the same NotFound category with different recovery policy. Typed
qint64 identity paths must retain wide IDs; legacy int records must report an
unrepresentable stored ID instead of silently truncating it. Preserve the
singular RosterPrint orphan-data behavior separately from the batch reader’s
intentional suppression, and make test doubles implement the repository path
used by their adapter.

F1450 was committed locally as `bd03110d7de6a034db9f631099164d9562c2435b`;
it remains local until Batch 22 closes. Independent discovery accepted F1451
to cover every fallible `TeacherRepository` API, including nested batch-item
errors, legacy DataService/TeacherService conversions, and affected direct
ports. Keep caller-specific lookup, missing-row, batching/fallback, identity,
diagnostic, and recoverability behavior. Teacher deletion's transaction must
report rollback failure as Technical while retaining the primary failure.


## 2026-10-24 — F1451 verified; local commit pending

F1451 converted all public fallible `TeacherRepository` operations and nested
batch-item outcomes to `RepositoryResult`/`RepositoryStatus`. Legacy string
edges and direct ports preserve exact diagnostics and caller-specific
recoverability, missing-row, join, ordering, fallback, metrics, and ID-width
behavior. Delete now checks rollback failures.

Independent macOS focused verification passed 24 selected CTests. The repaired
schedule-import selector passed eight data cases, including readable teacher
IDs `-1` and `0`; the changed TeacherProfileReadPort CTest passed 1/1. The
broader ClassTransfer run had an unresolved fallback failure in the Executor
run and a no-screens Qt abort in the independent run. TeacherImport UI parity
aborted during bundle setup; the modified refresh selector passed in isolation.
No same-revision baseline, full suite, other-platform run, or injected rollback
failure was obtained.

Durable lesson: ID validity is caller-specific. Preserve documented sentinel
IDs such as `-1` and `0` where the existing schedule-import path accepts them;
do not apply a general positive-ID rule across repository projections.

## 2026-10-24 — F1452 verified and committed; F1453 started

F1451 is committed locally as `f8261f96cb57f2c7baf41941be2636f1014fd9a4`;
it remains unpushed until Batch 22 closes. F1452 GsTeamRepository is accepted
and committed locally as `4ccb5c8ceda848e4f09afcd41a958437939aca14`; it will
be pushed when Batch 22 closes. F1453 NativeEnglishTeacherRepository
discovery began. Batch 23 discovery remains due at F1462.

F1452's accepted classification keeps missing/duplicate names as Validation,
not Conflict: those are explicit save rules, and the schema has no matching
unique constraint. Positive stale updates are NotFound with the save port's
existing recoverability; SQL, cursor, transaction, and rollback failures are
Technical. Preserve the birthday cursor's raw diagnostic and do not add a
repository-level duplicate-row-ID rule that the application use case already
enforces.

Independent focused verification passed six CTests, including injected
rollback failure. Exact DataService/TeacherService conversion strings and the
birthday cursor diagnostic were source-reviewed without dedicated runtime
assertions; no full suite or other-platform build ran.


## 2026-10-25 — F1453 verified and committed; F1454 started

F1453 is committed locally as `78189be6fe288a1ac6e8fef8760c151edf687f20`;
it remains unpushed until Batch 22 closes. F1454 IntensiveSlotStateRepository
discovery has started under the Heavy route.

F1453 follows the same schema-evidence rule: duplicate names are Validation,
not Conflict because the table has no name uniqueness constraint. Keep empty
saves, skipped nonpositive deletes, missing-delete no-ops, and nonpositive
member IDs as insert requests. The birthday projection omits IDs and must not
gain persisted-ID validation; its raw cursor diagnostic remains unchanged.

F1453 independent macOS verification passed 12 focused CTests across
DataService, the three repository ports, StaffDirectory, Native English
application queries, and Teacher Import. Exact legacy errors, validation
codes, stale-update recovery, SQL/cursor failures, and field/order behavior
were exercised. Malformed-ID, raw birthday cursor message, no-op, and rollback
failure branches remain source-reviewed without direct runtime assertions.


## 2026-10-25 — F1454–F1462 committed; F1463 discovery active

F1454 is committed locally as `b362325f8a3d2f162a14e30c59ee171a52024e77`;
it remains unpushed until Batch 22 closes. F1455 RosterRepository discovery
is complete under the Heavy route; its scope is accepted, implementation and
independent verification are complete, and commit
`5cf27a6a7589eb19c0d859684b5e44f53b197c4e` is local and not pushed. F1456
CalendarEventRepository implementation and independent verification are
complete; commit `86667de56547273c8897198470e9c271a583035c` is local and not
pushed. F1457 SpeakingEvalRepository scope, implementation, and independent
verification are complete; commit `2ccba709122ae44a246302bdf8dab8d6a179e3cb`
is local and not pushed. F1458 ScheduleImportRepository implementation and
independent verification are complete; its scope is accepted and commit
`b968a9d2f93016ac03c1df9af8704ed5854ef2c2` is local and not pushed. F1459
ClassTransferRepository implementation and independent verification are
complete; its scope is accepted and commit
`12feaf380f2bc5368f3a709821a73a81b34d50fd` is local and not pushed. F1460
SettingsRepository implementation and independent verification are complete
and accepted; commit `46ffe1a8711ee5ec8cb997b5921868aab553ebce` is local and
not pushed. Its three operations return typed repository
results, operational failures remain Technical with existing diagnostics,
DataService and SettingsService retain QString compatibility boundaries, and
direct preference ports preserve fallback, warning, and best-effort policies.
Missing settings and empty batch saves remain successful; unrelated direct SQL
access to `app_settings` stays outside this slice. A fresh forced build of
ClassMngr and 23 focused test targets succeeded; 23 CTest suites passed.
Late cursor-fetch error handling is source-reviewed but was not injected by the
SQLite fixture. No full suite or other-platform build ran. F1461
PersonalDetailsRepository discovery is complete and scope is accepted:
surface repository read/save outcomes as typed results, retain Technical
diagnostics, keep missing-key defaults, atomic nine-key saves, field
conversions, and best-effort Zoom migration. Query failures formerly hidden as
defaults will be surfaced; active page ports stay unchanged. Independent
verification passed a fresh five-target build and 5/5 focused CTest suites;
the follow-up malformed-signature test rebuilt and passed (10 Qt cases).
`git diff --check` passed. No full suite or other-platform build ran. F1461 is
committed locally as `630260d30ec2c4df935c6dffd758d2cba2c7f071` and not
pushed. F1462 CampusRecordRepository implementation and independent
verification are complete and accepted; commit is pending. SQL/transaction
failures are Technical, invalid caller IDs InvalidInput, absent lookups/updates
NotFound, malformed stored/generated IDs Validation, and missing positive-ID
deletes remain successful. A fresh lifecycle rebuild passed; CTest passed 1/1
and direct QtTest passed 51 cases, including non-convertible persisted-ID
coverage. Malformed IDs through `getCampus()` and nonpositive generated IDs are
source-reviewed only; no full suite or other-platform build ran. F1462 is
committed locally as `9228864cbb40393bd84515ab06d02ca8c2d758ac` and not
pushed. F1463 CampusJsonRepository implementation and independent verification
are complete and accepted; commit is pending. Typed point reads distinguish
absence from Technical I/O and Validation JSON failures; writes use shared
repository errors and preserve create Conflict. Bulk directory loads remain
best-effort because vector-only consumers intentionally skip
malformed/unreadable records; the selected-record port propagates point-read
errors. The repaired four-target build passed 6/6 CTest cases and 68 Qt cases;
the prior eight-target run passed 10/10 CTest cases and 93 Qt cases, including
bulk-list adapters. `git diff --check` passed. Short-write/commit failures are
source-reviewed only because QSaveFile lacks a deterministic test seam. No full
suite or other-platform build ran. The scheduled Batch23 scan found no
additional eligible repository candidate.
The scheduled Batch23 discovery completed through independent Explorer and
Investigator scans. No new eligible repository candidate was accepted:
DataService conversions stay inside the queued campus slices as legacy
compatibility, and DocumentCatalog, ResourcePackManager, and FeatureService are
outside §3.3's repository scope. The final exit-gate audit can reconsider only
if new evidence changes that boundary.

F1454 converts the two IntensiveSlotStateRepository fallible APIs and keeps
all current repository errors Technical. Input validation stays in the typed
Next save port. Preserve empty successful loads, absent-row default deletes,
upsert collisions as success, raw unfamiliar values, and ordered results.
The repository has no IDs or transactions; DataService and ScheduleService
remain legacy string boundaries, and read/save ports keep their distinct
recoverability policies. Schedule Import writes the table through a separate
transactional path and remains outside this slice.

Independent macOS verification passed five focused CTests: repository,
DataService lifecycle, read/save ports, and ScheduleWidget. SQL and terminal
cursor errors remain Technical, exact diagnostic conversions pass, and the
direct ports retain their differing recoverability. Upsert collision,
ordering, and raw unfamiliar values were source-compared as unchanged. No full
suite or other-platform build ran.

F1456 preserves CalendarEventRepository's tolerant stored date/time reads,
empty-batch success, no-op deletes, missing-event sentinels, and nonpositive
save IDs as inserts. Invalid requests are InvalidInput, missing lookups and
positive-ID updates are NotFound, and SQL/cursor/transaction failures are
Technical. The schema provides no Conflict case; no new persisted-data
Validation rule is accepted. The terminal cursor check and checked rollback
are in scope. A fresh macOS build passed four focused CTests (4/4), including
24 repository cases and 81 calendar-port cases. Missing-delete no-op,
malformed stored dates, negative-ID save, and single-save transaction
start/commit cases remain source-reviewed only; no full suite or other-platform
build ran.

F1457 converts every fallible SpeakingEvalRepository API and its custom
missing-parent results to structured errors. Invalid caller preconditions are
InvalidInput; explicit missing parents are NotFound, while missing evaluations
remain successful empty reads. Fractional persisted row indexes rejected by a
reader are Validation, and typed ports should preserve that category without
changing their recovery policy. SQL, cursor, transaction, and rollback errors
are Technical; there is no repository Conflict case. Preserve legacy versus
detailed read behavior, SQL-NULL index differences, batch ordering/empty
semantics, callback behavior, and save normalization. Fresh build/test targets
passed for DataService lifecycle, Speaking Evaluation service, analytics, read
port, roster-score import, and save port. The save-port test passed 16/16 Qt
cases; the changed ClassesPage selector passed 3/3 while its aggregate target
remained incomplete after hanging without output. Rollback-failure
primary-diagnostic and direct streaming callback cases remain source-reviewed
only. No full suite or other-platform build ran.

F1455 converts every fallible public RosterRepository API and nested batch
failure. Caller preconditions are InvalidInput, stored content rejected by a
reader is Validation, and SQL, cursor, transaction, and rollback failures are
Technical; no Conflict category is introduced without concurrency semantics.
Preserve parent provenance and intentional successful-empty behavior, fix the
missing terminal cursor check, and check rollback while retaining the primary
diagnostic. A fresh macOS incremental Debug build succeeded; 22 focused CTests
passed 22/22. A broader ClassTransfer teacher-profile fallback assertion failed
outside this roster/export path, and the broad Classes Page offscreen target
timed out without a specific case; neither has a pre-change baseline. No full
suite or other-platform build ran.

F1458 structures failures from `preview`, legacy `apply`, and the active typed
apply while preserving typed policy and state details. Invalid requests map to
InvalidInput, malformed imported/persisted schedules to Validation, state
changed since review or schedule overlap to Conflict, and SQL/cursor/closed
database/transaction/rollback failures to Technical. Empty inventories and
default class-info values remain successful. Shared-table writers stay outside
this slice. Fresh build targets succeeded and five focused CTests passed 5/5;
four QtTest executables reported 216 passing cases, with one optional workbook
test skipped. Commit-failure rollback and rollback-failure injection remain
unverified; no full suite or other-platform build ran.

F1459 converts ClassTransferRepository failures while preserving the already
typed preview snapshot. Staged export errors and custom import failures retain
RepositoryError categories, diagnostics, and stage precedence. Invalid caller
choices are InvalidInput, missing export classes NotFound, malformed packages
and unsupported IDs Validation, stale targets and schedule overlap Conflict,
and SQL/cursor/transaction failures Technical. Keep export fallback/order,
wide teacher IDs and legacy projection, replacement/skip semantics, and
transaction atomicity. Other repository writers and JSON/schema version
boundaries stay outside this slice. Fresh affected-target build succeeded;
five of six focused CTests passed, with 420 cases passing in the integration
target before one unbaselined teacher-profile fallback UI failure. The other
five targets, including apply-port coverage, passed. Scalar fallback success,
malformed batch ordering recovery, export commit/rollback injection, and all
legacy conversion strings remain source-reviewed only; no full suite or
other-platform build ran.


## 2026-10-25 — Phase 3 complete after final gate audit

Batch 22 (F1444–F1463) is complete and pushed to `origin/Qt-Rewrite` at
implementation tip `ec66ccd9e398868b006cc7def8d68398cc400a26`. The branch and
remote tip matched with a clean worktree after the push. Batch 23 discovery
ran at the scheduled F1462 trigger; independent scans found no additional
eligible repository candidate.

The independent final v6 compatibility audit passed 123 QtTest entries with
zero failures or skips. It covered v6 creation/open/save, representative
schedule and teacher imports, save-as/export/copy/recovery/backups, and 48
v0–v5 rejection rows through schema, workspace, and startup routes. The
independent source-boundary scan found no DataService or SQL access in
`src/next`. `WorkspaceStore` publicly exposes `QSqlDatabase`, so that boundary
remains reviewed rather than compile-time enforced. Based on the documented
Phase 3 exit gate and this evidence, Phase 3 is accepted Complete.

Limits remain explicit: the full suite and Windows/Linux builds were not run;
imports used synthetic plans; v2 old-install save-as/export was not simulated
end to end; recovery artifacts were simulated; and selected QSaveFile,
cursor, and rollback-failure branches remain source-reviewed. F1459's broad
ClassTransfer UI target had 420 passing cases and one teacher-profile fallback
failure with no same-revision baseline. That failure is not labeled
pre-existing or attributed to F1459. See the Phase 3 progress log for the
slice-level evidence. Phase 4 is not started.

## 2026-10-25 — Phase 4 native resource matrix passed

After the user re-enabled Actions, the F1500 retry push started run 40224983452
on `Qt-Rewrite` at `277de9057168e67dc0b9ebc2e39719acc204a60f`. The independent
review accepted the complete macOS, Windows x64, and Linux x64 matrix. Each
platform passed the 193-file resource audit (187 SHA-256 checks, five QM files,
two QML keys); macOS CTest passed 3/3, and Windows/Linux passed 8/8. Windows
confirmed the real symlink containment fixture with no skip path.

Reusable lessons: exact-hash package sources need Git attributes that prevent
line-ending conversion; on Windows, `QFile::link` for a JSON fixture creates a
`.lnk` shortcut rather than a file symlink, so containment tests must create
and inspect a native symlink; and `std::int64_t` should be explicitly boxed as
`qlonglong` at the `QVariant` boundary for portable Qt builds. These fixes are
recorded in the Phase 4 plan and progress log. Phase 4 is Complete; Phase 5 is
the next planned phase.

## 2026-10-26 — Next runtime and page lifetime

`ApplicationRuntime` is Qt-free and uses the abstract workspace gateway. It is
composed even when no workspace is active so a closed state can still support
later create/open operations. Next `ResourceScope` values label ownership but
do not expire handles: page-scoped RAII handles stay with suspended pages,
feature handles are cleared on suspension, and release destroys the page and
its remaining handles.

F1509 stores the localized `DocumentCatalogProjection` in the Qt-free runtime.
`StartupReady` follows successful metadata loading and activation of the initial
page. A metadata failure can be recorded as `InitialPageReady` failure before
`ShellCreated`; successful or warning initial-page outcomes still require a
shell.

F1510 keeps the app updater in narrow shared targets, but defers updater and
network-manager construction until the first queued event-loop turn after
`StartupReady`, with a visible shell and active initial page. No resource-pack
update service is composed into startup.

## 2026-10-26 — F1511 shutdown ownership and retry

Shutdown now flushes settings, explicitly cancels the deferred startup update
request, and closes the workspace before final teardown. `UpdateService`
aborts its active reply and suppresses the cancellation outcome; the legacy
manual update path is unchanged. A settings-flush or workspace-close failure
leaves the bootstrap retryable. The shell vetoes close on failure, preserving
the runtime, gateway, session, page, and resources. On success, a queued
finalizer runs after `closeEvent`, releases the shell/page and startup resource
owners while `QApplication` is still alive, then requests quit. Repeated
shutdown does not rerun successful cleanup.

The Next composition currently instantiates no worker registry or external
automation object; the deferred updater is the only asynchronous shutdown job.
No empty registry or placeholder automation owner was added. Tests verify the
settings-flush call and ordering through an injected seam because
`SettingsManager::sync()` returns no QSettings status. Retry depends on the
bootstrap remaining alive; destruction of the whole bootstrap ends its object
ownership even if a workspace close still fails.


## 2026-10-26 — Phase 5 startup/bootstrap exit gate passed

Phase 5 is complete at implementation head
`6bbff54abc524723e23911d65130b1b198dde2b3`. The phase-specific startup,
workflow-isolation, packaged-smoke, and cross-platform resource-install gates
passed. `ClassMngrNext` stays splash-free and pack-free at startup, becomes
ready with catalog metadata only, and defers application updates until its
initial page is interactive. F1512 keeps dialog automation at the Qt
presentation/test boundary; shutdown retains retryable workspace close.

The full Linux and Windows Debug CTest suites did not pass (11 and 14 failures
or timeouts respectively). Linux startup performance passed; the Windows
120-second target timeout emitted startup metrics first. Windows had no Qt DLL
load failures after the CTest PATH fix. The separate DocumentCatalog source
test still expects the old member renamed by Phase 4, so it is a stale test
assertion rather than a Next startup failure. Keep these broad-suite results
visible; the Phase 5 behavior gate did not require a full-suite pass.

## 2026-10-26 — Phase 6 bounded windows

Keep a windowed table model's resident-row capacity fixed while it is in
windowed mode; a capacity change requires an explicit transition back to the
unwindowed state before selecting another bound. Keep feature persistence
separate from a resident window when its save path expects `rowCount()` and
`rowAt()` to enumerate the complete dataset. Exercise large logical data by
replacing bounded windows in place, and verify invalid replacements preserve
the current generation and indexes. The shared model bounds the supplied rows;
feature code still owns fetching each window and persisting the full source.

## 2026-10-26 — Phase 7A.3 teacher-entry acceptance

The v2 manual teacher-entry stage now calls the typed teacher-create use case
and writes through `WorkspaceStoreGateway`. It keeps initial setup pending,
preserves the recovery journal and original-profile backup, and leaves recent
history untouched until the full setup workflow completes. If an existing
teacher allows the entry stage to be skipped, only a genuinely blank form may
be skipped; optional-only user input stays visible and actionable.

The legacy `shared_validation.cpp` translation unit combined name checks with
color, filename, and schedule helpers. Reusing the existing teacher validator
in Next pulled those unrelated implementations into the Next link closure.
Isolate the name checks in their own Domain translation unit and move
`StudentNameUtils` into a small shared QtCore target so both legacy and Next
reuse the same implementation without adding broad Core dependencies. Keep
the source-owner and link-boundary assertions alongside this split.

The slice passed focused behavioral, persistence, localization/theme, and
dependency checks. The Phase 7 screenshot/reference and memory evidence remain
open, and the legacy wizard parity test still aborts in the macOS Qt bundle
setup before reaching an assertion; do not describe those gates as passed.

## 2026-10-29 — Roster preview capture integrity

For output previews, a successful PDF render does not prove that the visible
capture contains the same page. Keep an independent PDF raster for comparison,
assert expected PDF text, reject a white page, and compare the saved screenshot
region to the rendered page. This caught and now prevents blank preview captures
from being accepted. The earlier blank observation could not be reproduced, so
its cause remains unknown rather than being attributed to a production defect.

## 2026-10-29 — Speaking evaluation residency and switching

Keep a large evaluation feature compact by retaining class summaries while
loading one fixed 25×11 matrix at a time. Track dirty cells by changed
coordinates instead of retaining a second full baseline matrix. Test the Save
choice during switching as well as cancel/discard: successful saves must finish
before activation changes, and failures must preserve the original selection,
matrix, and dirty state for retry.

## 2026-10-29 — Speaking Evaluation AI comment boundary

Keep class analytics in candidate #27. Candidate #39 adds single-student and
batch AI-assisted comments without duplicating the analytics screen. Redact
student names before copying a prompt to the configured external HTTPS site,
then restore names locally when applying the response; do not send requests to
a hosted AI API. Cap a batch at the Legacy 25 evaluation rows and review/apply
through the existing evaluation matrix undo, dirty-state, and save path.

## 2026-10-29 — Speaking-evaluation report output ownership

Keep report context behind a path-scoped WorkspaceStore port and resolve
templates through the Next resource catalog before creating report dialogs.
Stage PDFs, PowerPoint inputs, and ZIP output in operation-scoped directories
and verify cleanup after success, failure, and cancellation. A report preview
capture should be checked against its generated PDF and expected text; a
successful render alone does not prove that the visible preview is correct.
Qt standard dialog buttons can bypass the application translation catalogue,
so assert visible Korean labels for Save, Print, Save As, and Close actions.

## 2026-10-29 — Separate diagnostic memory collection from release gates

Keep the Phase 7 Windows startup collector diagnostic and inspect its manifest,
metrics, and validator output after the hosted run. A workflow can report
success while a non-gating collector prerequisite fails; require the expected
artifact and successful validator before claiming evidence. Keep the numeric
Windows working-set threshold in Phase 9; five startup samples across each
Phase 7 scenario do not establish that threshold.

## 2026-10-29 — Keep WorkspaceStore fixture targets narrow

Standalone WorkspaceStore fixture tests need explicit ScheduleImportRules,
workspace-domain, and inactive-profiler compatibility dependencies. The shared
test finalizer can otherwise hide those links by adding the broad Legacy
Runtime closure. Reuse one compiled profiler shim owner and assert the final
link command contains one WorkspaceStore archive without Legacy Runtime or
Calendar libraries.

## 2026-10-29 — Campus Directory data and edit boundaries

The normal Legacy Campus Dashboard reads campus JSON from a mounted resource
pack, where `QSaveFile` cannot persist edits. Earlier releases stored campus
overrides under the exact process-relative `data/campuses` directory. In Next,
keep the installed catalog read-only, persist overrides in app data, and only
try that one known legacy location for migration; do not guess among other
roots. Campus edit capability stays local to Campus Dashboard routes, while
the shared permission gate remains separate. Campus Staff directories are
workspace data already covered by #17–#19, not campus-record children.

When a shared resource loader caches decoded images, the requested resolution
must be part of cache identity (or bounded decoding must happen after a
separate full-resolution cache lookup). A bounded request must not make a later
unbounded request return a smaller image, and the reverse order must preserve
the requested bound.

Initial Setup schedule import can use the existing path-scoped adapter: its
use case commits through its own WorkspaceStore, while the active setup session
can still observe the rows. Verify failed imports preserve recovery journal
and original-profile backup contents, then verify durability with a fresh-store
reopen; do not add a generic Gateway save call after that committed operation.

Keep the Next document catalog as metadata-only navigation: emit a typed
DocumentId selection from a dedicated tree, keep it out of page history, and
let the viewer own PDF loading and release. The projection refresh should
preserve the selected ID when the locale changes.

## 2026-11-09 — Phase 8 Linux link closure and parity evidence

The Phase 8 Linux link issue was broader than Runtime/WorkspaceStore: the
DomainArchive, SubPrepShared, and CalendarUi archives can participate in the
same cyclic closure. Keep the existing CMake RESCAN group and unsupported-linker
direct order explicit, and add that closure only to test targets that expose a
real link failure. A clean Linux build can also encounter read-only ccache and
ignored generated resource/output collisions; use `CCACHE_DISABLE=1` and isolate
generated directories without altering tracked baselines.

Qt Core 6.12 plus QtPdf 6.14 is valid within the Qt 6.12 release composition;
future Phase 8 evidence must not downgrade those captures to smoke-only on that
basis. Same-host Linux parity is strong evidence, but it does not close the
cross-platform gate while Windows/macOS captures and a green/accepted baseline
classification remain outstanding. CTest failure visibility must remain intact:
record the 619-test result (602 pass, 14 fail, 3 timeout) instead of weakening
the suite or hiding failures.

## 2026-11-12 — Windows clean-candidate path and timeout

MSVC C1083 can report an invalid compiler-generated file when the computed
object path exceeds the toolchain's path limit. Shortening a long test source
filename reduced that path while preserving the target, CTest identity, and
test body. Do not force CMake's shared `SHORT` intermediate directory strategy
when CMake reports target collisions; keep the normal strategy and remove only
the redundant workflow timeout override so the recorder supplies its Windows
240-second default. The clean candidate then passed all 618 CTests and required
Windows output captures without suppressing warnings or weakening assertions.

### Phase 8 Windows test fixture transactions and system-font checks — 2026-11-12

File-backed SQLite tests that seed thousands of rows individually can spend
minutes in autocommit overhead on Windows. Batch fixture inserts in explicit
transactions while retaining the same rows, assertions, and production path;
profile the setup before changing timeouts. Target-only hosted timeout logs do
not identify the in-flight test slot, so use focused QtTest traces for local
cause attribution and report the hosted limitation separately.

Windows system-font availability checks require Qt's native Windows platform
backend. The offscreen backend did not enumerate Segoe UI on the local Windows
host; keep other platforms on their existing offscreen test environment.
Family availability and configured font chains do not establish PDF rendering.


## 2026-11-13 — GitHub workflow follow-up

Qt PDF output may name the regular Pretendard variable-font face as
PretendardVariable and the 700-weight face as PretendardVariable700wght,
without explicit Regular/Bold suffixes. Test the normalized names the PDF
writer emits while retaining separate regular and bold face checks.

The Windows baseline failure timed out one aggregate CTest executable after
240 seconds. That test target includes child-process guards up to 180 seconds;
its outer limit must leave room for those guards and preceding slots to report
specific failures. The hosted log did not identify the current in-flight slot,
so the target-specific timeout adjustment is not evidence of a Windows pass.


## 2026-11-14 — Phase 8/8a gate attempt

The final clean candidate was `f6b258f1bbb010ec0b7847f81827fd0409832888`
(tree `65239452d50f917b5817e8e34682e2da731224d5`). The full macOS run before
the five fixes was 613/620. Focused reruns confirm #243, #244, #259, and #330
now pass; #326, #339, and #620 remain reproducible capture-test SEGFAULTs.
Crash reports locate `EXC_BAD_ACCESS` in Qt stylesheet/StyleChange paths, but
do not establish cause. Keep those failures visible and diagnose from the
focused report at `/private/tmp/phase8-8a-macos-ctest-final-rerun.junit.xml`.

C53 is pixel-identical across 17 pages with unchanged font resource
provenance. The universal Release DMG and package verification passed, as did
the 13 package-verifier tests. Linux/Windows could not run because auto-review
rejected uploading the source to the public repository without explicit
authorization. No remote branch, PR, workflow, or ref changed. The next step
requires authorization for candidate `f6b258f` to be uploaded to
`papercutter0324/ClassMngr-cpp` on a draft PR against `Qt-Rewrite`.


## 2026-11-15 — Local Windows Debug build and full CTest

The Debug build failure came from an existing generated resource directory
whose manifest was missing; the folder was preserved, and the resource catalog
was regenerated in the standard build tree. The later full local Debug build
passed. The standalone Sub Prep capture's missing PDF text was traced to its
omitting the app's bundled-font registration; the test harness now retains
those registrations and preserves the existing PDF checks. Two one-second
Bootstrap test sleeps now wait on the same save/failure outcomes with the same
one-second bounds. The full serial CTest suite passed 618/618 in 1,047.99s.
All 19 tests over 10s were reviewed; the long startup, PDF, integration, and
visual-capture jobs are proportionate, and only the fixed Bootstrap delays
showed a small safe reduction. Linux/macOS runtime tests were not available on
this Windows host; Phase 8/8a remain open.


## 2026-11-25 — Phase 10 Linux continuation

- Current-source visual captures are only decision-ready when both Legacy and Next use their production fonts and the artifact binds source, fixture, font, toolchain, executable, and image hashes. The My Classes capture harness now registers the production font setup.
- In My Classes, a cleared but visible empty QLabel still occupied layout height; hide the transient status when empty and show it only for actual status messages. Qt's QTabBar also elided a valid Korean grade code; preserve the complete label and retain scroll controls.
- For schedule displays, keep ordinary class rows compact, but derive plain Testing assignment height from the actual translated wrapped text and current column width. Use the existing full translated catalog message rather than concatenating a raw localized prefix.
- Schedule Import readiness already carries a deterministic first typed overlap. Carry that pair through the validation error and format it in the review UI instead of recomputing it. A clipped compact preview still needs full tooltip and accessibility values.

These decisions preserve Apply gating and imported data while making the relevant information visible or accessible. Cross-platform confirmation remains open.


## 2026-11-25 — Phase 10 publication boundary

Publishing the verified Linux candidate work as one commit does not close Phase 10. Keep Candidate 4's disposition, Candidate 11's installed-runtime work, cross-platform evidence, and Candidates 15–20 open. Stage the reviewed tracked paths only; generated captures and build trees remain ignored artifacts.

## 2026-11-26 — Phase 10 Windows native follow-up limits

For Qt Widgets UI Automation on Windows, the accepted main-shell AutomationId
is `QApplication.classMngrNextApplicationShell`; matching only the Qt
`objectName` without its provider prefix can cause a false timeout. Avoid
PowerShell parameter names that collide case-insensitively with automatic
variables such as `$PID`; use an explicit name like `TargetProcessId`.

Treat a Windows-QPA QtTest pass as platform-backend evidence, not a UIA or
native-input pass. Do not run tests that replace the shared clipboard. Do not
open the Windows print route when it enumerates the user's default printer, or
launch Office, installers, browser, or Explorer when the test cannot bind and
clean up the exact process/window. Record these gates as open when isolation
does not provide a safe route.

## 2026-11-27 — Phase 10 Candidate 38 capture fonts

Synthetic Qt page-capture fixtures need the same packaged font registration and locale-specific family ordering as production before visual review. Check Latin and Hangul glyph coverage and restore shared QApplication state after each locale/theme capture. A default-sandbox packaged-resource access failure may require a reviewed-access rerun; attribute that limitation to the execution context unless a product failure is reproduced. Candidate 38 required only a fixture correction, not production changes.

## 2026-12-02 — Phase 10 macOS Preferences sizing and runtime evidence

The macOS Preferences capture showed the shared roster controls clipped at the
fixed Windows-sized 680x620 dialog. Keep the font/style fit assertion and
derive the Mac window minimum from its content after retranslation; preserve the
Windows geometry. Review parent containment as well as control height so a
passing height check cannot hide a clipped group. A universal binary's
x86_64 slice does not prove translated execution: this host rejected
`arch -x86_64 /usr/bin/true` with `Bad CPU type`. A successful Computer Use app
inventory also does not prove native UI access when subsequent app-surface
calls time out before launch or input.
