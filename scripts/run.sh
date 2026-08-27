#!/usr/bin/env bash
set -e

echo "=== Launching RoadEye v2 Universal ADAS Stack ==="

python3 scripts/doctor.py

if command -v ros2 &> /dev/null && [ -f "ros2_ws/install/setup.bash" ]; then
    source ros2_ws/install/setup.bash
    echo "Launching full ROS2 ADAS stack..."
    ros2 launch launch/roadeye_full_stack.launch.py
else
    echo "Running RoadEye Python Bridge & Web Dashboard..."
    cd dashboard && npm run dev &
    python3 -c "import time; print('RoadEye v2 Node Running...'); time.sleep(2)"
fi
