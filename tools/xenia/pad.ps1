# Virtual Xbox 360 pad fed from a command file (needs the ViGEmBus driver).
# Each line of pad_cmd.txt is a comma list of steps run in order:
#   A / B / X / Y / LB / RB / START / BACK / UP / DOWN / LEFT / RIGHT / LS / RS   press (":ms" holds, default 120)
#   LX+ LX- LY+ LY- RX+ RX- RY+ RY- LT RT                                           hold an axis or trigger (":ms")
#   wait:ms                                                                         pause
#   hold:NAME / release:NAME                                                        keep a control down across steps
# Example line: hold:RX+,wait:1500,release:RX+,A:200
param([string]$Dll, [string]$Commands)
Add-Type -Path $Dll
$client = New-Object Nefarius.ViGEm.Client.ViGEmClient
$pad = $client.CreateXbox360Controller()
$pad.Connect()
# The setters are explicit interface members: PowerShell reaches them only through the interface.
$setters = @{}
foreach ($name in 'SetButtonState', 'SetAxisValue', 'SetSliderValue') {
  $setters[$name] = $pad.GetType().GetInterface('IXbox360Controller') | ForEach-Object { $_.GetMethod($name) } | Where-Object { $_ } | Select-Object -First 1
  if (-not $setters[$name]) { Write-Output "the ViGEm client has no '$name'; expected Nefarius.ViGEm.Client 1.21"; exit 1 }
}
# Nothing reaches the driver until the report is submitted.
$submit = $pad.GetType().GetInterface('IVirtualGamepad').GetMethod('SubmitReport')
function Invoke-Pad([string]$method, $what, $value) { [void]$setters[$method].Invoke($pad, @($what, $value)); [void]$submit.Invoke($pad, @()) }
$B = [Nefarius.ViGEm.Client.Targets.Xbox360.Xbox360Button]
$A = [Nefarius.ViGEm.Client.Targets.Xbox360.Xbox360Axis]
$S = [Nefarius.ViGEm.Client.Targets.Xbox360.Xbox360Slider]
$buttons = @{ A=$B::A; B=$B::B; X=$B::X; Y=$B::Y; LB=$B::LeftShoulder; RB=$B::RightShoulder; START=$B::Start; BACK=$B::Back; UP=$B::Up; DOWN=$B::Down; LEFT=$B::Left; RIGHT=$B::Right; LS=$B::LeftThumb; RS=$B::RightThumb }
$axes = @{ LX=$A::LeftThumbX; LY=$A::LeftThumbY; RX=$A::RightThumbX; RY=$A::RightThumbY }
function Set-Control([string]$name, [bool]$down) {
  if ($buttons.ContainsKey($name)) { Invoke-Pad 'SetButtonState' $buttons[$name] $down; return }
  if ($name -eq 'LT') { Invoke-Pad 'SetSliderValue' $S::LeftTrigger ([byte]$(if ($down) {255} else {0})); return }
  if ($name -eq 'RT') { Invoke-Pad 'SetSliderValue' $S::RightTrigger ([byte]$(if ($down) {255} else {0})); return }
  $axis = $name.Substring(0, 2); $sign = $name.Substring(2)
  if (-not $axes.ContainsKey($axis)) { Write-Output "unknown control '$name'; expected a button, LT, RT or an axis like RX+"; return }
  $value = if (-not $down) { 0 } elseif ($sign -eq '-') { -32768 } else { 32767 }
  Invoke-Pad 'SetAxisValue' $axes[$axis] ([int16]$value)
}
Write-Output "pad connected"
while ($true) {
  if ((Test-Path $Commands) -and (Get-Item $Commands).Length -gt 0) {
    $lines = Get-Content $Commands; Clear-Content $Commands
    foreach ($line in $lines) {
      if ($line.Trim() -eq 'quit') { $pad.Disconnect(); exit }
      foreach ($step in $line.Split(',')) {
        $name, $arg = $step.Trim().Split(':')
        if ($name -eq 'wait') { Start-Sleep -Milliseconds ([int]$arg) }
        elseif ($name -eq 'hold') { Set-Control $arg $true }
        elseif ($name -eq 'release') { Set-Control $arg $false }
        else { Set-Control $name $true; Start-Sleep -Milliseconds $(if ($arg) { [int]$arg } else { 120 }); Set-Control $name $false; Start-Sleep -Milliseconds 60 }
      }
    }
  }
  Start-Sleep -Milliseconds 30
}
