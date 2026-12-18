HARNESS_ENTRY = harness
HARNESS_FILE = foc_02f_q31_float_out_harness
PROOF_UID = foc_02f_q31_float_out

FOC_EQUIVALENCE_ONLY = 1

# 1: multiplications and divisions abstracted (see test/cbmc/README.md, FOC); FOC_MUL_UF=0 builds the real arithmetic
FOC_MUL_UF ?= 1
FOC_FLOAT_UF = 1
FOC_UF_MUL_N = 4
FOC_UF_DIV_N = 2
FOC_UF_FMUL_N = 4

include ../Makefile-foc-defines

PROOF_SOURCES += $(PROOFDIR)/$(HARNESS_FILE).c

PROJECT_SOURCES += $(HAND_FOC_Q31_SEL)
PROJECT_SOURCES += $(X2C_FOC_LIB_SOURCES_SEL)
PROJECT_SOURCES += $(X2C_FOC_CORE_SOURCES)

include ../Makefile.common
