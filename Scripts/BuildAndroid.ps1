param(
    [string]$EngineRoot = 'D:\Epic Games\UE_5.8',
    [string]$AndroidSdkRoot = 'F:\Android\Sdk',
    [string]$JavaHome = 'D:\Java\jdk-21',
    [string]$NdkVersion = '28.2.13676358'
)

$ErrorActionPreference = 'Stop'
$projectRoot = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$projectFile = Join-Path $projectRoot 'InfernalFeast.uproject'
$ndkRoot = Join-Path $AndroidSdkRoot "ndk\$NdkVersion"
$buildBat = Join-Path $EngineRoot 'Engine\Build\BatchFiles\Build.bat'
$uatDirectory = Join-Path $EngineRoot 'Engine\Build\BatchFiles'
$archiveDirectory = Join-Path $projectRoot 'Artifacts\Android'

foreach ($path in @($projectFile, $buildBat, $AndroidSdkRoot, $JavaHome, $ndkRoot)) {
    if (-not (Test-Path -LiteralPath $path)) {
        throw "Required Android build path was not found: $path"
    }
}

$env:ANDROID_HOME = $AndroidSdkRoot
$env:ANDROID_SDK_ROOT = $AndroidSdkRoot
$env:NDKROOT = $ndkRoot
$env:ANDROID_NDK_ROOT = $ndkRoot
$env:JAVA_HOME = $JavaHome
$env:PATH = (Join-Path $AndroidSdkRoot 'platform-tools') + ';' + (Join-Path $JavaHome 'bin') + ';' + $env:PATH

Write-Host 'Compiling the Android arm64 target...'
& $buildBat InfernalFeast Android Development "-project=$projectFile" -WaitMutex -NoHotReloadFromIDE
if ($LASTEXITCODE -ne 0) {
    throw "Android compile failed with exit code $LASTEXITCODE."
}

Write-Host 'Cooking, staging, and archiving the Android package...'
New-Item -ItemType Directory -Path $archiveDirectory -Force | Out-Null
Push-Location $uatDirectory
try {
    & '.\RunUAT.bat' BuildCookRun "-project=$projectFile" -noP4 -platform=Android -clientconfig=Development -cook -stage -pak -package -archive -skipbuild "-archivedirectory=$archiveDirectory" -utf8output
    if ($LASTEXITCODE -ne 0) {
        throw "Android cook/package failed with exit code $LASTEXITCODE."
    }
}
finally {
    Pop-Location
}

Write-Host "Android package files are in $archiveDirectory"
