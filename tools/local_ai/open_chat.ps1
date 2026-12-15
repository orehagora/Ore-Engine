$ErrorActionPreference = 'Stop'
$exe = Join-Path $env:LOCALAPPDATA 'Programs\LM Studio\LM Studio.exe'
$shell = New-Object -ComObject WScript.Shell
Add-Type @'
using System;
using System.Runtime.InteropServices;
using System.Text;
public static class OreChatWindow {
    private delegate bool Visit(IntPtr h, IntPtr unused);
    [DllImport("user32.dll")] private static extern bool EnumWindows(Visit callback, IntPtr unused);
    [DllImport("user32.dll")] private static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
    [DllImport("user32.dll", CharSet=CharSet.Unicode)] private static extern int GetClassName(IntPtr h, StringBuilder text, int length);
    [DllImport("user32.dll", CharSet=CharSet.Unicode)] private static extern int GetWindowText(IntPtr h, StringBuilder text, int length);
    [DllImport("user32.dll")] public static extern bool ShowWindowAsync(IntPtr h, int command);
    [DllImport("user32.dll")] public static extern bool IsIconic(IntPtr h);
    [DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr h);
    [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
    public static IntPtr Find(int[] ids) {
        IntPtr result = IntPtr.Zero;
        EnumWindows(delegate(IntPtr h, IntPtr unused) {
            uint pid; GetWindowThreadProcessId(h,out pid);
            if (Array.IndexOf(ids,(int)pid)<0) return true;
            var text = new StringBuilder(256);
            GetClassName(h,text,256);
            if (text.ToString()!="Chrome_WidgetWin_1") return true;
            GetWindowText(h,text,256);
            if (text.Length==0) return true;
            result=h; return false;
        },IntPtr.Zero);
        return result;
    }
}
'@
function Find-ChatWindow {
    $ids = @(Get-Process -Name 'LM Studio' -ErrorAction SilentlyContinue |
        Where-Object Path -eq $exe | Select-Object -ExpandProperty Id)
    return [OreChatWindow]::Find([int[]]$ids)
}
$window = Find-ChatWindow
if ($window -eq [IntPtr]::Zero) {
    Start-Process -FilePath $exe -ArgumentList '--new-window' -WindowStyle Normal
}
$deadline = (Get-Date).AddSeconds(75)
do {
    $window = Find-ChatWindow
    if ($window -ne [IntPtr]::Zero) {
        if ([OreChatWindow]::IsIconic($window)) {
            [void][OreChatWindow]::ShowWindowAsync($window, 9)
        } else {
            [void][OreChatWindow]::ShowWindowAsync($window, 5)
        }
        [void]$shell.AppActivate('LM Studio')
        [void][OreChatWindow]::SetForegroundWindow($window)
        Start-Sleep -Milliseconds 200
        if ([OreChatWindow]::IsWindowVisible($window) -and ![OreChatWindow]::IsIconic($window)) {
            & "$PSScriptRoot\..\..\work\local-ai\venv\Scripts\python.exe" "$PSScriptRoot\select_chat.py" $window.ToInt64()
            if ($LASTEXITCODE -eq 0) {
                Write-Output 'Ore Project is open with stream-everything-local enabled.'
                exit 0
            }
        }
    }
    Start-Sleep -Milliseconds 400
} while ((Get-Date) -lt $deadline)
throw 'Could not open the saved Ore Project chat with its tools enabled.'
