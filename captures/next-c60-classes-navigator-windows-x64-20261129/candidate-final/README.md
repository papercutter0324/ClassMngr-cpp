# C60 Classes Navigator Windows x64 candidate evidence

Task: `P10-C60-CLASSES-NAVIGATOR-WIN64-CANDIDATE`  
Source revision at acquisition: `81e4c6e94248f91c8c7a456b818a3dd771964664` (`Qt-Rewrite`). No source or test files were changed for this candidate.

## Verified scope

The standard `build/windows-x64-debug` Debug build completed for the listed app, resource and four test targets. Focused CTests 307, 337, 349 and 609 passed (4/4, 12.04 s). The typed visibility preferences port test was included because it covers `active_schedule` and `all_classes` mapping. This is not a full-suite result. CTest 345 was not run; the fixed-output visual capture directory was not written by this candidate.

The production Next app was exercised on a disposable copy of the large Classes fixture. `Active Schedule` was observed as the default when the key was absent, changing to `All Classes` persisted `all_classes` through relaunch, and changing back persisted `active_schedule` through relaunch. Four production UI captures use isolated settings roots for en_US/ko_KR × light/dark; each capture has a unique `CLASSMNGR_SETTINGS_ROOT` verified from the child PEB, a saved INI, UIA state, and workspace DB snapshot. Images are 1298×947 pixels, captured from the PID-verified app HWND with `PrintWindow(flags=2)`. No native v1 or pixel parity claim is made.

Workspace seed caveat: the ko_KR-light visual-only run began from a disposable workspace copy with whole-file SHA-256 5fd8c5f5ba7248fabf37b14d002d11ff2e45274a25c0213d6f353b12021f5ff7, which differs from the source fixture. Its non-app_settings table fingerprints matched the source; its app_settings contained the expected all_classes scope. This context supports Korean language/theme and selected-scope appearance only, not a byte-identical workspace seed. The persistence proof comes from the separately recorded behavior run.

The source fixture hash was `dadd8dcfb7abbbb291e5975286413cf1c489c793c8e640d33c181112df38835f` at copy time and remained unchanged. Workspace clones are not bundled; their paths and before/after hashes are recorded. The data has 96 classes, 768 regular schedule rows, and zero classes without regular rows/nonempty regular times; therefore this fixture cannot visually demonstrate rows appearing or disappearing between the two scopes. Workspace table fingerprints for the Next persistence exercise differ only in `app_settings`.

The Legacy executable was available, and the Legacy Preferences → Navigation Bar controls were opened in en_US/light on a separate disposable clone. Screenshots show the initial `Active Schedule` and selected `All Classes` radio states. The script’s generic Close lookup matched three buttons and cleanup closed the process before a page-after-selection capture. The Legacy comparison is explicitly partial; the initial Classes page is preserved, no Legacy visual parity claim is made, and there is no native-v1 comparison.

## Build and runtime provenance

The C60 build used `build/windows-x64-debug`. The successful run built `ClassMngrNextResourcePackage`, `ClassMngrNext`, and the focused test executables; it generated 199 resource catalog records (192 direct and 7 generated). The standard app executable SHA-256 is `eeff0bd5b5d62600484a5c2134f9b1b2be8d718a10578b86490ee21869544d64`.

UI capture launched the already audited C59 retry-r5 runtime-stage executable; its SHA matches the C60 standard build executable. The C59 stage audit/install logs and provenance are included here. The C59 README explains that retry-r4 supplied retry-r5 and retry-r2/r4/r5 stage bytes were identical; the C60 process itself used retry-r5. Both an un-elevated FileTracker build attempt and a `TrackFileAccess=false` attempt failed with access denied; the same standard-folder build succeeded under the approved elevated execution. Raw logs are under `build/logs/`.

## Isolation and limits

`preflight.json` records that the normal process environment override was absent and the registry settings key was absent before execution. All Next launches used per-context INI roots; the Legacy comparison used its separate INI root. No registry writes were issued. The tracked source fixture was never edited. The original `ClassMngr.exe` was read-only and no app file dialogs were opened.

The package index maps copied evidence to acquisition paths and source hashes. `SHA256SUMS.txt` covers every package file except itself exactly once. Workspace databases are not bundled; the recorded SQLite snapshots and table hashes provide the relevant persistence evidence.
