HARNESS_ENTRY = harness
HARNESS_FILE = uav_14_step_gps_harness
PROOF_UID = uav_14_step_gps

UAV_EQUIVALENCE_ONLY = 1
include ../Makefile-uav-defines

PROOF_SOURCES += $(PROOFDIR)/$(HARNESS_FILE).c
PROOF_SOURCES += $(PROOF_SOURCE)/x2c_uav_mbd_helper.c
PROOF_SOURCES += $(PROOF_STUB)/x2c_uav_scope_stub.c
PROOF_SOURCES += $(PROOF_STUB)/libm_uf_stub.c

PROJECT_SOURCES += $(X2C_UAV_SOURCES_MODELLED)
# Compositional cut, see $(PROOF_STUB)/uav_cut_ekf.c: the EKF is cut: the hand GPS gets the model's EKF outputs (justified by uav_13).
PROJECT_SOURCES += $(filter-out %/uav_attitude_ekf.c,$(HAND_UAV_SOURCES))
PROJECT_SOURCES += $(PROOF_STUB)/uav_cut_ekf.c

include ../Makefile.common
