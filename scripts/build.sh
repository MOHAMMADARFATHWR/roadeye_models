#!/usr/bin/env bash
set -e

echo "=== Building RoadEye v2 Universal Stack ==="

if command -v colcon &> /dev/null && [ -d "ros2_ws" ]; then
    echo "Building ROS2 C++ Workspace with colcon..."
    cd ros2_ws
    colcon build --symlink-install --cmake-args -DCMAKE_BUILD_TYPE=Release
    source install/setup.bash
    cd ..
else
    echo "Colcon not found or non-ROS environment. Building C++ core with CMake..."
    mkdir -p build && cd build
    cmake .. -DCMAKE_BUILD_TYPE=Release
    cmake --build . --config Release
    cd ..
fi

echo "=== Build Complete! ==="
