# 🚀 Quick Start Guide - Advanced Robotics Platform

## ⚡ Super Fast Start

### Windows:
```bash
# Just double-click or run:
build.bat
Robos.exe
```

### Linux/macOS:
```bash
# Make script executable (first time only)
chmod +x build.sh

# Build and run
./build.sh
./Robos
```

---

## 📋 Prerequisites

### Required:
- **C++17 compatible compiler**
  - Windows: MinGW-w64 or MSVC 2017+
  - Linux: GCC 7+ or Clang 5+
  - macOS: Xcode Command Line Tools

### Optional (but recommended):
- **CMake** 3.10+ (for easier building)
- **Make** (for Makefile support)

---

## 🔧 Installation

### Windows:

1. **Install MinGW-w64:**
   - Download from: https://www.mingw-w64.org/
   - Or use MSYS2: https://www.msys2.org/
   - Add to PATH

2. **Install CMake (optional):**
   - Download from: https://cmake.org/download/
   - Add to PATH

### Linux (Ubuntu/Debian):
```bash
sudo apt update
sudo apt install build-essential cmake
```

### macOS:
```bash
# Install Xcode Command Line Tools
xcode-select --install

# Install CMake (optional, via Homebrew)
brew install cmake
```

---

## 🏗️ Building the Project

You have **4 easy options**:

### Option 1: Build Script (Easiest!)

#### Windows:
```bash
build.bat
```

#### Linux/macOS:
```bash
chmod +x build.sh    # First time only
./build.sh
```

### Option 2: CMake (Recommended)

```bash
mkdir build
cd build
cmake ..
cmake --build .

# Run
./Robos              # Linux/macOS
# or
build\Robos.exe      # Windows
```

### Option 3: Makefile

```bash
make          # Build
make run      # Build and run
make clean    # Clean build files
```

### Option 4: Manual Compilation

#### Windows:
```bash
g++ -std=c++17 -O2 -I. -Isrc main.cpp src/**/*.cpp -o Robos.exe
```

#### Linux/macOS:
```bash
g++ -std=c++17 -O2 -I. -Isrc main.cpp src/*/*.cpp -o Robos
```

---

## ▶️ Running the Program

### After building:

#### Windows:
```bash
Robos.exe
# or if using CMake:
build\Robos.exe
```

#### Linux/macOS:
```bash
./Robos
# or if using CMake:
./build/Robos
```

---

## 📊 What You'll See

When you run the program, you'll see:

1. **🎨 Beautiful ASCII Art Banner**
   ```
   ██████╗  ██████╗ ██████╗  ██████╗ ████████╗██╗ ██████╗███╗   ██╗
   ...
   ```

2. **📋 System Specifications**
   - Robot weight, speed, torque
   - Sensor specifications (IMU, GPS, LIDAR)
   - Control systems info

3. **🎯 Real-Time Dashboard** (updates 10 times/second)
   - Battery level with progress bar
   - Current speed and position
   - Mission status
   - Sensor readings
   - Performance metrics
   - Obstacle detection

4. **📝 Automatic Logging**
   - Creates `logs/` directory
   - Saves telemetry data to CSV
   - Logs all events with timestamps

5. **📈 Final Performance Report**
   - Statistics on all systems
   - Timing information
   - Success/completion status

---

## 📁 Project Structure

```
Robos/
├── main.cpp                    # Entry point
├── CMakeLists.txt              # CMake configuration
├── Makefile                    # Makefile for make command
├── build.bat                   # Windows build script
├── build.sh                    # Linux/macOS build script
├── QUICKSTART.md              # This file
├── ENHANCEMENTS.md            # Feature documentation
├── BUILD_GUIDE.md             # Detailed build guide
│
├── src/
│   ├── Core/
│   │   ├── Robot.hpp          # Main robot controller
│   │   └── Robot.cpp
│   │
│   ├── Systems/
│   │   ├── RobotSpecs.hpp     # System constants
│   │   ├── BatterySystem.*    # Power management
│   │   ├── MotionSystem.*     # 4-wheel drive
│   │   └── VisionSystem.hpp   # Depth camera
│   │
│   ├── Hardware/
│   │   ├── wheel.hpp          # Individual wheel
│   │   └── Wheel.cpp
│   │
│   ├── Sensors/
│   │   ├── IMUSensor.*        # 9-axis IMU
│   │   ├── GPSSensor.*        # GPS positioning
│   │   └── LIDARSensor.*      # 360° LIDAR
│   │
│   ├── Controllers/
│   │   └── PIDController.*    # PID control
│   │
│   ├── Navigation/
│   │   └── PathPlanner.*      # Path planning
│   │
│   ├── Mission/
│   │   └── MissionController.* # Mission management
│   │
│   ├── GUI/
│   │   └── Dashboard.*        # Real-time display
│   │
│   └── Utils/
│       ├── Logger.*           # Logging system
│       └── PerformanceMonitor.* # Performance tracking
│
└── logs/                       # Auto-generated logs
    ├── robot_log_*.txt        # Event logs
    └── robot_data_*.csv       # Telemetry data
```

---

## 🐛 Troubleshooting

### "g++ not found" or "command not found"
- **Windows:** Install MinGW-w64 and add to PATH
- **Linux:** `sudo apt install build-essential`
- **macOS:** `xcode-select --install`

### "filesystem not found" error
- Update to GCC 8+ or use C++17 flag
- Some older compilers need: `-lstdc++fs`

### Colors not showing in terminal
- **Windows:** Use Windows Terminal or newer PowerShell
- **Linux/macOS:** Most terminals support ANSI colors by default

### "Permission denied" on Linux/macOS
```bash
chmod +x build.sh
chmod +x Robos
```

### Build errors about missing files
- Make sure you're in the project root directory
- Check that all files in `src/` exist
- Try `make clean` then rebuild

---

## 🎮 Usage Examples

### Run the default simulation:
```bash
./Robos
```

### Watch the logs in real-time:
```bash
# In another terminal:
tail -f logs/robot_log_*.txt
```

### View telemetry data:
```bash
# Open the CSV file with Excel, LibreOffice, or:
cat logs/robot_data_*.csv
```

---

## 🔧 Customization

### Change waypoints:
Edit `src/Core/Robot.cpp` in the `initialize()` function:
```cpp
addWaypoint(10.0, 10.0, 1.5);  // x, y, speed
addWaypoint(20.0, 15.0, 1.8);
```

### Adjust PID gains:
Edit `src/Core/Robot.cpp` constructor:
```cpp
speedController(1.2, 0.1, 0.05),    // Kp, Ki, Kd
headingController(2.0, 0.05, 0.1),
```

### Change simulation duration:
Edit `main.cpp`:
```cpp
const int maxIterations = 100;  // Change this value
```

---

## 📚 Learn More

- **ENHANCEMENTS.md** - Complete feature documentation
- **BUILD_GUIDE.md** - Detailed build instructions
- **Source code** - Well-commented and organized

---

## 🎯 Quick Commands Cheat Sheet

```bash
# Windows
build.bat          # Build
Robos.exe          # Run

# Linux/macOS
./build.sh         # Build
./Robos            # Run

# Using Make
make               # Build
make run           # Build and run
make clean         # Clean

# Using CMake
mkdir build && cd build
cmake ..
cmake --build .
./Robos            # Run
```

---

## ✅ System Requirements

- **CPU:** Any modern processor
- **RAM:** ~50 MB
- **Disk:** ~10 MB
- **OS:** Windows 7+, Linux, macOS 10.12+
- **Compiler:** C++17 support required

---

## 🚀 You're Ready!

Just run the build script for your platform and enjoy the simulation!

```bash
# Windows
build.bat && Robos.exe

# Linux/macOS
./build.sh && ./Robos
```

**Enjoy your Advanced Robotics Platform!** 🤖✨
