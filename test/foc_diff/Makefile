# Differential fuzz test: X2C-generated FOC controller vs hand-coded controller, bit for bit.
# Builds both shared libraries through model/foc/Makefile, then runs the fuzzer.
#   make run [STEPS=2000000] [SEED=1]
STEPS ?= 2000000
SEED ?= 1
FOC := ../../model/foc

.PHONY: run libs clean
run: build/foc_diff_fuzz libs
	./build/foc_diff_fuzz $(FOC)/build/libfoc_ctrl_mbd.so $(FOC)/build/libfoc_ctrl_hand.so $(STEPS) $(SEED)

libs:
	$(MAKE) -C $(FOC) lib IMPL=mbd
	$(MAKE) -C $(FOC) lib IMPL=hand

build/foc_diff_fuzz: foc_diff_fuzz.c $(FOC)/foc_ctrl_io.h
	@mkdir -p build
	gcc -std=gnu11 -O2 -Wall -Wextra -I$(FOC) -o $@ $< -ldl -lm

clean:
	rm -rf build
