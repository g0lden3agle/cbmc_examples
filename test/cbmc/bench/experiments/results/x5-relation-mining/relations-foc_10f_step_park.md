# Relations mined for foc_10f_step_park

Trace `trace-foc_10f_step_park.csv`: 10000 rows; columns in/hand/model = 28/43/42. Mining time 31.7 s.

## Regimes

| regime | rows | columns | constant | affine groups | nullspace dim (mod p) | Boolean groups |
|---|---|---|---|---|---|---|
| all rows | 10000 | 113 | 4 | 48 | 5 | 8 |
| all rows; and in:d09_bool == 0 | 5023 | 113 | 6 | 47 | 9 | 7 |
| all rows; and in:d09_bool == 1 | 4977 | 113 | 6 | 47 | 6 | 7 |
| all rows; and in:d11_bool == 0 | 5018 | 113 | 6 | 47 | 5 | 7 |
| all rows; and in:d11_bool == 1 | 4982 | 113 | 6 | 47 | 9 | 7 |
| all rows; and in:d17_bool == 0 | 4997 | 113 | 6 | 47 | 7 | 7 |
| all rows; and in:d17_bool == 1 | 5003 | 113 | 6 | 47 | 9 | 7 |
| all rows; and in:d18_bool == 1 | 9951 | 113 | 5 | 47 | 6 | 7 |
| all rows; and in:d20_bool == 1 | 9943 | 113 | 5 | 47 | 5 | 7 |
| all rows; and in:d22_bool == 1 | 9926 | 113 | 5 | 47 | 5 | 7 |
| all rows; and hand:q31_add[foc_park@foc_transforms.c:30].satflag == 0 | 9831 | 113 | 6 | 46 | 6 | 7 |
| all rows; and hand:q31_sub[foc_park@foc_transforms.c:31].satflag == 0 | 9853 | 113 | 6 | 46 | 8 | 7 |

Regime all rows: affine groups by side {"in": 28, "hand": 0, "model": 4, "hand/model": 16}.
hand-only groups: none
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`

Regime all rows; and in:d09_bool == 0: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 16}.
hand-only groups: none
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`

Regime all rows; and in:d09_bool == 1: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 16}.
hand-only groups: none
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`

Regime all rows; and in:d11_bool == 0: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 16}.
hand-only groups: none
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`

Regime all rows; and in:d11_bool == 1: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 16}.
hand-only groups: none
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`

Regime all rows; and in:d17_bool == 0: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 16}.
hand-only groups: none
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`

Regime all rows; and in:d17_bool == 1: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 16}.
hand-only groups: none
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`

Regime all rows; and in:d18_bool == 1: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 16}.
hand-only groups: none
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`

Regime all rows; and in:d20_bool == 1: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 16}.
hand-only groups: none
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`

Regime all rows; and in:d22_bool == 1: affine groups by side {"in": 27, "hand": 0, "model": 4, "hand/model": 16}.
hand-only groups: none
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`

Regime all rows; and hand:q31_add[foc_park@foc_transforms.c:30].satflag == 0: affine groups by side {"in": 28, "hand": 0, "model": 4, "hand/model": 14}.
hand-only groups: none
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`

Regime all rows; and hand:q31_sub[foc_park@foc_transforms.c:31].satflag == 0: affine groups by side {"in": 28, "hand": 0, "model": 4, "hand/model": 14}.
hand-only groups: none
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`

## Counts

- cross equality classes (x = ±y + c across hand/model): {"by-construction": 4, "beyond-asserted": 12, "asserted": 4, "conditional asserted": 2}
- cross exact linear relations (not plain equalities): {"via-shared-group": 2}
- cross APPROXIMATE relations (residual in [-2, 2], not exact): {}
- cross XOR relations: {}

`pure`: the relation involves a group with only hand columns and a group with only model columns. `via-shared-group`: it is cross only because one of its groups already contains a hand and a model column (a one-sided relation restated through a known cross equality).

## Cross equality classes: beyond-asserted (12)

- [all rows, 10000 rows] `model:spark.bb_s.wide = hand:q31_mul[foc_park@foc_transforms.c:30/1].wide`
- [all rows, 10000 rows] `hand:q31_add[foc_park@foc_transforms.c:30].b = hand:q31_mul[foc_park@foc_transforms.c:30/1].ret`; `model:spark.bb_s.ret = hand:q31_mul[foc_park@foc_transforms.c:30/1].ret`; `model:spark.bid.in2 = hand:q31_mul[foc_park@foc_transforms.c:30/1].ret`; `model:spark.bb_s.Out = hand:q31_mul[foc_park@foc_transforms.c:30/1].ret`
- [all rows, 10000 rows] `model:spark.ba_c.wide = hand:q31_mul[foc_park@foc_transforms.c:30/2].wide`
- [all rows, 10000 rows] `hand:q31_add[foc_park@foc_transforms.c:30].a = hand:q31_mul[foc_park@foc_transforms.c:30/2].ret`; `model:spark.ba_c.ret = hand:q31_mul[foc_park@foc_transforms.c:30/2].ret`; `model:spark.bid.in1 = hand:q31_mul[foc_park@foc_transforms.c:30/2].ret`; `model:spark.ba_c.Out = hand:q31_mul[foc_park@foc_transforms.c:30/2].ret`
- [all rows, 10000 rows] `model:spark.bid.wide = hand:q31_add[foc_park@foc_transforms.c:30].wide`
- [all rows, 10000 rows] `model:spark.bid.satflag = hand:q31_add[foc_park@foc_transforms.c:30].satflag`
- [all rows, 10000 rows] `model:spark.ba_s.wide = hand:q31_mul[foc_park@foc_transforms.c:31/1].wide`
- [all rows, 10000 rows] `hand:q31_sub[foc_park@foc_transforms.c:31].b = hand:q31_mul[foc_park@foc_transforms.c:31/1].ret`; `model:spark.ba_s.ret = hand:q31_mul[foc_park@foc_transforms.c:31/1].ret`; `model:spark.biq.in2 = hand:q31_mul[foc_park@foc_transforms.c:31/1].ret`; `model:spark.ba_s.Out = hand:q31_mul[foc_park@foc_transforms.c:31/1].ret`
- [all rows, 10000 rows] `model:spark.bb_c.wide = hand:q31_mul[foc_park@foc_transforms.c:31/2].wide`
- [all rows, 10000 rows] `hand:q31_sub[foc_park@foc_transforms.c:31].a = hand:q31_mul[foc_park@foc_transforms.c:31/2].ret`; `model:spark.bb_c.ret = hand:q31_mul[foc_park@foc_transforms.c:31/2].ret`; `model:spark.biq.in1 = hand:q31_mul[foc_park@foc_transforms.c:31/2].ret`; `model:spark.bb_c.Out = hand:q31_mul[foc_park@foc_transforms.c:31/2].ret`
- [all rows, 10000 rows] `model:spark.biq.wide = hand:q31_sub[foc_park@foc_transforms.c:31].wide`
- [all rows, 10000 rows] `model:spark.biq.satflag = hand:q31_sub[foc_park@foc_transforms.c:31].satflag`

## Cross equality classes: asserted (6)

- [all rows, 10000 rows] `hand:foc_park[hc_park@foc_wired_hand.h:72].d = hand:q31_add[foc_park@foc_transforms.c:30].ret`; `model:spark.bid.ret = hand:q31_add[foc_park@foc_transforms.c:30].ret`; `hand:q31_to_float[harness@foc_wired_harness.h:436].a = hand:q31_add[foc_park@foc_transforms.c:30].ret`; `model:spark.bid.Out = hand:q31_add[foc_park@foc_transforms.c:30].ret`
- [all rows, 10000 rows] `hand:foc_park[hc_park@foc_wired_hand.h:72].q = hand:q31_sub[foc_park@foc_transforms.c:31].ret`; `model:spark.biq.ret = hand:q31_sub[foc_park@foc_transforms.c:31].ret`; `hand:q31_to_float[harness@foc_wired_harness.h:437].a = hand:q31_sub[foc_park@foc_transforms.c:31].ret`; `model:spark.biq.Out = hand:q31_sub[foc_park@foc_transforms.c:31].ret`
- [all rows, 10000 rows] `model:bid_f.Out_bits = hand:q31_to_float[harness@foc_wired_harness.h:436].ret_bits`
- [all rows, 10000 rows] `model:biq_f.Out_bits = hand:q31_to_float[harness@foc_wired_harness.h:437].ret_bits`
- [CONDITIONAL: all rows; and hand:q31_add[foc_park@foc_transforms.c:30].satflag == 0, 9831 rows] `hand:q31_add[foc_park@foc_transforms.c:30].ret = hand:q31_add[foc_park@foc_transforms.c:30].wide`; `hand:foc_park[hc_park@foc_wired_hand.h:72].d = hand:q31_add[foc_park@foc_transforms.c:30].wide`; `model:spark.bid.wide = hand:q31_add[foc_park@foc_transforms.c:30].wide`; `model:spark.bid.ret = hand:q31_add[foc_park@foc_transforms.c:30].wide`; `hand:q31_to_float[harness@foc_wired_harness.h:436].a = hand:q31_add[foc_park@foc_transforms.c:30].wide`; `model:spark.bid.Out = hand:q31_add[foc_park@foc_transforms.c:30].wide`
- [CONDITIONAL: all rows; and hand:q31_sub[foc_park@foc_transforms.c:31].satflag == 0, 9853 rows] `hand:q31_sub[foc_park@foc_transforms.c:31].ret = hand:q31_sub[foc_park@foc_transforms.c:31].wide`; `hand:foc_park[hc_park@foc_wired_hand.h:72].q = hand:q31_sub[foc_park@foc_transforms.c:31].wide`; `model:spark.biq.wide = hand:q31_sub[foc_park@foc_transforms.c:31].wide`; `model:spark.biq.ret = hand:q31_sub[foc_park@foc_transforms.c:31].wide`; `hand:q31_to_float[harness@foc_wired_harness.h:437].a = hand:q31_sub[foc_park@foc_transforms.c:31].wide`; `model:spark.biq.Out = hand:q31_sub[foc_park@foc_transforms.c:31].wide`

## Cross equality classes: by-construction (4)

- [all rows, 10000 rows] `hand:q31_mul[foc_park@foc_transforms.c:30/2].a = in:d24_int32`; `hand:q31_mul[foc_park@foc_transforms.c:31/1].a = in:d24_int32`; `model:spark.ba_c.in1 = in:d24_int32`
- [all rows, 10000 rows] `hand:q31_mul[foc_park@foc_transforms.c:30/1].a = in:d25_int32`; `hand:q31_mul[foc_park@foc_transforms.c:31/2].a = in:d25_int32`; `model:spark.bb_c.in1 = in:d25_int32`
- [all rows, 10000 rows] `hand:q31_mul[foc_park@foc_transforms.c:30/1].b = in:d26_int32`; `hand:q31_mul[foc_park@foc_transforms.c:31/1].b = in:d26_int32`; `model:spark.ba_s.in2 = in:d26_int32`
- [all rows, 10000 rows] `hand:q31_mul[foc_park@foc_transforms.c:30/2].b = in:d27_int32`; `hand:q31_mul[foc_park@foc_transforms.c:31/2].b = in:d27_int32`; `model:spark.ba_c.in2 = in:d27_int32`

## Exact linear relations (2)

- [via-shared-group, all rows, 10000 rows] `hand:q31_mul[foc_park@foc_transforms.c:30/1].ret + hand:q31_mul[foc_park@foc_transforms.c:30/2].ret - hand:q31_add[foc_park@foc_transforms.c:30].wide = 0`
    - `hand:q31_mul[foc_park@foc_transforms.c:30/1].ret` aliases: `hand:q31_add[foc_park@foc_transforms.c:30].b`, `model:spark.bb_s.ret`, `model:spark.bid.in2`, `model:spark.bb_s.Out`
    - `hand:q31_mul[foc_park@foc_transforms.c:30/2].ret` aliases: `hand:q31_add[foc_park@foc_transforms.c:30].a`, `model:spark.ba_c.ret`, `model:spark.bid.in1`, `model:spark.ba_c.Out`
    - `hand:q31_add[foc_park@foc_transforms.c:30].wide` aliases: `model:spark.bid.wide`
- [via-shared-group, all rows, 10000 rows] `hand:q31_mul[foc_park@foc_transforms.c:31/1].ret - hand:q31_mul[foc_park@foc_transforms.c:31/2].ret + hand:q31_sub[foc_park@foc_transforms.c:31].wide = 0`
    - `hand:q31_mul[foc_park@foc_transforms.c:31/1].ret` aliases: `hand:q31_sub[foc_park@foc_transforms.c:31].b`, `model:spark.ba_s.ret`, `model:spark.biq.in2`, `model:spark.ba_s.Out`
    - `hand:q31_mul[foc_park@foc_transforms.c:31/2].ret` aliases: `hand:q31_sub[foc_park@foc_transforms.c:31].a`, `model:spark.bb_c.ret`, `model:spark.biq.in1`, `model:spark.bb_c.Out`
    - `hand:q31_sub[foc_park@foc_transforms.c:31].wide` aliases: `model:spark.biq.wide`

## APPROXIMATE relations (not exact) (0)


## XOR relations (0)

