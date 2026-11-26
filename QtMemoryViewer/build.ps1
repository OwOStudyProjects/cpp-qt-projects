param(
    [ValidateSet("Debug", "Release")]
    [string]$Config = "Release",

    [switch]$Clean,
    [switch]$DeployOnly
)

$ErrorActionPreference = "Stop"

function Resolve-FirstExistingPath {
    param(
        [string[]]$Candidates
    )

    foreach ($candidate in $Candidates) {
        if ($candidate -and (Test-Path $candidate)) {
            return (Resolve-Path $candidate).Path
        }
    }

    return $null
}

function Add-ToolPathIfExists {
    param(
        [string]$PathToAdd
    )

    if ($PathToAdd -and (Test-Path $PathToAdd)) {
        if (-not ($env:Path.Split(';') | Where-Object { $_ -eq $PathToAdd })) {
            $env:Path = "$PathToAdd;$env:Path"
        }
    }
}

$RepoRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
Set-Location $RepoRoot

$cmakeExe = Resolve-FirstExistingPath @(
    (Get-Command cmake -ErrorAction SilentlyContinue | Select-Object -ExpandProperty Source -ErrorAction SilentlyContinue),
    "C:\Qt\Tools\CMake_64\bin\cmake.exe"
)

$ninjaExe = Resolve-FirstExistingPath @(
    (Get-Command ninja -ErrorAction SilentlyContinue | Select-Object -ExpandProperty Source -ErrorAction SilentlyContinue),
    "C:\Qt\Tools\Ninja\ninja.exe"
)

$mingwMakeExe = Resolve-FirstExistingPath @(
    (Get-Command mingw32-make -ErrorAction SilentlyContinue | Select-Object -ExpandProperty Source -ErrorAction SilentlyContinue),
    "C:\Program Files\mingw64\bin\mingw32-make.exe",
    "C:\Qt\Tools\mingw1310_64\bin\mingw32-make.exe"
)

$gppExe = Resolve-FirstExistingPath @(
    (Get-Command g++ -ErrorAction SilentlyContinue | Select-Object -ExpandProperty Source -ErrorAction SilentlyContinue),
    "C:\Program Files\mingw64\bin\g++.exe",
    "C:\Qt\Tools\mingw1310_64\bin\g++.exe"
)

$qtRoot = Resolve-FirstExistingPath @(
    $env:QT_ROOT,
    "C:\Qt\6.10.1\mingw_64"
)
$windeployFromQt = $null
if ($qtRoot) {
    $windeployFromQt = Join-Path $qtRoot "bin\windeployqt.exe"
}
$windeployqtExe = Resolve-FirstExistingPath @(
    (Get-Command windeployqt -ErrorAction SilentlyContinue | Select-Object -ExpandProperty Source -ErrorAction SilentlyContinue),
    $windeployFromQt
)

if (-not $cmakeExe) {
    throw "CMake not found. Install it or ensure C:\Qt\Tools\CMake_64\bin\cmake.exe exists."
}

if (-not $qtRoot) {
    throw "Qt not found. Set QT_ROOT or install a Qt MinGW kit such as C:\Qt\6.10.1\mingw_64."
}

if (-not $gppExe) {
    throw "g++ not found. Install MinGW and ensure g++.exe is available."
}

$cmakeBinDir = Split-Path -Parent $cmakeExe
$qtBinDir = Join-Path $qtRoot "bin"
$qtPrefix = $qtRoot
$mingwBinDir = Split-Path -Parent $gppExe
$gccExe = Join-Path $mingwBinDir "gcc.exe"

Add-ToolPathIfExists $cmakeBinDir
Add-ToolPathIfExists $qtBinDir
Add-ToolPathIfExists $mingwBinDir
if ($ninjaExe) {
    Add-ToolPathIfExists (Split-Path -Parent $ninjaExe)
}
if ($mingwMakeExe) {
    Add-ToolPathIfExists (Split-Path -Parent $mingwMakeExe)
}

$Generator = "MinGW Makefiles"
$BuildDir = Join-Path $RepoRoot ("build\windows-mingw-" + $Config.ToLower())

if ($Clean -and (Test-Path $BuildDir)) {
    Remove-Item -LiteralPath $BuildDir -Recurse -Force
}

if (-not (Test-Path $BuildDir)) {
    New-Item -ItemType Directory -Path $BuildDir | Out-Null
}

Write-Host "==> Repo      : $RepoRoot"
Write-Host "==> Config    : $Config"
Write-Host "==> Generator : $Generator"
Write-Host "==> Qt        : $qtRoot"
Write-Host "==> CMake     : $cmakeExe"
Write-Host "==> Compiler  : $gppExe"
Write-Host "==> Build Dir : $BuildDir"
if ($windeployqtExe) {
    Write-Host "==> Deploy Qt : $windeployqtExe"
} else {
    Write-Host "==> Deploy Qt : not found"
}

if (-not $DeployOnly) {
    $cmakeConfigureArgs = @(
        "-S", $RepoRoot,
        "-B", $BuildDir,
        "-G", $Generator,
        "-DCMAKE_BUILD_TYPE=$Config",
        "-DCMAKE_PREFIX_PATH=$qtPrefix",
        "-DCMAKE_C_COMPILER=$gccExe",
        "-DCMAKE_CXX_COMPILER=$gppExe"
    )

    if (Test-Path (Join-Path $BuildDir "CMakeCache.txt")) {
        Remove-Item -LiteralPath (Join-Path $BuildDir "CMakeCache.txt") -Force
    }

    if (Test-Path (Join-Path $BuildDir "CMakeFiles")) {
        Remove-Item -LiteralPath (Join-Path $BuildDir "CMakeFiles") -Recurse -Force
    }

    & $cmakeExe @cmakeConfigureArgs

    & $cmakeExe --build $BuildDir --config $Config --parallel
}

$exePath = Join-Path $BuildDir "memory_viewer.exe"
if (-not (Test-Path $exePath)) {
    $foundExe = Get-ChildItem (Join-Path $RepoRoot "build") -Recurse -Filter "memory_viewer.exe" -ErrorAction SilentlyContinue | Select-Object -First 1
    if ($foundExe) {
        $exePath = $foundExe.FullName
        $BuildDir = Split-Path -Parent $exePath
    }
}
if (Test-Path $exePath) {
    if ($windeployqtExe) {
        try {
            & $windeployqtExe --compiler-runtime --no-translations $exePath
        } catch {
            Write-Warning "windeployqt failed, fallback copy will be used."
        }
    } else {
        Write-Warning "windeployqt not found, Qt runtime DLLs were not copied."
    }

    # Fallback: ensure the minimal Qt runtime files exist beside the executable.
    $qtDllNames = @("Qt6Core.dll", "Qt6Gui.dll", "Qt6Widgets.dll")
    foreach ($dllName in $qtDllNames) {
        $src = Join-Path $qtBinDir $dllName
        $dst = Join-Path $BuildDir $dllName
        if ((Test-Path $src) -and (-not (Test-Path $dst))) {
            Copy-Item -LiteralPath $src -Destination $dst -Force
        }
    }
    $platformDir = Join-Path $BuildDir "platforms"
    if (-not (Test-Path $platformDir)) {
        New-Item -ItemType Directory -Path $platformDir | Out-Null
    }
    $qwindowsSrc = Join-Path $qtRoot "plugins\platforms\qwindows.dll"
    $qwindowsDst = Join-Path $platformDir "qwindows.dll"
    if ((Test-Path $qwindowsSrc) -and (-not (Test-Path $qwindowsDst))) {
        Copy-Item -LiteralPath $qwindowsSrc -Destination $qwindowsDst -Force
    }

    Write-Host ""
    Write-Host "Build complete: $exePath"
} else {
    Write-Warning "Build finished, but memory_viewer.exe was not found in the expected output folder. Use -DeployOnly only if exe already exists."
}
