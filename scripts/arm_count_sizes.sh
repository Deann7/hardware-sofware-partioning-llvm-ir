#!/bin/bash
# Dynamic ARM instruction count per image for the larger image sizes -> results/arm_count_sizes.csv
set -e; cd "$(dirname "$0")/.."; T=$(mktemp -d /dev/shm/armXXXXXX); trap "rm -rf $T" EXIT
declare -A fn=([sobel]=sobel_codesign_filter [gauss]=gauss_filter [median]=median_filter [conv5]=conv5_filter)
cnt() { qemu-arm -one-insn-per-tb -d exec,nochain -D /dev/stdout $1 $2 | LC_ALL=C grep -c '^Trace'; }
one() { local k=$1 s=$2 o=$3 W=${2%x*} H=${2#*x}; local b=$T/${k}_${s}_$o
  arm-linux-gnueabihf-g++ -$o -mcpu=cortex-a9 -mfpu=neon -mfloat-abi=hard -static -DIMG_WW=$W -DIMG_HH=$H -DKREF=${fn[$k]} -Ikernels_var/${k}_$s arm/armcount_size.cpp -o $b
  echo "$k,$s,$o,$(( $(cnt $b 1) - $(cnt $b 0) ))"; }
export -f one cnt; R=results/arm_count_sizes.csv; [ -f $R ] || echo "kernel,size,opt,instr_per_image" > $R  # finished rows are kept
for s in 512x512 1920x1080; do for k in sobel gauss conv5 median; do for o in O3 O2; do [ $s$o = 1920x1080O2 ] || grep -q "^$k,$s,$o," $R || one $k $s $o | tee -a $R; done; done; done
