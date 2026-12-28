// One PLE line holds six UINT8 activations followed by six weight words.
// Every stream invocation must write all eight output ports. The host
// consumes the first four signed partial sums and skips the padding.
module mnist_tile (
    input wire [31:0] x0, x1, w0, w1, w2, w3, w4, w5,
    output wire [31:0] s0, s1, s2, s3, pad0, pad1, pad2, pad3
);
    wire [127:0] a, b, c, d, e;
    mnist_mac4 m0(x0[7:0],   w0, 128'b0, a);
    mnist_mac4 m1(x0[15:8],  w1, a, b);
    mnist_mac4 m2(x0[23:16], w2, b, c);
    mnist_mac4 m3(x0[31:24], w3, c, d);
    mnist_mac4 m4(x1[7:0],   w4, d, e);
    mnist_mac4 m5(x1[15:8],  w5, e, {s3, s2, s1, s0});
    assign {pad3, pad2, pad1, pad0} = 128'b0;
endmodule
