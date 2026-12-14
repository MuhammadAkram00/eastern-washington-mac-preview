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
$distDir = Join-Path $projectDir "dist"
& cmake --install $buildDir --config Release --prefix $distDir
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
Write-Host "Build complete. Run dist\bin\eastern-washington.exe and keep the package together."
