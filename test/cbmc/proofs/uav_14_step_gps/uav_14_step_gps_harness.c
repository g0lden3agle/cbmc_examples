/*
 * Induction step, GPS smoother: est_pn/pe/chi and its registers.
 * Shared body: test/cbmc/include/uav_step_harness.h
 */
#define UAV_CHECK_GPS 1
#define UAV_CUT_EKF 1 /* compositional cut, see test/cbmc/stubs/uav_cut_*.c */

#include "uav_step_harness.h"
