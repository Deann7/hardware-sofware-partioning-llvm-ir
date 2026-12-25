#!/bin/bash
# run_one.sh <case.cpp> <images> [pass options]: runs the LLVM flow and prints "<case>,<status>,<detail>".
PARTIAL="-mllvm -unroll-allow-partial=false -mllvm -unroll-runtime=false"
ROOT=$(cd "$(dirname "$0")/.." && pwd); VITIS_INC=${VITIS_INC:-/mnt/e/Xilinx/Vitis_HLS/2023.2/include}
SRC=$(realpath $1); NIMG=$2; shift 2; K=$(basename $SRC .cpp)
G=$(mktemp -d /dev/shm/hwsw_XXXX); trap "rm -rf $G" EXIT
clang-18 -O1 -funroll-loops $PARTIAL -fno-discard-value-names -emit-llvm -S -x c++ $SRC -o $G/a.ll 2>$G/e || { echo "$K,CLANG_ERROR,"; exit; }
opt-18 -S -unroll-full-max-count=25 -unroll-threshold=100000 \
 -passes='function(loop(loop-unroll-full),sroa,instcombine,simplifycfg,loop(loop-unroll-full),sroa,instcombine,simplifycfg,early-cse,instcombine,simplifycfg)' $G/a.ll -o $G/b.ll
M=$(opt-18 -S -load-pass-plugin=${PLUGIN:-$ROOT/pass/build/HwSwPartition.so} -passes=hwsw-partition -hwsw-kernel=k -hwsw-out-dir=$G "$@" $G/b.ll -o $G/c.ll 2>&1 | grep '^hwsw-partition' | head -1)
if [ ! -f $G/hw.cpp ]; then echo "$K,REJECTED,${M##*: }"; exit; fi
opt-18 -S -passes='dce,simplifycfg' $G/c.ll -o $G/sw.ll
clang++-18 -O1 -w -DHWSW_VERIFY -DSRC="\"$SRC\"" -I$VITIS_INC -I$G -I$ROOT/common $G/sw.ll $ROOT/tests/check.cpp -lpthread -o $G/t 2>$G/e || { echo "$K,INVALID_CPP,$(grep -m1 error $G/e | cut -c1-120)"; exit; }
R=$($G/t $NIMG | grep -v INFO) && echo "$K,PASS,$R" || echo "$K,MISMATCH,$R"
