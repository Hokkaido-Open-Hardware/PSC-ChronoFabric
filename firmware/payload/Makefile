# Bare-metal DDR3 payload for the AE350 FAT32 loader.
CROSS   ?= riscv64-unknown-elf-
RUSTC   ?= rustc
OBJCOPY := $(CROSS)objcopy
BUILD   := build
BSP     := ../src/bsp
MEMTOOL := ../../software/os_rust/tools/bin_to_mem.py

.PHONY: all clean
all: $(BUILD)/KERNEL.MEM

$(BUILD)/payload.elf: payload.rs payload.ld $(BSP)/lib/uart.rs $(BSP)/config/board.rs Makefile
	mkdir -p $(BUILD)
	$(RUSTC) --edition=2021 --target=riscv32im-unknown-none-elf -C panic=abort \
	    -C opt-level=s -C lto=fat -C link-arg=--no-relax -C link-arg=-Tpayload.ld $< -o $@

$(BUILD)/payload.bin: $(BUILD)/payload.elf
	$(OBJCOPY) -O binary $< $@

$(BUILD)/KERNEL.MEM: $(BUILD)/payload.bin $(MEMTOOL)
	python3 $(MEMTOOL) $< $@

clean:
	$(RM) -r $(BUILD)
