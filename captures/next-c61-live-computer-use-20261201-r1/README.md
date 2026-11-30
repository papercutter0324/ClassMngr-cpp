# C61 live workflow replacement attempt

Task ID: c61_live_replacement

## Outcome

Blocked before launch by the isolation constraint. At 2026-12-01 00:23:00.919 +09:00, `sky.list_apps()` returned no app matching `ClassMngrNext`, and `sky.list_windows()` returned no matching Next window (0 matching app targets; 0 matching windows). No Next window was available to select.

The documented `@oai/sky` `LaunchAppInput` has only an `app` identifier/path and no environment or argument fields. The app reads `CLASSMNGR_SETTINGS_ROOT` at process startup for its isolated settings file; if unset, it constructs the default user QSettings location. The app also uses `QStandardPaths::AppDataLocation` for campus data. As the supported launch interface cannot establish the required isolated roots, no launch or UI input was attempted.

Save As: not attempted. Export: not attempted. Interrupted recovery: not attempted. No screenshot or workflow output was produced. This is a tool/isolation limitation, not a product pass or product failure. The scoped C61 exit gate remains open and C61 remains unaccepted.

## Provenance and method

- Checkout HEAD: `7748212c4742dd4a0244483d8ed30895847e18f7`.
- Staged app: `D:\Git\ClassMngr-cpp\build\windows-x64-ninja-debug\stage\bin\ClassMngrNext.exe`.
- Staged executable SHA-256: `58fe7ecf73f0066be8dfd8b227ef58395de2c76331ec7aca99b3a7283a39f01c`.
- Method: initialized `@oai/sky`, then called `sky.list_apps()` and `sky.list_windows()` and filtered returned objects for `ClassMngrNext`. Reviewed the Computer Use API `LaunchAppInput` schema and production settings-path implementation. No tests were run and no files outside this new attempt package were changed.
- Evidence: [targetability.json](ui/targetability.json), [preflight.json](runtime/preflight.json).

Previous C61 attempt directories were preserved.
