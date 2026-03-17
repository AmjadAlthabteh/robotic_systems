@echo off
echo.
echo ========================================
echo   Advanced Robotics Platform v2.0
echo ========================================
echo.
echo Starting simulation...
echo.

REM Check if executable exists
if not exist "Robos.exe" (
    echo ERROR: Robos.exe not found!
    echo.
    echo Please build the project first:
    echo   1. Double-click: OPEN_IN_VISUAL_STUDIO.bat
    echo   2. Press Ctrl + F5 in Visual Studio
    echo.
    pause
    exit /b 1
)

REM Run the program
Robos.exe

echo.
echo ========================================
echo   Simulation Complete!
echo ========================================
echo.
echo Check the logs\ folder for output files
echo.
pause
