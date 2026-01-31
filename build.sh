#!/bin/bash
rm -rf build
mkdir build
cd build || exit 1
cmake ..
make
echo "Build done. Run example:"
echo "   ./lab5"
