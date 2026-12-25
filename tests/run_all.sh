#!/bin/bash
# Full test of the pass (about one minute on 8 threads). Writes results/tests_*.csv.
ROOT=$(cd "$(dirname "$0")/.." && pwd); rm -rf /dev/shm/hw; mkdir /dev/shm/hw; cp -r $ROOT/tests $ROOT/common $ROOT/pass /dev/shm/hw; mkdir /dev/shm/hw/results; cd /dev/shm/hw; trap "cp results/*.csv $ROOT/results/" EXIT
[ -d /dev/shm/vinc ] || cp -r ${VITIS_INC:-/mnt/e/Xilinx/Vitis_HLS/2023.2/include} /dev/shm/vinc; export VITIS_INC=/dev/shm/vinc
run() { ls $2/*.cpp | xargs -P 8 -I{} bash tests/run_one.sh {} $3 $4 $5 | sort > results/tests_$1.csv; echo "$1: $(cut -d, -f2 results/tests_$1.csv | sort | uniq -c | tr '\n' ' ')"; }
run reject tests/reject 100
run accept tests/accept 1000
run fuzz tests/fuzz 50
run accept_opt tests/accept 1000 -hwsw-narrow -hwsw-share-cmp
run fuzz_opt tests/fuzz 50 -hwsw-narrow -hwsw-share-cmp
