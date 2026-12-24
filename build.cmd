@echo off
cd /d "%~dp0"
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 || exit /b 1
cmake --build build --config Release --parallel 4 || exit /b 1
if not exist bin mkdir bin
copy /Y build\Release\Lab2.exe bin\Lab2.exe >nul || exit /b 1
