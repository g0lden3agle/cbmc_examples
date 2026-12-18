HARNESS_ENTRY = harness
HARNESS_FILE = foc_01_init_harness
PROOF_UID = foc_01_init

include ../Makefile-foc-defines

PROOF_SOURCES += $(PROOFDIR)/$(HARNESS_FILE).c
PROOF_SOURCES += $(PROOF_SOURCE)/x2c_foc_mbd_helper.c
PROOF_SOURCES += $(PROOF_STUB)/x2c_uav_scope_stub.c
PROJECT_SOURCES += $(X2C_FOC_SOURCES)
PROJECT_SOURCES += $(HAND_FOC_SOURCES)

include ../Makefile.common
