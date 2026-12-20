#!/bin/bash
# ! AI assisted by Gemini 4 Hydrogen High

set -e

if [ "$1" = "clean" ]; then
    echo "=== CLEANING ==="
    rm -rf build
    rm -rf bin
    rm -rf out
	echo "=== DONE ==="
    exit 0
fi

case "$1" in
    d)	cmake -B build -DCMAKE_BUILD_TYPE=Debug ;;
    *)		cmake -B build -DCMAKE_BUILD_TYPE=Release ;;
esac

echo "=== BUILDING ==="
VERBOSE=1 cmake --build build -j$(nproc)

echo "=== DONE ==="