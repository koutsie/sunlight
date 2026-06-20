#!/bin/bash
set -e
mkdir -p build
cd build
psp-cmake -DBUILD_PRX=1 ..
make
cp sunlight.prx ../
echo "sunlight.prx"
