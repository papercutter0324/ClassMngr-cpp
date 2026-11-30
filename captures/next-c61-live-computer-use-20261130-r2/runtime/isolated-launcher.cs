using System;
using System.Diagnostics;
using System.IO;
using System.Text;

internal static class IsolatedLauncher
{
    [STAThread]
    private static int Main()
    {
        const string appPath = @"D:\Git\ClassMngr-cpp\build\windows-x64-ninja-debug\stage\bin\ClassMngrNext.exe";
        const string workingDirectory = @"D:\Git\ClassMngr-cpp\build\windows-x64-ninja-debug\stage\bin";
        const string settingsRoot = @"D:\Git\ClassMngr-cpp\captures\next-c61-live-computer-use-20261130-r2\settings";
        const string profileRoot = @"D:\Git\ClassMngr-cpp\captures\next-c61-live-computer-use-20261130-r2\isolated-user-profile";
        const string launchRecord = @"D:\Git\ClassMngr-cpp\captures\next-c61-live-computer-use-20261130-r2\runtime\launcher-child.json";
        try
        {
            ProcessStartInfo info = new ProcessStartInfo();
            info.FileName = appPath;
            info.WorkingDirectory = workingDirectory;
            info.UseShellExecute = false;
            info.WindowStyle = ProcessWindowStyle.Normal;
            info.EnvironmentVariables["CLASSMNGR_SETTINGS_ROOT"] = settingsRoot;
            info.EnvironmentVariables["APPDATA"] = Path.Combine(profileRoot, "Roaming");
            info.EnvironmentVariables["LOCALAPPDATA"] = Path.Combine(profileRoot, "Local");
            info.EnvironmentVariables["USERPROFILE"] = profileRoot;
            info.EnvironmentVariables["HOME"] = Path.Combine(profileRoot, "Home");
            using (Process child = Process.Start(info))
            {
                string json = "{\n" +
                    "  \"taskId\": \"c61_live_workflows\",\n" +
                    "  \"launcherPid\": " + Process.GetCurrentProcess().Id + ",\n" +
                    "  \"childPid\": " + child.Id + ",\n" +
                    "  \"childExecutable\": \"" + appPath.Replace("\\", "\\\\") + "\",\n" +
                    "  \"settingsRoot\": \"" + settingsRoot.Replace("\\", "\\\\") + "\",\n" +
                    "  \"profileRoot\": \"" + profileRoot.Replace("\\", "\\\\") + "\"\n" +
                    "}\n";
                File.WriteAllText(launchRecord, json, new UTF8Encoding(false));
            }
            return 0;
        }
        catch (Exception exception)
        {
            File.WriteAllText(Path.Combine(Path.GetDirectoryName(launchRecord), "launcher-error.txt"), exception.ToString(), new UTF8Encoding(false));
            return 1;
        }
    }
}
