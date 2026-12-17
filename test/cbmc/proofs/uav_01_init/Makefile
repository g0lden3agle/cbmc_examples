HARNESS_ENTRY = harness
HARNESS_FILE = uav_01_init_harness
PROOF_UID = uav_01_init

include ../Makefile-uav-defines

PROOF_SOURCES += $(PROOFDIR)/$(HARNESS_FILE).c
PROOF_SOURCES += $(PROOF_SOURCE)/x2c_uav_mbd_helper.c
PROOF_SOURCES += $(PROOF_STUB)/x2c_uav_scope_stub.c
PROOF_SOURCES += $(PROOF_STUB)/libm_uf_stub.c

PROJECT_SOURCES += $(X2C_UAV_SOURCES)
PROJECT_SOURCES += $(HAND_UAV_SOURCES)

include ../Makefile.common
