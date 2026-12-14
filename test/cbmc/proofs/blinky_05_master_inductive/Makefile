HARNESS_ENTRY = harness
HARNESS_FILE = blinky_05_master_inductive_harness
PROOF_UID = blinky_05_master_inductive

UNWINDSET += $(X2C_INIT_UNWINDSET)

PROOF_SOURCES += $(PROOFDIR)/$(HARNESS_FILE).c
PROOF_SOURCES += $(PROOF_SOURCE)/x2c_blinky_mbd_helper.c
PROOF_SOURCES += $(PROOF_STUB)/x2c_unused_blocks_stub.c

PROJECT_SOURCES += $(X2C_BLINKY_SOURCES)
PROJECT_SOURCES += $(HAND_BLINKY_SUPPORT_SOURCES)

include ../Makefile.common
