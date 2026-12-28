set count 0
set n $::env(N)
foreach inst [find_macros] {
    set name [$inst getName]
    if {![regexp {Tile_X([0-9]+)Y([0-9]+)_LUT4AB$} $name -> x y]} {
        error "Unexpected macro $name"
    }
    # Centers of opposing M4/M5 pins are on the same 48 nm tracks.
    set px [expr {21.600 + 40.32 * ($x - 1)}]
    set py [expr {16.320 + 40.32 * ($n - $y)}]
    place_macro -macro_name $name -location [list $px $py] -orientation R0 -exact
    incr count
}
if {$count != $n*$n} {error "Expected [expr {$n*$n}] tiles, got $count"}
