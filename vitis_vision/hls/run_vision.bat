@echo off
rem Usage: run_vision.bat <sobel|gauss3> <steps>
setlocal
if not defined XILINX_ROOT set XILINX_ROOT=C:\Xilinx
call %XILINX_ROOT%\Vivado\2023.2\settings64.bat
call %XILINX_ROOT%\Vitis_HLS\2023.2\settings64.bat
cd /d %~dp0
vitis_hls -f run_vision.tcl -tclargs %1 %2 > ..\logs\%1.log 2>&1
endlocal
