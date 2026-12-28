#include <verilated.h>
#include "Vmnist.h"
#include <fstream>
#include <cassert>
#include <cstdio>
#include <vector>
#include <omp.h>
template<class T> std::vector<T> load(const char *name, size_t n) {
    std::vector<T> buf(n);
    std::ifstream file(name, std::ios::binary);
    if(!file.read((char*)buf.data(),n*sizeof(T))) std::abort();
    return buf;
}
int main() {
    auto weights=load<uint32_t>("model.bin",27532);
    auto imgs=load<uint32_t>("images.bin",10000*196);
    auto labels=load<uint8_t>("labels.bin",10000);
    auto ref=load<int32_t>("rust.bin",10000*10);
    int correct=0;
#pragma omp parallel reduction(+:correct)
    {
        VerilatedContext ctx;
        ctx.threads(1);
        Vmnist dut(&ctx);
        auto tick=[&](){dut.clk=0;dut.eval();dut.clk=1;dut.eval();};
        dut.rst=1;tick();dut.rst=0;
        dut.model_valid=1;
#pragma omp for schedule(static)
        for(int n=0;n<10000;n++) {
            dut.word_valid=1;
            for(int i=0;i<196;i++){
                dut.word_in=imgs[n*196+i];tick();
                if((i<195)!=dut.word_ready || dut.done || dut.score_valid || dut.model_req!=(i==195))std::abort();
            }
            dut.word_valid=0;
            int addr=0,s=0,best=0;
            for(int k=0;k<27590;k++) {
                if(dut.done || dut.word_ready)std::abort();
                if(dut.model_req){
                    if(dut.model_addr!=addr||addr>=27532)std::abort();
                    dut.model_data=weights[addr++];
                }
                if(dut.score_valid){
                    if(dut.score_index!=s||s>=10||(int32_t)dut.score!=ref[10*n+s])std::abort();
                    if(ref[10*n+s]>ref[10*n+best])best=s;
                    s++;
                }
                tick();
            }
            if(!dut.done||dut.digit!=best||s!=10||addr!=27532)std::abort();
            correct+=best==labels[n];
        }
    }
    printf("Verilator PASS 10000 images 100000 scores. Correct %d\n",correct);
}
