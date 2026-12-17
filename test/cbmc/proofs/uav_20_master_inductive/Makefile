HARNESS_ENTRY = harness
HARNESS_FILE = uav_20_master_inductive_harness
PROOF_UID = uav_20_master_inductive

UAV_EQUIVALENCE_ONLY = 1
include ../Makefile-uav-defines

PROOF_SOURCES += $(PROOFDIR)/$(HARNESS_FILE).c
PROOF_SOURCES += $(PROOF_SOURCE)/x2c_uav_mbd_helper.c
PROOF_SOURCES += $(PROOF_STUB)/x2c_uav_scope_stub.c
PROOF_SOURCES += $(PROOF_STUB)/libm_uf_stub.c

PROJECT_SOURCES += $(X2C_UAV_SOURCES_MODELLED)
PROJECT_SOURCES += $(HAND_UAV_SOURCES)

include ../Makefile.common
