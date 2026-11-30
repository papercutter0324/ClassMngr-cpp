# C61 live workflow verification run

Task ID: c61_live_workflows

## Outcome

Blocked before the interactive workflows. The staged app was launched once using an isolated ProcessStartInfo environment. Its executable path, PID, nonzero main-window handle, title, and settings root were recorded. The supported Computer Use runtime returned no ClassMngr Next window in either sky.list_windows() or sky.list_apps(); it exposed no Window object for screenshot capture or input. That isolated process was gracefully closed. No UI input was sent.

Save As: not attempted. Export: not attempted. Interrupted recovery: not attempted. No workflow screenshot was available. This is an observation/environment limitation, not a product pass or product failure.

## Focused retry on 2026-12-01

A fresh sky.list_apps()/sky.list_windows() observation in this worker runtime returned zero ClassMngr Next targets. The documented LaunchAppInput accepts only an app id or executable path and has no environment or argument field. A package-local GUI launcher was built to apply the isolated settings and user-data roots before starting the staged app. Calling sky.launch_app for that helper returned “Computer Use app approval timed out”; no child process or target window appeared. The staged app was not launched directly because the API cannot pass its isolated environment and it could open against ordinary user settings. No UI action was sent. See ui/retry-constraint.json. The parent agent reports its separate targetable app uses ordinary settings, which does not qualify an isolated workflow.

## Provenance and isolation

Checkout HEAD: 7748212c4742dd4a0244483d8ed30895847e18f7
Staged app: D:\Git\ClassMngr-cpp\build\windows-x64-ninja-debug\stage\bin\ClassMngrNext.exe
Staged executable SHA-256: 58fe7ecf73f0066be8dfd8b227ef58395de2c76331ec7aca99b3a7283a39f01c
Build output: D:\Git\ClassMngr-cpp\build\windows-x64-ninja-debug\ClassMngrNext.exe
Build output SHA-256: 58fe7ecf73f0066be8dfd8b227ef58395de2c76331ec7aca99b3a7283a39f01c
Staged runtime resources: 198/198 file hashes matched the Ninja generated resources, catalog, and translations.
PID from the isolated ProcessStartInfo launch: 34484
Settings root: D:\Git\ClassMngr-cpp\captures\next-c61-live-computer-use-20261130-r2\settings
Isolated APPDATA, LOCALAPPDATA, USERPROFILE, and HOME are recorded in runtime/launch.json.

The disposable profile copy remained byte-identical to the tracked source fixture after process close. The app-specific registry subtree remained absent. The output folder is empty. This attempt did not edit production source, tests, plans, or earlier C61 packages.

## Evidence

- runtime/preflight.json: source HEAD, staged and build executable hashes, fixture/settings paths.
- runtime/resource-provenance.json: staged runtime inventory and generated-source hash comparisons.
- runtime/launch.json: process identity, isolated environment roots, settings hash, and registry check.
- runtime/final-isolation-check.json: final process, profile, output and registry status.
- runtime/isolated-launcher.cs and runtime/ClassMngrNextIsolatedLauncher.exe: temporary package-local launcher source and binary. The launcher itself was not started; sky.launch_app approval timed out.
- ui/targetability.json: first Computer Use inventory, postconditions, skipped workflows, and closeout.
- ui/actions.jsonl: observation-only record.
- ui/retry-constraint.json: focused retry, supported launch API constraint, and timeout result.

This attempt does not qualify C61. Fresh workflow screenshots and output hashes were unavailable because the supported Computer Use runtime did not return an isolated targetable window.
