@echo off
rem Builds the management libraries the Unreal module links (footballmgmt, footballmgmt_play), Release, with CMake.
rem Run by the Football targets' pre-build step; safe to run by hand.
setlocal
pushd "%~dp0..\..\.."
if not exist build\all\CMakeCache.txt (
    cmake -S . -B build/all -G "Visual Studio 17 2022" -A x64 || goto fail
)
cmake --build build/all --config Release --target footballmgmt_play || goto fail
popd
exit /b 0
:fail
popd
echo build_mgmt: the management libraries failed to build 1>&2
exit /b 1
