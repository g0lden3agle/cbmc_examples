HARNESS_ENTRY = harness
HARNESS_FILE = uav_02_math_blocks_harness
PROOF_UID = uav_02_math_blocks

# The unpatched fork finishes this proof in ~15 s; the lazy-congruence build
# (the UAV default) times out on it (test/cbmc/bench/results.md).
UAV_CBMC ?= $(firstword $(wildcard $(HOME)/cbmc/build/bin/cbmc) cbmc)

include ../Makefile-uav-defines

PROOF_SOURCES += $(PROOFDIR)/$(HARNESS_FILE).c
PROOF_SOURCES += $(PROOF_STUB)/libm_uf_stub.c

PROJECT_SOURCES += $(HAND_UAV_DIR)/uav_math.c
PROJECT_SOURCES += $(X2C_UAV_LIB_SOURCES)

include ../Makefile.common
