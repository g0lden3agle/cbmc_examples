HARNESS_ENTRY = harness
HARNESS_FILE = foc_30f_ub_protection_harness
PROOF_UID = foc_30f_ub_protection

include ../Makefile-foc-defines

# Undefined behaviour and memory safety, strict: shifts, signed overflow, bounds, pointers, division, float
# overflow and NaN. Two of CBMC's checks are switched off because they flag the hand code's *defined* modular
# arithmetic (the Q62 phase and the angle subtraction wrap in uint32_t / uint64_t on purpose):
#   --unsigned-overflow-check  (unsigned wrap is defined C), and
#   --conversion-check         (also reports signed -> unsigned conversions such as (uint32_t)angle, and
#                               unsigned truncations such as (uint32_t)(phase >> 31); both defined).
# A run of all q31.c helpers with them on reports exactly 14 failures, all with an unsigned target type (see
# test/cbmc/bench/foc_results_minisat.md); every conversion with a signed target type passes.
CBMC_FLAG_UNDEFINED_SHIFT_CHECK = --undefined-shift-check
CBMC_FLAG_CONVERSION_CHECK =
CBMC_FLAG_UNSIGNED_OVERFLOW_CHECK =

PROOF_SOURCES += $(PROOFDIR)/$(HARNESS_FILE).c
PROJECT_SOURCES += $(HAND_FOC_SOURCES)

include ../Makefile.common
