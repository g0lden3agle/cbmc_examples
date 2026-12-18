HARNESS_ENTRY = harness
HARNESS_FILE = foc_02i_q31_addsat_harness
PROOF_UID = foc_02i_q31_addsat

FOC_EQUIVALENCE_ONLY = 1

# 1: multiplications and divisions abstracted (see test/cbmc/README.md, FOC); FOC_MUL_UF=0 builds the real arithmetic
FOC_MUL_UF ?= 1

include ../Makefile-foc-defines

PROOF_SOURCES += $(PROOFDIR)/$(HARNESS_FILE).c

PROJECT_SOURCES += $(HAND_FOC_Q31_SEL)
PROJECT_SOURCES += $(X2C_FOC_LIB_SOURCES_SEL)
PROJECT_SOURCES += $(X2C_FOC_CORE_SOURCES)

include ../Makefile.common
