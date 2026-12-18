HARNESS_ENTRY = harness
HARNESS_FILE = foc_02k_mul_uf_facts_harness
PROOF_UID = foc_02k_mul_uf_facts

FOC_EQUIVALENCE_ONLY = 1

# The REAL multiplication (no abstraction): this proof is the justification of the facts stubs/foc_mul_uf.c assumes.
FOC_MUL_UF = 0

include ../Makefile-foc-defines

PROOF_SOURCES += $(PROOFDIR)/$(HARNESS_FILE).c
PROJECT_SOURCES += $(HAND_FOC_DIR)/q31.c  # unused by the harness (the facts are about C `*`); Makefile.common wants one

include ../Makefile.common
