# Build a Paper Cut native mod and package it (docs/MOD_SDK.md): Windows.
#
#   .\build.ps1 [MOD_FOLDER] [-Debug]     build MOD_FOLDER (default: this folder's template)
#                                         into MOD_FOLDER\build\<name>.zip
#   .\build.ps1 -New MOD_FOLDER [-Id ID]  start a mod: a copy of the template, its id set to ID
#   .\build.ps1 MOD_FOLDER -Arm64         a library for Windows on Arm
#
# Needs CMake 3.20 or newer and Visual Studio 2022 (or its Build Tools) with
# "Desktop development with C++". Double-clicking build.bat builds the template.
param(
    [Parameter(Position = 0)][string]$Mod = "",
    [switch]$New,
    [string]$Id = "",
    [switch]$Debug,
    [switch]$Arm64
)
$ErrorActionPreference = "Stop"
$Sdk = $PSScriptRoot

if ($New) {
    if ($Mod -eq "") { Write-Host ".\build.ps1 -New MOD_FOLDER [-Id ID]"; exit 2 }
    if (Test-Path $Mod) { Write-Host "$Mod is already there"; exit 1 }
    Copy-Item -Recurse (Join-Path $Sdk "template") $Mod
    if (Test-Path (Join-Path $Mod "build")) { Remove-Item -Recurse -Force (Join-Path $Mod "build") }
    if ($Id -ne "") {
        $json = Get-Content -Raw (Join-Path $Mod "mod.json")
        [IO.File]::WriteAllText((Join-Path $Mod "mod.json"), $json.Replace("com.example.my-mod", $Id))
    }
    # the copy finds the SDK where it is now
    $cm = Get-Content -Raw (Join-Path $Mod "CMakeLists.txt")
    $sdkPath = $Sdk.Replace("\", "/")
    [IO.File]::WriteAllText((Join-Path $Mod "CMakeLists.txt"), $cm.Replace('${CMAKE_CURRENT_LIST_DIR}/..', $sdkPath))
    Write-Host "A new mod in ${Mod}: edit src\main.c and mod.json, then: .\build.ps1 $Mod"
    exit 0
}

if ($Mod -eq "") { $Mod = Join-Path $Sdk "template" }
if (-not (Test-Path (Join-Path $Mod "mod.json")) -or -not (Test-Path (Join-Path $Mod "CMakeLists.txt"))) {
    Write-Host "$Mod has no mod.json and CMakeLists.txt"; exit 1
}
$config = if ($Debug) { "Debug" } else { "Release" }
$arch = if ($Arm64) { "ARM64" } else { "x64" }
$build = Join-Path $Mod "build"

cmake -S $Mod -B $build -G "Visual Studio 17 2022" -A $arch "-DPAPERCUT_SDK=$($Sdk.Replace('\', '/'))"
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
cmake --build $build --config $config --target mod_package
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
Write-Host "Done: the zip in $build goes in Paper Cut's mods folder (or drop it on the window)."
