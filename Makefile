# Makefile for Advanced Robotics Platform

# Compiler settings
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I. -Isrc
TARGET = Robos

# Source files
SOURCES = main.cpp \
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
          src/Utils/PerformanceMonitor.cpp

# Object files
OBJECTS = $(SOURCES:.cpp=.o)

# Default target
all: $(TARGET)
	@echo ""
	@echo "========================================"
	@echo "Build complete! Run with: ./$(TARGET)"
	@echo "========================================"

# Link
$(TARGET): $(OBJECTS)
	@echo "Linking $(TARGET)..."
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile
%.o: %.cpp
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean
clean:
	@echo "Cleaning build files..."
	rm -f $(OBJECTS) $(TARGET)
	rm -rf logs/
	@echo "Clean complete!"

# Run
run: $(TARGET)
	@echo "Running $(TARGET)..."
	@echo ""
	./$(TARGET)

# Build and run
all-run: all run

# Debug build
debug: CXXFLAGS += -g -DDEBUG
debug: clean $(TARGET)
	@echo "Debug build complete!"

# Help
help:
	@echo "Advanced Robotics Platform - Makefile"
	@echo ""
	@echo "Available targets:"
	@echo "  make          - Build the project"
	@echo "  make run      - Build and run the project"
	@echo "  make clean    - Remove build files"
	@echo "  make debug    - Build with debug symbols"
	@echo "  make help     - Show this help message"

.PHONY: all clean run all-run debug help
