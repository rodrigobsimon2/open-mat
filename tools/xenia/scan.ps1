param([string]$Start, [string]$End, [string]$Out, [string]$Proc = "xenia_canary", [string]$Base = "100000000")
Add-Type @"
using System; using System.Runtime.InteropServices;
public class M {
 [DllImport("kernel32.dll")] public static extern IntPtr OpenProcess(int a, bool b, int pid);
 [DllImport("kernel32.dll")] public static extern bool ReadProcessMemory(IntPtr h, IntPtr addr, byte[] buf, IntPtr size, out IntPtr read);
}
"@
$p = Get-Process $Proc | Select-Object -First 1
$h = [M]::OpenProcess(0x10, $false, $p.Id)
$fs = [IO.File]::Create($Out); $idx = New-Object System.Text.StringBuilder
$chunk = 0x10000; $buf = New-Object byte[] $chunk; $n = [IntPtr]::Zero
for ($a = [Convert]::ToInt64($Start,16); $a -lt [Convert]::ToInt64($End,16); $a += $chunk) {
  if ([M]::ReadProcessMemory($h, [IntPtr]($a + [Convert]::ToInt64($Base,16)), $buf, [IntPtr]$chunk, [ref]$n)) { $fs.Write($buf,0,$chunk); [void]$idx.AppendLine($a.ToString("x")) }
}
$fs.Close(); [IO.File]::WriteAllText($Out + ".idx", $idx.ToString())
