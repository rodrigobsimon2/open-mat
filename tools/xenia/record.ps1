# Save a PNG of the game's window each time its picture changes (the operator flips the pages).
# Example: powershell -File record.ps1 -Dir C:\Users\rodrigosimon\vigem\rec1 -Minutes 60
param([string]$Dir, [int]$Minutes = 60, [string]$Proc = "ufc3")
Add-Type -AssemblyName System.Drawing
Add-Type @"
using System; using System.Runtime.InteropServices;
public class W { [StructLayout(LayoutKind.Sequential)] public struct R { public int L, T, Rt, B; }
 [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out R r);
 [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr h, IntPtr dc, uint flags);
 [DllImport("user32.dll")] public static extern bool SetProcessDPIAware(); }
"@
[void][W]::SetProcessDPIAware()
New-Item -ItemType Directory -Force -Path $Dir | Out-Null
$end = (Get-Date).AddMinutes($Minutes); $last = ""; $count = 0
while ((Get-Date) -lt $end) {
  $p = Get-Process $Proc -ErrorAction SilentlyContinue | Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1
  if (-not $p) { Start-Sleep -Seconds 2; continue }
  $r = New-Object W+R; [void][W]::GetWindowRect($p.MainWindowHandle, [ref]$r)
  $bmp = New-Object System.Drawing.Bitmap ($r.Rt - $r.L), ($r.B - $r.T)
  $g = [System.Drawing.Graphics]::FromImage($bmp); $dc = $g.GetHdc(); [void][W]::PrintWindow($p.MainWindowHandle, $dc, 2); $g.ReleaseHdc($dc); $g.Dispose()
  # Fingerprint of the list area only, so the scrolling tip line at the bottom does not count as a change.
  $tiny = New-Object System.Drawing.Bitmap 48, 27; $tg = [System.Drawing.Graphics]::FromImage($tiny)
  $from = New-Object System.Drawing.Rectangle 0, ([int]($bmp.Height * 0.15)), $bmp.Width, ([int]($bmp.Height * 0.68))
  $tg.DrawImage($bmp, (New-Object System.Drawing.Rectangle 0, 0, 48, 27), $from, [System.Drawing.GraphicsUnit]::Pixel); $tg.Dispose()
  $sb = New-Object System.Text.StringBuilder
  for ($y = 0; $y -lt 27; $y += 2) { for ($x = 0; $x -lt 48; $x += 2) { [void]$sb.Append([int]($tiny.GetPixel($x, $y).GetBrightness() * 12)) } }
  $key = $sb.ToString(); $tiny.Dispose()
  if ($key -ne $last) { $last = $key; $bmp.Save((Join-Path $Dir ("{0:D5}.png" -f $count)), [System.Drawing.Imaging.ImageFormat]::Png); $count++ }
  $bmp.Dispose()
  Start-Sleep -Milliseconds 350
}
