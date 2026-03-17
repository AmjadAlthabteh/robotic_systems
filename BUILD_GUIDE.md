# 🔨 Build Guide - Advanced Robotics Platform

## Prerequisites

### Compiler Requirements
- **C++17** or later (C++20 recommended)
- GCC 7+, Clang 5+, or MSVC 2017+

### Standard Libraries Required
- `<iostream>`, `<string>`, `<vector>`, `<map>`, `<array>`
- `<chrono>`, `<thread>` (for timing and delays)
- `<filesystem>` (for log directory creation)
- `<random>` (for sensor noise simulation)
- `<cmath>`, `<algorithm>`, `<sstream>`, `<iomanip>`

---

## Project Structure

```
Robos/
├── main.cpp
├── src/
│   ├── Core/
│   │   ├── Robot.hpp
│   │   └── Robot.cpp
│   ├── Systems/
│   │   ├── RobotSpecs.hpp
│   │   ├── BatterySystem.hpp
│   │   ├── BatterySystem.cpp
│   │   ├── MotionSystem.hpp
│   │   ├── MotionSystem.cpp
│   │   ├── VisionSystem.hpp
│   │   ├── VisionSystem.cpp
│   │   └── (Wheel files...)
│   ├── Sensors/
│   │   ├── IMUSensor.hpp
│   │   ├── IMUSensor.cpp
│   │   ├── GPSSensor.hpp
│   │   ├── GPSSensor.cpp
│   │   ├── LIDARSensor.hpp
│   │   └── LIDARSensor.cpp
│   ├── Controllers/
│   │   ├── PIDController.hpp
│   │   └── PIDController.cpp
│   ├── Navigation/
│   │   ├── PathPlanner.hpp
│   │   └── PathPlanner.cpp
│   ├── Mission/
│   │   ├── MissionController.hpp
│   │   └── MissionController.cpp
│   ├── GUI/
│   │   ├── Dashboard.hpp
│   │   └── Dashboard.cpp
│   └── Utils/
│       ├── Logger.hpp
│       ├── Logger.cpp
│       ├── PerformanceMonitor.hpp
│       └── PerformanceMonitor.cpp
└── logs/ (auto-created)
```

---

## Compilation Options

### Option 1: Manual Compilation (GCC/Clang)

#### Basic Command:
```bash
g++ -std=c++17 -O2 -o Robos \
  main.cpp \
  src/Core/Robot.cpp \
  src/Systems/BatterySystem.cpp \
  src/Systems/MotionSystem.cpp \
  src/Systems/VisionSystem.cpp \
  src/Hardware/Wheel.cpp \
  src/Sensors/IMUSensor.cpp \
  src/Sensors/GPSSensor.cpp \
  src/Sensors/LIDARSensor.cpp \
  src/Controllers/PIDController.cpp \
  src/Navigation/PathPlanner.cpp \
  src/Mission/MissionController.cpp \
  src/GUI/Dashboard.cpp \
  src/Utils/Logger.cpp \
  src/Utils/PerformanceMonitor.cpp
```

#### With Warnings and Optimizations:
```bash
g++ -std=c++17 -Wall -Wextra -O3 -march=native -o Robos \
  main.cpp \
  src/Core/Robot.cpp \
  src/Systems/BatterySystem.cpp \
  src/Systems/MotionSystem.cpp \
  src/Systems/VisionSystem.cpp \
  src/Hardware/Wheel.cpp \
  src/Sensors/IMUSensor.cpp \
  src/Sensors/GPSSensor.cpp \
  src/Sensors/LIDARSensor.cpp \
  src/Controllers/PIDController.cpp \
  src/Navigation/PathPlanner.cpp \
  src/Mission/MissionController.cpp \
  src/GUI/Dashboard.cpp \
  src/Utils/Logger.cpp \
  src/Utils/PerformanceMonitor.cpp
```

---

### Option 2: Using CMake (Recommended)

Create a `CMakeLists.txt` file:

```cmake
cmake_minimum_required(VERSION 3.10)
project(AdvancedRobotics)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add executable
add_executable(Robos
    main.cpp
    src/Core/Robot.cpp
    src/Systems/BatterySystem.cpp
    src/Systems/MotionSystem.cpp
    src/Systems/VisionSystem.cpp
    src/Hardware/Wheel.cpp
    src/Sensors/IMUSensor.cpp
    src/Sensors/GPSSensor.cpp
    src/Sensors/LIDARSensor.cpp
    src/Controllers/PIDController.cpp
    src/Navigation/PathPlanner.cpp
    src/Mission/MissionController.cpp
    src/GUI/Dashboard.cpp
    src/Utils/Logger.cpp
    src/Utils/PerformanceMonitor.cpp
)

# Include directories
target_include_directories(Robos PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Compiler flags
if(MSVC)
    target_compile_options(Robos PRIVATE /W4)
else()
    target_compile_options(Robos PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Enable optimization in Release mode
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native")
```

Then build:
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

---

### Option 3: Visual Studio (Windows)

1. Create a new C++ Console Application project
2. Add all `.cpp` files to the project
3. Set C++ Language Standard to C++17 or later:
   - Project Properties → C/C++ → Language → C++ Language Standard → ISO C++17
4. Build the project (F7)
5. Run (F5)

**Note:** On Windows, you may need to enable ANSI escape codes in your terminal for colors to work properly. Windows Terminal and recent versions of PowerShell support this by default.

---

### Option 4: Makefile

Create a `Makefile`:

```makefile
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = Robos

SOURCES = main.cpp \
          src/Core/Robot.cpp \
          src/Systems/BatterySystem.cpp \
          src/Systems/MotionSystem.cpp \
          src/Systems/VisionSystem.cpp \
          src/Hardware/Wheel.cpp \
          src/Sensors/IMUSensor.cpp \
          src/Sensors/GPSSensor.cpp \
          src/Sensors/LIDARSensor.cpp \
          src/Controllers/PIDController.cpp \
          src/Navigation/PathPlanner.cpp \
          src/Mission/MissionController.cpp \
          src/GUI/Dashboard.cpp \
          src/Utils/Logger.cpp \
          src/Utils/PerformanceMonitor.cpp

OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
```

Then:
```bash
make          # Compile
make run      # Compile and run
make clean    # Clean build files
```

---

## Platform-Specific Notes

### Windows
- Use `\` instead of `/` for paths in manual commands
- Enable ANSI escape codes for colored output
- Consider using Windows Terminal for best experience
- May need to link against additional libraries for `<filesystem>`

### Linux/macOS
- Should work out of the box with GCC or Clang
- May need to link `stdc++fs` for filesystem support on older compilers:
  ```bash
  g++ ... -lstdc++fs
  ```

---

## Troubleshooting

### Issue: "filesystem not found"
**Solution:** Make sure you're using C++17 or later. On older GCC, you may need to link with `-lstdc++fs`.

### Issue: Colors not showing in terminal
**Solution:**
- Windows: Use Windows Terminal or enable ANSI escape codes
- Linux/macOS: Should work by default in most terminals

### Issue: "undefined reference" errors
**Solution:** Make sure all `.cpp` files are included in the compilation command.

### Issue: Include path errors
**Solution:** Make sure you're compiling from the project root directory, or adjust include paths accordingly.

---

## Running the Program

After successful compilation:

### Linux/macOS:
```bash
./Robos
```

### Windows:
```bash
Robos.exe
```

The program will:
1. Display a beautiful ASCII banner
2. Show system specifications
3. Initialize all subsystems
4. Run a 100-iteration simulation at 10 Hz
5. Display real-time dashboard with telemetry
6. Save logs to `logs/` directory
7. Display final performance report

---

## Expected Output

You should see:
- 🎨 Colorful ASCII art banner
- 📊 System specifications table
- 🤖 Real-time dashboard with:
  - Battery level and voltage
  - Current and target speed
  - Position and heading
  - Obstacle detection
  - Mission status
  - Sensor readings (IMU, GPS)
  - Performance metrics
- 📝 Log files in `logs/` directory
- 📈 Final performance report

---

## Performance

The simulation runs at **10 Hz** (100ms per iteration) by default. On modern hardware, you should see:
- Frame time: ~1-5ms
- Low CPU usage
- Smooth real-time visualization

---

## Next Steps

After successful build:
1. ✅ Run the program and observe the dashboard
2. ✅ Check the `logs/` directory for output files
3. ✅ Modify waypoints in `Robot::initialize()` to change the path
4. ✅ Adjust PID gains for different control behavior
5. ✅ Create custom missions using the Mission Controller
6. ✅ Add new sensors or controllers as needed

---

## Support

If you encounter issues:
1. Check compiler version (must support C++17)
2. Verify all source files are present
3. Check include paths are correct
4. Review error messages carefully
5. Ensure sufficient permissions for log file creation

---

## Quick Start Commands

### Fastest way to build and run:

#### Linux/macOS (one-liner):
```bash
g++ -std=c++17 -O2 main.cpp src/**/*.cpp -o Robos && ./Robos
```

#### Windows (PowerShell):
```powershell
g++ -std=c++17 -O2 main.cpp (Get-ChildItem -Recurse src/*.cpp).FullName -o Robos.exe; .\Robos.exe
```

---

Happy Building! 🚀🤖
