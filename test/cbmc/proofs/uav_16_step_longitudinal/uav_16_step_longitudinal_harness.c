/*
 * Induction step, longitudinal autopilot: delta_e/t, ref_h/theta and the four integrators.
 * Shared body: test/cbmc/include/uav_step_harness.h
 */
#define UAV_CHECK_LONGITUDINAL 1
#define UAV_CUT_ESTIMATE 1 /* compositional cut, see test/cbmc/stubs/uav_cut_*.c */

#include "uav_step_harness.h"
