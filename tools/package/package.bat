@echo off
rem M7 packaging: one script for the publishable build (docs/reports/m7).
rem   tools\package\package.bat [Development|Shipping] [engine dir]
rem 1. builds management (build\all, Release: the libraries the game links),
rem 2. runs Unreal's BuildCookRun (as M1 did) into build\package (the game in build\package\Windows),
rem    management's data staged beside the project as FootballData (Football.Build.cs), checked below,
rem 3. zips the packaged game as build\Football-beta-<config>.zip (the fallback to the installer),
rem 4. compiles the Inno Setup installer (tools\package\football.iss) when Inno Setup 6 is installed.
rem Nothing is downloaded. Close the editor first (a cook needs the project's files).
setlocal EnableExtensions

set CONFIG=%~1
if "%CONFIG%"=="" set CONFIG=Development
set ENGINE=%~2
if "%ENGINE%"=="" set ENGINE=D:\UE_5.8
set ROOT=%~dp0..\..
for %%I in ("%ROOT%") do set ROOT=%%~fI
set PROJECT=%ROOT%\unreal\Football\Football.uproject
set OUT=%ROOT%\build\package
set GAME=%OUT%\Windows
set ZIP=%ROOT%\build\Football-beta-%CONFIG%.zip

if not exist "%ENGINE%\Engine\Build\BatchFiles\RunUAT.bat" (
    echo No Unreal Engine at %ENGINE% ^(give its folder as the second argument^).
    exit /b 1
)

echo [1/4] Building management (build\all, Release)
cmake --build "%ROOT%\build\all" --config Release --target footballmgmt_play -- /m
if errorlevel 1 exit /b 1

echo [2/4] BuildCookRun (%CONFIG%) into %OUT%
call "%ENGINE%\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun -project="%PROJECT%" -platform=Win64 -clientconfig=%CONFIG% -build -cook -stage -pak -prereqs -archive -archivedirectory="%OUT%" -unattended -nop4 -utf8output
if errorlevel 1 exit /b 1

rem management's data beside the project (staged by Football.Build.cs; copied here if a stage ever missed it)
if not exist "%GAME%\Football\FootballData\league\teams.json" (
    echo FootballData was not staged: copying data\ beside the project
    robocopy "%ROOT%\data" "%GAME%\Football\FootballData" /E /NFL /NDL /NJH /NJS >nul
    if errorlevel 8 exit /b 1
)

echo [3/4] Zipping the packaged game: %ZIP%
if exist "%ZIP%" del "%ZIP%"
powershell -NoProfile -Command "Compress-Archive -Path '%GAME%\*' -DestinationPath '%ZIP%' -CompressionLevel Optimal"
if errorlevel 1 exit /b 1

echo [4/4] The installer (Inno Setup 6)
set ISCC=
if exist "%ProgramFiles(x86)%\Inno Setup 6\ISCC.exe" set ISCC=%ProgramFiles(x86)%\Inno Setup 6\ISCC.exe
if exist "%ProgramFiles%\Inno Setup 6\ISCC.exe" set ISCC=%ProgramFiles%\Inno Setup 6\ISCC.exe
if exist "%LOCALAPPDATA%\Programs\Inno Setup 6\ISCC.exe" set ISCC=%LOCALAPPDATA%\Programs\Inno Setup 6\ISCC.exe
if "%ISCC%"=="" (
    echo Inno Setup 6 is not installed: the zip is the build to share. Install it, then run this again, or:
    echo   ISCC.exe /DGameDir="%GAME%" "%ROOT%\tools\package\football.iss"
    exit /b 0
)
"%ISCC%" /DGameDir="%GAME%" /DOutDir="%ROOT%\build\installer" "%ROOT%\tools\package\football.iss"
if errorlevel 1 exit /b 1
echo Done: %GAME%, %ZIP% and build\installer
exit /b 0
