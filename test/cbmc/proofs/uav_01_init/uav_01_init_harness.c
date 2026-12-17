/*
 * Base case of the hand-code / X2C bisimulation: after power-on
 * (uav_ctrl_init() and X2C_Init()) the two controllers' states are coupled
 * (test/cbmc/include/uav_state_map.h). With the uav_1x_step_* induction
 * step proofs this gives output equivalence at every step.
 */
#include <assert.h>

#include "uav_ctrl.c"

#include "uav_state_map.h"

void harness(void)
{
    mbd_uav_state_t mbd;
    mbd_uav_state_t hand;

    mbd_uav_init();
    uav_ctrl_init();

    mbd_uav_get_state(&mbd);
    hand_uav_get_state(&hand);

    assert(uav_all_coupled(&mbd, &hand));
}
