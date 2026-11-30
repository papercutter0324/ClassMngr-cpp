# C62 live signature-image picker attempt

Task ID: `c62_live_picker_attempt`

## Outcome

Blocked before app launch. The CUA inventory showed a VS Code window and an installed Legacy app entry without a window; no targetable Next or Legacy window was available. No launch, UI input, screenshot, picker interaction, or persistence workflow was attempted.

The documented `sky.launch_app` input accepts an app identifier or executable path and cannot set process environment variables. Safe execution requires `CLASSMNGR_SETTINGS_ROOT` for settings and, for Next, an isolated `QStandardPaths::AppDataLocation` because campus data is stored there. Launching without these roots could use ordinary user settings/data, so the Tester stopped before launch. C62 remains blocked and unaccepted. Cancel, select, preview, and saved-profile persistence remain unobserved in both Legacy and Next.

## Build provenance

- Current repository HEAD during the Legacy build: `ccf00d748fe5a34b9e8c7ec1066699cc5dd2fcdd` (documentation-only C61 record commit; application source matches the preceding tested source HEAD).
- Legacy `ClassMngr` Debug target: first Ninja attempt exited 2 because MSVC standard headers such as `limits`, `type_traits`, and `utility` were unavailable in the shell environment. The retry initialized the VS x64 developer environment via `vcvars64.bat` and exited 0 at Ninja step 236/237, linking `build/windows-x64-ninja-debug/ClassMngr.exe`.
- Legacy executable SHA-256: `3bf452ed9faa3cfb0191a57f1560f0ac1db458954297ce5c4981339a9fd1562f`.
- Staged Next Debug runtime: `build/windows-x64-ninja-debug/stage/bin/ClassMngrNext.exe`, built from application source HEAD `7748212c4742dd4a0244483d8ed30895847e18f7`; executable SHA-256 `58fe7ecf73f0066be8dfd8b227ef58395de2c76331ec7aca99b3a7283a39f01c`. Qt runtime DLLs are colocated with the staged executable.

The six build log, metadata, and exit-code files are retained under [`build/logs`](build/logs/). No tests were run and no source files were changed for this attempt.
