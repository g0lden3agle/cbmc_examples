# Relations mined for foc_11a_step_invpark

Trace `trace-foc_11a_step_invpark.csv`: 10000 rows; columns in/hand/model = 28/39/36. Mining time 23.0 s.

## Regimes

| regime | rows | columns | constant | affine groups | nullspace dim (mod p) | Boolean groups |
|---|---|---|---|---|---|---|
| all rows | 10000 | 103 | 0 | 46 | 5 | 8 |
| all rows; and in:d09_bool == 0 | 5023 | 103 | 2 | 45 | 9 | 7 |
| all rows; and in:d09_bool == 1 | 4977 | 103 | 2 | 45 | 6 | 7 |
| all rows; and in:d11_bool == 0 | 5018 | 103 | 2 | 45 | 5 | 7 |
| all rows; and in:d11_bool == 1 | 4982 | 103 | 2 | 45 | 9 | 7 |
| all rows; and in:d17_bool == 0 | 4997 | 103 | 2 | 45 | 7 | 7 |
| all rows; and in:d17_bool == 1 | 5003 | 103 | 2 | 45 | 8 | 7 |
| all rows; and in:d18_bool == 1 | 9951 | 103 | 1 | 45 | 6 | 7 |
| all rows; and in:d20_bool == 1 | 9943 | 103 | 1 | 45 | 5 | 7 |
| all rows; and in:d22_bool == 1 | 9926 | 103 | 1 | 45 | 5 | 7 |
| all rows; and hand:q31_sub[foc_inv_park@foc_transforms.c:39].satflag == 0 | 9832 | 103 | 2 | 44 | 6 | 7 |
| all rows; and hand:q31_add[foc_inv_park@foc_transforms.c:40].satflag == 0 | 9847 | 103 | 2 | 44 | 5 | 7 |

Regime all rows: affine groups by side {"in": 28, "hand": 0, "model": 4, "hand/model": 14}.
hand-only groups: none
model-only groups: `model:smod.bd_s.in1`, `model:smod.bq_c.in2`, `model:smod.bq_s.in1`, `model:smod.bq_s.in2`

Regime all rows; and in:d09_bool == 0: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 14}.
hand-only groups: none
model-only groups: `model:smod.bd_s.in1`, `model:smod.bq_c.in2`, `model:smod.bq_s.in1`, `model:smod.bq_s.in2`

Regime all rows; and in:d09_bool == 1: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 14}.
hand-only groups: none
model-only groups: `model:smod.bd_s.in1`, `model:smod.bq_c.in2`, `model:smod.bq_s.in1`, `model:smod.bq_s.in2`

Regime all rows; and in:d11_bool == 0: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 14}.
hand-only groups: none
model-only groups: `model:smod.bd_s.in1`, `model:smod.bq_c.in2`, `model:smod.bq_s.in1`, `model:smod.bq_s.in2`

Regime all rows; and in:d11_bool == 1: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 14}.
hand-only groups: none
model-only groups: `model:smod.bd_s.in1`, `model:smod.bq_c.in2`, `model:smod.bq_s.in1`, `model:smod.bq_s.in2`

Regime all rows; and in:d17_bool == 0: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 14}.
hand-only groups: none
model-only groups: `model:smod.bd_s.in1`, `model:smod.bq_c.in2`, `model:smod.bq_s.in1`, `model:smod.bq_s.in2`

Regime all rows; and in:d17_bool == 1: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 14}.
hand-only groups: none
model-only groups: `model:smod.bd_s.in1`, `model:smod.bq_c.in2`, `model:smod.bq_s.in1`, `model:smod.bq_s.in2`

Regime all rows; and in:d18_bool == 1: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 14}.
hand-only groups: none
model-only groups: `model:smod.bd_s.in1`, `model:smod.bq_c.in2`, `model:smod.bq_s.in1`, `model:smod.bq_s.in2`

Regime all rows; and in:d20_bool == 1: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 14}.
hand-only groups: none
model-only groups: `model:smod.bd_s.in1`, `model:smod.bq_c.in2`, `model:smod.bq_s.in1`, `model:smod.bq_s.in2`

Regime all rows; and in:d22_bool == 1: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 14}.
hand-only groups: none
model-only groups: `model:smod.bd_s.in1`, `model:smod.bq_c.in2`, `model:smod.bq_s.in1`, `model:smod.bq_s.in2`

Regime all rows; and hand:q31_sub[foc_inv_park@foc_transforms.c:39].satflag == 0: affine groups by side {"in": 28, "hand": 0, "model": 4, "hand/model": 12}.
hand-only groups: none
model-only groups: `model:smod.bd_s.in1`, `model:smod.bq_c.in2`, `model:smod.bq_s.in1`, `model:smod.bq_s.in2`

Regime all rows; and hand:q31_add[foc_inv_park@foc_transforms.c:40].satflag == 0: affine groups by side {"in": 28, "hand": 0, "model": 4, "hand/model": 12}.
hand-only groups: none
model-only groups: `model:smod.bd_s.in1`, `model:smod.bq_c.in2`, `model:smod.bq_s.in1`, `model:smod.bq_s.in2`

## Counts

- cross equality classes (x = ±y + c across hand/model): {"by-construction": 4, "beyond-asserted": 12, "asserted": 2, "conditional asserted": 2}
- cross exact linear relations (not plain equalities): {"via-shared-group": 2}
- cross APPROXIMATE relations (residual in [-2, 2], not exact): {}
- cross XOR relations: {}

`pure`: the relation involves a group with only hand columns and a group with only model columns. `via-shared-group`: it is cross only because one of its groups already contains a hand and a model column (a one-sided relation restated through a known cross equality).

## Cross equality classes: beyond-asserted (12)

- [all rows, 10000 rows] `model:smod.bq_s.wide = hand:q31_mul[foc_inv_park@foc_transforms.c:39/1].wide`
- [all rows, 10000 rows] `hand:q31_sub[foc_inv_park@foc_transforms.c:39].b = hand:q31_mul[foc_inv_park@foc_transforms.c:39/1].ret`; `model:smod.bq_s.ret = hand:q31_mul[foc_inv_park@foc_transforms.c:39/1].ret`; `model:smod.bm_alpha.in2 = hand:q31_mul[foc_inv_park@foc_transforms.c:39/1].ret`; `model:smod.bq_s.Out = hand:q31_mul[foc_inv_park@foc_transforms.c:39/1].ret`
- [all rows, 10000 rows] `model:smod.bd_c.wide = hand:q31_mul[foc_inv_park@foc_transforms.c:39/2].wide`
- [all rows, 10000 rows] `hand:q31_sub[foc_inv_park@foc_transforms.c:39].a = hand:q31_mul[foc_inv_park@foc_transforms.c:39/2].ret`; `model:smod.bd_c.ret = hand:q31_mul[foc_inv_park@foc_transforms.c:39/2].ret`; `model:smod.bm_alpha.in1 = hand:q31_mul[foc_inv_park@foc_transforms.c:39/2].ret`; `model:smod.bd_c.Out = hand:q31_mul[foc_inv_park@foc_transforms.c:39/2].ret`
- [all rows, 10000 rows] `model:smod.bm_alpha.wide = hand:q31_sub[foc_inv_park@foc_transforms.c:39].wide`
- [all rows, 10000 rows] `model:smod.bm_alpha.satflag = hand:q31_sub[foc_inv_park@foc_transforms.c:39].satflag`
- [all rows, 10000 rows] `model:smod.bq_c.wide = hand:q31_mul[foc_inv_park@foc_transforms.c:40/1].wide`
- [all rows, 10000 rows] `hand:q31_add[foc_inv_park@foc_transforms.c:40].b = hand:q31_mul[foc_inv_park@foc_transforms.c:40/1].ret`; `model:smod.bq_c.ret = hand:q31_mul[foc_inv_park@foc_transforms.c:40/1].ret`; `model:smod.bm_beta.in2 = hand:q31_mul[foc_inv_park@foc_transforms.c:40/1].ret`; `model:smod.bq_c.Out = hand:q31_mul[foc_inv_park@foc_transforms.c:40/1].ret`
- [all rows, 10000 rows] `model:smod.bd_s.wide = hand:q31_mul[foc_inv_park@foc_transforms.c:40/2].wide`
- [all rows, 10000 rows] `hand:q31_add[foc_inv_park@foc_transforms.c:40].a = hand:q31_mul[foc_inv_park@foc_transforms.c:40/2].ret`; `model:smod.bd_s.ret = hand:q31_mul[foc_inv_park@foc_transforms.c:40/2].ret`; `model:smod.bm_beta.in1 = hand:q31_mul[foc_inv_park@foc_transforms.c:40/2].ret`; `model:smod.bd_s.Out = hand:q31_mul[foc_inv_park@foc_transforms.c:40/2].ret`
- [all rows, 10000 rows] `model:smod.bm_beta.wide = hand:q31_add[foc_inv_park@foc_transforms.c:40].wide`
- [all rows, 10000 rows] `model:smod.bm_beta.satflag = hand:q31_add[foc_inv_park@foc_transforms.c:40].satflag`

## Cross equality classes: asserted (4)

- [all rows, 10000 rows] `hand:foc_inv_park[hc_inv_park@foc_wired_hand.h:137].alpha = hand:q31_sub[foc_inv_park@foc_transforms.c:39].ret`; `model:smod.bm_alpha.ret = hand:q31_sub[foc_inv_park@foc_transforms.c:39].ret`; `model:smod.bm_alpha.Out = hand:q31_sub[foc_inv_park@foc_transforms.c:39].ret`
- [all rows, 10000 rows] `hand:foc_inv_park[hc_inv_park@foc_wired_hand.h:137].beta = hand:q31_add[foc_inv_park@foc_transforms.c:40].ret`; `model:smod.bm_beta.ret = hand:q31_add[foc_inv_park@foc_transforms.c:40].ret`; `model:smod.bm_beta.Out = hand:q31_add[foc_inv_park@foc_transforms.c:40].ret`
- [CONDITIONAL: all rows; and hand:q31_sub[foc_inv_park@foc_transforms.c:39].satflag == 0, 9832 rows] `hand:q31_sub[foc_inv_park@foc_transforms.c:39].ret = hand:q31_sub[foc_inv_park@foc_transforms.c:39].wide`; `hand:foc_inv_park[hc_inv_park@foc_wired_hand.h:137].alpha = hand:q31_sub[foc_inv_park@foc_transforms.c:39].wide`; `model:smod.bm_alpha.wide = hand:q31_sub[foc_inv_park@foc_transforms.c:39].wide`; `model:smod.bm_alpha.ret = hand:q31_sub[foc_inv_park@foc_transforms.c:39].wide`; `model:smod.bm_alpha.Out = hand:q31_sub[foc_inv_park@foc_transforms.c:39].wide`
- [CONDITIONAL: all rows; and hand:q31_add[foc_inv_park@foc_transforms.c:40].satflag == 0, 9847 rows] `hand:q31_add[foc_inv_park@foc_transforms.c:40].ret = hand:q31_add[foc_inv_park@foc_transforms.c:40].wide`; `hand:foc_inv_park[hc_inv_park@foc_wired_hand.h:137].beta = hand:q31_add[foc_inv_park@foc_transforms.c:40].wide`; `model:smod.bm_beta.wide = hand:q31_add[foc_inv_park@foc_transforms.c:40].wide`; `model:smod.bm_beta.ret = hand:q31_add[foc_inv_park@foc_transforms.c:40].wide`; `model:smod.bm_beta.Out = hand:q31_add[foc_inv_park@foc_transforms.c:40].wide`

## Cross equality classes: by-construction (4)

- [all rows, 10000 rows] `hand:q31_mul[foc_inv_park@foc_transforms.c:39/2].a = in:d24_int32`; `hand:q31_mul[foc_inv_park@foc_transforms.c:40/2].b = in:d24_int32`; `model:smod.bd_c.in1 = in:d24_int32`
- [all rows, 10000 rows] `hand:q31_mul[foc_inv_park@foc_transforms.c:39/1].a = in:d25_int32`; `hand:q31_mul[foc_inv_park@foc_transforms.c:40/1].b = in:d25_int32`; `model:smod.bq_c.in1 = in:d25_int32`
- [all rows, 10000 rows] `hand:q31_mul[foc_inv_park@foc_transforms.c:39/1].b = in:d26_int32`; `hand:q31_mul[foc_inv_park@foc_transforms.c:40/2].a = in:d26_int32`; `model:smod.bd_s.in2 = in:d26_int32`
- [all rows, 10000 rows] `hand:q31_mul[foc_inv_park@foc_transforms.c:39/2].b = in:d27_int32`; `hand:q31_mul[foc_inv_park@foc_transforms.c:40/1].a = in:d27_int32`; `model:smod.bd_c.in2 = in:d27_int32`

## Exact linear relations (2)

- [via-shared-group, all rows, 10000 rows] `hand:q31_mul[foc_inv_park@foc_transforms.c:39/1].ret - hand:q31_mul[foc_inv_park@foc_transforms.c:39/2].ret + hand:q31_sub[foc_inv_park@foc_transforms.c:39].wide = 0`
    - `hand:q31_mul[foc_inv_park@foc_transforms.c:39/1].ret` aliases: `hand:q31_sub[foc_inv_park@foc_transforms.c:39].b`, `model:smod.bq_s.ret`, `model:smod.bm_alpha.in2`, `model:smod.bq_s.Out`
    - `hand:q31_mul[foc_inv_park@foc_transforms.c:39/2].ret` aliases: `hand:q31_sub[foc_inv_park@foc_transforms.c:39].a`, `model:smod.bd_c.ret`, `model:smod.bm_alpha.in1`, `model:smod.bd_c.Out`
    - `hand:q31_sub[foc_inv_park@foc_transforms.c:39].wide` aliases: `model:smod.bm_alpha.wide`
- [via-shared-group, all rows, 10000 rows] `hand:q31_mul[foc_inv_park@foc_transforms.c:40/1].ret + hand:q31_mul[foc_inv_park@foc_transforms.c:40/2].ret - hand:q31_add[foc_inv_park@foc_transforms.c:40].wide = 0`
    - `hand:q31_mul[foc_inv_park@foc_transforms.c:40/1].ret` aliases: `hand:q31_add[foc_inv_park@foc_transforms.c:40].b`, `model:smod.bq_c.ret`, `model:smod.bm_beta.in2`, `model:smod.bq_c.Out`
    - `hand:q31_mul[foc_inv_park@foc_transforms.c:40/2].ret` aliases: `hand:q31_add[foc_inv_park@foc_transforms.c:40].a`, `model:smod.bd_s.ret`, `model:smod.bm_beta.in1`, `model:smod.bd_s.Out`
    - `hand:q31_add[foc_inv_park@foc_transforms.c:40].wide` aliases: `model:smod.bm_beta.wide`

## APPROXIMATE relations (not exact) (0)


## XOR relations (0)

