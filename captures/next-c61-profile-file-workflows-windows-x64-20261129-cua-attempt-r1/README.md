# C61 Computer Use attempt r1

Task ID: P10-C61-WIN64-PROFILE-DIALOGS

A fresh en_US/light disposable workspace copy and package-local `CLASSMNGR_SETTINGS_ROOT` were prepared under this attempt root. The source and copy both hash to `dadd8dcfb7abbbb291e5975286413cf1c489c793c8e640d33c181112df38835f` (622,592 bytes).

Computer Use `listWindows()` returned no `ClassMngrNext` window before or after the explicit `.exe` launch attempt. `cua.computer.launch_app()` returned exactly: `Computer Use app approval timed out`. No screenshot-backed CUA window was available and no UI input or file-dialog acceptance occurred. The environment-isolated process started for this attempt was terminated by its exact task-created PID (35920). No output profile was created. The app registry subtree `HKCU\Software\PaperCloud\ClassMngr` was absent before and after.

See `computer-use-attempt.json`, `launch.json`, and `preflight.json` for the observed inventory, launch result, environment, process cleanup, and hashes. This attempt does not change or replace the earlier `-final/` partial package.