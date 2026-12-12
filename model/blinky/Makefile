# Builds the generated Blinky code (mbd/blinky/generated) against the X2C
# runtime + block library (NOT vendored here; see top-level README for license).
#
#   make host    -> build/host/blinky_host   (x86-64, gcc)
#   make run     -> run it
X2C_ROOT ?= $(HOME)/Documents/X2C
MCU ?= atmega328p
TICK_US ?= 200
SIM_MS ?= 3000
GEN      := ../../mbd/blinky/generated

BLOCKS := Constant_Bool SinGen_FiP16 Constant_FiP16 Sin3Gen_FiP16 \
          AutoSwitch_FiP16 LoopBreaker_FiP16 Scope_Main \
          I_FiP16 Negation_FiP16
LIB_SRC := $(foreach b,$(BLOCKS),$(wildcard $(X2C_ROOT)/Library/*/Controller/src/$(b).c))
CORE_SRC := $(X2C_ROOT)/Controller/Common/CommonFcts.c \
            $(X2C_ROOT)/Controller/Common/TableStruct.c \
            $(X2C_ROOT)/Controller/Common/Sin_Data.c \
            $(X2C_ROOT)/Controller/Common/Sin2_Data.c

INCS := -I$(GEN) -I$(X2C_ROOT)/Controller/Common \
        $(foreach d,$(wildcard $(X2C_ROOT)/Library/*/Controller/inc),-I$(d))

GEN_SRC := $(GEN)/X2C.c $(GEN)/RamTable.c $(GEN)/FlashTable.c

CFLAGS_HOST := -std=gnu11 -O1 -Wall -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast \
               -D__GENERIC_X86__ -DSCOPE_SIZE=64 $(INCS)

CFLAGS_AVR := -std=gnu11 -Os -ffunction-sections -fdata-sections -Wl,--gc-sections -Wl,-u,_mmcu -Wall -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast \
              -idirafter /usr/include -mmcu=$(MCU) -DMCU_NAME='"$(MCU)"' -DTICK_US=$(TICK_US) -DF_CPU=16000000UL -D__GENERIC_MICROCHIP_DSPIC__ -DSCOPE_SIZE=64 $(INCS)

.PHONY: host run avr board sim vcd clean
host: build/host/blinky_host

build/host/blinky_host: host_main.c $(GEN_SRC) $(LIB_SRC) $(CORE_SRC)
	@mkdir -p $(@D)
	gcc $(CFLAGS_HOST) -o $@ $^

avr: build/avr/blinky_avr.elf

build/avr/blinky_avr.elf: avr_main.c $(GEN_SRC) $(LIB_SRC) $(CORE_SRC)
	@mkdir -p $(@D)
	avr-gcc $(CFLAGS_AVR) -o $@ $^
	avr-size $@

# Level 2: libsimavr board model, deterministic simulated time, PASS/FAIL exit code
board: build/avr/board_blinky
build/avr/board_blinky: board_main.c
	@mkdir -p $(@D)
	gcc -std=gnu11 -O1 -Wall -o $@ $< -lsimavr -lm

# Level 1: stock simavr CLI + VCD (wall-clock limited), open with gtkwave
vcd: avr
	(cd build/avr && timeout -s INT 3 simavr blinky_avr.elf ; ls -la blinky_avr.vcd)

sim: avr board
	build/avr/board_blinky build/avr/blinky_avr.elf --tick-us $(TICK_US) --sim-ms $(SIM_MS) \
	    --expect-half-ticks 630 --vcd build/avr/board.vcd

run: host
	build/host/blinky_host

clean:
	rm -rf build
