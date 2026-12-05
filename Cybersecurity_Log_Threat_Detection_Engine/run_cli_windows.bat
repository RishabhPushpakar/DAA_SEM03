@echo off
setlocal
cd /d "%~dp0"
if not exist build mkdir build
g++ -DCYBER_FORCE_CLI -std=c++17 -O2 -Wall -Wextra -Iinclude src\main.cpp src\engine.cpp src\algorithms.cpp -o build\CyberLogCLI.exe
if errorlevel 1 (
  echo CLI build failed.
  pause
  exit /b 1
)
if not exist results mkdir results
build\CyberLogCLI.exe
pause
