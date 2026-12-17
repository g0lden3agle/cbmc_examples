HARNESS_ENTRY = harness
HARNESS_FILE = uav_30_hand_ub_strict_harness
PROOF_UID = uav_30_hand_ub_strict

include ../Makefile-uav-defines

CBMC_FLAG_CONVERSION_CHECK = --conversion-check
CBMC_FLAG_UNDEFINED_SHIFT_CHECK = --undefined-shift-check

PROOF_SOURCES += $(PROOFDIR)/$(HARNESS_FILE).c
PROOF_SOURCES += $(PROOF_STUB)/libm_uf_stub.c

PROJECT_SOURCES += $(HAND_UAV_SOURCES)

include ../Makefile.common
