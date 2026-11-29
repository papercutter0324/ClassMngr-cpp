# C61 Windows x64 profile workflow evidence

**Task ID:** `P10-C61-WIN64-PROFILE-DIALOGS`  
**Status:** Partial candidate; the required four Next workflows are not all qualified.  
**Source HEAD:** `5ff680466b16ad13e54fbf4221e7805cd37b6ad8`.

This package preserves accepted Open evidence and focused test results, plus the final live Save As inspection. It does not claim successful Save As, Export, interrupted recovery, or completion of C61.

## Windows dialog backend

The live dialogs were Qt widget dialogs (`Qt6120dQWindowIcon`; titles included "Open Teacher Profile" and "Save Teacher Profile"). Current source selects the native backend only on macOS and applies `DontUseNativeDialog` on Windows. This evidence makes no native Windows common-dialog or pixel-parity claim.

## Build and tests

The standard `build/windows-x64-debug` tree was used. The app/resource and focused dialog/Open/Save As/Export targets were built in the initial build; the app executable SHA-256 is `eeff0bd5b5d62600484a5c2134f9b1b2be8d718a10578b86490ee21869544d64`. After the recovery-flow test repair, `ClassMngrNextWorkspaceInterruptedRecoveryFlowTests` was rebuilt; its build exit code was 0. See `build/logs/` for raw build logs and `build/provenance/resource-stage-provenance.json` for the runtime stage audit (199 records, 192 assets, five translations, 200 stage files, zero source/stage mismatches). The full runtime stage and executable are not bundled; the provenance paths are historical acquisition paths from the preserved first-attempt package.

The final selected CTest run passed **7/7**: #260 `ClassMngrNextFileDialogContractTests`, #261 `ClassMngrNextFileDialogPresenterTests`, #321 `ClassMngrNextWorkspaceOpenFlowTests`, #322 `ClassMngrNextWorkspaceInterruptedRecoveryFlowTests`, #323 `ClassMngrNextWorkspaceSaveAsFlowTests`, #324 `ClassMngrNextWorkspaceExportFlowTests`, and #616 `ClassMngrFileControllerWorkspaceLifecycleTests`. The final log is `build/logs/ctest-focused-final.log`; this is a focused result, not a full-suite pass. CTest #630 was not run and its fixed output directory was not touched.

The only C61 source edit is the authorized test-contract repair in `tests/next_workspace_interrupted_recovery_flow_tests.cpp`: two assertions now verify the typed `informativeTextSourceText` template and literal arguments supplied by the current recovery flow. This aligns tests with the committed presenter contract; no production code changed. `build/logs/ctest-before-repair.log` records the earlier 6/7 failure before that repair.

## Live workflow evidence

Open Cancel and successful Open were verified in the original isolated en_US/light run. The selected file was a disposable copy of the tracked large fixture; before/after hashes match the source fixture. Relevant screenshots, JSON sidecars, isolated INI, launch record, registry observation, and selected/cancel workspace copies are included under `ui/open/previous-run/` and `profiles/previous-open-*.tps`. Their source paths in `package-index.json` are historical paths into the preserved first-attempt root.

A fresh final-root Next process (PID 31688) was launched en_US/light with `CLASSMNGR_SETTINGS_ROOT` under this package and a disposable workspace copy. The live Save As dialog was verified as owned by that PID. UI Automation returned zero dialog descendants and no filename `ValuePattern`; `PrintWindow` captured the directory/list but not the filename row or Save button. `CopyFromScreen` failed with "The handle is invalid," and foreground activation returned false with foreground HWND `0x0`. One bounded Alt+N/WM_CHAR route did not expose a readable or visible filename value. No Save action or ambiguous Return was sent. The dialog and app were closed by PID/HWND-verified `WM_CLOSE`; the target output remained absent, the workspace hash remained identical to the source fixture, and the app-specific registry subtree remained absent. See `ui/save-as/ui-blocker.json`, `ui/save-as/actions.jsonl`, and the captured dialog images.

Export and interrupted recovery were not attempted after Save As stopped at the filename-verification boundary. This is an interaction/capture blocker, not evidence of a product defect. No live Legacy comparison or additional locale/theme dialog contexts were attempted.

## Isolation and preservation

The source fixture SHA-256 is `dadd8dcfb7abbbb291e5975286413cf1c489c793c8e640d33c181112df38835f` (622,592 bytes). The final-root source and active copies had the same hash before launch, and the active copy still matched after shutdown. Settings were written under this package's `settings/` root; `settings/PaperCloud/ClassMngr.ini` records the isolated en_US/light state. `HKCU\Software\PaperCloud\ClassMngr` was absent before the original accepted Open selection and remained absent after both runs. No restoration was needed.

The original partial evidence root was preserved unchanged; its `SHA256SUMS.txt` hash remains `65cbe6238d4887dedd90c98722bc074a099f923ef1c2b131000ca6c255a7aed5` (492 entries). This package does not alter C54 outputs or the fixed #630 output.

This package contains 65 files totaling 3,289,728 bytes (62 evidence artifacts plus README, index, and checksums). `package-index.json` maps local files and copied historical evidence to their sources and SHA-256 values. `SHA256SUMS.txt` covers every package file except itself exactly once.