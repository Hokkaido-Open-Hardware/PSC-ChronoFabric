#include "Vcpu.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <string>

int main(int argc, char **argv) {
    Vcpu dut;
    unsigned cycles = std::stoul(argv[1]);
    bool trace = argc > 2;
    std::vector<unsigned> stimulus(4096);
    for (auto &v : stimulus)
        if (scanf("%x", &v) != 1) return 2;
    dut.clock = 0;
    dut.reset_n = 1;
    dut.stim = 0;
    dut.eval();
    unsigned digest = 0;
    auto start = std::chrono::steady_clock::now();
    for (unsigned i = 0; i < cycles; ++i) {
        unsigned j = i & 4095;
        dut.clock = 0;
        dut.reset_n = j != 0;
        dut.stim = stimulus[j];
        dut.eval();
        if (trace && i) { printf("%08x %08x %08x %08x %08x %08x %08x %08x\n", dut.fetch, dut.load_addr, dut.load_data, dut.pins, dut.store_addr, dut.store_data, dut.wb_addr, dut.wb_data); }
        dut.clock = 1;
        dut.eval();
        if (trace) { printf("%08x %08x %08x %08x %08x %08x %08x %08x\n", dut.fetch, dut.load_addr, dut.load_data, dut.pins, dut.store_addr, dut.store_data, dut.wb_addr, dut.wb_data); }
        digest = (((digest << 5) | (digest >> 27)) + dut.fetch) ^ 0x9e3779b9u;
        digest = (((digest << 5) | (digest >> 27)) + dut.load_addr) ^ 0x9e3779b9u;
        digest = (((digest << 5) | (digest >> 27)) + dut.load_data) ^ 0x9e3779b9u;
        digest = (((digest << 5) | (digest >> 27)) + dut.pins) ^ 0x9e3779b9u;
        digest = (((digest << 5) | (digest >> 27)) + dut.store_addr) ^ 0x9e3779b9u;
        digest = (((digest << 5) | (digest >> 27)) + dut.store_data) ^ 0x9e3779b9u;
        digest = (((digest << 5) | (digest >> 27)) + dut.wb_addr) ^ 0x9e3779b9u;
        digest = (((digest << 5) | (digest >> 27)) + dut.wb_data) ^ 0x9e3779b9u;
    }
    auto elapsed = std::chrono::steady_clock::now() - start;
    printf("R %08x %.9f\n", digest, std::chrono::duration<double>(elapsed).count());
}
