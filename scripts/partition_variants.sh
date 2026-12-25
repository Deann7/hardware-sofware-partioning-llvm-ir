#!/bin/bash
# Pass output for the revision experiments: kernels_var/<kernel>_<W>x<H>/gen (other image sizes) and
# kernels_var/<kernel>_opt/gen (64x64, value-range narrowing and shared min/max comparators).
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd); PLUGIN=$ROOT/pass/build/HwSwPartition.so
O='function(loop(loop-unroll-full),sroa,instcombine,simplifycfg,loop(loop-unroll-full),sroa,instcombine,simplifycfg,early-cse,instcombine,simplifycfg)'
one() { # kernel tag W H options...
  local k=$1 d=$ROOT/kernels_var/$1_$2 W=$3 H=$4; shift 4; local G=$d/gen; mkdir -p $G
  cp $ROOT/kernels/$k/kcfg.h $ROOT/kernels/$k/op.h $d/
  sed -e "s/\[64\]\[64\]/[$H][$W]/g" -e "s/y < 64/y < $H/; s/x < 64/x < $W/" -e "s/y == 63/y == $((H-1))/; s/x == 63/x == $((W-1))/" \
      -e "s/y >= 62/y >= $((H-2))/; s/x >= 62/x >= $((W-2))/; s/y > 61/y > $((H-3))/; s/x > 61/x > $((W-3))/" $ROOT/kernels/$k/ref.cpp > $d/ref.cpp
  if [ $W != 64 ] && grep -nE '\b(6[1-4])\b' $d/ref.cpp; then echo "size left in $d"; exit 1; fi
  printf '// Hand-written operator in the same template.\n#include "op.h"\n#define IMG_N %d\n#define IMG_H %d\n#define STREAM_TOP %s_stream\n#include "stencil_stream.inc"\n' $W $H $k > $d/stream.cpp
  clang-18 -O1 -funroll-loops -mllvm -unroll-allow-partial=false -mllvm -unroll-runtime=false -fno-discard-value-names -emit-llvm -S -x c++ $d/ref.cpp -o $G/ref_O1.ll
  opt-18 -S -unroll-full-max-count=25 -unroll-threshold=100000 -passes="$O" $G/ref_O1.ll -o $G/ref_pre.ll
  opt-18 -S -load-pass-plugin=$PLUGIN -passes=hwsw-partition -hwsw-kernel=$k -hwsw-out-dir=$G -hwsw-row-width=$W -hwsw-rows=$H "$@" $G/ref_pre.ll -o $G/annotated.ll
  opt-18 -S -passes='dce,simplifycfg' $G/annotated.ll -o $G/sw.ll
  sed -i "s#$ROOT/##g" $G/*.ll  # no machine-specific paths in the archived IR
}
for k in sobel gauss median conv5; do
  one $k 512x512 512 512; one $k 1920x1080 1920 1080
  one $k opt 64 64 -hwsw-narrow -hwsw-share-cmp
done
