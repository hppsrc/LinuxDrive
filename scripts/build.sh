#!/bin/bash
# ! AI assisted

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
    debug)	cmake -B build -DCMAKE_BUILD_TYPE=Debug ;;
    *)		cmake -B build -DCMAKE_BUILD_TYPE=Release ;;
esac

echo "=== BUILDING ==="
VERBOSE=1 cmake --build build -j$(nproc)

echo "=== RUNNING ==="
./out/linuxdrive

echo "=== DONE ==="