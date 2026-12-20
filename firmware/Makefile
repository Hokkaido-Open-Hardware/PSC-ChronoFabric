# Tang Mega 138K Pro / PSC-ChronoFabric, AE350 SPI XIP firmware.
# make           -> build/ae350_fw.{elf,bin,lst,map}
# make payload   -> payload/build/KERNEL.MEM (SD boot demo)
# make check     -> build both images and check the FAT32 loader

CROSS   ?= riscv64-unknown-elf-
RUSTC   ?= rustc
OBJCOPY := $(CROSS)objcopy
OBJDUMP := $(CROSS)objdump
SIZE    := $(CROSS)size

TARGET  := ae350_fw
BUILD   := build
SRCDIR  := src
BSP     := $(SRCDIR)/bsp
LDSCRIPT := $(BSP)/sag/ae350-xip.ld
ARCH    := --target=riscv32im-unknown-none-elf -C target-feature=+zicsr,+zifencei
RUSTFLAGS := --edition=2021 $(ARCH) -C opt-level=s -C panic=abort -C lto=fat \
             -C codegen-units=1 -C relocation-model=static -C link-arg=--no-relax

.PHONY: all clean payload check smoke
all: $(BUILD)/$(TARGET).bin $(BUILD)/$(TARGET).lst $(BUILD)/$(TARGET).map

$(BUILD):
	mkdir -p $@

$(BUILD)/$(TARGET).elf $(BUILD)/$(TARGET).map &: $(SRCDIR)/main.rs $(LDSCRIPT) Makefile | $(BUILD)
	$(RUSTC) $(RUSTFLAGS) --crate-name $(TARGET) $< -C link-arg=-T$(LDSCRIPT) \
	    -C link-arg=-Map=$(BUILD)/$(TARGET).map --emit=link,dep-info=$(BUILD)/$(TARGET).d \
	    -o $(BUILD)/$(TARGET).elf
	$(SIZE) $(BUILD)/$(TARGET).elf

$(BUILD)/$(TARGET).bin: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(BUILD)/$(TARGET).lst: $(BUILD)/$(TARGET).elf
	$(OBJDUMP) -d $< > $@

payload:
	$(MAKE) -C payload

check: all payload
	$(RUSTC) --edition=2021 --test $(SRCDIR)/main.rs -o $(BUILD)/test_loader
	$(BUILD)/test_loader
	bash -n flash_fw.sh
	./flash_fw.sh

$(BUILD)/spi_read.vvp: sim/spi_read_tb.sv ../hardware/rtl/model/SPI_FLASH_MODEL/W25Q64.sv | $(BUILD)
	iverilog -g2012 -s spi_read_tb -o $@ $^

RTL := ../hardware/rtl
SD := $(RTL)/soc/mmio/PSC_SDCARD/src
SD_SRC := sim/sd_tb.sv $(RTL)/soc/soc_tang138k_top/PSC_AE350_MMIO.v \
          $(RTL)/soc/mmio/UART/PSC_RV32IS_UART.v \
          $(SD)/sim_PSC_SDCard.v $(SD)/PSC_SDCard.sv $(SD)/PSC_SDCard_SPI.sv \
          $(RTL)/model/SDCARD_model/sdcard_spi_model.v

$(BUILD)/sd/Vsd_tb: $(SD_SRC) Makefile | $(BUILD)
	verilator --binary --timing -j 4 --top-module sd_tb --Mdir $(BUILD)/sd \
	    -Wno-WIDTHEXPAND -Wno-WIDTHTRUNC -Wno-INITIALDLY -Wno-COMBDLY $(SD_SRC)

smoke: check $(BUILD)/spi_read.vvp $(BUILD)/sd/Vsd_tb
	python3 -B sim/smoke.py

clean:
	$(RM) -r $(BUILD)
	$(MAKE) -C payload clean

-include $(BUILD)/$(TARGET).d
