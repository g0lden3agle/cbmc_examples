HARNESS_ENTRY = harness
HARNESS_FILE = uav_16_step_longitudinal_harness
PROOF_UID = uav_16_step_longitudinal

UAV_EQUIVALENCE_ONLY = 1
include ../Makefile-uav-defines

PROOF_SOURCES += $(PROOFDIR)/$(HARNESS_FILE).c
PROOF_SOURCES += $(PROOF_SOURCE)/x2c_uav_mbd_helper.c
PROOF_SOURCES += $(PROOF_STUB)/x2c_uav_scope_stub.c
PROOF_SOURCES += $(PROOF_STUB)/libm_uf_stub.c

PROJECT_SOURCES += $(X2C_UAV_SOURCES_MODELLED)
# Compositional cut, see $(PROOF_STUB)/uav_cut_estimator.c: the estimator is cut: the hand guidance and autopilot get the model's estimate (justified by uav_11, uav_13, uav_14).
PROJECT_SOURCES += $(filter-out %/uav_estimator.c,$(HAND_UAV_SOURCES))
PROJECT_SOURCES += $(PROOF_STUB)/uav_cut_estimator.c

include ../Makefile.common
