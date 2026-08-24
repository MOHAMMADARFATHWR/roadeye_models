#!/bin/bash
# RoadEye System Setup Script for Ubuntu 24.04 LTS & ROS2 Humble

set -e

echo "=========================================================="
echo "      RoadEye Level-3 ADAS — Environment Setup"
echo "=========================================================="

# Setup ROS2 Repository GPG Key & Source
sudo mkdir -p /usr/share/keyrings
curl -sSL https://raw.githubusercontent.com/ros/rosdistro/master/ros.key | sudo tee /usr/share/keyrings/ros-archive-keyring.gpg > /dev/null
echo "deb [arch=$(dpkg --print-architecture) signed-by=/usr/share/keyrings/ros-archive-keyring.gpg] http://packages.ros.org/ros2/ubuntu $(. /etc/os-release && echo $UBUNTU_CODENAME) main" | sudo tee /etc/apt/sources.list.d/ros2.list > /dev/null

sudo apt update
sudo apt install -y \
    build-essential \
    cmake \
    git \
    libyaml-cpp-dev \
    libopencv-dev \
    nlohmann-json3-dev \
    python3-pip \
    python3-colcon-common-extensions \
    ros-humble-desktop \
    ros-humble-cv-bridge \
    ros-humble-image-transport \
    ros-humble-tf2 \
    ros-humble-tf2-ros \
    ros-humble-tf2-geometry-msgs

# Install Node dependencies for Web Dashboard
if command -v npm &> /dev/null; then
    echo "Installing Dashboard NPM Dependencies..."
    cd dashboard && npm install && cd ..
fi

echo "Setup completed successfully!"
