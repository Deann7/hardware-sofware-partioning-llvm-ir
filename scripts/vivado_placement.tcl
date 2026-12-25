# Usage: vivado -mode batch -source scripts/vivado_placement.tcl -tclargs <design> [<design> ...]
# Dumps the site of every placed primitive in the post-route checkpoint of each design,
# plus the slice/DSP/BRAM site grid of the device, for the floorplan figure.
set root [file normalize [file join [file dirname [info script]] ..]]
set out  "$root/results/placement"
file mkdir $out
set designs $argv
set first 1
foreach d $designs {
    set dcp "$root/hls/prj/$d/solution1/impl/verilog/project.runs/impl_1/bd_0_wrapper_routed.dcp"
    open_checkpoint $dcp
    if {$first} {
        set f [open "$out/device_sites.csv" w]
        puts $f "site,type,rpm_x,rpm_y"
        foreach s [get_sites -filter {SITE_TYPE =~ SLICE* || SITE_TYPE =~ DSP48* || SITE_TYPE =~ RAMB36*}] {
            puts $f "$s,[get_property SITE_TYPE $s],[get_property RPM_X $s],[get_property RPM_Y $s]"
        }
        close $f
        set first 0
    }
    set f [open "$out/$d.csv" w]
    puts $f "site,ref"
    foreach c [get_cells -hier -filter {IS_PRIMITIVE && LOC != ""}] {
        puts $f "[get_property LOC $c],[get_property REF_NAME $c]"
    }
    close $f
    close_design
}
