# Current Slice Batches

## Active batch - Phase 10 supplemental Windows x64 (Candidates 57-76)

| Slice | Status and scope / next action |
| --- | --- |
| Candidate 61 - Windows profile file dialogs (Qt widget backend) | Deferred by user to the Phase 10 exit gate; unaccepted. Open cancel/open and focused tests are verified. Save As, Export, and interrupted recovery still require live production-app evidence. Computer Use did not expose a targetable app; the default current-source build failed at `ZERO_CHECK`/FileTracker `E_ACCESSDENIED`, while the elevated retry is incomplete. Existing executable provenance and C61 package checksum/index mismatches remain unresolved; see the Phase 10 progress log. |
| Candidate 62 - Windows signature-image picker | Deferred by user to the Phase 10 exit gate; unaccepted. Default current-source build failed at `ZERO_CHECK`/FileTracker `E_ACCESSDENIED`; elevated build log is incomplete and existing executables have unverified provenance. No UIA or picker workflow evidence was produced. Live Legacy/Next picker interaction and persistence remain required; see the Phase 10 progress log. |
| Candidate 63 - Windows Teacher Birthday popup | Deferred by user to the Phase 10 exit gate; unaccepted. Offscreen tests/captures can review dialog content and layout, but actual Windows screen placement remains unverified. |
| Candidate 64 - Schedule long-entry hover and row order | Accepted on scoped offscreen criteria. Focused C64 test passed 3/3 (exit 0). The full SchedulePage executable reported 17 passed/2 failed (exit 2) on `plainTestingAssignmentRowsFitAndResizeWithAvailableWidth` and `qtFontFamilyAdapterComposesScheduleFallbackByPlatform`; no pre-change baseline proves attribution. See the [C64 evidence package](../../captures/next-c64-schedule-hover-order-windows-x64-20261130/README.md). |
| Candidate 65 - Schedule Import review accessibility | Accepted on scoped Legacy/Next accessibility criteria. Focused tests passed 3/3 each (exit 0); full Legacy passed 62/62 (exit 0). Full Next reported 17 passed/2 failed (exit 2) on `timeoutAndCanceledLateParseResultsAreDiscarded` and `bootstrapScheduleImportUsesSessionGatewayAndRejectsUnavailableGateway`; no pre-change baseline establishes their cause, so the failures remain unresolved. See the [C65 evidence package](../../captures/next-c65-schedule-import-accessibility-windows-x64-20261130/README.md). |
| Candidate 66 - Legacy Sub Prep PDF copy/search | Current - Verify correctness, including used tab-delimited fields. |
| Candidate 67 - Windows native printing | Queued - Verify print workflow and settings on a controlled destination. |
| Candidate 68 - Speaking Evaluation PowerPoint handoff | Queued - Verify Office/COM handoff behavior. |
| Candidate 69 - Updater installer process | Queued - Verify launch, exit, and failure behavior. |
| Candidate 70 - Windows browser/Explorer handlers | Queued - Verify real URL and folder handlers. |
| Candidate 71 - macOS universal x86_64 runtime | Queued - Verify x86_64 execution; current runtime evidence is ARM64-only. |
| Candidate 72 - Linux Phase 7 feature intake | Queued - Run focused intake; the older 8.7.13 result is not this intake. |
| Candidate 73 - Windows ARM64 native runtime | Queued - Verify native execution; current evidence is cross-build only. |
| Candidate 74 - App-wide Preferences cross-platform matrix | Queued - Extend beyond accepted Windows C45 evidence. |
| Candidate 75 - Calendar page-owned Preferences | Queued - Requalify cross-platform beyond Windows C33/C34. |
| Candidate 76 - Schedule page-owned Preferences | Queued - Requalify cross-platform beyond Windows C45/C51. |

At C75 start, continue discovery for remaining possible candidates after C76 and any other gaps, including the Schedule table header clipping observed in C56 English screenshots.
