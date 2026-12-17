/*
 * Induction step, guidance + lateral autopilot: delta_a, ref_phi, ref_chi, course integrator.
 * Shared body: test/cbmc/include/uav_step_harness.h
 */
#define UAV_CHECK_LATERAL 1
#define UAV_CUT_ESTIMATE 1 /* compositional cut, see test/cbmc/stubs/uav_cut_*.c */

#include "uav_step_harness.h"
