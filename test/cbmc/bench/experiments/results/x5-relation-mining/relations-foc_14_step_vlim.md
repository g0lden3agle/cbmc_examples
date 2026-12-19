# Relations mined for foc_14_step_vlim

Trace `trace-foc_14_step_vlim.csv`: 10000 rows; columns in/hand/model = 27/29/26. Mining time 8.8 s.

## Regimes

| regime | rows | columns | constant | affine groups | nullspace dim (mod p) | Boolean groups |
|---|---|---|---|---|---|---|
| all rows | 10000 | 82 | 2 | 36 | 1 | 7 |
| all rows; and in:d09_bool == 0 | 5019 | 82 | 4 | 35 | 1 | 6 |
| all rows; and in:d09_bool == 1 | 4981 | 82 | 4 | 35 | 3 | 6 |
| all rows; and in:d11_bool == 0 | 5045 | 82 | 4 | 35 | 2 | 6 |
| all rows; and in:d11_bool == 1 | 4955 | 82 | 4 | 35 | 3 | 6 |
| all rows; and in:d17_bool == 0 | 4999 | 82 | 4 | 35 | 1 | 6 |
| all rows; and in:d17_bool == 1 | 5001 | 82 | 4 | 35 | 3 | 6 |
| all rows; and in:d18_bool == 1 | 9945 | 82 | 3 | 35 | 2 | 6 |
| all rows; and in:d20_bool == 1 | 9936 | 82 | 3 | 35 | 1 | 6 |
| all rows; and in:d22_bool == 1 | 9921 | 82 | 3 | 35 | 2 | 6 |
| all rows; and hand:q31_div[foc_limit_voltage@foc_modulation.c:16].satflag == 0 | 6835 | 82 | 4 | 35 | 2 | 6 |
| all rows; and hand:q31_div[foc_limit_voltage@foc_modulation.c:16].satflag == 1 | 3165 | 82 | 4 | 35 | 3 | 6 |

Regime all rows: affine groups by side {"in": 27, "hand": 0, "model": 1, "hand/model": 8}.
hand-only groups: none
model-only groups: `model:svlim.bv_mag.sumsq_shifted`

Regime all rows; and in:d09_bool == 0: affine groups by side {"in": 26, "hand": 0, "model": 1, "hand/model": 8}.
hand-only groups: none
model-only groups: `model:svlim.bv_mag.sumsq_shifted`

Regime all rows; and in:d09_bool == 1: affine groups by side {"in": 26, "hand": 0, "model": 1, "hand/model": 8}.
hand-only groups: none
model-only groups: `model:svlim.bv_mag.sumsq_shifted`

Regime all rows; and in:d11_bool == 0: affine groups by side {"in": 26, "hand": 0, "model": 1, "hand/model": 8}.
hand-only groups: none
model-only groups: `model:svlim.bv_mag.sumsq_shifted`

Regime all rows; and in:d11_bool == 1: affine groups by side {"in": 26, "hand": 0, "model": 1, "hand/model": 8}.
hand-only groups: none
model-only groups: `model:svlim.bv_mag.sumsq_shifted`

Regime all rows; and in:d17_bool == 0: affine groups by side {"in": 26, "hand": 0, "model": 1, "hand/model": 8}.
hand-only groups: none
model-only groups: `model:svlim.bv_mag.sumsq_shifted`

Regime all rows; and in:d17_bool == 1: affine groups by side {"in": 26, "hand": 0, "model": 1, "hand/model": 8}.
hand-only groups: none
model-only groups: `model:svlim.bv_mag.sumsq_shifted`

Regime all rows; and in:d18_bool == 1: affine groups by side {"in": 26, "hand": 0, "model": 1, "hand/model": 8}.
hand-only groups: none
model-only groups: `model:svlim.bv_mag.sumsq_shifted`

Regime all rows; and in:d20_bool == 1: affine groups by side {"in": 26, "hand": 0, "model": 1, "hand/model": 8}.
hand-only groups: none
model-only groups: `model:svlim.bv_mag.sumsq_shifted`

Regime all rows; and in:d22_bool == 1: affine groups by side {"in": 26, "hand": 0, "model": 1, "hand/model": 8}.
hand-only groups: none
model-only groups: `model:svlim.bv_mag.sumsq_shifted`

Regime all rows; and hand:q31_div[foc_limit_voltage@foc_modulation.c:16].satflag == 0: affine groups by side {"in": 27, "hand": 0, "model": 1, "hand/model": 7}.
hand-only groups: none
model-only groups: `model:svlim.bv_mag.sumsq_shifted`

Regime all rows; and hand:q31_div[foc_limit_voltage@foc_modulation.c:16].satflag == 1: affine groups by side {"in": 27, "hand": 0, "model": 1, "hand/model": 7}.
hand-only groups: none
model-only groups: `model:svlim.bv_mag.sumsq_shifted`

## Counts

- cross equality classes (x = ±y + c across hand/model): {"by-construction": 3, "beyond-asserted": 6, "asserted": 2}
- cross exact linear relations (not plain equalities): {}
- cross APPROXIMATE relations (residual in [-2, 2], not exact): {}
- cross XOR relations: {}

`pure`: the relation involves a group with only hand columns and a group with only model columns. `via-shared-group`: it is cross only because one of its groups already contains a hand and a model column (a one-sided relation restated through a known cross equality).

## Cross equality classes: beyond-asserted (6)

- [all rows, 10000 rows] `model:svlim.bv_mag.sumsq = hand:q31_hypot[foc_limit_voltage@foc_modulation.c:16].sumsq`
- [all rows, 10000 rows] `hand:q31_div[foc_limit_voltage@foc_modulation.c:16].den = hand:q31_hypot[foc_limit_voltage@foc_modulation.c:16].ret`; `model:svlim.bv_mag.ret = hand:q31_hypot[foc_limit_voltage@foc_modulation.c:16].ret`; `model:svlim.bscale.den = hand:q31_hypot[foc_limit_voltage@foc_modulation.c:16].ret`; `model:svlim.bv_mag.Out = hand:q31_hypot[foc_limit_voltage@foc_modulation.c:16].ret`
- [all rows, 10000 rows] `hand:q31_mul[foc_limit_voltage@foc_modulation.c:19].b = hand:q31_div[foc_limit_voltage@foc_modulation.c:16].ret`; `hand:q31_mul[foc_limit_voltage@foc_modulation.c:20].a = hand:q31_div[foc_limit_voltage@foc_modulation.c:16].ret`; `model:svlim.bscale.ret = hand:q31_div[foc_limit_voltage@foc_modulation.c:16].ret`; `model:svlim.bvd_l.in2 = hand:q31_div[foc_limit_voltage@foc_modulation.c:16].ret`; `model:svlim.bvq_l.in2 = hand:q31_div[foc_limit_voltage@foc_modulation.c:16].ret`; `model:svlim.bscale.Out = hand:q31_div[foc_limit_voltage@foc_modulation.c:16].ret`
- [all rows, 10000 rows] `model:svlim.bscale.satflag = hand:q31_div[foc_limit_voltage@foc_modulation.c:16].satflag`
- [all rows, 10000 rows] `model:svlim.bvd_l.wide = hand:q31_mul[foc_limit_voltage@foc_modulation.c:19].wide`
- [all rows, 10000 rows] `model:svlim.bvq_l.wide = hand:q31_mul[foc_limit_voltage@foc_modulation.c:20].wide`

## Cross equality classes: asserted (2)

- [all rows, 10000 rows] `hand:foc_limit_voltage[hc_limit@foc_wired_hand.h:127].d = hand:q31_mul[foc_limit_voltage@foc_modulation.c:19].ret`; `model:svlim.bvd_l.ret = hand:q31_mul[foc_limit_voltage@foc_modulation.c:19].ret`; `model:svlim.bvd_l.Out = hand:q31_mul[foc_limit_voltage@foc_modulation.c:19].ret`
- [all rows, 10000 rows] `hand:foc_limit_voltage[hc_limit@foc_wired_hand.h:127].q = hand:q31_mul[foc_limit_voltage@foc_modulation.c:20].ret`; `model:svlim.bvq_l.ret = hand:q31_mul[foc_limit_voltage@foc_modulation.c:20].ret`; `model:svlim.bvq_l.Out = hand:q31_mul[foc_limit_voltage@foc_modulation.c:20].ret`

## Cross equality classes: by-construction (3)

- [all rows, 10000 rows] `hand:q31_div[foc_limit_voltage@foc_modulation.c:16].num = in:d24_int32`; `model:svlim.bscale.num = in:d24_int32`; `model:scurr.bvmax.Out = in:d24_int32`
- [all rows, 10000 rows] `hand:q31_hypot[foc_limit_voltage@foc_modulation.c:16].a = in:d25_int32`; `hand:q31_mul[foc_limit_voltage@foc_modulation.c:19].a = in:d25_int32`; `model:svlim.bv_mag.u1 = in:d25_int32`; `model:svlim.bvd_l.in1 = in:d25_int32`; `model:scurr.bvd.Out = in:d25_int32`
- [all rows, 10000 rows] `hand:q31_hypot[foc_limit_voltage@foc_modulation.c:16].b = in:d26_int32`; `hand:q31_mul[foc_limit_voltage@foc_modulation.c:20].b = in:d26_int32`; `model:svlim.bv_mag.u2 = in:d26_int32`; `model:svlim.bvq_l.in1 = in:d26_int32`; `model:scurr.bvq.Out = in:d26_int32`

## Exact linear relations (0)


## APPROXIMATE relations (not exact) (0)


## XOR relations (0)

