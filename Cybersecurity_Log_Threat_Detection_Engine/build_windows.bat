@echo off
setlocal
cd /d "%~dp0"
where g++ >nul 2>nul
if errorlevel 1 (
  echo GCC was not found. Install MinGW-w64 and add its bin folder to PATH.
  pause
  exit /b 1
)
if not exist build mkdir build
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src\main.cpp src\engine.cpp src\algorithms.cpp -o build\CyberLogEngine.exe -mwindows -lcomctl32
if errorlevel 1 (
  echo Build failed. Read the compiler messages above.
  pause
  exit /b 1
)
if not exist results mkdir results
echo Build successful. Starting desktop application...
start "CyberLog" build\CyberLogEngine.exe
endlocal
