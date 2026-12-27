[CmdletBinding()]
param(
    [string[]]$MakeArgs = @('all'),
    [ValidateRange(1, 32)]
    [int]$Jobs = 8,
    [string]$ArmToolchain = 'C:\BuildTools\SoulGoldRedux\arm-gcc-13.2.1'
)

$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path -Parent $PSScriptRoot
$bashPath = Join-Path $repoRoot 'build\local-env\msys64\usr\bin\bash.exe'
$buildScript = (Join-Path $PSScriptRoot 'build-msys.sh').Replace('\', '/')
if (!(Test-Path -LiteralPath $bashPath)) {
    throw 'Portable MSYS2 is missing. See LOCAL_DEVELOPMENT.md.'
}
if (!(Test-Path -LiteralPath (Join-Path $ArmToolchain 'bin\arm-none-eabi-gcc.exe'))) {
    throw "ARM GCC is missing at $ArmToolchain. See LOCAL_DEVELOPMENT.md."
}
if ($ArmToolchain -match '\s') {
    throw 'Use an ARM GCC installation path without spaces. See LOCAL_DEVELOPMENT.md.'
}

$oldJobs = $env:SOULGOLD_JOBS
$oldToolchain = $env:SOULGOLD_ARM_TOOLCHAIN
try {
    $env:SOULGOLD_JOBS = [string]$Jobs
    $env:SOULGOLD_ARM_TOOLCHAIN = $ArmToolchain
    & $bashPath --noprofile --norc $buildScript @MakeArgs
    $buildExitCode = $LASTEXITCODE
} finally {
    $env:SOULGOLD_JOBS = $oldJobs
    $env:SOULGOLD_ARM_TOOLCHAIN = $oldToolchain
}
exit $buildExitCode
