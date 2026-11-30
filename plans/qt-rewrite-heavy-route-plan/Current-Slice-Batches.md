# Current Slice Batches

## Active batch - Phase 10 supplemental Windows x64 (Candidates 57-76)

| Slice | Status and scope / next action |
| --- | --- |
| Candidate 61 - Windows profile file dialogs (Qt widget backend) | Deferred by user to the end-of-phase exit gate; unaccepted. Open cancel/open and focused tests are verified. Save As, Export, and interrupted recovery still require live production-app evidence before Phase 10 can complete. Computer Use timed out. The default current-source build failed before compilation at `ZERO_CHECK`; an elevated retry passed `ZERO_CHECK` and compiled several libraries, then ended during workspace-store compilation without an exit record. Cause remains unconfirmed; see the Phase 10 progress log. Existing C61 package checksum/index mismatches remain unresolved. |
| Candidate 62 - Windows signature-image picker | Current - Verify picker interaction and persistence. |
| Candidate 63 - Windows Teacher Birthday popup | Queued - Verify interaction and placement. |
| Candidate 64 - Schedule long-entry hover and row order | Queued - Compare hover/accessibility behavior and row ordering. |
| Candidate 65 - Schedule Import review accessibility | Queued - Verify review tooltip and keyboard accessibility. |
| Candidate 66 - Legacy Sub Prep PDF copy/search | Queued - Verify correctness, including used tab-delimited fields. |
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
