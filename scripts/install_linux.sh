#!/usr/bin/env bash
set -e

echo "=== RoadEye v2 Universal Installer (Ubuntu 22.04 / Linux) ==="

sudo apt update
sudo apt install -y build-essential cmake python3-pip python3-dev \
    libopencv-dev python3-opencv curl wget git ffmpeg v4l-utils

echo "Checking ROS2 Humble..."
if ! command -v ros2 &> /dev/null; then
    echo "Installing ROS2 Humble Desktop..."
    sudo apt install -y software-properties-common
    sudo add-apt-repository -y universe
    sudo curl -sSL https://raw.githubusercontent.com/ros/rosdistro/master/ros.key -o /usr/share/keyrings/ros-archive-keyring.gpg
    echo "deb [arch=$(dpkg --print-architecture) signed-by=/usr/share/keyrings/ros-archive-keyring.gpg] http://packages.ros.org/ros2/ubuntu $(. /etc/os-release && echo $UBUNTU_CODENAME) main" | sudo tee /etc/apt/sources.list.d/ros2.list > /dev/null
    sudo apt update
    sudo apt install -y ros-humble-desktop ros-humble-rosbridge-suite ros-dev-tools
fi

pip3 install --upgrade pip
pip3 install onnxruntime opencv-python numpy pyyaml matplotlib pyflann-py3 websockets flask

echo "Downloading ONNX models..."
python3 scripts/download_models.py

echo "=== RoadEye Setup Complete! ==="
