@echo off
rem Usage: run.bat <kernel> <variant> <steps>
setlocal
rem Set XILINX_ROOT to the folder that contains Vivado and Vitis_HLS.
if not defined XILINX_ROOT set XILINX_ROOT=C:\Xilinx
call %XILINX_ROOT%\Vivado\2023.2\settings64.bat
call %XILINX_ROOT%\Vitis_HLS\2023.2\settings64.bat
cd /d %~dp0
if not exist logs mkdir logs
vitis_hls -f run.tcl -tclargs %1 %2 %3 > logs\%1_%2.log 2>&1
endlocal
