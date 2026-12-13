use circuit::{Circuit, Inputs};
use std::{env, io::{self, Read}, time::Instant};

fn main() {
    let cycles: usize = env::args().nth(1).unwrap().parse().unwrap();
    let trace = env::args().nth(2).is_some();
    let mut text = String::new();
    io::stdin().read_to_string(&mut text).unwrap();
    let stimulus: Vec<u32> = text.split_whitespace()
        .map(|s| u32::from_str_radix(s, 16).unwrap()).collect();
    let mut dut = Circuit::default();
    dut.set_inputs(Inputs {p_reset_n: 1, p_stim: 0});
    let mut digest = 0u32;
    let start = Instant::now();
    for i in 0..cycles {
        let j = i & 4095;
        dut.set_inputs(Inputs {p_reset_n: (j != 0) as u32, p_stim: stimulus[j]});
        if trace && i != 0 {
            let o = dut.get_outputs();
            println!("{:08x} {:08x} {:08x} {:08x} {:08x} {:08x} {:08x} {:08x}", o.p_fetch, o.p_load_addr, o.p_load_data, o.p_pins, o.p_store_addr, o.p_store_data, o.p_wb_addr, o.p_wb_data);
        }
        dut.tick();
        let o = dut.get_outputs();
        if trace { println!("{:08x} {:08x} {:08x} {:08x} {:08x} {:08x} {:08x} {:08x}", o.p_fetch, o.p_load_addr, o.p_load_data, o.p_pins, o.p_store_addr, o.p_store_data, o.p_wb_addr, o.p_wb_data); }
        digest = digest.rotate_left(5).wrapping_add(o.p_fetch) ^ 0x9e3779b9;
        digest = digest.rotate_left(5).wrapping_add(o.p_load_addr) ^ 0x9e3779b9;
        digest = digest.rotate_left(5).wrapping_add(o.p_load_data) ^ 0x9e3779b9;
        digest = digest.rotate_left(5).wrapping_add(o.p_pins) ^ 0x9e3779b9;
        digest = digest.rotate_left(5).wrapping_add(o.p_store_addr) ^ 0x9e3779b9;
        digest = digest.rotate_left(5).wrapping_add(o.p_store_data) ^ 0x9e3779b9;
        digest = digest.rotate_left(5).wrapping_add(o.p_wb_addr) ^ 0x9e3779b9;
        digest = digest.rotate_left(5).wrapping_add(o.p_wb_data) ^ 0x9e3779b9;
    }
    let elapsed = start.elapsed();
    println!("R {digest:08x} {:.9}", elapsed.as_secs_f64());
    dut.finish();
}
