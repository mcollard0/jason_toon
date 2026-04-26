#!/bin/bash
set -e

echo "Building jason_toon for Windows using MinGW-w64..."

# Create a separate build directory for Windows
mkdir -p build_win
cd build_win

# Configure CMake with the MinGW toolchain
cmake -DCMAKE_TOOLCHAIN_FILE=../mingw-toolchain.cmake -DCMAKE_BUILD_TYPE=Release ..

# Build the project
cmake --build .

echo "Build complete. Check the build_win directory for jason_toon.exe."
