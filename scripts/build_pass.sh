#!/bin/bash
set -e
cd "$(dirname "$0")/../pass"
mkdir -p build
clang++-18 -shared -fPIC -O2 $(llvm-config-18 --cxxflags) HwSwPartition.cpp -o build/HwSwPartition.so
echo built
