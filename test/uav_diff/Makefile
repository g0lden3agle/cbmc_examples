# Differential fuzz test: X2C-generated controller vs hand-coded controller, bit for bit (NaN == NaN).
# Builds both shared libraries through model/uav/Makefile, then runs the fuzzer.
#   make run [STEPS=2000000] [SEED=1]
STEPS ?= 2000000
SEED ?= 1
UAV := ../../model/uav

.PHONY: run libs clean
run: build/uav_diff_fuzz libs
	./build/uav_diff_fuzz $(UAV)/build/libuav_ctrl_mbd.so $(UAV)/build/libuav_ctrl_hand.so $(STEPS) $(SEED)

libs:
	$(MAKE) -C $(UAV) lib IMPL=mbd
	$(MAKE) -C $(UAV) lib IMPL=hand

build/uav_diff_fuzz: uav_diff_fuzz.c $(UAV)/uav_ctrl_io.h
	@mkdir -p build
	gcc -std=gnu11 -O2 -Wall -Wextra -I$(UAV) -o $@ $< -ldl -lm

clean:
	rm -rf build
