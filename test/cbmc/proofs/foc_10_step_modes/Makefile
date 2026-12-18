HARNESS_ENTRY = harness
HARNESS_FILE = foc_10_step_modes_harness
PROOF_UID = foc_10_step_modes

FOC_EQUIVALENCE_ONLY = 1

# 1: multiplications and divisions abstracted (see test/cbmc/README.md, FOC); FOC_MUL_UF=0 builds the real arithmetic
FOC_MUL_UF ?= 1

include ../Makefile-foc-defines

PROOF_SOURCES += $(PROOFDIR)/$(HARNESS_FILE).c
PROOF_SOURCES += $(PROOF_SOURCE)/x2c_foc_mbd_helper.c
PROOF_SOURCES += $(PROOF_STUB)/x2c_uav_scope_stub.c
PROJECT_SOURCES += $(X2C_FOC_SOURCES_SEL)
PROJECT_SOURCES += $(HAND_FOC_SOURCES_SEL)

include ../Makefile.common
