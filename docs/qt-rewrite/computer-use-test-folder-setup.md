# Windows Computer Use Test Folder Setup

This guide rebuilds a local Debug runtime for both `ClassMngrNext` and Legacy from a fresh checkout. Generated build artifacts, staged app files, launcher binaries, and profiles stay under ignored `build/computer-use-test/`. It does not create or supply user fixtures.

The tracked preset builds the two executables, but the `ClassMngrNextResourcePackage` target does not deploy the Qt runtime or create the complete Computer Use folder. This guide stages both executables, deploys Qt, installs the Next resources, copies Legacy resource packs, and builds isolated launcher wrappers from source included below.

## Prerequisites

Use an x64 Windows machine with:

- CMake 3.25 or newer, Ninja, Python 3, Git, and Visual Studio or Build Tools with the x64 MSVC compiler and Windows SDK.
- Qt 6.12 MSVC x64 with Qt Concurrent, Core, Gui, Widgets, Network, Pdf, PdfWidgets, PrintSupport, Sql, Qml, Quick, QuickControls2, QuickWidgets, LinguistTools, and Qt Test, plus Qt's `windeployqt` tool. Qt Test is required because this Debug configuration enables `BUILD_TESTING` and configure requires `Qt6::Test`.
- The .NET Framework 4 x64 C# compiler at `%WINDIR%\Microsoft.NET\Framework64\v4.0.30319\csc.exe` for the launcher wrappers.
- A Computer Use host that is already available to the machine. Installing this app runtime does not install or repair the host's native Computer Use pipe.

Open **x64 Native Tools PowerShell** (or an x64 Visual Studio Developer PowerShell) at the repository root. Set the Qt path below to the local kit directory. This process-level environment setting is used by CMake and is not persisted in Windows user settings.

```powershell
$ErrorActionPreference = 'Stop'
$repoRoot = (Get-Location).Path
if (-not (Test-Path -LiteralPath (Join-Path $repoRoot 'CMakeLists.txt'))) {
    throw 'Run this from the ClassMngr-cpp repository root.'
}

$repoRootFull = [IO.Path]::GetFullPath($repoRoot).TrimEnd('\') + '\'
$testRoot = [IO.Path]::GetFullPath((Join-Path $repoRoot 'build\computer-use-test')).TrimEnd('\')
if (-not $testRoot.StartsWith($repoRootFull, [StringComparison]::OrdinalIgnoreCase) -or
    [IO.Path]::GetFileName($testRoot) -cne 'computer-use-test') {
    throw 'The Computer Use output path is not the expected repository build folder.'
}
if (Test-Path -LiteralPath $testRoot) {
    throw "Output already exists at '$testRoot'. Inspect and preserve any profiles or fixtures before choosing a new clean checkout or moving that folder aside."
}

$qtPrefix = 'C:\path\to\Qt\6.12.0\msvc2022_64' # Replace with this machine's Qt MSVC x64 kit path.
if ($qtPrefix -like '*\path\to\*') { throw 'Set $qtPrefix to the local Qt MSVC x64 kit directory.' }
$env:QT_MSVC_X64_PREFIX = $qtPrefix
$qt6Config = Join-Path $qtPrefix 'lib\cmake\Qt6\Qt6Config.cmake'
$windeployqt = Join-Path $qtPrefix 'bin\windeployqt.exe'
$csc = Join-Path $env:WINDIR 'Microsoft.NET\Framework64\v4.0.30319\csc.exe'
foreach ($requiredPath in @($qt6Config, $windeployqt, $csc)) {
    if (-not (Test-Path -LiteralPath $requiredPath -PathType Leaf)) {
        throw "Required local tool or Qt file is missing: $requiredPath"
    }
}
foreach ($tool in @('cmake', 'ninja', 'python', 'git')) {
    if (-not (Get-Command $tool -ErrorAction SilentlyContinue)) { throw "Required command not found: $tool" }
}
if (-not $env:VCINSTALLDIR -or $env:VSCMD_ARG_TGT_ARCH -ne 'x64') {
    throw 'Open an x64 Visual Studio Developer PowerShell before configuring or deploying.'
}

$cmakeVersionLine = (& cmake --version | Select-Object -First 1)
if ($LASTEXITCODE -ne 0) { throw 'Unable to read the CMake version.' }
$cmakeVersion = [version]($cmakeVersionLine -replace '^cmake version ', '')
if ($cmakeVersion -lt [version]'3.25') { throw "CMake 3.25 or newer is required; found $cmakeVersion." }
$pythonVersionLine = (& python --version 2>&1 | Select-Object -First 1)
if ($LASTEXITCODE -ne 0 -or $pythonVersionLine -notmatch '^Python 3\.') { throw 'Python 3 is required.' }
```

The `windows-x64-ninja-debug` preset sets C++23, Debug, testing, Qt prefix, and Qt zlib fallback options ([`CMakePresets.json`](../../CMakePresets.json)). Its default binary directory is outside the Computer Use folder, so override it with `-B`:

```powershell
$buildDir = Join-Path $testRoot 'build'
cmake --preset windows-x64-ninja-debug -B $buildDir
if ($LASTEXITCODE -ne 0) { throw 'CMake configure failed.' }

cmake --build $buildDir --target ClassMngr ClassMngrNextResourcePackage --parallel 4
if ($LASTEXITCODE -ne 0) { throw 'App or Next resource build failed.' }
```

## Stage the apps and resources

Create the staging tree only after the output-root check above. The `ClassMngrNext` binary is configured to resolve `resources` relative to its executable directory ([`cmake/next_resources.cmake`](../../cmake/next_resources.cmake)). Install the Next resource component at both `next/resources` and `next/bin/resources`: the first preserves the package's sibling resource tree, while the second matches the executable's configured lookup path. The app and Qt runtime live in `next/bin`.

Legacy also looks for resource packs at `resources/resource-packs` beside its executable ([`src/core/resource_packs/resource_pack_manager.cpp`](../../src/core/resource_packs/resource_pack_manager.cpp)). Copy those generated packs into the Legacy runtime after building `ClassMngr`.

```powershell
$nextBuildExe = Join-Path $buildDir 'ClassMngrNext.exe'
$legacyBuildExe = Join-Path $buildDir 'ClassMngr.exe'
$resourcePackBuild = Join-Path $buildDir 'resource-packs'
foreach ($requiredPath in @($nextBuildExe, $legacyBuildExe, $resourcePackBuild)) {
    if (-not (Test-Path -LiteralPath $requiredPath)) { throw "Build output is missing: $requiredPath" }
}

$nextRoot = Join-Path $testRoot 'next'
$nextBin = Join-Path $nextRoot 'bin'
$legacyRoot = Join-Path $testRoot 'legacy'
$launcherRoot = Join-Path $testRoot 'launchers'
$profileRoot = Join-Path $testRoot 'profiles'
New-Item -ItemType Directory -Force -Path @(
    $nextBin,
    $legacyRoot,
    (Join-Path $launcherRoot 'next'),
    (Join-Path $launcherRoot 'legacy'),
    (Join-Path $profileRoot 'next'),
    (Join-Path $profileRoot 'legacy')
) | Out-Null

$nextExe = Join-Path $nextBin 'ClassMngrNext.exe'
$legacyExe = Join-Path $legacyRoot 'ClassMngr.exe'
Copy-Item -LiteralPath $nextBuildExe -Destination $nextExe
Copy-Item -LiteralPath $legacyBuildExe -Destination $legacyExe

cmake --install $buildDir --config Debug --prefix $nextRoot --component ClassMngrNextResources
if ($LASTEXITCODE -ne 0) { throw 'Installing Next resources beside the bin directory failed.' }
cmake --install $buildDir --config Debug --prefix $nextBin --component ClassMngrNextResources
if ($LASTEXITCODE -ne 0) { throw 'Installing Next resources beside the executable failed.' }

$legacyPackRoot = Join-Path $legacyRoot 'resources\resource-packs'
New-Item -ItemType Directory -Force -Path $legacyPackRoot | Out-Null
$packFiles = @(Get-ChildItem -LiteralPath $resourcePackBuild -File -Filter '*.rcc')
if ($packFiles.Count -eq 0) { throw 'No generated Legacy resource packs were found.' }
foreach ($packFile in $packFiles) {
    Copy-Item -LiteralPath $packFile.FullName -Destination $legacyPackRoot
}

# Deploy Qt 6.12 MSVC x64 Debug DLLs, plugins, QML modules, and compiler runtime.
& $windeployqt --debug --compiler-runtime --qmldir (Join-Path $repoRoot 'src\features\calendar\ui\qml') --dir $nextBin $nextExe
if ($LASTEXITCODE -ne 0) { throw 'Next windeployqt deployment failed.' }
& $windeployqt --debug --compiler-runtime --qmldir (Join-Path $repoRoot 'src\features\calendar\ui\qml') --dir $legacyRoot $legacyExe
if ($LASTEXITCODE -ne 0) { throw 'Legacy windeployqt deployment failed.' }
```

Both commands pass the tracked QML directory `src/features/calendar/ui/qml` to `--qmldir`, matching the repository's deployment scripts. `windeployqt` must exit successfully for each app, and the staged-file checks below must pass. The app binaries, Qt deployment trees, Next resource trees, and Legacy resource packs are generated from the current checkout; none are copied from the old ignored runtime.

## Build the isolated launcher wrappers

The wrapper source below is included because the previous source and build commands were under ignored `build/`. It derives the test root from its executable location, launches the matching staged app in its own directory, sets separate profile paths for the child process, writes `launch-record.json`, waits for input idle, and then waits for the child to exit. Its path checks are lexical checks; they do not prove that Qt or the application writes only inside the profile.

```powershell
$launcherSource = Join-Path $launcherRoot 'IsolatedLauncher.cs'
@'
using System;
using System.Diagnostics;
using System.IO;
using System.Text;

internal static class IsolatedLauncher
{
#if NEXT_APP
    private const string Variant = "next";
    private const string AppRelativePath = "next\\bin\\ClassMngrNext.exe";
#else
    private const string Variant = "legacy";
    private const string AppRelativePath = "legacy\\ClassMngr.exe";
#endif

    [STAThread]
    private static int Main()
    {
        string testRoot = Path.GetFullPath(Path.Combine(
            AppDomain.CurrentDomain.BaseDirectory,
            "..",
            ".."
        ));
        string profileRoot = Path.Combine(testRoot, "profiles", Variant);
        string settingsRoot = Path.Combine(profileRoot, "settings");
        string appDataRoot = Path.Combine(profileRoot, "appdata");
        string roamingAppData = Path.Combine(appDataRoot, "roaming");
        string localAppData = Path.Combine(appDataRoot, "local");
        string tempRoot = Path.Combine(profileRoot, "temp");
        string homeRoot = Path.Combine(profileRoot, "home");
        string appPath = Path.GetFullPath(Path.Combine(testRoot, AppRelativePath));
        string recordPath = Path.Combine(profileRoot, "launch-record.json");
        string errorPath = Path.Combine(profileRoot, "launcher-error.txt");

        try
        {
            EnsureInside(testRoot, profileRoot);
            EnsureInside(testRoot, appPath);
            Directory.CreateDirectory(settingsRoot);
            Directory.CreateDirectory(roamingAppData);
            Directory.CreateDirectory(localAppData);
            Directory.CreateDirectory(tempRoot);
            Directory.CreateDirectory(homeRoot);

            if (!File.Exists(appPath))
            {
                throw new FileNotFoundException("Staged application not found.", appPath);
            }

            ProcessStartInfo info = new ProcessStartInfo();
            info.FileName = appPath;
            info.WorkingDirectory = Path.GetDirectoryName(appPath);
            info.UseShellExecute = false;
            info.WindowStyle = ProcessWindowStyle.Normal;
            info.EnvironmentVariables["CLASSMNGR_SETTINGS_ROOT"] = settingsRoot;
            info.EnvironmentVariables["APPDATA"] = roamingAppData;
            info.EnvironmentVariables["LOCALAPPDATA"] = localAppData;
            info.EnvironmentVariables["TEMP"] = tempRoot;
            info.EnvironmentVariables["TMP"] = tempRoot;
            info.EnvironmentVariables["USERPROFILE"] = profileRoot;
            info.EnvironmentVariables["HOME"] = homeRoot;

            using (Process child = Process.Start(info))
            {
                if (child == null)
                {
                    throw new InvalidOperationException("Application process did not start.");
                }

                bool inputIdle = false;
                try
                {
                    inputIdle = child.WaitForInputIdle(20000);
                }
                catch (InvalidOperationException)
                {
                    // Some launch paths do not expose an input queue.
                }

                File.WriteAllText(
                    recordPath,
                    "{\n" +
                    "  \"variant\": \"" + Variant + "\",\n" +
                    "  \"launcherPid\": " + Process.GetCurrentProcess().Id + ",\n" +
                    "  \"childPid\": " + child.Id + ",\n" +
                    "  \"childExecutable\": \"" + EscapeJson(appPath) + "\",\n" +
                    "  \"childWorkingDirectory\": \"" + EscapeJson(info.WorkingDirectory) + "\",\n" +
                    "  \"inputIdleObserved\": " + (inputIdle ? "true" : "false") + ",\n" +
                    "  \"environment\": {\n" +
                    "    \"CLASSMNGR_SETTINGS_ROOT\": \"" + EscapeJson(settingsRoot) + "\",\n" +
                    "    \"APPDATA\": \"" + EscapeJson(roamingAppData) + "\",\n" +
                    "    \"LOCALAPPDATA\": \"" + EscapeJson(localAppData) + "\",\n" +
                    "    \"TEMP\": \"" + EscapeJson(tempRoot) + "\",\n" +
                    "    \"TMP\": \"" + EscapeJson(tempRoot) + "\",\n" +
                    "    \"USERPROFILE\": \"" + EscapeJson(profileRoot) + "\",\n" +
                    "    \"HOME\": \"" + EscapeJson(homeRoot) + "\"\n" +
                    "  }\n" +
                    "}\n",
                    new UTF8Encoding(false)
                );

                child.WaitForExit();
                return child.ExitCode;
            }
        }
        catch (Exception exception)
        {
            Directory.CreateDirectory(profileRoot);
            File.WriteAllText(errorPath, exception.ToString(), new UTF8Encoding(false));
            return 1;
        }
    }

    private static void EnsureInside(string root, string candidate)
    {
        string normalizedRoot = Path.GetFullPath(root).TrimEnd(Path.DirectorySeparatorChar) + Path.DirectorySeparatorChar;
        string normalizedCandidate = Path.GetFullPath(candidate);
        if (!normalizedCandidate.StartsWith(normalizedRoot, StringComparison.OrdinalIgnoreCase))
        {
            throw new InvalidOperationException("Resolved test path escaped the test folder.");
        }
    }

    private static string EscapeJson(string value)
    {
        return value.Replace("\\", "\\\\").Replace("\"", "\\\"");
    }
}
'@ | Set-Content -LiteralPath $launcherSource -Encoding ASCII

$nextLauncher = Join-Path $launcherRoot 'next\ClassMngrNextIsolatedLauncher.exe'
$legacyLauncher = Join-Path $launcherRoot 'legacy\ClassMngrLegacyIsolatedLauncher.exe'
& $csc /nologo /target:winexe /reference:System.dll /out:$nextLauncher /define:NEXT_APP $launcherSource
if ($LASTEXITCODE -ne 0) { throw 'Compiling the Next launcher failed.' }
& $csc /nologo /target:winexe /reference:System.dll /out:$legacyLauncher $launcherSource
if ($LASTEXITCODE -ne 0) { throw 'Compiling the Legacy launcher failed.' }
```

## Initialize and verify clean profiles

The two profiles use distinct settings, roaming/local AppData, temp, and home directories. The launcher creates them on launch too; create them in advance so their clean initial state can be checked before using Computer Use.

```powershell
foreach ($variant in @('next', 'legacy')) {
    $profile = Join-Path $profileRoot $variant
    foreach ($relativeDirectory in @(
        'settings', 'appdata\roaming', 'appdata\local', 'temp', 'home'
    )) {
        New-Item -ItemType Directory -Force -Path (Join-Path $profile $relativeDirectory) | Out-Null
    }
}

$checks = @(
    [pscustomobject]@{
        Root = $nextBin
        Files = @(
            'ClassMngrNext.exe', 'Qt6Cored.dll', 'Qt6Guid.dll', 'Qt6Quickd.dll',
            'platforms\qwindowsd.dll', 'qml\QtQuick\qmldir', 'resources\resource-catalog.json'
        )
    },
    [pscustomobject]@{
        Root = $nextRoot
        Files = @('resources\resource-catalog.json')
    },
    [pscustomobject]@{
        Root = $legacyRoot
        Files = @(
            'ClassMngr.exe', 'Qt6Cored.dll', 'Qt6Guid.dll', 'Qt6Widgetsd.dll',
            'platforms\qwindowsd.dll', 'qml\QtQuick\qmldir',
            'resources\resource-packs\campuses.rcc',
            'resources\resource-packs\documents.rcc',
            'resources\resource-packs\files.rcc',
            'resources\resource-packs\images.rcc',
            'resources\resource-packs\templates.rcc'
        )
    }
)
foreach ($check in $checks) {
    foreach ($relativeFile in $check.Files) {
        $path = Join-Path $check.Root $relativeFile
        if (-not (Test-Path -LiteralPath $path -PathType Leaf)) { throw "Required staged file is missing: $path" }
    }
    $dlls = @(Get-ChildItem -LiteralPath $check.Root -Recurse -File -Filter '*.dll')
    if ($dlls.Count -eq 0) { throw "No deployed DLLs found under $($check.Root)." }
    $emptyDlls = @($dlls | Where-Object { $_.Length -eq 0 })
    if ($emptyDlls.Count -gt 0) { throw "Empty DLL found under $($check.Root): $($emptyDlls[0].FullName)" }
}
foreach ($launcher in @($nextLauncher, $legacyLauncher)) {
    if (-not (Test-Path -LiteralPath $launcher -PathType Leaf)) { throw "Launcher is missing: $launcher" }
}
foreach ($profile in @((Join-Path $profileRoot 'next'), (Join-Path $profileRoot 'legacy'))) {
    $profileFiles = @(Get-ChildItem -LiteralPath $profile -Recurse -File)
    if ($profileFiles.Count -gt 0) { throw "Profile is not clean; inspect before proceeding: $profile" }
}
git check-ignore --quiet 'build/computer-use-test'
if ($LASTEXITCODE -ne 0) { throw 'Expected Computer Use output folder is not ignored by Git.' }
```

Stop if any required DLL, plugin, QML file, resource catalog, pack, launcher, or clean-profile check fails. Do not work around missing deployment files by copying them from another computer's ignored `build/` directory.

## Launch and inspect

Pass one wrapper executable as the app path to `sky.launch_app`:

- Next: `build/computer-use-test/launchers/next/ClassMngrNextIsolatedLauncher.exe`
- Legacy: `build/computer-use-test/launchers/legacy/ClassMngrLegacyIsolatedLauncher.exe`

Launch one variant at a time. Before sending any UI input, inspect `profiles/<variant>/launch-record.json` and verify its `variant`, child executable, child PID, working directory, and recorded environment paths. Confirm the child executable is the staged app. If `inputIdleObserved` is false, treat the app as not ready: wait for a fresh, stable observation that confirms the child window is targetable, or stop before input. A true value only records the launcher's `WaitForInputIdle` result; still confirm the target window is stable before input. Investigate startup-created files against the matching profile roots and stop if data appears outside them.

The record reports environment values passed by the launcher; it does not prove how Qt `QStandardPaths` or later file dialogs resolve paths. Startup file inspection does not guarantee that subsequent open, import, save, export, or other file operations will stay under the profile. Some `QStandardPaths` defaults can still use host Documents or Home folders. For every file operation, use an explicit absolute source or destination under `build/computer-use-test/`. Verify the exact source before reading; before writing, verify the full destination and whether it already exists. Do not proceed with an implicit host Documents/Home path or an unverified destination. Live containment remains unverified.

The Computer Use API accepts an app identifier or executable path; this wrapper is the environment adapter. Approval, targeting the child app window, and live profile containment still need verification. A folder with app DLLs and isolated profile directories cannot install or repair the Computer Use host's native pipe. If Computer Use reports a native-pipe error, treat that as a host availability issue and stop until the host is available.

No tracked `signature-test.png` fixture was found. This recipe deliberately creates no fixture. If a scenario needs one, provide test data separately and verify that its destination does not already exist before copying it; never overwrite an existing profile fixture. The wrapper rewrites `launch-record.json` on each launch, so preserve any record you need before relaunching.

## Reset and cleanup

`build/` is ignored by Git ([`.gitignore`](../../.gitignore)); this runtime will not appear in a fresh clone or a commit. Keep profile data you may need. Before preparing another clean runtime, inspect `build/computer-use-test` and preserve or move the entire folder aside under `build/` if its profiles, logs, or fixtures matter. Do not run a recursive delete against it unless you have checked the exact resolved path and confirmed the contents can be discarded. A later setup must pass the initial output-root gate before creating a new tree.
