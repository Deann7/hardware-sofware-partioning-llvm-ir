set n [lindex $argv end-1]; set t [lindex $argv end]
open_project -reset p_$n
set_top $t
add_files $n.cpp
open_solution -reset s -flow_target vivado
set_part {xc7z020clg484-1}
create_clock -period 10
csynth_design
exit
