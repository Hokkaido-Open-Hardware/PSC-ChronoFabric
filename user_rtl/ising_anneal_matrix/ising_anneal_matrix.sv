// PSC-ChronoFabric: parameterized 2-D Ising simulated-annealing network.
//
// A spin is a single bit: 1 = +1, 0 = -1. Open boundaries (no wrap).
// Energy: E = -sum(J_ij*s_i*s_j) - sum(h_i*s_i).
// Each undirected bond is stored once (east or south of the source site).
// J = +1 (ferromagnetic) or -1 (antiferromagnetic); h = -1, 0 or +1.
//
// One enabled clock updates one checkerboard color in parallel; two enabled
// clocks form one sweep. Spins of the opposite color retain their old values.
// Flip if deltaE <= 0, otherwise with quantized probability exp(-deltaE/T).
// An 8-bit random draw is compared to floor(256*exp(-deltaE/T)).
// Temperature codes 7..0: 5.0, 3.0, 2.0, 1.5, 1.0, 0.75, 0.5, 0.0.
// All arithmetic is integer; the table is generated offline.
//
// Usage:
// 1. Assert rst for one rising edge.
// 2. When busy=0, optionally program bonds/fields via cfg_we/cfg_index/cfg_data.
//    cfg_data[0]=east bond sign, [1]=south sign (0:+1, 1:-1).
//    cfg_data[3:2]=field (00:0, 01:+1, 10:-1, 11:0).
//    Edge bonds outside the matrix are ignored. Invalid index: no update.
// 3. Pulse start for one clock while idle. This randomizes the initial spins
//    from their local PRNG states and starts cooling from temperature code 7.
// 4. Assert step_en to advance; it may be deasserted to pause.
// 5. done is sticky until reset or the next start. Read energy and individual
//    spins with read_index. The host may track the best (lowest-energy) state.
//
// Parameters: ROWS >= 1, COLS >= 1, SWEEPS_PER_TEMP >= 1.
// The default configuration is a 4x4 matrix; scale up with ROWS and COLS.
// Single module, single positive-edge clock, fixed-width ports <=32 bits.
// Per-site PRNGs are deterministic and intended for functional benchmarking,
// not statistically independent or cryptographic random-number generation.
module ising_anneal_matrix #(
    parameter integer ROWS = 4,
    parameter integer COLS = 4,
    parameter integer SWEEPS_PER_TEMP = 64
)(
    input  logic               clk,
    input  logic               rst,
    input  logic               start,
    input  logic               step_en,
    input  logic               cfg_we,
    input  logic [31:0]        cfg_index,
    input  logic [3:0]         cfg_data,
    input  logic [31:0]        read_index,
    output logic               busy,
    output logic               done,
    output logic [2:0]         temperature_level,
    output logic               color_phase,
    output logic [31:0]        sweep_count,
    output wire signed [31:0]  energy,
    output wire [31:0]         spin_up_count,
    output wire                spin_read
);

    localparam integer N = ROWS * COLS;
    logic [31:0] dwell_count;

    // Cooling controller. Only the second color completes a sweep.
    always_ff @(posedge clk) begin
        if (rst) begin
            busy              <= 1'b0;
            done              <= 1'b0;
            temperature_level <= 3'd7;
            color_phase       <= 1'b0;
            sweep_count       <= 32'd0;
            dwell_count       <= 32'd0;
        end else if (!busy) begin
            if (start) begin
                busy              <= 1'b1;
                done              <= 1'b0;
                temperature_level <= 3'd7;
                color_phase       <= 1'b0;
                sweep_count       <= 32'd0;
                dwell_count       <= 32'd0;
            end
        end else if (step_en) begin
            color_phase <= ~color_phase;
            if (color_phase) begin
                sweep_count <= sweep_count + 32'd1;
                if (dwell_count == SWEEPS_PER_TEMP - 1) begin
                    dwell_count <= 32'd0;
                    if (temperature_level == 3'd0) begin
                        busy <= 1'b0;
                        done <= 1'b1;
                    end else begin
                        temperature_level <= temperature_level - 3'd1;
                    end
                end else begin
                    dwell_count <= dwell_count + 32'd1;
                end
            end
        end
    end

    function automatic [7:0] accept_threshold(
        input [2:0] t,
        input [2:0] margin
    );
        // margin is deltaE/2, positive and in the range 1..5.
        case ({t, margin})
            6'b001_001: accept_threshold = 8'd4;
            6'b010_001: accept_threshold = 8'd17;
            6'b010_010: accept_threshold = 8'd1;
            6'b011_001: accept_threshold = 8'd34;
            6'b011_010: accept_threshold = 8'd4;
            6'b100_001: accept_threshold = 8'd67;
            6'b100_010: accept_threshold = 8'd17;
            6'b100_011: accept_threshold = 8'd4;
            6'b100_100: accept_threshold = 8'd1;
            6'b101_001: accept_threshold = 8'd94;
            6'b101_010: accept_threshold = 8'd34;
            6'b101_011: accept_threshold = 8'd12;
            6'b101_100: accept_threshold = 8'd4;
            6'b101_101: accept_threshold = 8'd1;
            6'b110_001: accept_threshold = 8'd131;
            6'b110_010: accept_threshold = 8'd67;
            6'b110_011: accept_threshold = 8'd34;
            6'b110_100: accept_threshold = 8'd17;
            6'b110_101: accept_threshold = 8'd9;
            6'b111_001: accept_threshold = 8'd171;
            6'b111_010: accept_threshold = 8'd115;
            6'b111_011: accept_threshold = 8'd77;
            6'b111_100: accept_threshold = 8'd51;
            6'b111_101: accept_threshold = 8'd34;
            default:     accept_threshold = 8'd0;
        endcase
    endfunction

    wire spin [0:N-1];
    wire bond_east [0:N-1];
    wire bond_south [0:N-1];

    // Balanced reduction trees. The heap layout also supports odd dimensions.
    // Energy/count widths are fixed to 32 bits independent of matrix size.
    wire signed [31:0] energy_tree [1:2*N-1];
    wire [31:0] count_tree [1:2*N-1];
    wire read_tree [1:2*N-1];

    for (genvar r = 0; r < ROWS; r = r + 1) begin : row
        for (genvar c = 0; c < COLS; c = c + 1) begin : col
            localparam integer ID = r*COLS + c;
            localparam bit COLOR = (r+c) % 2;
            localparam [15:0] SEED_RAW = 16'hace1 ^ ((ID+1)*32'h00009e37);
            localparam [15:0] SEED = SEED_RAW == 16'd0 ? 16'd1 : SEED_RAW;

            logic q;
            logic j_e;
            logic j_s;
            logic [1:0] h;
            logic [15:0] prng;
            wire [15:0] random_next = {
                prng[14:0], prng[15] ^ prng[13] ^ prng[12] ^ prng[10]
            };

            assign spin[ID] = q;
            assign bond_east[ID] = j_e;
            assign bond_south[ID] = j_s;

            // Each contribution is +1 for a satisfied bond, -1 otherwise.
            // Flipping this spin changes the Hamiltonian by twice the sum.
            wire signed [4:0] east;
            wire signed [4:0] west;
            wire signed [4:0] south;
            wire signed [4:0] north;
            wire signed [4:0] field_term;

            if (c+1 < COLS) begin : has_east
                assign east = ((q ^ spin[ID+1]) == j_e)
                              ? 5'sd1 : -5'sd1;
            end else begin : no_east
                assign east = 5'sd0;
            end

            if (c > 0) begin : has_west
                assign west = ((q ^ spin[ID-1]) == bond_east[ID-1])
                              ? 5'sd1 : -5'sd1;
            end else begin : no_west
                assign west = 5'sd0;
            end

            if (r+1 < ROWS) begin : has_south
                assign south = ((q ^ spin[ID+COLS]) == j_s)
                               ? 5'sd1 : -5'sd1;
            end else begin : no_south
                assign south = 5'sd0;
            end

            if (r > 0) begin : has_north
                assign north = ((q ^ spin[ID-COLS]) == bond_south[ID-COLS])
                              ? 5'sd1 : -5'sd1;
            end else begin : no_north
                assign north = 5'sd0;
            end

            assign field_term = (h == 2'b01) ? (q ? 5'sd1 : -5'sd1) :
                                (h == 2'b10) ? (q ? -5'sd1 : 5'sd1) :
                                5'sd0;

            wire signed [4:0] margin = east + west + south + north + field_term;
            wire [7:0] threshold = accept_threshold(temperature_level, margin[2:0]);
            wire flip = (margin <= 5'sd0) || (prng[15:8] < threshold);

            // Count only east and south bonds in the global energy, so every
            // undirected bond contributes exactly once.
            wire signed [4:0] site_energy = -(east + south + field_term);
            assign energy_tree[N+ID] = {{27{site_energy[4]}}, site_energy};
            assign count_tree[N+ID] = {31'd0, q};
            assign read_tree[N+ID] = (read_index == ID) && q;

            always_ff @(posedge clk) begin
                if (rst) begin
                    q    <= SEED[0] ^ SEED[7] ^ SEED[12];
                    prng <= SEED;
                    // Deterministic, mixed-sign couplings with frustrated loops.
                    // For a pure ferromagnetic test, program cfg_data=4'b0000.
                    j_e <= ((r+c) % 4 == 0);
                    j_s <= ((r+2*c) % 5 == 0);
                    h   <= 2'b00;
                end else if (!busy) begin
                    if (start) begin
                        q    <= prng[0] ^ prng[7] ^ prng[12];
                        prng <= random_next;
                    end else if (cfg_we && cfg_index == ID) begin
                        j_e <= cfg_data[0];
                        j_s <= cfg_data[1];
                        h   <= cfg_data[3:2];
                    end
                end else if (step_en && color_phase == COLOR) begin
                    if (flip)
                        q <= ~q;
                    prng <= random_next;
                end
            end
        end
    end

    for (genvar k = 1; k < N; k = k + 1) begin : reduce
        assign energy_tree[k] = energy_tree[2*k] + energy_tree[2*k+1];
        assign count_tree[k]  = count_tree[2*k] + count_tree[2*k+1];
        assign read_tree[k]   = read_tree[2*k] | read_tree[2*k+1];
    end
    assign energy        = energy_tree[1];
    assign spin_up_count = count_tree[1];
    assign spin_read     = read_tree[1];

endmodule
