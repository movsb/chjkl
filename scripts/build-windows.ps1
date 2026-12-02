param([ValidateSet('win-arm64', 'win-x64')][string]$Runtime = 'win-arm64')
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
$arch = if ($Runtime -eq 'win-arm64') { 'ARM64' } else { 'x64' }
$config = 'MinSizeRel'
$build = "$root/build/cmake-$Runtime"
cmake -S "$root/Windows" -B $build -A $arch
if ($LASTEXITCODE -ne 0) { throw 'CMake configuration failed' }
cmake --build $build --config $config
if ($LASTEXITCODE -ne 0) { throw 'Windows build failed' }
# Cross-compiled ARM64 tests cannot run on x64 CI. Always run state tests natively.
$tests = "$root/build/cmake-tests"
cmake -S "$root/Windows" -B $tests -A x64
if ($LASTEXITCODE -ne 0) { throw 'Test configuration failed' }
cmake --build $tests --config $config --target remapper-tests
if ($LASTEXITCODE -ne 0) { throw 'Test build failed' }
ctest --test-dir $tests -C $config --output-on-failure
if ($LASTEXITCODE -ne 0) { throw 'Windows remapper tests failed' }
New-Item -ItemType Directory -Force "$root/build/windows/$Runtime" | Out-Null
Copy-Item "$build/$config/Chjkl.exe" "$root/build/windows/$Runtime/Chjkl.exe"
