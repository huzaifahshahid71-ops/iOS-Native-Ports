@echo off
rem Build a Paper Cut native mod (docs/MOD_SDK.md): build.bat [MOD_FOLDER]; with no folder, the SDK's template.
rem The work is build.ps1's; this lets a double-click run it.
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0build.ps1" %*
if errorlevel 1 pause
