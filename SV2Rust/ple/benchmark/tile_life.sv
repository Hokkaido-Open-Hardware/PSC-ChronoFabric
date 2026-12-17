// A five-cell automaton: birth with two neighbors, survival with three.
module tile_life (
    input wire center, north, south, west, east,
    output wire next_state,
    output wire [3:0] score
);
    wire [2:0] count = {2'b0, north} + {2'b0, south} + {2'b0, west} + {2'b0, east};
    assign next_state = count == 3 ? center : count == 2;
    assign score = {count[2], count};
endmodule
