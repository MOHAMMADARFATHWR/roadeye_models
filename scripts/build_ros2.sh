#!/bin/bash
# RoadEye ROS2 Workspace Build Script

set -e

echo "Building RoadEye ROS2 C++17 Workspace..."

cd ros2_ws
colcon build --symlink-install --cmake-args -DCMAKE_BUILD_TYPE=Release
source install/setup.bash
cd ..

echo "Workspace build complete!"
#!/bin/bash
# RoadEye ROS2 Workspace Build Script
set -e

echo "Building RoadEye ROS2 C++17 Workspace..."

cd ros2_ws
colcon build --symlink-install --cmake-args \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
source install/setup.bash

# Merge each package's compile_commands.json into one file clangd can find
python3 - <<'PY'
import json, glob, pathlib
entries = []
for f in glob.glob("build/*/compile_commands.json"):
    entries += json.load(open(f))
pathlib.Path("compile_commands.json").write_text(json.dumps(entries, indent=2))
PY

cd ..
echo "Workspace build complete!"