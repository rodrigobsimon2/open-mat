# Save a PNG of the game's own window (not the whole desktop).
param([string]$Out, [string]$Proc = "ufc3")
Add-Type -AssemblyName System.Drawing
Add-Type @"
using System; using System.Runtime.InteropServices;
public class W { [StructLayout(LayoutKind.Sequential)] public struct R { public int L, T, Rt, B; }
 [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out R r);
 [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr h, IntPtr dc, uint flags);
 [DllImport("user32.dll")] public static extern bool SetProcessDPIAware(); }
"@
[void][W]::SetProcessDPIAware()
$p = Get-Process $Proc | Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1
if (-not $p) { Write-Output "no window for process '$Proc'"; exit 1 }
$r = New-Object W+R; [void][W]::GetWindowRect($p.MainWindowHandle, [ref]$r)
$bmp = New-Object System.Drawing.Bitmap ($r.Rt - $r.L), ($r.B - $r.T)
# PrintWindow asks the window for its own pixels, so nothing covering it is captured.
$g = [System.Drawing.Graphics]::FromImage($bmp); $dc = $g.GetHdc(); [void][W]::PrintWindow($p.MainWindowHandle, $dc, 2); $g.ReleaseHdc($dc)
$small = New-Object System.Drawing.Bitmap $bmp, 960, ([int](960 * $bmp.Height / $bmp.Width))
$small.Save($Out, [System.Drawing.Imaging.ImageFormat]::Png)
