#!/bin/bash
# Rebuilds the pass and reruns the LLVM flow for every kernel.
set -e
bash $(dirname "$0")/build_pass.sh
for k in sobel gauss median conv5; do
  echo "== $k"; bash $(dirname "$0")/partition.sh $k 2>&1 | tail -2
done
