# Usage: vitis_hls -f run_vision.tcl -tclargs <sobel|gauss3> <steps>
#   steps: plus-separated list of csim,csynth,cosim,impl
set root [file dirname [file dirname [file normalize [info script]]]]
set vl   "$root/vlib/vision/L1/include"
set which [lindex $argv end-1]
set steps [split [lindex $argv end] "+"]
if {$which eq "sobel"} {
    set top sobel_stream_top; set src "$root/src/sobel_vision.cpp"; set def USE_SOBEL
} elseif {$which eq "gauss3fix"} {
    set top gauss3fix_stream_top; set src "$root/src/gauss3fix_vision.cpp"; set def USE_GAUSS3FIX
} else {
    set top gauss3_stream_top; set src "$root/src/gauss3_vision.cpp"; set def USE_GAUSS3
}
set inc "-I$vl -I$root/src"
open_project -reset "$root/hls/prj_$which"
set_top $top
add_files $src -cflags $inc
add_files -tb "$root/src/tb.cpp" -cflags "$inc -D$def"
open_solution -reset "solution1" -flow_target vivado
set_part {xc7z020clg484-1}
create_clock -period 10 -name default
foreach s $steps {
    switch $s {
        csim   { csim_design -clean }
        csynth { csynth_design }
        cosim  { cosim_design -rtl verilog -trace_level none }
        impl   { export_design -flow impl -rtl verilog -format ip_catalog }
    }
}
exit
