[CmdletBinding()]
param(
    [Parameter(Mandatory=$true)][string]$DeviceIP,
    [Parameter(Mandatory=$true)][ValidatePattern('^[0-9a-fA-F]{7,40}$')][string]$ExpectedRevision,
    [ValidateSet('live','preview','almanac','almanac2')][string]$ExpectedMode = 'live'
)
$ErrorActionPreference = 'Stop'
function Invoke-Checked {
    param([string]$Executable, [string[]]$Arguments)
    & $Executable @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "$Executable failed (exit $LASTEXITCODE); deployment stopped."
    }
}
Push-Location (Split-Path -Parent $PSScriptRoot)
try {
    $branch = Invoke-Checked git @('branch','--show-current')
    if ($branch -ne 'main') { throw 'Deployment requires main.' }
    $dirty = Invoke-Checked git @('status','--porcelain')
    if ($dirty) { throw 'Local changes present. Review git status; nothing has been discarded.' }
    Invoke-Checked git @('pull','--ff-only')
    $revision = Invoke-Checked git @('rev-parse','HEAD')
    $remote = Invoke-Checked git @('rev-parse','origin/main')
    if ($revision -ne $remote -or -not $revision.StartsWith($ExpectedRevision,[StringComparison]::OrdinalIgnoreCase)) {
        throw "Unexpected revision $revision; expected $ExpectedRevision and origin/main."
    }
    Write-Host "Building revision $revision"
    $bin = '.pio/build/reterminal_e1001/firmware.bin'
    $pio = Join-Path $env:USERPROFILE '.platformio/penv/Scripts/pio.exe'
    $python = Join-Path $env:USERPROFILE '.platformio/penv/Scripts/python.exe'
    # Do not allow an old binary to survive a failed build.
    if (Test-Path $bin) { Remove-Item -LiteralPath $bin }
    Invoke-Checked $pio @('run','-e','reterminal_e1001')
    if (!(Test-Path $bin -PathType Leaf)) { throw 'No new firmware binary.' }
    $image = [System.Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes((Resolve-Path $bin).Path))
    if (!$image.Contains('OTA listening requested at ') -or $image.Contains('OTA disabled; offline build')) {
        throw 'OTA not enabled in firmware; refusing wireless upload.'
    }
    $isPreview = $image.Contains('[Telefinch] Static almanac preview')
    $isAlmanac = $image.Contains('[Telefinch] Live almanac mode')
    $isAlmanac2 = $image.Contains('[Telefinch] Revised almanac mode')
    if ($isPreview -ne ($ExpectedMode -eq 'preview') -or $isAlmanac -ne ($ExpectedMode -eq 'almanac') -or $isAlmanac2 -ne ($ExpectedMode -eq 'almanac2')) {
        throw "Firmware display mode differs from $ExpectedMode; refusing upload. Check local preview setting."
    }
    Write-Host "Verified display mode: $ExpectedMode"
    $after = Invoke-Checked git @('rev-parse','HEAD')
    $dirty = Invoke-Checked git @('status','--porcelain')
    if ($after -ne $revision -or $dirty) { throw 'Source changed during build; deployment stopped.' }
    Write-Host "Uploading $revision to $DeviceIP"
    Invoke-Checked $python @('tools/upload_ota.py',$DeviceIP)
    Write-Host 'Uploader returned success. Verify the physical display and device reboot.'
} finally {
    Pop-Location
}
