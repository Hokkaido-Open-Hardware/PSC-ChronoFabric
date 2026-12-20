# Same RV32IM ABI as PSC-ONE, with a separate memory map and M-mode entry.
include $(ROOT)/src/board/psc_one/board.mk
LINK_DIR := $(ROOT)/src/board/psc_one
BOARD_RUSTFLAGS := -C target-feature=+zicsr,+zifencei
ifneq ($(MICROPYTHON),0)
$(error AE350 does not yet support the MicroPython IRQ console)
endif
