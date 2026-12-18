/*
 * Induction step, modes: the fault output, the over-current latch and the
 * start-up generator registers (speed ramp, open-loop phase, running flag).
 * See test/cbmc/include/foc_step_harness.h.
 */
#define FOC_CHECK_MODES 1
#include "foc_step_harness.h"
