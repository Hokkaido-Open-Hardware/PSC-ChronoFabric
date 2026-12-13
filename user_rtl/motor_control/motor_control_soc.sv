// Synthetic motor-control datapath benchmark; not a production motor driver.
// Single clock, synchronous active-low reset, four independent axes by default.
module command_decoder(input wire clock, reset_n, cmd_valid,
 input wire [15:0] cmd_target, input wire cmd_enable,
 output reg [15:0] target, output reg enabled);
 always @(posedge clock) begin
  if (!reset_n) begin target<=0; enabled<=0; end
  else if(cmd_valid) begin target<=cmd_target; enabled<=cmd_enable; end
 end
endmodule

module sensor_filter(input wire clock, reset_n, sample_valid,
 input wire [15:0] sample, output reg [15:0] filtered);
 wire [18:0] sum = {3'b0,filtered} * 19'd7 + {3'b0,sample};
 always @(posedge clock) begin
  if(!reset_n) filtered<=0;
  else if(sample_valid) filtered<=sum[18:3];
 end
endmodule

module pi_controller(input wire clock, reset_n, enabled, sample_valid,
 input wire [15:0] target, measured,
 output reg [11:0] duty);
 reg signed [23:0] integral;
 wire signed [16:0] error_value = $signed({1'b0,target})-$signed({1'b0,measured});
 wire signed [24:0] integral_next = $signed({integral[23],integral}) + {{8{error_value[16]}},error_value};
 wire signed [23:0] integral_sat = integral_next > 25'sd1048575 ? 24'sd1048575 :
  integral_next < -25'sd1048576 ? -24'sd1048576 : integral_next[23:0];
 wire signed [25:0] p_term = $signed(error_value) * 26'sd3;
 wire signed [25:0] i_term = $signed({{2{integral_sat[23]}},integral_sat}) >>> 4;
 wire signed [25:0] control_value = (p_term + i_term) >>> 3;
 always @(posedge clock) begin
  if(!reset_n || !enabled) begin integral<=0; duty<=0; end
  else if(sample_valid) begin
   integral<=integral_sat;
   if(control_value < 0) duty<=0;
   else if(control_value > 26'sd4095) duty<=12'd4095;
   else duty<=control_value[11:0];
  end
 end
endmodule

module pwm_generator(input wire clock, reset_n, enabled,
 input wire [11:0] duty, output wire pwm);
 reg [11:0] phase;
 always @(posedge clock) begin
  if(!reset_n) phase<=0; else phase<=phase+12'd1;
 end
 assign pwm=reset_n && enabled && (phase<duty);
endmodule

module safety_monitor(input wire clock, reset_n, clear_fault,
 input wire sample_valid, input wire [15:0] current_sample,
 output reg fault);
 always @(posedge clock) begin
  if(!reset_n) fault<=0;
  else if(sample_valid && current_sample>16'd50000) fault<=1;
  else if(clear_fault) fault<=0;
 end
endmodule

module telemetry(input wire clock, reset_n,
 input wire [15:0] measured, input wire [11:0] duty,
 input wire fault, enabled, output reg [31:0] status);
 always @(posedge clock) begin
  if(!reset_n) status<=0;
  else status<={fault,enabled,2'b0,duty,measured};
 end
endmodule

module motor_control_soc #(parameter integer AXES=4)(
 input wire clock, reset_n,
 input wire [AXES-1:0] cmd_valid, cmd_enable, sample_valid, clear_fault,
 input wire [16*AXES-1:0] cmd_target, speed_sample, current_sample,
 output wire [AXES-1:0] pwm, fault,
 output wire [12*AXES-1:0] duty_out,
 output wire [32*AXES-1:0] status
);
 genvar i;
 generate for(i=0;i<AXES;i=i+1) begin: axis
  wire [15:0] target, measured;
  wire enabled, safe_enable;
  wire [11:0] duty;
  assign safe_enable=enabled && !fault[i];
  assign duty_out[12*i+:12]=duty;
  command_decoder cmd(clock,reset_n,cmd_valid[i],cmd_target[16*i+:16],cmd_enable[i],target,enabled);
  sensor_filter filt(clock,reset_n,sample_valid[i],speed_sample[16*i+:16],measured);
  safety_monitor safety(clock,reset_n,clear_fault[i],sample_valid[i],current_sample[16*i+:16],fault[i]);
  pi_controller pi(clock,reset_n,safe_enable,sample_valid[i],target,measured,duty);
  pwm_generator pwm_unit(clock,reset_n,safe_enable,duty,pwm[i]);
  telemetry diag(clock,reset_n,measured,duty,fault[i],enabled,status[32*i+:32]);
 end endgenerate
endmodule
