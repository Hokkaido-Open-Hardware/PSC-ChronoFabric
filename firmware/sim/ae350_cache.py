"""Model only the XIP loader's Andes CSR sequence on Unicorn RV32."""
from unicorn import UC_HOOK_CODE
from unicorn.riscv_const import UC_RISCV_REG_A0, UC_RISCV_REG_A1, UC_RISCV_REG_PC


def model_mcache_ctl(cpu, xip, image, initial=0):
    # csrr a0, 0x7ca / csrci 0x7ca, 3 / csrr a1, 0x7ca
    sequence = bytes.fromhex("73 25 a0 7c  73 f0 a1 7c  f3 25 a0 7c")
    start = xip + image.index(sequence)

    def snapshots(uc, pc, size, _):
        uc.reg_write(UC_RISCV_REG_A0, initial)
        uc.reg_write(UC_RISCV_REG_A1, initial & ~3)
        uc.reg_write(UC_RISCV_REG_PC, pc + len(sequence))

    cpu.hook_add(UC_HOOK_CODE, snapshots, begin=start, end=start)
