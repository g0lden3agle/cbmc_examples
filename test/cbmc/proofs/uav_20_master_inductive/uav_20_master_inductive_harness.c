/*
 * Induction step, everything at once (the conjunction of uav_10 .. uav_16).
 * Shared body: test/cbmc/include/uav_step_harness.h
 */
#define UAV_CHECK_MODES 1
#define UAV_CHECK_FILTERS 1
#define UAV_CHECK_RUDDER 1
#define UAV_CHECK_EKF 1
#define UAV_CHECK_GPS 1
#define UAV_CHECK_LATERAL 1
#define UAV_CHECK_LONGITUDINAL 1

#include "uav_step_harness.h"
