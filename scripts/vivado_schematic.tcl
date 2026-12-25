# Elaborates the HLS-generated RTL of one design and exports its top-level RTL schematic.
# Usage: vivado -mode batch -source scripts/vivado_schematic.tcl -tclargs <design> <top>
set root [file normalize [file join [file dirname [info script]] ..]]
set design [lindex $argv 0]
set top    [lindex $argv 1]
set_param general.maxThreads 1
foreach v [glob $root/hls/prj/$design/solution1/impl/verilog/*.v] { read_verilog $v }
synth_design -rtl -top $top -part xc7z020clg484-1
set f [open "$root/results/vivado/${design}_rtl_cells.txt" w]
foreach c [get_cells] { puts $f "$c [get_property REF_NAME $c]" }
close $f
if {[catch {
    start_gui
    show_schematic -name rtl [get_cells]
    write_schematic -force -format pdf -orientation landscape -scope all -name rtl "$root/results/vivado/${design}_rtl.pdf"
    write_schematic -force -format svg -orientation landscape -scope all -name rtl "$root/results/vivado/${design}_rtl.svg"
    stop_gui
} m]} { puts "ERROR $m" }
exit
