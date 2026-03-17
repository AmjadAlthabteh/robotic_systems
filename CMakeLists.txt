cmake_minimum_required(VERSION 3.10)
project(AdvancedRobotics)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Collect all source files
file(GLOB_RECURSE SOURCES
    "src/**/*.cpp"
    "main.cpp"
)

# Create executable
add_executable(Robos ${SOURCES})

# Include directories - add src to include path
target_include_directories(Robos PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Compiler-specific options
if(MSVC)
    target_compile_options(Robos PRIVATE /W4 /utf-8)
    # Enable ANSI colors on Windows
    target_compile_definitions(Robos PRIVATE _CRT_SECURE_NO_WARNINGS)
else()
    target_compile_options(Robos PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Optimization flags for Release
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    if(MSVC)
        target_compile_options(Robos PRIVATE /O2)
    else()
        target_compile_options(Robos PRIVATE -O3 -march=native)
    endif()
endif()

# Link filesystem library if needed (for older compilers)
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(Robos stdc++fs)
endif()

# Print build info
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
