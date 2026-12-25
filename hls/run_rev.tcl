# vitis_hls -f run_rev.tcl -tclargs <root> <name> <kernel> <kdir> <design> <W> <H> <period> <images> <stall> <steps>
#   design: gen (per window) | gen_stream | stream ; stall: 1 = random stalls on all AXI channels in co-simulation
lassign [lrange $argv end-10 end] root name kernel kd design W H period nimg stall steps
set kdir "$root/$kd"
set inc "-I$kdir -I$root/common"
if {$design eq "gen"} {
    set top ${kernel}_hw_gen; set src "$kdir/gen/hw.cpp"; set tb "$root/common/tb.cpp"; set tbf "$inc -DV_GEN"
} else {
    set top ${kernel}_stream
    set src [expr {$design eq "gen_stream" ? "$kdir/gen/stream.cpp" : "$kdir/stream.cpp"}]
    set tb "$root/common/tb_size.cpp"; set tbf "$inc -DNW=$W -DNH=$H -DNIMG=$nimg"
}
open_project -reset $name
set_top $top
add_files $src -cflags $inc
add_files -tb $tb -cflags $tbf
open_solution -reset "solution1" -flow_target vivado
set_part {xc7z020clg484-1}
create_clock -period $period -name default
foreach s [split $steps "+"] {
    switch $s {
        csim   { csim_design }
        csynth { csynth_design }
        cosim  { if {$stall} { cosim_design -rtl verilog -random_stall } else { cosim_design -rtl verilog } }
        impl   { export_design -flow impl -rtl verilog -format ip_catalog }
    }
}
exit
