.option norvc
.text
.global _start
_start:
    addi t0, zero, 64
    addi t1, zero, 0
loop:
    addi t0, t0, 1
    andi t0, t0, 127
#ifdef SYSTEM
    sw t0, 0(t1)
    lw t2, 0(t1)
    sw t2, 256(zero)
    addi t1, t1, 4
    andi t1, t1, 63
#endif
    addi t3, zero, 8
delay:
    addi t3, t3, -1
    bne t3, zero, delay
    jal zero, loop
