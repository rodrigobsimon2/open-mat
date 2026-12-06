# Bring the game window to the front: it ignores the controller while another window has focus.
param([string]$Proc = "ufc3")
Add-Type @"
using System; using System.Runtime.InteropServices;
public class F { [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
 [DllImport("user32.dll")] public static extern void keybd_event(byte k, byte s, uint f, UIntPtr e);
 [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow(); }
"@
$p = Get-Process $Proc | Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1
if (-not $p) { Write-Output "no window for process '$Proc'"; exit 1 }
# Windows only lets a process take the foreground right after input: tap ALT first.
[F]::keybd_event(0x12, 0, 0, [UIntPtr]::Zero); [F]::keybd_event(0x12, 0, 2, [UIntPtr]::Zero)
[void][F]::SetForegroundWindow($p.MainWindowHandle)
Start-Sleep -Milliseconds 200
Write-Output ("foreground: " + ([F]::GetForegroundWindow() -eq $p.MainWindowHandle))
