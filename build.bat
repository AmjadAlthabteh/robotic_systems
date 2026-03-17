@echo off
echo ========================================
echo Advanced Robotics Platform - Build Script
echo ========================================
echo.

REM Check if CMake is available
where cmake >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo CMake not found! Attempting manual compilation...
    goto MANUAL_BUILD
)

echo Using CMake to build...
echo.

REM Create build directory
if not exist build mkdir build
cd build

REM Configure and build
cmake .. -G "MinGW Makefiles"
if %ERRORLEVEL% NEQ 0 (
    echo CMake configuration failed! Trying manual build...
    cd ..
    goto MANUAL_BUILD
)

cmake --build .
if %ERRORLEVEL% NEQ 0 (
    echo Build failed!
    cd ..
    exit /b 1
)

echo.
echo Build successful! Executable: build\Robos.exe
cd ..
goto END

:MANUAL_BUILD
echo.
echo Manual compilation with g++...
echo.

g++ --version >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: g++ compiler not found!
    echo Please install MinGW or MSVC
    exit /b 1
)

g++ -std=c++17 -O2 -I. -Isrc ^
    main.cpp ^
    src/Core/Robot.cpp ^
    src/Systems/BatterySystem.cpp ^
    src/Systems/MotionSystem.cpp ^
    src/Hardware/Wheel.cpp ^
    src/Sensors/IMUSensor.cpp ^
    src/Sensors/GPSSensor.cpp ^
    src/Sensors/LIDARSensor.cpp ^
    src/Controllers/PIDController.cpp ^
    src/Navigation/PathPlanner.cpp ^
    src/Mission/MissionController.cpp ^
    src/GUI/Dashboard.cpp ^
    src/Utils/Logger.cpp ^
    src/Utils/PerformanceMonitor.cpp ^
    -o Robos.exe

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Build successful! Executable: Robos.exe
) else (
    echo.
    echo Build failed!
    exit /b 1
)

:END
echo.
echo ========================================
echo To run the program: Robos.exe
echo   or: build\Robos.exe (if using CMake)
echo ========================================
