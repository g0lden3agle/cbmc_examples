# Relations mined for foc_04_filters

Trace `trace-foc_04_filters.csv`: 10000 rows; columns in/hand/model = 20/45/61. Mining time 83.5 s.

## Regimes

| regime | rows | columns | constant | affine groups | nullspace dim (mod p) | Boolean groups |
|---|---|---|---|---|---|---|
| all rows | 10000 | 113 | 29 | 37 | 8 | 10 |
| all rows; and in:d00_bool == 0 | 5000 | 113 | 30 | 36 | 8 | 9 |
| all rows; and in:d00_bool == 1 | 5000 | 113 | 30 | 36 | 7 | 9 |
| all rows; and in:d01_bool == 0 | 5062 | 113 | 43 | 31 | 7 | 8 |
| all rows; and in:d01_bool == 1 | 4938 | 116 | 31 | 36 | 8 | 9 |
| all rows; and in:d06_bool == 0 | 5019 | 113 | 30 | 36 | 8 | 9 |
| all rows; and in:d06_bool == 1 | 4981 | 113 | 30 | 36 | 8 | 9 |
| all rows; and in:d07_bool == 0 | 5078 | 113 | 32 | 36 | 8 | 9 |
| all rows; and in:d07_bool == 1 | 4922 | 113 | 32 | 36 | 8 | 9 |
| all rows; and in:d10_bool == 0 | 4998 | 113 | 30 | 36 | 8 | 9 |
| all rows; and in:d10_bool == 1 | 5002 | 113 | 30 | 36 | 8 | 9 |
| all rows; and in:d12_bool == 0 | 4856 | 113 | 30 | 36 | 8 | 9 |
| all rows; and in:d12_bool == 1 | 5144 | 113 | 30 | 36 | 8 | 9 |
| all rows; and in:d14_bool == 0 | 5008 | 113 | 30 | 36 | 8 | 9 |
| all rows; and in:d14_bool == 1 | 4992 | 113 | 30 | 36 | 8 | 9 |
| all rows; and model:sspeed.bw_raw.satflag == 0 | 5602 | 113 | 31 | 35 | 8 | 9 |
| all rows; and model:sspeed.bw_raw.satflag == 1 | 4398 | 116 | 33 | 35 | 8 | 8 |
| all rows; and model:sspeed.bw_est.satflag == 0 | 9992 | 113 | 31 | 35 | 6 | 9 |
| all rows; and in:d19_bool == 0 | 4964 | 113 | 39 | 33 | 8 | 9 |
| all rows; and in:d19_bool == 1 | 5036 | 121 | 37 | 37 | 9 | 9 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present | 5036 | 121 | 37 | 37 | 9 | 9 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d00_bool == 0 | 2556 | 121 | 38 | 36 | 8 | 8 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d00_bool == 1 | 2480 | 121 | 38 | 36 | 9 | 8 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d01_bool == 0 | 2585 | 121 | 53 | 29 | 6 | 6 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d01_bool == 1 | 2451 | 124 | 39 | 36 | 9 | 8 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d06_bool == 0 | 2494 | 121 | 38 | 36 | 9 | 8 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d06_bool == 1 | 2542 | 121 | 40 | 34 | 7 | 7 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d07_bool == 0 | 2540 | 123 | 40 | 34 | 10 | 8 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d07_bool == 1 | 2496 | 121 | 40 | 35 | 9 | 8 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d10_bool == 0 | 2488 | 121 | 40 | 34 | 7 | 7 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d10_bool == 1 | 2548 | 121 | 38 | 36 | 9 | 8 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d12_bool == 0 | 2459 | 121 | 38 | 36 | 9 | 8 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d12_bool == 1 | 2577 | 121 | 38 | 36 | 9 | 8 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d14_bool == 0 | 2548 | 121 | 40 | 34 | 7 | 7 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d14_bool == 1 | 2488 | 121 | 38 | 36 | 9 | 8 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and model:sspeed.bw_raw.satflag == 0 | 2828 | 121 | 41 | 33 | 7 | 7 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and model:sspeed.bw_raw.satflag == 1 | 2208 | 124 | 41 | 35 | 9 | 7 |
| rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and model:sspeed.bw_est.satflag == 0 | 5034 | 121 | 39 | 35 | 7 | 8 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present | 4938 | 116 | 31 | 36 | 8 | 9 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d00_bool == 0 | 2498 | 116 | 32 | 35 | 8 | 8 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d00_bool == 1 | 2440 | 116 | 32 | 35 | 8 | 8 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d06_bool == 0 | 2492 | 116 | 32 | 35 | 8 | 8 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d06_bool == 1 | 2446 | 116 | 32 | 35 | 8 | 8 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d07_bool == 0 | 2495 | 116 | 34 | 35 | 8 | 8 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d07_bool == 1 | 2443 | 116 | 34 | 35 | 8 | 8 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d10_bool == 0 | 2480 | 116 | 32 | 35 | 8 | 8 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d10_bool == 1 | 2458 | 116 | 32 | 35 | 8 | 8 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d12_bool == 0 | 2392 | 116 | 32 | 35 | 8 | 8 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d12_bool == 1 | 2546 | 116 | 32 | 35 | 8 | 8 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d14_bool == 0 | 2459 | 116 | 32 | 35 | 7 | 8 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d14_bool == 1 | 2479 | 116 | 32 | 35 | 7 | 8 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and model:sspeed.bw_raw.satflag == 0 | 540 | 116 | 35 | 32 | 7 | 7 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and model:sspeed.bw_raw.satflag == 1 | 4398 | 116 | 33 | 35 | 8 | 8 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and model:sspeed.bw_est.satflag == 0 | 4931 | 116 | 33 | 34 | 6 | 8 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d19_bool == 0 | 2487 | 116 | 41 | 32 | 8 | 8 |
| rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d19_bool == 1 | 2451 | 124 | 39 | 36 | 9 | 8 |
| rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present | 2540 | 123 | 40 | 34 | 10 | 8 |
| rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d00_bool == 0 | 1348 | 123 | 41 | 33 | 10 | 7 |
| rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d00_bool == 1 | 1192 | 123 | 43 | 31 | 8 | 6 |
| rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d01_bool == 0 | 1297 | 123 | 56 | 26 | 7 | 5 |
| rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d01_bool == 1 | 1243 | 126 | 42 | 33 | 10 | 7 |
| rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d06_bool == 0 | 1275 | 123 | 41 | 33 | 10 | 7 |
| rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d06_bool == 1 | 1265 | 123 | 43 | 31 | 8 | 6 |
| rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d10_bool == 0 | 1275 | 123 | 43 | 31 | 8 | 6 |
| rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d10_bool == 1 | 1265 | 123 | 41 | 33 | 10 | 7 |
| rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d12_bool == 0 | 1213 | 123 | 43 | 31 | 8 | 6 |
| rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d12_bool == 1 | 1327 | 123 | 41 | 33 | 10 | 7 |
| rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d14_bool == 0 | 1268 | 123 | 43 | 31 | 8 | 6 |
| rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d14_bool == 1 | 1272 | 123 | 41 | 33 | 10 | 7 |
| rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and model:sspeed.bw_raw.satflag == 0 | 1423 | 123 | 44 | 30 | 9 | 6 |
| rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and model:sspeed.bw_raw.satflag == 1 | 1117 | 126 | 44 | 32 | 10 | 6 |
| rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and model:sspeed.bw_est.satflag == 0 | 2539 | 123 | 42 | 32 | 8 | 7 |

Regime all rows: affine groups by side {"in": 20, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and in:d00_bool == 0: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and in:d00_bool == 1: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and in:d01_bool == 0: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 10}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and in:d01_bool == 1: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and in:d06_bool == 0: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and in:d06_bool == 1: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and in:d07_bool == 0: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and in:d07_bool == 1: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and in:d10_bool == 0: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and in:d10_bool == 1: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and in:d12_bool == 0: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and in:d12_bool == 1: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and in:d14_bool == 0: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and in:d14_bool == 1: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and model:sspeed.bw_raw.satflag == 0: affine groups by side {"in": 20, "hand": 0, "model": 2, "hand/model": 13}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and model:sspeed.bw_raw.satflag == 1: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 14}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and model:sspeed.bw_est.satflag == 0: affine groups by side {"in": 20, "hand": 0, "model": 2, "hand/model": 13}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and in:d19_bool == 0: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 12}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime all rows; and in:d19_bool == 1: affine groups by side {"in": 19, "hand": 1, "model": 1, "hand/model": 16}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present: affine groups by side {"in": 19, "hand": 1, "model": 1, "hand/model": 16}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d00_bool == 0: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 16}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d00_bool == 1: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 16}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d01_bool == 0: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 9}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d01_bool == 1: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 16}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d06_bool == 0: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 16}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d06_bool == 1: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 14}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d07_bool == 0: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 14}.
hand-only groups: `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d07_bool == 1: affine groups by side {"in": 18, "hand": 0, "model": 1, "hand/model": 16}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d10_bool == 0: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 14}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d10_bool == 1: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 16}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d12_bool == 0: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 16}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d12_bool == 1: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 16}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d14_bool == 0: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 14}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d14_bool == 1: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 16}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and model:sspeed.bw_raw.satflag == 0: affine groups by side {"in": 19, "hand": 1, "model": 1, "hand/model": 12}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and model:sspeed.bw_raw.satflag == 1: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 15}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and model:sspeed.bw_est.satflag == 0: affine groups by side {"in": 19, "hand": 1, "model": 1, "hand/model": 14}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d00_bool == 0: affine groups by side {"in": 18, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d00_bool == 1: affine groups by side {"in": 18, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d06_bool == 0: affine groups by side {"in": 18, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d06_bool == 1: affine groups by side {"in": 18, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d07_bool == 0: affine groups by side {"in": 18, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d07_bool == 1: affine groups by side {"in": 18, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d10_bool == 0: affine groups by side {"in": 18, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d10_bool == 1: affine groups by side {"in": 18, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d12_bool == 0: affine groups by side {"in": 18, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d12_bool == 1: affine groups by side {"in": 18, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d14_bool == 0: affine groups by side {"in": 18, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d14_bool == 1: affine groups by side {"in": 18, "hand": 0, "model": 2, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and model:sspeed.bw_raw.satflag == 0: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 11}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and model:sspeed.bw_raw.satflag == 1: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 14}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and model:sspeed.bw_est.satflag == 0: affine groups by side {"in": 19, "hand": 0, "model": 2, "hand/model": 13}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d19_bool == 0: affine groups by side {"in": 18, "hand": 0, "model": 2, "hand/model": 12}.
hand-only groups: none
model-only groups: `model:sangle.bw_ref_rl.diff`, `model:sangle.btheta_ol.iterm`

Regime rows where hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].a is present; and in:d19_bool == 1: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 16}.
hand-only groups: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 14}.
hand-only groups: `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d00_bool == 0: affine groups by side {"in": 17, "hand": 1, "model": 1, "hand/model": 14}.
hand-only groups: `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d00_bool == 1: affine groups by side {"in": 17, "hand": 1, "model": 1, "hand/model": 12}.
hand-only groups: `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d01_bool == 0: affine groups by side {"in": 17, "hand": 1, "model": 1, "hand/model": 7}.
hand-only groups: `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d01_bool == 1: affine groups by side {"in": 17, "hand": 1, "model": 1, "hand/model": 14}.
hand-only groups: `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d06_bool == 0: affine groups by side {"in": 17, "hand": 1, "model": 1, "hand/model": 14}.
hand-only groups: `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d06_bool == 1: affine groups by side {"in": 17, "hand": 1, "model": 1, "hand/model": 12}.
hand-only groups: `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d10_bool == 0: affine groups by side {"in": 17, "hand": 1, "model": 1, "hand/model": 12}.
hand-only groups: `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d10_bool == 1: affine groups by side {"in": 17, "hand": 1, "model": 1, "hand/model": 14}.
hand-only groups: `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d12_bool == 0: affine groups by side {"in": 17, "hand": 1, "model": 1, "hand/model": 12}.
hand-only groups: `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d12_bool == 1: affine groups by side {"in": 17, "hand": 1, "model": 1, "hand/model": 14}.
hand-only groups: `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d14_bool == 0: affine groups by side {"in": 17, "hand": 1, "model": 1, "hand/model": 12}.
hand-only groups: `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and in:d14_bool == 1: affine groups by side {"in": 17, "hand": 1, "model": 1, "hand/model": 14}.
hand-only groups: `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and model:sspeed.bw_raw.satflag == 0: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 10}.
hand-only groups: `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and model:sspeed.bw_raw.satflag == 1: affine groups by side {"in": 17, "hand": 1, "model": 1, "hand/model": 13}.
hand-only groups: `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret`
model-only groups: `model:sangle.bw_ref_rl.diff`

Regime rows where hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle is present; and model:sspeed.bw_est.satflag == 0: affine groups by side {"in": 18, "hand": 1, "model": 1, "hand/model": 12}.
hand-only groups: `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret`
model-only groups: `model:sangle.bw_ref_rl.diff`

## Counts

- cross equality classes (x = ±y + c across hand/model): {"by-construction": 3, "beyond-asserted": 12, "asserted": 3, "conditional by-construction": 6, "conditional beyond-asserted": 4, "conditional asserted": 3}
- cross exact linear relations (not plain equalities): {"via-shared-group": 1, "conditional via-shared-group": 3}
- cross APPROXIMATE relations (residual in [-2, 2], not exact): {"via-shared-group": 1}
- cross XOR relations: {}

`pure`: the relation involves a group with only hand columns and a group with only model columns. `via-shared-group`: it is cross only because one of its groups already contains a hand and a model column (a one-sided relation restated through a known cross equality).

## Cross equality classes: beyond-asserted (16)

- [all rows, 10000 rows] `hand:q31_scale[foc_speed_est_step@foc_speed.c:75].a = model:sspeed.bw_raw.in`
- [all rows, 10000 rows] `hand:q31_scale[foc_speed_est_step@foc_speed.c:75].wide = model:sspeed.bw_raw.wide`
- [all rows, 10000 rows] `hand:q31_scale[foc_speed_est_step@foc_speed.c:75].shifted = model:sspeed.bw_raw.shifted`
- [all rows, 10000 rows] `model:sspeed.bw_est.in = model:sspeed.bw_raw.ret`; `hand:q31_scale[foc_speed_est_step@foc_speed.c:75].ret = model:sspeed.bw_raw.ret`; `hand:foc_speed_est_step[harness@foc_04_filters_harness.c:76].raw_prev_after = model:sspeed.bw_raw.ret`
- [all rows, 10000 rows] `hand:q31_scale[foc_speed_est_step@foc_speed.c:75].satflag = model:sspeed.bw_raw.satflag`
- [all rows, 10000 rows] `hand:q31_wide_mul[foc_speed_est_step@foc_speed.c:77].ret = model:sspeed.bw_est.b0_term`; `hand:q31_shift_right[foc_speed_est_step@foc_speed.c:77].x = model:sspeed.bw_est.b0_term`
- [all rows, 10000 rows] `hand:q31_shift_right[foc_speed_est_step@foc_speed.c:77].ret = model:sspeed.bw_est.drive`
- [all rows, 10000 rows] `hand:q31_wide_mul[foc_speed_est_step@foc_speed.c:78].ret = model:sspeed.bw_est.a0_term`; `hand:q31_shift_right[foc_speed_est_step@foc_speed.c:78].x = model:sspeed.bw_est.a0_term`
- [all rows, 10000 rows] `hand:q31_shift_right[foc_speed_est_step@foc_speed.c:78].ret = model:sspeed.bw_est.decay`
- [all rows, 10000 rows] `hand:q31_sat[foc_speed_est_step@foc_speed.c:80].x = model:sspeed.bw_est.pre_sat`
- [all rows, 10000 rows] `hand:q31_sat[foc_speed_est_step@foc_speed.c:80].ret = model:sspeed.bw_est.ret`; `hand:foc_speed_est_step[harness@foc_04_filters_harness.c:76].ret = model:sspeed.bw_est.ret`; `hand:foc_speed_est_step[harness@foc_04_filters_harness.c:76].speed_after = model:sspeed.bw_est.ret`
- [all rows, 10000 rows] `hand:q31_sat[foc_speed_est_step@foc_speed.c:80].satflag = model:sspeed.bw_est.satflag`
- [CONDITIONAL: all rows; and in:d01_bool == 1, 4938 rows] `hand:q31_scale[foc_speed_est_step@foc_speed.c:75].a = model:sspeed.bw_raw.in`; `hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].ret = model:sspeed.bw_raw.in`
- [CONDITIONAL: all rows; and model:sspeed.bw_raw.satflag == 0, 5602 rows] `model:sspeed.bw_raw.ret = model:sspeed.bw_raw.shifted`; `model:sspeed.bw_est.in = model:sspeed.bw_raw.shifted`; `hand:q31_scale[foc_speed_est_step@foc_speed.c:75].shifted = model:sspeed.bw_raw.shifted`; `hand:q31_scale[foc_speed_est_step@foc_speed.c:75].ret = model:sspeed.bw_raw.shifted`; `hand:foc_speed_est_step[harness@foc_04_filters_harness.c:76].raw_prev_after = model:sspeed.bw_raw.shifted`
- [CONDITIONAL: all rows; and model:sspeed.bw_est.satflag == 0, 9992 rows] `model:sspeed.bw_est.ret = model:sspeed.bw_est.pre_sat`; `hand:q31_sat[foc_speed_est_step@foc_speed.c:80].x = model:sspeed.bw_est.pre_sat`; `hand:q31_sat[foc_speed_est_step@foc_speed.c:80].ret = model:sspeed.bw_est.pre_sat`; `hand:foc_speed_est_step[harness@foc_04_filters_harness.c:76].ret = model:sspeed.bw_est.pre_sat`; `hand:foc_speed_est_step[harness@foc_04_filters_harness.c:76].speed_after = model:sspeed.bw_est.pre_sat`
- [CONDITIONAL: all rows; and in:d19_bool == 1, 5036 rows] `hand:q31_wide_mul[foc_startup_step@foc_speed.c:57].ret = model:sangle.btheta_ol.iterm`; `hand:q31_phase_add[foc_startup_step@foc_speed.c:57].term = model:sangle.btheta_ol.iterm`

## Cross equality classes: asserted (6)

- [all rows, 10000 rows] `model:sangle.btheta_ol.in = model:sangle.bw_ref_rl.ret`; `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].speed_ref = model:sangle.bw_ref_rl.ret`; `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].ramp_after = model:sangle.bw_ref_rl.ret`; `model:sangle.bw_ref_rl.Out = model:sangle.bw_ref_rl.ret`
- [all rows, 10000 rows] `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].phase_after = model:sangle.btheta_ol.i_old_after`; `model:sangle.btheta_ol.i_old = model:sangle.btheta_ol.i_old_after`
- [all rows, 10000 rows] `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].angle = model:sangle.btheta_ol.ret`; `model:sangle.btheta_ol.Out = model:sangle.btheta_ol.ret`
- [CONDITIONAL: all rows; and in:d19_bool == 1, 5036 rows] `model:sangle.btheta_ol.in = model:sangle.bw_ref_rl.ret`; `hand:q31_wide_mul[foc_startup_step@foc_speed.c:57].b = model:sangle.bw_ref_rl.ret`; `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].speed_ref = model:sangle.bw_ref_rl.ret`; `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].ramp_after = model:sangle.bw_ref_rl.ret`; `model:sangle.bw_ref_rl.Out = model:sangle.bw_ref_rl.ret`
- [CONDITIONAL: all rows; and in:d19_bool == 1, 5036 rows] `hand:q31_phase_add[foc_startup_step@foc_speed.c:57].after = model:sangle.btheta_ol.i_old_after`; `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].phase_after = model:sangle.btheta_ol.i_old_after`; `model:sangle.btheta_ol.i_old = model:sangle.btheta_ol.i_old_after`
- [CONDITIONAL: all rows; and in:d19_bool == 1, 5036 rows] `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].ret = model:sangle.btheta_ol.ret`; `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].angle = model:sangle.btheta_ol.ret`; `model:sangle.btheta_ol.Out = model:sangle.btheta_ol.ret`

## Cross equality classes: by-construction (9)

- [all rows, 10000 rows] `model:sspeed.bw_est.in_old_before = in:d03_int32`; `hand:q31_wide_mul[foc_speed_est_step@foc_speed.c:77].b = in:d03_int32`; `model:sspeed.bw_est.in_old = in:d03_int32`
- [all rows, 10000 rows] `model:sspeed.bw_est.out_before = in:d04_int32`; `hand:q31_wide_mul[foc_speed_est_step@foc_speed.c:78].b = in:d04_int32`
- [all rows, 10000 rows] `model:sangle.bw_ref_rl.enable = in:d19_bool`; `model:sangle.btheta_ol.enable = in:d19_bool`; `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].running_after = in:d19_bool`; `model:sangle.bw_ref_rl.enable_old = in:d19_bool`; `model:sangle.btheta_ol.enable_old = in:d19_bool`; `model:sprot.bactive_prev.Out = in:d19_bool`
- [CONDITIONAL: all rows; and in:d01_bool == 1, 4938 rows] `model:sspeed.btheta_z.In_old = in:d02_int32`; `hand:q31_angle_sub[foc_speed_est_step@foc_speed.c:74].b = in:d02_int32`
- [CONDITIONAL: all rows; and in:d19_bool == 0, 4964 rows] `model:sangle.btheta_ol.i_old_before = in:d08_int64`; `model:sangle.btheta_ol.i_old_after = in:d08_int64`; `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].phase_after = in:d08_int64`; `model:sangle.btheta_ol.i_old = in:d08_int64`
- [CONDITIONAL: all rows; and in:d19_bool == 0, 4964 rows] `model:sangle.bw_ref_rl.in = in:d16_int32`; `model:sangle.bw_ref_rl.ret = in:d16_int32`; `model:sangle.btheta_ol.in = in:d16_int32`; `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].speed_ref = in:d16_int32`; `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].ramp_after = in:d16_int32`; `model:sangle.bw_ref_rl.Out = in:d16_int32`; `model:sinp.bw_ref_s.Out = in:d16_int32`
- [CONDITIONAL: rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d07_bool == 0, 2540 rows] `model:sangle.bw_ref_rl.ret = in:d17_int32`; `model:sangle.btheta_ol.in = in:d17_int32`; `hand:q31_wide_mul[foc_startup_step@foc_speed.c:57].b = in:d17_int32`; `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].speed_ref = in:d17_int32`; `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].ramp_after = in:d17_int32`; `model:sspeed.bw_est.Out = in:d17_int32`; `model:sangle.bw_ref_rl.Out = in:d17_int32`
- [CONDITIONAL: rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d07_bool == 0, 2540 rows] `model:sangle.btheta_ol.ret = in:d18_int32`; `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].angle = in:d18_int32`; `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].ret = in:d18_int32`; `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].angle = in:d18_int32`; `model:sangle.btheta_ol.Out = in:d18_int32`
- [CONDITIONAL: rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d07_bool == 1, 2496 rows] `model:sangle.btheta_ol.i_old_before = in:d08_int64`; `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase = in:d08_int64`; `hand:q31_phase_add[foc_startup_step@foc_speed.c:57].before = in:d08_int64`

## Exact linear relations (4)

- [via-shared-group, all rows, 10000 rows] `model:sspeed.bw_est.drive - model:sspeed.bw_est.decay - model:sspeed.bw_est.pre_sat = 0`
    - `model:sspeed.bw_est.drive` aliases: `hand:q31_shift_right[foc_speed_est_step@foc_speed.c:77].ret`
    - `model:sspeed.bw_est.decay` aliases: `hand:q31_shift_right[foc_speed_est_step@foc_speed.c:78].ret`
    - `model:sspeed.bw_est.pre_sat` aliases: `hand:q31_sat[foc_speed_est_step@foc_speed.c:80].x`
- [via-shared-group, CONDITIONAL: all rows; and in:d19_bool == 1, 5036 rows] `model:sangle.btheta_ol.iterm - model:sangle.btheta_ol.i_old_after + hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase = 0`
    - `model:sangle.btheta_ol.iterm` aliases: `hand:q31_wide_mul[foc_startup_step@foc_speed.c:57].ret`, `hand:q31_phase_add[foc_startup_step@foc_speed.c:57].term`
    - `model:sangle.btheta_ol.i_old_after` aliases: `hand:q31_phase_add[foc_startup_step@foc_speed.c:57].after`, `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].phase_after`, `model:sangle.btheta_ol.i_old`
    - `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase` aliases: `hand:q31_phase_add[foc_startup_step@foc_speed.c:57].before`
- [via-shared-group, CONDITIONAL: rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d07_bool == 0, 2540 rows] `model:sangle.btheta_ol.iterm - model:sangle.btheta_ol.i_old_after + hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret = 0`
    - `model:sangle.btheta_ol.iterm` aliases: `hand:q31_wide_mul[foc_startup_step@foc_speed.c:57].ret`, `hand:q31_phase_add[foc_startup_step@foc_speed.c:57].term`
    - `model:sangle.btheta_ol.i_old_after` aliases: `hand:q31_phase_add[foc_startup_step@foc_speed.c:57].after`, `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].phase_after`, `model:sangle.btheta_ol.i_old`
    - `hand:q31_phase_from_angle[foc_startup_step@foc_speed.c:50].ret` aliases: `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`, `hand:q31_phase_add[foc_startup_step@foc_speed.c:57].before`
- [via-shared-group, CONDITIONAL: rows where hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase is present; and in:d07_bool == 1, 2496 rows] `in:d08_int64 + model:sangle.btheta_ol.iterm - model:sangle.btheta_ol.i_old_after = 0`
    - `in:d08_int64` aliases: `model:sangle.btheta_ol.i_old_before`, `hand:q31_angle_from_phase[foc_startup_step@foc_speed.c:56].phase`, `hand:q31_phase_add[foc_startup_step@foc_speed.c:57].before`
    - `model:sangle.btheta_ol.iterm` aliases: `hand:q31_wide_mul[foc_startup_step@foc_speed.c:57].ret`, `hand:q31_phase_add[foc_startup_step@foc_speed.c:57].term`
    - `model:sangle.btheta_ol.i_old_after` aliases: `hand:q31_phase_add[foc_startup_step@foc_speed.c:57].after`, `hand:foc_startup_step[harness@foc_04_filters_harness.c:111].phase_after`, `model:sangle.btheta_ol.i_old`

## APPROXIMATE relations (not exact) (1)

- [via-shared-group, all rows, 10000 rows] `model:sspeed.bw_est.ret - model:sspeed.bw_est.pre_sat = 0` residual histogram {"0": 9992, "1": 8}
    - `model:sspeed.bw_est.ret` aliases: `hand:q31_sat[foc_speed_est_step@foc_speed.c:80].ret`, `hand:foc_speed_est_step[harness@foc_04_filters_harness.c:76].ret`, `hand:foc_speed_est_step[harness@foc_04_filters_harness.c:76].speed_after`
    - `model:sspeed.bw_est.pre_sat` aliases: `hand:q31_sat[foc_speed_est_step@foc_speed.c:80].x`

## XOR relations (0)

