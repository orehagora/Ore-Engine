@echo off
rem Configure + build everything (RelWithDebInfo). Run from anywhere.
cd /d "%~dp0"
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 || exit /b 1
cmake --build build --config RelWithDebInfo -- /m:6 /nodeReuse:false || exit /b 1
