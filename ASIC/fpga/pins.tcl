# Face matching wire bundles across every channel. FABulous y increases south.
set ::side [ord::dbu_to_microns [[[ord::get_db_block] getDieArea] xMax]]
proc bundle {axis offset low high width} {
    global side
    for {set i 0} {$i < $width} {incr i} {
        set u [expr {2.412 + 0.192 * ($offset + $i)}]
        foreach name [list $low $high] v [list 0 $side] {
            if {$width > 1} {append name "\[$i\]"}
            if {$axis eq "x"} {
                set layer M4
                set loc [list $v $u]
            } else {
                set layer M5
                set loc [list $u $v]
            }
            place_pin -pin_name $name -layer $layer -location $loc -force_to_die_boundary
        }
    }
}
foreach axis {x y} pos {E N} neg {W S} {
    set k 0
    if {$axis eq "x"} {
        set wires {1 4 2 8 2b 8 6 12 D4 16}
    } else {
        set wires {1 4 2 8 2b 8 4 16 D4 16}
    }
    foreach dir [list $pos $neg] {
        foreach {wire width} $wires {
            set prefix $dir[string map [list D $dir b {}] $wire]
            set beg ${prefix}BEG
            set end ${prefix}END
            if {$wire eq "2b"} {append beg b}
            if {$wire eq "2"} {set end ${prefix}MID}
            if {$dir eq $pos} {
                bundle $axis $k $end $beg $width
            } else {
                bundle $axis $k $beg $end $width
            }
            incr k $width
        }
    }
}
bundle x 96 FrameData FrameData_O 32
bundle y 104 Ci Co 1
bundle y 105 UserCLK UserCLKo 1
bundle y 106 FrameStrobe FrameStrobe_O 20
