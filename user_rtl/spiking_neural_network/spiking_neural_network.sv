// Clocked leaky integrate-and-fire ring. One sweep advances neural time once.
// Cycle-level reference for the PLE tile in spiking_neural_network_ple.sv.
module spiking_neural_network #(
    parameter integer NEURONS = 100000,  // positive
    localparam integer INDEX_BITS = NEURONS > 1 ? $clog2(NEURONS) : 1
) (
    input  logic clk,
    input  logic rst,
    input  logic start,
    input  logic [7:0] drive,
    input  logic [7:0] drive_mask,
    output wire ready,
    output logic valid,
    output logic done,
    output logic [INDEX_BITS-1:0] neuron_id,
    output logic spike,
    output logic [6:0] potential
);
    localparam [INDEX_BITS-1:0] LAST = INDEX_BITS'(NEURONS-1);
    localparam [1:0] CLEAR = 0, IDLE = 1, UPDATE = 2;

    logic [1:0] phase;
    logic [INDEX_BITS-1:0] index;
    logic [7:0] state_mem [0:NEURONS-1];
    logic [7:0] read_word;
    logic previous_spike;
    logic [7:0] sweep_drive, sweep_mask;

    assign ready = phase == IDLE;
    wire accept = ready && start;
    wire last = index == LAST;
    wire advance = phase == UPDATE && !last;
    wire [INDEX_BITS-1:0] read_addr = advance ? index + 1'b1 : '0;
    wire [6:0] old_potential = read_word[6:0];
    wire [7:0] external_drive = sweep_mask[3'(index)] ? sweep_drive : 8'd0;
    wire [8:0] integrated = {2'b0, old_potential} - {4'b0, old_potential[6:2]} +
                            (previous_spike ? 9'd48 : 9'd0) + {1'b0, external_drive};
    wire fired = integrated >= 9'd128;
    wire [6:0] next_potential = fired ? 7'd0 : integrated[6:0];

    // Read the next neuron while committing the current one. The two
    // addresses are always distinct when both ports are active.
    always_ff @(posedge clk) begin
        if (!rst && (accept || advance))
            read_word <= state_mem[read_addr];
        if (!rst && (phase == CLEAR || phase == UPDATE))
            state_mem[index] <= phase == CLEAR ? 8'd0 : {fired, next_potential};
    end

    always_ff @(posedge clk) begin
        if (rst) begin
            phase <= CLEAR;
            index <= '0;
            previous_spike <= 1'b0;
            sweep_drive <= '0;
            sweep_mask <= '0;
            valid <= 1'b0;
            done <= 1'b0;
            neuron_id <= '0;
            spike <= 1'b0;
            potential <= '0;
        end else begin
            valid <= phase == UPDATE;
            done <= phase == UPDATE && last;
            if (phase == CLEAR || phase == UPDATE) begin
                index <= last ? '0 : index + 1'b1;
                if (last)
                    phase <= IDLE;
            end
            if (accept) begin
                phase <= UPDATE;
                sweep_drive <= drive;
                sweep_mask <= drive_mask;
            end
            if (phase == UPDATE) begin
                // Save the old spike before overwriting the word. On wrap,
                // the last neuron's new spike belongs to the next sweep.
                previous_spike <= last ? fired : read_word[7];
                neuron_id <= index;
                spike <= fired;
                potential <= next_potential;
            end
        end
    end
endmodule
