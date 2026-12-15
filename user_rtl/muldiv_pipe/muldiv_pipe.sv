// stimulus = {valid, divisor[6:0], bias[7:0], b[7:0], a[7:0]}
// result   = {valid, divide_by_zero, unsigned_quotient[15:0]}
// Input at edge n appears at edge n+4. Invalid slots and zero divisors
// produce a zero quotient. Synchronous reset flushes all five stages.
module muldiv_pipe(
    input logic clk, rst,
    input logic [31:0] stimulus,
    output logic [17:0] result
);
    logic [3:0] valid;
    logic [7:0] a1, b1, bias1, bias2;
    logic [6:0] d1, d2, d3;
    logic [15:0] product2, sum3, quotient4;
    logic zero4;

    always_ff @(posedge clk) begin
        if (rst) begin
            valid <= 0;
            result <= 0;
        end else begin
            valid <= {valid[2:0], stimulus[31]};
            // 1. Capture operands.
            {d1, bias1, b1, a1} <= stimulus[30:0];
            // 2. Multiply.
            product2 <= a1 * b1;
            bias2 <= bias1;
            d2 <= d1;
            // 3. Add (maximum 65280).
            sum3 <= product2 + {8'b0, bias2};
            d3 <= d2;
            // 4. Divide.
            zero4 <= d3 == 0;
            quotient4 <= d3 == 0 ? 16'd0 : sum3 / {9'b0, d3};
            // 5. Register the qualified result.
            result <= valid[3] ? {1'b1, zero4, quotient4} : 18'd0;
        end
    end
endmodule
