#!/bin/bash

echo "========================================"
echo "Advanced Robotics Platform - Build Script"
echo "========================================"
echo ""

# Check if CMake is available
if command -v cmake &> /dev/null; then
    echo "Using CMake to build..."
    echo ""

    # Create build directory
    mkdir -p build
    cd build

    # Configure and build
    cmake .. -DCMAKE_BUILD_TYPE=Release
    if [ $? -ne 0 ]; then
        echo "CMake configuration failed! Trying manual build..."
        cd ..
        manual_build
    else
        cmake --build .
        if [ $? -eq 0 ]; then
            echo ""
            echo "Build successful! Executable: build/Robos"
            cd ..
            exit 0
        else
            echo "Build failed!"
            cd ..
            exit 1
        fi
    fi
else
    manual_build
fi

manual_build() {
    echo ""
    echo "Manual compilation with g++..."
    echo ""

    # Check if g++ is available
    if ! command -v g++ &> /dev/null; then
        echo "ERROR: g++ compiler not found!"
        echo "Please install g++ (sudo apt install build-essential on Ubuntu)"
        exit 1
    fi

    # Compile with g++
    g++ -std=c++17 -O2 -I. -Isrc \
        main.cpp \
        src/Core/Robot.cpp \
        src/Systems/BatterySystem.cpp \
        src/Systems/MotionSystem.cpp \
        src/Hardware/Wheel.cpp \
        src/Sensors/IMUSensor.cpp \
        src/Sensors/GPSSensor.cpp \
        src/Sensors/LIDARSensor.cpp \
        src/Controllers/PIDController.cpp \
        src/Navigation/PathPlanner.cpp \
        src/Mission/MissionController.cpp \
        src/GUI/Dashboard.cpp \
        src/Utils/Logger.cpp \
        src/Utils/PerformanceMonitor.cpp \
        -o Robos

    if [ $? -eq 0 ]; then
        echo ""
        echo "Build successful! Executable: ./Robos"
    else
        echo ""
        echo "Build failed!"
        exit 1
    fi
}

echo ""
echo "========================================"
echo "To run the program: ./Robos"
echo "  or: ./build/Robos (if using CMake)"
echo "========================================"
