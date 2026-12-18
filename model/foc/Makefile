# Builds the FOC controller as a shared library the Python harness (sim.py) loads with ctypes:
#   IMPL=mbd   (default) -> X2C-generated code (mbd/foc/generated + X2C_ROOT)  -> build/libfoc_ctrl_mbd.so
#   IMPL=hand            -> hand-coded C (hand-code/foc/*.c, implementing foc_ctrl_io.h) -> build/libfoc_ctrl_hand.so
#
# Run `make help` for targets and options.
IMPL ?= mbd
X2C_ROOT ?= $(HOME)/Documents/X2C
PY ?= python3
SCENARIO ?= all

GEN := ../../mbd/foc/generated
HAND := ../../hand-code/foc

ifeq ($(IMPL),mbd)
# every X2C block type the generated model uses, read from the #includes in X2C.h
BLOCKS := $(sort $(patsubst %.h,%,$(shell grep -o '^\#include "[A-Za-z0-9_]*\.h"' $(GEN)/X2C.h | grep -o '[A-Za-z0-9_]*\.h')))
LIB_SRC := $(foreach b,$(BLOCKS),$(wildcard $(X2C_ROOT)/Library/*/Controller/src/$(b).c))
CORE_SRC := $(X2C_ROOT)/Controller/Common/CommonFcts.c $(X2C_ROOT)/Controller/Common/TableStruct.c \
            $(X2C_ROOT)/Controller/Common/Sin_Data.c $(X2C_ROOT)/Controller/Common/Sqrt_Data.c
GEN_SRC := $(GEN)/X2C.c $(GEN)/RamTable.c $(GEN)/FlashTable.c
CTRL_SRC := controller_port_mbd.c $(GEN_SRC) $(LIB_SRC) $(CORE_SRC)
CTRL_INCS := -I. -I$(GEN) -I$(X2C_ROOT)/Controller/Common \
             $(foreach d,$(wildcard $(X2C_ROOT)/Library/*/Controller/inc),-I$(d))
CTRL_DEFS := -D__GENERIC_X86__ -DSCOPE_SIZE=64 -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast
else ifeq ($(IMPL),hand)
CTRL_SRC := $(wildcard $(HAND)/*.c)
CTRL_INCS := -I. -I$(HAND)
CTRL_DEFS :=
else
$(error Unknown IMPL='$(IMPL)'. Expected 'mbd' or 'hand')
endif

LIB := build/libfoc_ctrl_$(IMPL).so
# no -ffast-math: the reference model and any refactor are compared bit-for-bit in float32
CFLAGS := -std=gnu11 -O2 -fPIC -Wall -ffp-contract=off $(CTRL_DEFS) $(CTRL_INCS)

.PHONY: help lib sim compare clean
help:
	@echo "FOC controller library (current IMPL=$(IMPL))"
	@echo ""
	@echo "Targets:"
	@echo "  make lib     [IMPL=mbd|hand]  Build $(LIB)"
	@echo "  make sim     [IMPL=mbd|hand]  Build, then fly SCENARIO=$(SCENARIO) headless with that controller"
	@echo "  make compare [IMPL=mbd|hand]  Build, then run the Python reference and the C controller in lockstep"
	@echo "  make clean                    Remove build/"
	@echo ""
	@echo "Options: IMPL=mbd|hand  SCENARIO=<name>|all  X2C_ROOT=$(X2C_ROOT)"

lib: $(LIB)

$(LIB): Makefile foc_ctrl_io.h $(CTRL_SRC)
	@test -n "$(CTRL_SRC)" || (echo "no sources for IMPL=$(IMPL)" && false)
	@mkdir -p $(@D)
	gcc $(CFLAGS) -shared -o $@ $(filter %.c,$^) -lm

sim: $(LIB)
	$(PY) sim.py $(SCENARIO) --ctrl $(IMPL)

compare: $(LIB)
	$(PY) sim.py $(SCENARIO) --compare py,$(IMPL)

clean:
	rm -rf build
