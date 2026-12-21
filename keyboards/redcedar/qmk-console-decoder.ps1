# Reads input events and six-key keyboard_report lines from hid_listen.
# You can get HID listen from here: https://www.pjrc.com/teensy/hid_listen.html
# Saved log: Get-Content .\keyboard.log | .\qmk-console-decoder.ps1
# Live log: .\hid_listen.exe | .\qmk-console-decoder.ps1
# Shows key transitions, not reconstructed text or host-generated key repeats.
# US Shift mapping assumes Caps Lock is off; OS remapping is not tracked.
# Releases are gray in compatible terminals; use -NoColor for plain-text redirection.
# Keys, modifiers, and directions have aligned columns.
# Modifier names use L_/R_ prefixes and spaces; no modifiers shows none.
# Firmware [t=...] prefixes display as Uptime=h:mm:ss.fff with total hours.
# Older logs without firmware timestamps show Uptime=-.
# Input columns show numeric QMK keycodes and zero-based matrix locations.
# Input time is the original event time; output time is when the report was logged.
# Other timestamped firmware messages appear on separate cyan trace lines.
[CmdletBinding()]
param(
    [Parameter(ValueFromPipeline = $true)]
    [AllowEmptyString()]
    [string] $Line,

    [switch] $NoColor
)

begin {
    $useColor = -not $NoColor -and $Host.UI.SupportsVirtualTerminal -and
        -not [Console]::IsOutputRedirected -and
        $MyInvocation.PipelinePosition -eq $MyInvocation.PipelineLength

    function Format-Uptime([uint32] $Milliseconds) {
        $uptime = [TimeSpan]::FromMilliseconds($Milliseconds)
        'Uptime={0}:{1:00}:{2:00}.{3:000}' -f (
            $uptime.Days * 24 + $uptime.Hours
        ), $uptime.Minutes, $uptime.Seconds, $uptime.Milliseconds
    }

    function Format-KeyEvent(
        [string] $Key, [string] $Direction, [string] $Modifiers, [string] $Timestamp,
        [string] $Source = 'output', [string] $Location = ''
    ) {
        $details = if ($Source -eq 'input') { $Location } elseif ($Modifiers) { "(mods=$Modifiers)" } else { '' }
        $formatted = '{0,-21} {1,-6} {2,-12} {3,-58} {4}' -f $Timestamp, $Source, $Key, $details, $Direction
        if ($useColor -and $Direction -eq 'up') {
            "$([char]27)[90m$formatted$([char]27)[39m"
        } else {
            $formatted
        }
    }

    $previousKeys = @()
    $previousMods = 0
    $modifierNames = @(
        'L_Ctrl', 'L_Shft', 'L_Alt', 'L_Win',
        'R_Ctrl', 'R_Shft', 'R_Alt', 'R_Win'
    )
    $names = @{
        0x28 = 'Enter'; 0x29 = 'Escape'; 0x2A = 'Backspace'
        0x2B = 'Tab'; 0x2C = 'Space'; 0x39 = 'CapsLock'
        0x46 = 'PrintScreen'; 0x47 = 'ScrollLock'; 0x48 = 'Pause'
        0x49 = 'Insert'; 0x4A = 'Home'; 0x4B = 'PageUp'
        0x4C = 'Delete'; 0x4D = 'End'; 0x4E = 'PageDown'
        0x4F = 'Right'; 0x50 = 'Left'; 0x51 = 'Down'; 0x52 = 'Up'
    }
    $plain = @{}
    $shifted = @{}
    for ($i = 0; $i -lt 26; $i++) {
        $plain[4 + $i] = [string][char](97 + $i)
        $shifted[4 + $i] = [string][char](65 + $i)
    }
    $digits = '1234567890'
    $shiftDigits = '!@#$%^&*()'
    for ($i = 0; $i -lt 10; $i++) {
        $plain[0x1E + $i] = [string]$digits[$i]
        $shifted[0x1E + $i] = [string]$shiftDigits[$i]
    }
    $punctuation = @{
        0x2D = '-_'; 0x2E = '=+'; 0x2F = '[{'; 0x30 = ']}'
        0x31 = '\|'; 0x33 = ';:'; 0x34 = "'`""; 0x35 = '`~'
        0x36 = ',<'; 0x37 = '.>'; 0x38 = '/?'
    }
    foreach ($code in $punctuation.Keys) {
        $plain[$code] = [string]$punctuation[$code][0]
        $shifted[$code] = [string]$punctuation[$code][1]
    }
    for ($i = 0; $i -lt 12; $i++) {
        $names[0x3A + $i] = 'F{0}' -f ($i + 1)
    }
}

process {
    $timestamp = 'Uptime=-'
    $hasFirmwareTimestamp = $false
    if ($Line -match '^\[t=(?<Time>[0-9]+)\]\s+') {
        $firmwareTime = [uint32]::Parse($Matches.Time)
        $timestamp = Format-Uptime $firmwareTime
        $Line = $Line.Substring($Matches[0].Length)
        $hasFirmwareTimestamp = $true
    } elseif ($Line -match '^\[t=') {
        throw "Malformed firmware timestamp: $Line"
    }
    if ($Line -match '^input:') {
        if ($Line -notmatch '^input: (?<Time>[0-9]+) (?<Row>[0-9]+) (?<Col>[0-9]+) (?<Code>[0-9A-Fa-f]{4}) (?<Direction>[du])$') {
            throw "Malformed input event: $Line"
        }
        $timestamp = Format-Uptime ([uint32]::Parse($Matches.Time))
        $row = [byte]::Parse($Matches.Row)
        $col = [byte]::Parse($Matches.Col)
        $key = '0x{0:X4}' -f [Convert]::ToInt32($Matches.Code, 16)
        $direction = if ($Matches.Direction -eq 'd') { 'down' } else { 'up' }
        Format-KeyEvent $key $direction '' $timestamp 'input' "row=$row col=$col"
    } elseif ($Line -match '\bnkro_report:') {
        throw 'NKRO reports are not supported. Disable NKRO to use this six-key report decoder.'
    } elseif ($Line -match '\bkeyboard_report:') {
        if ($Line -notmatch '\bkeyboard_report:\s*([0-9A-Fa-f]{2})\s*\|\s*([0-9A-Fa-f]{2}(?:\s+[0-9A-Fa-f]{2}){5})\s*$') {
            throw "Malformed keyboard report: $Line"
        }
        $mods = [Convert]::ToInt32($Matches[1], 16)
        $keys = @(
            foreach ($hexCode in ($Matches[2] -split '\s+')) {
                $code = [Convert]::ToInt32($hexCode, 16)
                if ($code -gt 0) { $code }
            }
        )
        if (@($keys | Where-Object { $_ -le 3 }).Count -gt 0) {
            throw 'USB keyboard error/rollover report encountered; key state cannot be decoded reliably.'
        }

        # Releases use the previous modifiers; presses use the current modifiers.
        foreach ($direction in @('up', 'down')) {
            if ($direction -eq 'up') {
                $changedKeys = @($previousKeys | Where-Object { $_ -notin $keys })
                $eventMods = $previousMods
            } else {
                $changedKeys = @($keys | Where-Object { $_ -notin $previousKeys })
                $eventMods = $mods
            }
            $activeModifiers = @(
                for ($i = 0; $i -lt 8; $i++) {
                    if (($eventMods -band (1 -shl $i)) -ne 0) {
                        $modifierNames[$i]
                    }
                }
            )
            $modsLabel = if ($activeModifiers.Count -gt 0) { $activeModifiers -join ' ' } else { 'none' }
            foreach ($code in $changedKeys) {
                if ($plain.ContainsKey($code)) {
                    if (($eventMods -band 0x22) -ne 0) {
                        $label = $shifted[$code]
                    } else {
                        $label = $plain[$code]
                    }
                } elseif ($names.ContainsKey($code)) {
                    $label = $names[$code]
                } else {
                    $label = 'HID_0x{0:X2}' -f $code
                }
                Format-KeyEvent $label $direction $modsLabel $timestamp
            }
        }
        for ($i = 0; $i -lt 8; $i++) {
            $mask = 1 -shl $i
            if (($previousMods -band $mask) -ne ($mods -band $mask)) {
                $direction = if (($mods -band $mask) -ne 0) { 'down' } else { 'up' }
                Format-KeyEvent $modifierNames[$i] $direction '' $timestamp
            }
        }
        $previousKeys = $keys
        $previousMods = $mods
    } elseif ($hasFirmwareTimestamp -and -not [string]::IsNullOrWhiteSpace($Line)) {
        $formatted = '{0,-21} {1,-6} {2}' -f $timestamp, 'trace', $Line
        if ($useColor) {
            "$([char]27)[36m$formatted$([char]27)[39m"
        } else {
            $formatted
        }
    }
}
