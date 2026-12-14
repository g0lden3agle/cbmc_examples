HARNESS_ENTRY = harness
HARNESS_FILE = blinky_06_hand_ub_strict_harness
PROOF_UID = blinky_06_hand_ub_strict

CBMC_FLAG_CONVERSION_CHECK = --conversion-check
CBMC_FLAG_UNDEFINED_SHIFT_CHECK = --undefined-shift-check

PROOF_SOURCES += $(PROOFDIR)/$(HARNESS_FILE).c
PROJECT_SOURCES += $(PROOF_STUB)/x2c_unused_blocks_stub.c

include ../Makefile.common
