HARNESS_ENTRY = harness
HARNESS_FILE = foc_20a_hand_glue_harness
PROOF_UID = foc_20a_hand_glue

FOC_EQUIVALENCE_ONLY = 1
FOC_MUL_UF = 0

include ../Makefile-foc-defines

# Transcription gap, hand side: the REAL foc_ctrl_step() (foc_ctrl.c, included by the harness) against hc_step()
# (include/foc_wired_hand.h: the pieces the cone proofs use, in sequence), with every helper foc_ctrl.c calls replaced
# by an uninterpreted function (stubs/foc_20_glue_uf.c). Nothing else of hand-code/foc is linked.
UNWINDSET += memo_get.0:17 memo_get.1:17 memo_get.2:17 memo_get.3:17 memo_get.4:17 memo_get.5:17
PROOF_SOURCES += $(PROOFDIR)/$(HARNESS_FILE).c
PROJECT_SOURCES += $(PROOF_STUB)/foc_20_glue_uf.c

include ../Makefile.common
