# Vitis Vision baseline for the LLVM partitioning paper

Streaming Sobel and 3x3 Gaussian kernels from Vitis Vision (xf::cv), release v2023.2, built with the same tools,
part and clock as the generated kernels: Vitis HLS / Vivado 2023.2, xc7z020clg484-1, 10 ns clock constraint
(100 MHz), RTL co-simulation, post-route (out-of-context) results.

| Path | Contents |
|---|---|
| `vlib/` | Sparse clone of github.com/Xilinx/Vitis_Libraries at tag `v2023.2_rel` (folder `vision/L1` only) |
| `src/sobel_vision.cpp` | Streaming Sobel: `xf::cv::Sobel` (XF_16SC1 gradients) + magnitude stage `min(255, abs(gx)+abs(gy))`, zero border |
| `src/gauss3_vision.cpp` | `xf::cv::GaussianBlur` 3x3 with sigma = 0.8493 (weights 64,128,64 /256), the usual library API |
| `src/gauss3fix_vision.cpp` | `xfGaussianFilter3x3` with fixed weights 64,128,64 (same datapath, no sigma computation in hardware) |
| `src/tb.cpp` | Testbench: 8 frames of 64x64 (ramp, checkerboard, random); golden models copied from `kernels/*/ref.cpp` |
| `hls/run_vision.tcl`, `hls/run_vision.bat` | Flow: `run_vision.bat <sobel|gauss3|gauss3fix> csim+csynth+cosim+impl` |
| `extract_vitis.py` | Reads the reports and writes `results_vitis.csv` |
| `reports/` | Post-route, csynth and cosim reports of the three designs |
| `logs/` | Vitis HLS logs |

Results (64x64, 100 MHz):

| Design | LUT | FF | DSP | BRAM | Post-route ns | Cycles / image | Mpixel/s |
|---|---|---|---|---|---|---|---|
| Sobel, Vitis streaming (incl. AXI4-Stream conversion and FIFOs) | 547 | 655 | 0 | 3 | 6.143 | 4808 | 85.2 |
| Gaussian 3x3, Vitis fixed weights | 380 | 458 | 0 | 3 | 6.051 | 4807 | 85.2 |
| Gaussian 3x3, Vitis GaussianBlur (sigma) | 3102 | 3060 | 21 | 3 | 9.104 | 5726 | 71.5 |

Testbench (C simulation and RTL co-simulation): the Sobel is bit-exact on all 32,768 pixels. The fixed-weight Gaussian
equals a round-to-nearest reference on all interior pixels. The truncating reference used in the study (>> 4) differs by
one LSB on 42% of interior pixels, and border pixels differ because the vendor border is not zero.

Reproduce: `hls\run_vision.bat sobel csim+csynth+cosim+impl` (and `gauss3`, `gauss3fix`), then `python -I extract_vitis.py`.
Set `XILINX_ROOT` to the folder that contains Vivado and Vitis_HLS 2023.2. The library itself is not included; get it with
`git clone --depth 1 -b v2023.2_rel --filter=blob:none --sparse https://github.com/Xilinx/Vitis_Libraries vlib` and
`git -C vlib sparse-checkout set vision/L1`.
