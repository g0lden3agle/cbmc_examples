HARNESS_ENTRY = harness
HARNESS_FILE = blinky_03_osc_cycle_harness
PROOF_UID = blinky_03_osc_cycle

OSC_CYCLE_TICKS ?= 220
OSC_CYCLE_UNWIND := $(shell expr $(OSC_CYCLE_TICKS) + 1)
DEFINES += -DOSC_CYCLE_TICKS=$(OSC_CYCLE_TICKS)
EXPENSIVE = true

UNWINDSET += $(X2C_INIT_UNWINDSET) harness.0:$(OSC_CYCLE_UNWIND)

# Stub SinGen on this oscillator-only 220-tick proof so CBMC doesn't unroll 220
# unused Sin_Table16 lookups while checking bOsc_out.
PROOF_SOURCES += $(PROOFDIR)/$(HARNESS_FILE).c
PROOF_SOURCES += $(PROOF_SOURCE)/x2c_blinky_mbd_helper.c
PROOF_SOURCES += $(PROOF_STUB)/x2c_unused_blocks_stub.c

REMOVE_FUNCTION_BODY += SinGen_FiP16_Init SinGen_FiP16_Update

PROJECT_SOURCES += $(X2C_BLINKY_SOURCES)
PROJECT_SOURCES += $(HAND_BLINKY_DIR)/blinky.c
PROJECT_SOURCES += $(HAND_BLINKY_SUPPORT_SOURCES)

include ../Makefile.common
