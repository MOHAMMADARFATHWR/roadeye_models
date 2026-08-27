#!/usr/bin/env bash
set -e

echo "=== RoadEye v2 Universal Installer (macOS Apple Silicon / Intel) ==="

if ! command -v brew &> /dev/null; then
    echo "Homebrew required. Please install Homebrew first."
    exit 1
fi

brew install cmake python@3.10 opencv ffmpeg

pip3 install --upgrade pip
pip3 install onnxruntime opencv-python numpy pyyaml matplotlib websockets flask

python3 scripts/download_models.py

echo "=== RoadEye macOS Setup Complete! ==="
