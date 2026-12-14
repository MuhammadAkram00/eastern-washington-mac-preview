param([string]$QtPath = "")
$ErrorActionPreference = "Stop"
$projectDir = $PSScriptRoot
$buildDir = Join-Path $projectDir "build"
$configureArgs = @("-S", $projectDir, "-B", $buildDir, "-DCMAKE_BUILD_TYPE=Release")
if ($QtPath) { $configureArgs += "-DCMAKE_PREFIX_PATH=$QtPath" }
& cmake @configureArgs
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
& cmake --build $buildDir --config Release --parallel
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
Write-Host "Build complete. Run build\Release\eastern-washington.exe (Visual Studio) or build\eastern-washington.exe (Ninja/MinGW)."
