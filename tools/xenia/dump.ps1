param([string]$Ranges, [string]$Out, [string]$Proc = "xenia_canary", [string]$Base = "100000000")
Add-Type @"
using System; using System.Runtime.InteropServices;
public class M {
 [DllImport("kernel32.dll")] public static extern IntPtr OpenProcess(int a, bool b, int pid);
 [DllImport("kernel32.dll")] public static extern bool ReadProcessMemory(IntPtr h, IntPtr addr, byte[] buf, IntPtr size, out IntPtr read);
}
"@
$p = Get-Process $Proc | Select-Object -First 1
$h = [M]::OpenProcess(0x10, $false, $p.Id)
$fs = [IO.File]::Create($Out)
foreach ($r in $Ranges.Split(',')) {
  $a, $s = $r.Split(':'); $addr = [Convert]::ToInt64($a, 16) + [Convert]::ToInt64($Base,16); $size = [Convert]::ToInt32($s, 16)
  $buf = New-Object byte[] $size; $n = [IntPtr]::Zero
  [void][M]::ReadProcessMemory($h, [IntPtr]$addr, $buf, [IntPtr]$size, [ref]$n)
  $fs.Write($buf, 0, $size)
}
$fs.Close()
