HARNESS_ENTRY = harness
HARNESS_FILE = uav_03_pi_block_harness
PROOF_UID = uav_03_pi_block

include ../Makefile-uav-defines

PROOF_SOURCES += $(PROOFDIR)/$(HARNESS_FILE).c

PROJECT_SOURCES += $(HAND_UAV_DIR)/uav_math.c
PROJECT_SOURCES += $(X2C_ROOT)/Library/Control/Controller/src/PILimit_Float32.c
PROJECT_SOURCES += $(PROOF_STUB)/libm_uf_stub.c

include ../Makefile.common
