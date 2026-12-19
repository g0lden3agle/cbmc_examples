# Relations mined for foc_12c_step_qloop

Trace `trace-foc_12c_step_qloop.csv`: 10000 rows; columns in/hand/model = 30/68/84. Mining time 232.7 s.

## Regimes

| regime | rows | columns | constant | affine groups | nullspace dim (mod p) | Boolean groups |
|---|---|---|---|---|---|---|
| all rows | 10000 | 167 | 29 | 57 | 13 | 11 |
| all rows; and in:d09_bool == 0 | 5030 | 167 | 31 | 56 | 11 | 10 |
| all rows; and in:d09_bool == 1 | 4970 | 167 | 31 | 56 | 14 | 10 |
| all rows; and in:d11_bool == 0 | 5019 | 167 | 31 | 56 | 13 | 10 |
| all rows; and in:d11_bool == 1 | 4981 | 167 | 31 | 56 | 15 | 10 |
| all rows; and in:d17_bool == 0 | 5052 | 167 | 31 | 56 | 12 | 10 |
| all rows; and in:d17_bool == 1 | 4948 | 167 | 31 | 56 | 12 | 10 |
| all rows; and in:d18_bool == 1 | 9958 | 167 | 31 | 55 | 9 | 10 |
| all rows; and in:d20_bool == 1 | 9946 | 167 | 30 | 56 | 10 | 10 |
| all rows; and in:d22_bool == 1 | 9935 | 167 | 31 | 55 | 11 | 10 |
| all rows; and in:d27_bool == 0 | 5043 | 167 | 32 | 56 | 13 | 10 |
| all rows; and in:d27_bool == 1 | 4957 | 167 | 45 | 49 | 9 | 8 |
| all rows; and hand:q31_sub[hc_vq@foc_wired_hand.h:116].satflag == 0 | 8295 | 167 | 31 | 55 | 15 | 10 |
| all rows; and hand:q31_sub[hc_vq@foc_wired_hand.h:116].satflag == 1 | 1705 | 167 | 31 | 56 | 12 | 10 |
| all rows; and hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].enable == 0 | 4977 | 167 | 42 | 50 | 11 | 9 |
| all rows; and hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].enable == 1 | 5023 | 176 | 39 | 56 | 14 | 9 |
| all rows; and hand:q31_add[hc_vq@foc_wired_hand.h:117].satflag == 0 | 9832 | 167 | 31 | 55 | 12 | 10 |
| all rows; and hand:q31_add[hc_vq@foc_wired_hand.h:120].satflag == 0 | 9554 | 167 | 31 | 55 | 9 | 10 |
| all rows; and hand:q31_add[hc_vq@foc_wired_hand.h:120].satflag == 1 | 446 | 176 | 43 | 53 | 12 | 7 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present | 5023 | 176 | 39 | 56 | 14 | 9 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d09_bool == 0 | 2497 | 176 | 41 | 55 | 14 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d09_bool == 1 | 2526 | 176 | 41 | 55 | 13 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d11_bool == 0 | 2546 | 176 | 41 | 55 | 12 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d11_bool == 1 | 2477 | 176 | 41 | 55 | 12 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d17_bool == 0 | 2546 | 176 | 41 | 55 | 12 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d17_bool == 1 | 2477 | 176 | 41 | 55 | 13 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d18_bool == 1 | 4999 | 176 | 41 | 54 | 11 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d20_bool == 1 | 4995 | 176 | 40 | 55 | 13 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d22_bool == 1 | 4990 | 176 | 41 | 54 | 10 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and hand:q31_sub[hc_vq@foc_wired_hand.h:116].satflag == 0 | 4173 | 176 | 41 | 54 | 13 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and hand:q31_sub[hc_vq@foc_wired_hand.h:116].satflag == 1 | 850 | 176 | 41 | 55 | 15 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and hand:q31_add[hc_vq@foc_wired_hand.h:117].satflag == 0 | 4929 | 176 | 41 | 54 | 14 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and hand:q31_add[hc_vq@foc_wired_hand.h:120].satflag == 0 | 4577 | 176 | 41 | 54 | 10 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and hand:q31_add[hc_vq@foc_wired_hand.h:120].satflag == 1 | 446 | 176 | 43 | 53 | 12 | 7 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present | 1301 | 182 | 40 | 56 | 15 | 9 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d09_bool == 0 | 663 | 182 | 42 | 55 | 14 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d09_bool == 1 | 638 | 182 | 42 | 55 | 14 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d11_bool == 0 | 646 | 182 | 42 | 55 | 15 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d11_bool == 1 | 655 | 182 | 42 | 55 | 14 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d17_bool == 0 | 638 | 182 | 42 | 55 | 13 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d17_bool == 1 | 663 | 182 | 42 | 55 | 16 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d18_bool == 1 | 1296 | 182 | 42 | 54 | 12 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d20_bool == 1 | 1294 | 182 | 41 | 55 | 15 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d22_bool == 1 | 1292 | 182 | 42 | 54 | 12 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and hand:q31_sub[hc_vq@foc_wired_hand.h:116].satflag == 0 | 1257 | 182 | 42 | 54 | 16 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and hand:q31_add[hc_vq@foc_wired_hand.h:117].satflag == 0 | 1278 | 182 | 42 | 54 | 13 | 8 |
| rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and hand:q31_add[hc_vq@foc_wired_hand.h:120].satflag == 0 | 1199 | 182 | 42 | 54 | 15 | 8 |

Regime all rows: affine groups by side {"in": 30, "hand": 1, "model": 8, "hand/model": 18}.
hand-only groups: `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.yp`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:scurr.bpi_q.i_old_after`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime all rows; and in:d09_bool == 0: affine groups by side {"in": 29, "hand": 1, "model": 8, "hand/model": 18}.
hand-only groups: `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.yp`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:scurr.bpi_q.i_old_after`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime all rows; and in:d09_bool == 1: affine groups by side {"in": 29, "hand": 1, "model": 8, "hand/model": 18}.
hand-only groups: `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.yp`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:scurr.bpi_q.i_old_after`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime all rows; and in:d11_bool == 0: affine groups by side {"in": 29, "hand": 1, "model": 8, "hand/model": 18}.
hand-only groups: `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.yp`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:scurr.bpi_q.i_old_after`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime all rows; and in:d11_bool == 1: affine groups by side {"in": 29, "hand": 1, "model": 8, "hand/model": 18}.
hand-only groups: `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.yp`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:scurr.bpi_q.i_old_after`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime all rows; and in:d17_bool == 0: affine groups by side {"in": 29, "hand": 1, "model": 8, "hand/model": 18}.
hand-only groups: `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.yp`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:scurr.bpi_q.i_old_after`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime all rows; and in:d17_bool == 1: affine groups by side {"in": 29, "hand": 1, "model": 8, "hand/model": 18}.
hand-only groups: `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.yp`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:scurr.bpi_q.i_old_after`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime all rows; and in:d18_bool == 1: affine groups by side {"in": 29, "hand": 1, "model": 7, "hand/model": 18}.
hand-only groups: `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.yp`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:scurr.bpi_q.i_old_after`, `model:spark.bid.Out`, `model:sspeed.bw_est.Out`

Regime all rows; and in:d20_bool == 1: affine groups by side {"in": 29, "hand": 1, "model": 8, "hand/model": 18}.
hand-only groups: `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.yp`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:scurr.bpi_q.i_old_after`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime all rows; and in:d22_bool == 1: affine groups by side {"in": 29, "hand": 1, "model": 7, "hand/model": 18}.
hand-only groups: `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`
model-only groups: `model:scurr.bpi_q.yp`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:scurr.bpi_q.i_old_after`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime all rows; and in:d27_bool == 0: affine groups by side {"in": 29, "hand": 1, "model": 8, "hand/model": 18}.
hand-only groups: `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.yp`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:scurr.bpi_q.i_old_after`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime all rows; and in:d27_bool == 1: affine groups by side {"in": 29, "hand": 0, "model": 7, "hand/model": 13}.
hand-only groups: none
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.yp`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime all rows; and hand:q31_sub[hc_vq@foc_wired_hand.h:116].satflag == 0: affine groups by side {"in": 30, "hand": 1, "model": 8, "hand/model": 16}.
hand-only groups: `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.yp`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:scurr.bpi_q.i_old_after`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime all rows; and hand:q31_sub[hc_vq@foc_wired_hand.h:116].satflag == 1: affine groups by side {"in": 30, "hand": 1, "model": 8, "hand/model": 17}.
hand-only groups: `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.yp`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:scurr.bpi_q.i_old_after`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime all rows; and hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].enable == 0: affine groups by side {"in": 30, "hand": 0, "model": 7, "hand/model": 13}.
hand-only groups: none
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.yp`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime all rows; and hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].enable == 1: affine groups by side {"in": 29, "hand": 2, "model": 6, "hand/model": 19}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime all rows; and hand:q31_add[hc_vq@foc_wired_hand.h:117].satflag == 0: affine groups by side {"in": 30, "hand": 1, "model": 8, "hand/model": 16}.
hand-only groups: `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.yp`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:scurr.bpi_q.i_old_after`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime all rows; and hand:q31_add[hc_vq@foc_wired_hand.h:120].satflag == 0: affine groups by side {"in": 30, "hand": 1, "model": 8, "hand/model": 16}.
hand-only groups: `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.yp`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:scurr.bpi_q.i_old_after`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime all rows; and hand:q31_add[hc_vq@foc_wired_hand.h:120].satflag == 1: affine groups by side {"in": 28, "hand": 2, "model": 5, "hand/model": 18}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present: affine groups by side {"in": 29, "hand": 2, "model": 6, "hand/model": 19}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d09_bool == 0: affine groups by side {"in": 28, "hand": 2, "model": 6, "hand/model": 19}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d09_bool == 1: affine groups by side {"in": 28, "hand": 2, "model": 6, "hand/model": 19}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d11_bool == 0: affine groups by side {"in": 28, "hand": 2, "model": 6, "hand/model": 19}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d11_bool == 1: affine groups by side {"in": 28, "hand": 2, "model": 6, "hand/model": 19}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d17_bool == 0: affine groups by side {"in": 28, "hand": 2, "model": 6, "hand/model": 19}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d17_bool == 1: affine groups by side {"in": 28, "hand": 2, "model": 6, "hand/model": 19}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d18_bool == 1: affine groups by side {"in": 28, "hand": 2, "model": 5, "hand/model": 19}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d20_bool == 1: affine groups by side {"in": 28, "hand": 2, "model": 6, "hand/model": 19}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and in:d22_bool == 1: affine groups by side {"in": 28, "hand": 2, "model": 5, "hand/model": 19}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and hand:q31_sub[hc_vq@foc_wired_hand.h:116].satflag == 0: affine groups by side {"in": 29, "hand": 2, "model": 6, "hand/model": 17}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and hand:q31_sub[hc_vq@foc_wired_hand.h:116].satflag == 1: affine groups by side {"in": 29, "hand": 2, "model": 6, "hand/model": 18}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and hand:q31_add[hc_vq@foc_wired_hand.h:117].satflag == 0: affine groups by side {"in": 29, "hand": 2, "model": 6, "hand/model": 17}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and hand:q31_add[hc_vq@foc_wired_hand.h:120].satflag == 0: affine groups by side {"in": 29, "hand": 2, "model": 6, "hand/model": 17}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and hand:q31_add[hc_vq@foc_wired_hand.h:120].satflag == 1: affine groups by side {"in": 28, "hand": 2, "model": 5, "hand/model": 18}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.y_pre`, `model:scurr.bpi_q.iterm`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present: affine groups by side {"in": 29, "hand": 2, "model": 5, "hand/model": 20}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d09_bool == 0: affine groups by side {"in": 28, "hand": 2, "model": 5, "hand/model": 20}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d09_bool == 1: affine groups by side {"in": 28, "hand": 2, "model": 5, "hand/model": 20}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d11_bool == 0: affine groups by side {"in": 28, "hand": 2, "model": 5, "hand/model": 20}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d11_bool == 1: affine groups by side {"in": 28, "hand": 2, "model": 5, "hand/model": 20}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d17_bool == 0: affine groups by side {"in": 28, "hand": 2, "model": 5, "hand/model": 20}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d17_bool == 1: affine groups by side {"in": 28, "hand": 2, "model": 5, "hand/model": 20}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d18_bool == 1: affine groups by side {"in": 28, "hand": 2, "model": 4, "hand/model": 20}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:spark.bid.Out`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d20_bool == 1: affine groups by side {"in": 28, "hand": 2, "model": 5, "hand/model": 20}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d22_bool == 1: affine groups by side {"in": 28, "hand": 2, "model": 4, "hand/model": 20}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.y_pre`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and hand:q31_sub[hc_vq@foc_wired_hand.h:116].satflag == 0: affine groups by side {"in": 29, "hand": 2, "model": 5, "hand/model": 18}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and hand:q31_add[hc_vq@foc_wired_hand.h:117].satflag == 0: affine groups by side {"in": 29, "hand": 2, "model": 5, "hand/model": 18}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

Regime rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and hand:q31_add[hc_vq@foc_wired_hand.h:120].satflag == 0: affine groups by side {"in": 29, "hand": 2, "model": 5, "hand/model": 18}.
hand-only groups: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].ret`, `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret`
model-only groups: `model:scurr.bpi_q.i_old_before`, `model:scurr.bpi_q.y_pre`, `model:spark.bid.Out`, `model:scurr.sw.bpi.i_old`, `model:sspeed.bw_est.Out`

## Counts

- cross equality classes (x = ±y + c across hand/model): {"by-construction": 6, "beyond-asserted": 16, "asserted": 2, "conditional by-construction": 4, "conditional asserted": 3, "conditional beyond-asserted": 8}
- cross exact linear relations (not plain equalities): {"via-shared-group": 3, "conditional via-shared-group": 2, "conditional pure": 1}
- cross APPROXIMATE relations (residual in [-2, 2], not exact): {"via-shared-group": 2}
- cross XOR relations: {}

`pure`: the relation involves a group with only hand columns and a group with only model columns. `via-shared-group`: it is cross only because one of its groups already contains a hand and a model column (a one-sided relation restated through a known cross equality).

## Cross equality classes: beyond-asserted (24)

- [all rows, 10000 rows] `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].lo = hand:q31_neg[hc_vq@foc_wired_hand.h:115].ret`; `model:scurr.bvmin.ret = hand:q31_neg[hc_vq@foc_wired_hand.h:115].ret`; `model:scurr.bpi_q.lo = hand:q31_neg[hc_vq@foc_wired_hand.h:115].ret`; `model:scurr.bvmin.Out = hand:q31_neg[hc_vq@foc_wired_hand.h:115].ret`
- [all rows, 10000 rows] `model:scurr.berr_q.wide = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`
- [all rows, 10000 rows] `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].err = hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret`; `model:scurr.berr_q.ret = hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret`; `model:scurr.bpi_q.in = hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret`; `model:scurr.berr_q.Out = hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret`
- [all rows, 10000 rows] `model:scurr.berr_q.satflag = hand:q31_sub[hc_vq@foc_wired_hand.h:116].satflag`
- [all rows, 10000 rows] `hand:q31_add[hc_vq@foc_wired_hand.h:120].a = hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].ret`; `model:scurr.bpi_q.ret = hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].ret`; `model:scurr.bvq.in1 = hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].ret`; `model:scurr.bpi_q.Out = hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].ret`
- [all rows, 10000 rows] `model:scurr.bff_q_psi.wide = hand:q31_scale[hc_vq@foc_wired_hand.h:117/1].wide`
- [all rows, 10000 rows] `hand:q31_scale[hc_vq@foc_wired_hand.h:117/1].ret = hand:q31_scale[hc_vq@foc_wired_hand.h:117/1].shifted`; `hand:q31_add[hc_vq@foc_wired_hand.h:117].b = hand:q31_scale[hc_vq@foc_wired_hand.h:117/1].shifted`; `model:scurr.bff_q_psi.shifted = hand:q31_scale[hc_vq@foc_wired_hand.h:117/1].shifted`; `model:scurr.bff_q_psi.ret = hand:q31_scale[hc_vq@foc_wired_hand.h:117/1].shifted`; `model:scurr.bff_q.in2 = hand:q31_scale[hc_vq@foc_wired_hand.h:117/1].shifted`; `model:scurr.bff_q_psi.Out = hand:q31_scale[hc_vq@foc_wired_hand.h:117/1].shifted`
- [all rows, 10000 rows] `model:scurr.bw_id.wide = hand:q31_mul[hc_vq@foc_wired_hand.h:117].wide`
- [all rows, 10000 rows] `hand:q31_scale[hc_vq@foc_wired_hand.h:117/2].a = hand:q31_mul[hc_vq@foc_wired_hand.h:117].ret`; `model:scurr.bw_id.ret = hand:q31_mul[hc_vq@foc_wired_hand.h:117].ret`; `model:scurr.bff_q_l.in = hand:q31_mul[hc_vq@foc_wired_hand.h:117].ret`; `model:scurr.bw_id.Out = hand:q31_mul[hc_vq@foc_wired_hand.h:117].ret`
- [all rows, 10000 rows] `model:scurr.bff_q_l.wide = hand:q31_scale[hc_vq@foc_wired_hand.h:117/2].wide`
- [all rows, 10000 rows] `hand:q31_scale[hc_vq@foc_wired_hand.h:117/2].ret = hand:q31_scale[hc_vq@foc_wired_hand.h:117/2].shifted`; `hand:q31_add[hc_vq@foc_wired_hand.h:117].a = hand:q31_scale[hc_vq@foc_wired_hand.h:117/2].shifted`; `model:scurr.bff_q_l.shifted = hand:q31_scale[hc_vq@foc_wired_hand.h:117/2].shifted`; `model:scurr.bff_q_l.ret = hand:q31_scale[hc_vq@foc_wired_hand.h:117/2].shifted`; `model:scurr.bff_q.in1 = hand:q31_scale[hc_vq@foc_wired_hand.h:117/2].shifted`; `model:scurr.bff_q_l.Out = hand:q31_scale[hc_vq@foc_wired_hand.h:117/2].shifted`
- [all rows, 10000 rows] `model:scurr.bff_q.wide = hand:q31_add[hc_vq@foc_wired_hand.h:117].wide`
- [all rows, 10000 rows] `hand:q31_add[hc_vq@foc_wired_hand.h:120].b = hand:q31_add[hc_vq@foc_wired_hand.h:117].ret`; `model:scurr.bff_q.ret = hand:q31_add[hc_vq@foc_wired_hand.h:117].ret`; `model:scurr.bvq.in2 = hand:q31_add[hc_vq@foc_wired_hand.h:117].ret`; `model:scurr.bff_q.Out = hand:q31_add[hc_vq@foc_wired_hand.h:117].ret`
- [all rows, 10000 rows] `model:scurr.bff_q.satflag = hand:q31_add[hc_vq@foc_wired_hand.h:117].satflag`
- [all rows, 10000 rows] `model:scurr.bvq.wide = hand:q31_add[hc_vq@foc_wired_hand.h:120].wide`
- [all rows, 10000 rows] `model:scurr.bvq.satflag = hand:q31_add[hc_vq@foc_wired_hand.h:120].satflag`
- [CONDITIONAL: all rows; and hand:q31_sub[hc_vq@foc_wired_hand.h:116].satflag == 0, 8295 rows] `hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].err = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `model:scurr.berr_q.wide = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `model:scurr.berr_q.ret = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `model:scurr.bpi_q.in = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `model:scurr.berr_q.Out = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`
- [CONDITIONAL: all rows; and hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].enable == 1, 5023 rows] `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].b = hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret`; `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].err = hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret`; `model:scurr.berr_q.ret = hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret`; `model:scurr.bpi_q.in = hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret`; `model:scurr.berr_q.Out = hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret`
- [CONDITIONAL: all rows; and hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].enable == 1, 5023 rows] `model:scurr.bpi_q.yp = hand:q31_shift_right[foc_pi_step@foc_pi.c:17].ret`
- [CONDITIONAL: all rows; and hand:q31_add[hc_vq@foc_wired_hand.h:117].satflag == 0, 9832 rows] `hand:q31_add[hc_vq@foc_wired_hand.h:117].ret = hand:q31_add[hc_vq@foc_wired_hand.h:117].wide`; `hand:q31_add[hc_vq@foc_wired_hand.h:120].b = hand:q31_add[hc_vq@foc_wired_hand.h:117].wide`; `model:scurr.bff_q.wide = hand:q31_add[hc_vq@foc_wired_hand.h:117].wide`; `model:scurr.bff_q.ret = hand:q31_add[hc_vq@foc_wired_hand.h:117].wide`; `model:scurr.bvq.in2 = hand:q31_add[hc_vq@foc_wired_hand.h:117].wide`; `model:scurr.bff_q.Out = hand:q31_add[hc_vq@foc_wired_hand.h:117].wide`
- [CONDITIONAL: rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].a is present; and hand:q31_sub[hc_vq@foc_wired_hand.h:116].satflag == 0, 4173 rows] `hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].b = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].err = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `model:scurr.berr_q.wide = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `model:scurr.berr_q.ret = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `model:scurr.bpi_q.in = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `model:scurr.berr_q.Out = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`
- [CONDITIONAL: rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present, 1301 rows] `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].b = hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret`; `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].err = hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret`; `model:scurr.berr_q.ret = hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret`; `model:scurr.bpi_q.in = hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret`; `model:scurr.berr_q.Out = hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret`; `hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].b = hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret`
- [CONDITIONAL: rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present, 1301 rows] `hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].ret = model:scurr.bpi_q.iterm`; `hand:q31_acc_add[foc_pi_step@foc_pi.c:38].term = model:scurr.bpi_q.iterm`
- [CONDITIONAL: rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and hand:q31_sub[hc_vq@foc_wired_hand.h:116].satflag == 0, 1257 rows] `hand:q31_sub[hc_vq@foc_wired_hand.h:116].ret = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `hand:q31_wide_mul[foc_pi_step@foc_pi.c:17].b = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].err = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `model:scurr.berr_q.wide = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `model:scurr.berr_q.ret = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `model:scurr.bpi_q.in = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `model:scurr.berr_q.Out = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`; `hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].b = hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide`

## Cross equality classes: asserted (5)

- [all rows, 10000 rows] `model:scurr.bpi_q.enable = hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].enable`; `model:sprot.bactive.Out = hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].enable`; `model:scurr.bpi_q.enable_old = hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].enable`
- [all rows, 10000 rows] `model:scurr.bvq.ret = hand:q31_add[hc_vq@foc_wired_hand.h:120].ret`; `model:scurr.bvq.Out = hand:q31_add[hc_vq@foc_wired_hand.h:120].ret`
- [CONDITIONAL: all rows; and in:d27_bool == 1, 4957 rows] `hand:q31_add[hc_vq@foc_wired_hand.h:120].b = hand:q31_add[hc_vq@foc_wired_hand.h:117].ret`; `hand:q31_add[hc_vq@foc_wired_hand.h:120].wide = hand:q31_add[hc_vq@foc_wired_hand.h:117].ret`; `hand:q31_add[hc_vq@foc_wired_hand.h:120].ret = hand:q31_add[hc_vq@foc_wired_hand.h:117].ret`; `model:scurr.bff_q.ret = hand:q31_add[hc_vq@foc_wired_hand.h:117].ret`; `model:scurr.bvq.in2 = hand:q31_add[hc_vq@foc_wired_hand.h:117].ret`; `model:scurr.bvq.wide = hand:q31_add[hc_vq@foc_wired_hand.h:117].ret`; `model:scurr.bvq.ret = hand:q31_add[hc_vq@foc_wired_hand.h:117].ret`; `model:scurr.bff_q.Out = hand:q31_add[hc_vq@foc_wired_hand.h:117].ret`; `model:scurr.bvq.Out = hand:q31_add[hc_vq@foc_wired_hand.h:117].ret`
- [CONDITIONAL: all rows; and hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].enable == 1, 5023 rows] `model:scurr.bpi_q.i_old_after = hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`; `model:scurr.bpi_q.i_old = hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`; `hand:s_ctrl.q_pi.integral = hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`
- [CONDITIONAL: rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present, 1301 rows] `model:scurr.bpi_q.i_old_after = hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`; `model:scurr.bpi_q.i_old = hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`; `hand:s_ctrl.q_pi.integral = hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`; `hand:q31_acc_add[foc_pi_step@foc_pi.c:38].after = hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after`

## Cross equality classes: by-construction (10)

- [all rows, 10000 rows] `model:sspeed.bw_est.in_old = in:d12_int32`; `hand:s_ctrl.speed.raw_prev = in:d12_int32`
- [all rows, 10000 rows] `hand:q31_sub[hc_vq@foc_wired_hand.h:116].a = in:d24_int32`; `model:scurr.berr_q.in1 = in:d24_int32`; `model:scurr.sw.bpi.Out = in:d24_int32`
- [all rows, 10000 rows] `hand:q31_scale[hc_vq@foc_wired_hand.h:117/1].a = in:d25_int32`; `hand:q31_mul[hc_vq@foc_wired_hand.h:117].b = in:d25_int32`; `model:scurr.bff_q_psi.in = in:d25_int32`; `model:scurr.bw_id.in1 = in:d25_int32`
- [all rows, 10000 rows] `hand:q31_neg[hc_vq@foc_wired_hand.h:115].a = in:d26_int32`; `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].hi = in:d26_int32`; `model:scurr.bvmin.in = in:d26_int32`; `model:scurr.bpi_q.hi = in:d26_int32`; `model:scurr.bvmax.Out = in:d26_int32`
- [all rows, 10000 rows] `hand:q31_mul[hc_vq@foc_wired_hand.h:117].a = in:d28_int32`; `model:scurr.bw_id.in2 = in:d28_int32`
- [all rows, 10000 rows] `hand:q31_sub[hc_vq@foc_wired_hand.h:116].b = in:d29_int32`; `model:scurr.berr_q.in2 = in:d29_int32`; `model:spark.biq.Out = in:d29_int32`
- [CONDITIONAL: all rows; and in:d18_bool == 1, 9958 rows] `model:scurr.sw.bpi.i_old = in:d14_int64`; `hand:s_ctrl.speed_pi.integral = in:d14_int64`
- [CONDITIONAL: all rows; and in:d22_bool == 1, 9935 rows] `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_before = in:d16_int64`; `model:scurr.bpi_q.i_old_before = in:d16_int64`
- [CONDITIONAL: all rows; and hand:q31_add[hc_vq@foc_wired_hand.h:120].satflag == 1, 446 rows] `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].x = in:d16_int64`; `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_before = in:d16_int64`; `model:scurr.bpi_q.i_old_before = in:d16_int64`
- [CONDITIONAL: rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present; and in:d22_bool == 1, 1292 rows] `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].x = in:d16_int64`; `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_before = in:d16_int64`; `model:scurr.bpi_q.i_old_before = in:d16_int64`; `hand:q31_acc_add[foc_pi_step@foc_pi.c:38].before = in:d16_int64`

## Exact linear relations (6)

- [pure, CONDITIONAL: all rows; and hand:q31_add[hc_vq@foc_wired_hand.h:120].satflag == 1, 446 rows] `hand:q31_shift_right[foc_pi_step@foc_pi.c:17].ret + hand:q31_shift_right[foc_pi_step@foc_pi.c:18].ret - model:scurr.bpi_q.y_pre = 0`
    - `hand:q31_shift_right[foc_pi_step@foc_pi.c:17].ret` aliases: `model:scurr.bpi_q.yp`
- [via-shared-group, all rows, 10000 rows] `in:d24_int32 - in:d29_int32 - hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide = 0`
    - `in:d24_int32` aliases: `hand:q31_sub[hc_vq@foc_wired_hand.h:116].a`, `model:scurr.berr_q.in1`, `model:scurr.sw.bpi.Out`
    - `in:d29_int32` aliases: `hand:q31_sub[hc_vq@foc_wired_hand.h:116].b`, `model:scurr.berr_q.in2`, `model:spark.biq.Out`
    - `hand:q31_sub[hc_vq@foc_wired_hand.h:116].wide` aliases: `model:scurr.berr_q.wide`
- [via-shared-group, all rows, 10000 rows] `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].ret + hand:q31_add[hc_vq@foc_wired_hand.h:117].ret - hand:q31_add[hc_vq@foc_wired_hand.h:120].wide = 0`
    - `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].ret` aliases: `hand:q31_add[hc_vq@foc_wired_hand.h:120].a`, `model:scurr.bpi_q.ret`, `model:scurr.bvq.in1`, `model:scurr.bpi_q.Out`
    - `hand:q31_add[hc_vq@foc_wired_hand.h:117].ret` aliases: `hand:q31_add[hc_vq@foc_wired_hand.h:120].b`, `model:scurr.bff_q.ret`, `model:scurr.bvq.in2`, `model:scurr.bff_q.Out`
    - `hand:q31_add[hc_vq@foc_wired_hand.h:120].wide` aliases: `model:scurr.bvq.wide`
- [via-shared-group, all rows, 10000 rows] `hand:q31_scale[hc_vq@foc_wired_hand.h:117/1].shifted + hand:q31_scale[hc_vq@foc_wired_hand.h:117/2].shifted - hand:q31_add[hc_vq@foc_wired_hand.h:117].wide = 0`
    - `hand:q31_scale[hc_vq@foc_wired_hand.h:117/1].shifted` aliases: `hand:q31_scale[hc_vq@foc_wired_hand.h:117/1].ret`, `hand:q31_add[hc_vq@foc_wired_hand.h:117].b`, `model:scurr.bff_q_psi.shifted`, `model:scurr.bff_q_psi.ret`, `model:scurr.bff_q.in2`, `model:scurr.bff_q_psi.Out`
    - `hand:q31_scale[hc_vq@foc_wired_hand.h:117/2].shifted` aliases: `hand:q31_scale[hc_vq@foc_wired_hand.h:117/2].ret`, `hand:q31_add[hc_vq@foc_wired_hand.h:117].a`, `model:scurr.bff_q_l.shifted`, `model:scurr.bff_q_l.ret`, `model:scurr.bff_q.in1`, `model:scurr.bff_q_l.Out`
    - `hand:q31_add[hc_vq@foc_wired_hand.h:117].wide` aliases: `model:scurr.bff_q.wide`
- [via-shared-group, CONDITIONAL: all rows; and hand:q31_add[hc_vq@foc_wired_hand.h:117].satflag == 0, 9832 rows] `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].ret + hand:q31_add[hc_vq@foc_wired_hand.h:117].wide - hand:q31_add[hc_vq@foc_wired_hand.h:120].wide = 0`
    - `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].ret` aliases: `hand:q31_add[hc_vq@foc_wired_hand.h:120].a`, `model:scurr.bpi_q.ret`, `model:scurr.bvq.in1`, `model:scurr.bpi_q.Out`
    - `hand:q31_add[hc_vq@foc_wired_hand.h:117].wide` aliases: `hand:q31_add[hc_vq@foc_wired_hand.h:117].ret`, `hand:q31_add[hc_vq@foc_wired_hand.h:120].b`, `model:scurr.bff_q.wide`, `model:scurr.bff_q.ret`, `model:scurr.bvq.in2`, `model:scurr.bff_q.Out`
    - `hand:q31_add[hc_vq@foc_wired_hand.h:120].wide` aliases: `model:scurr.bvq.wide`
- [via-shared-group, CONDITIONAL: rows where hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].a is present, 1301 rows] `in:d16_int64 - hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after + model:scurr.bpi_q.iterm = 0`
    - `in:d16_int64` aliases: `hand:q31_shift_right[foc_pi_step@foc_pi.c:18].x`, `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_before`, `hand:q31_acc_add[foc_pi_step@foc_pi.c:38].before`
    - `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].integral_after` aliases: `model:scurr.bpi_q.i_old_after`, `model:scurr.bpi_q.i_old`, `hand:s_ctrl.q_pi.integral`, `hand:q31_acc_add[foc_pi_step@foc_pi.c:38].after`
    - `model:scurr.bpi_q.iterm` aliases: `hand:q31_wide_mul[foc_pi_step@foc_pi.c:38].ret`, `hand:q31_acc_add[foc_pi_step@foc_pi.c:38].term`

## APPROXIMATE relations (not exact) (2)

- [via-shared-group, all rows, 10000 rows] `hand:q31_neg[hc_vq@foc_wired_hand.h:115].ret + in:d26_int32 +1 = 0` residual histogram {"0": 166, "1": 9834}
    - `hand:q31_neg[hc_vq@foc_wired_hand.h:115].ret` aliases: `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].lo`, `model:scurr.bvmin.ret`, `model:scurr.bpi_q.lo`, `model:scurr.bvmin.Out`
    - `in:d26_int32` aliases: `hand:q31_neg[hc_vq@foc_wired_hand.h:115].a`, `hand:foc_pi_step[hc_vq@foc_wired_hand.h:116].hi`, `model:scurr.bvmin.in`, `model:scurr.bpi_q.hi`, `model:scurr.bvmax.Out`
- [via-shared-group, all rows, 10000 rows] `4*hand:q31_scale[hc_vq@foc_wired_hand.h:117/2].shifted - 3*hand:q31_mul[hc_vq@foc_wired_hand.h:117].ret +2 = 0` residual histogram {"-1": 2321, "0": 2218, "1": 2563, "2": 2898}
    - `hand:q31_scale[hc_vq@foc_wired_hand.h:117/2].shifted` aliases: `hand:q31_scale[hc_vq@foc_wired_hand.h:117/2].ret`, `hand:q31_add[hc_vq@foc_wired_hand.h:117].a`, `model:scurr.bff_q_l.shifted`, `model:scurr.bff_q_l.ret`, `model:scurr.bff_q.in1`, `model:scurr.bff_q_l.Out`
    - `hand:q31_mul[hc_vq@foc_wired_hand.h:117].ret` aliases: `hand:q31_scale[hc_vq@foc_wired_hand.h:117/2].a`, `model:scurr.bw_id.ret`, `model:scurr.bff_q_l.in`, `model:scurr.bw_id.Out`

## XOR relations (0)

