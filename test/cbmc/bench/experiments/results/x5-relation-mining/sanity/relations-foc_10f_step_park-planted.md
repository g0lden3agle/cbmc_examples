# Relations mined for foc_10f_step_park (PLANTED sanity run)

Trace `trace-foc_10f_step_park.csv`: 10000 rows; columns in/hand/model = 28/44/44. Mining time 49.3 s.

Planted columns:

- `model:PLANT_lin = model:spark.ba_c.ret + 2*hand:q31_mul[foc_park@foc_transforms.c:30/1].ret`
- `model:PLANT_approx = model:spark.ba_c.ret - 3*hand:q31_mul[foc_park@foc_transforms.c:30/1].ret + U{-1,0,1}`
- `hand:PLANT_xor = hand:q31_add[foc_park@foc_transforms.c:30].satflag ^ model:spark.biq.satflag ^ 1`

## Regimes

| regime | rows | columns | constant | affine groups | nullspace dim (mod p) | Boolean groups |
|---|---|---|---|---|---|---|
| all rows | 10000 | 116 | 4 | 51 | 7 | 9 |
| all rows; and in:d09_bool == 0 | 5023 | 116 | 6 | 50 | 11 | 8 |
| all rows; and in:d09_bool == 1 | 4977 | 116 | 6 | 50 | 8 | 8 |
| all rows; and in:d11_bool == 0 | 5018 | 116 | 6 | 50 | 6 | 8 |
| all rows; and in:d11_bool == 1 | 4982 | 116 | 6 | 50 | 11 | 8 |
| all rows; and in:d17_bool == 0 | 4997 | 116 | 6 | 50 | 9 | 8 |
| all rows; and in:d17_bool == 1 | 5003 | 116 | 6 | 50 | 11 | 8 |
| all rows; and in:d18_bool == 1 | 9951 | 116 | 5 | 50 | 8 | 8 |
| all rows; and in:d20_bool == 1 | 9943 | 116 | 5 | 50 | 7 | 8 |
| all rows; and in:d22_bool == 1 | 9926 | 116 | 5 | 50 | 7 | 8 |
| all rows; and hand:q31_add[foc_park@foc_transforms.c:30].satflag == 0 | 9831 | 116 | 6 | 48 | 7 | 7 |
| all rows; and hand:q31_sub[foc_park@foc_transforms.c:31].satflag == 0 | 9853 | 116 | 6 | 48 | 9 | 7 |
| all rows; and hand:PLANT_xor == 0 | 316 | 116 | 5 | 49 | 3 | 7 |
| all rows; and hand:PLANT_xor == 1 | 9684 | 116 | 9 | 46 | 7 | 6 |

Regime all rows: affine groups by side {"in": 28, "hand": 1, "model": 6, "hand/model": 16}.
hand-only groups: `hand:PLANT_xor`
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`, `model:PLANT_lin`, `model:PLANT_approx`

Regime all rows; and in:d09_bool == 0: affine groups by side {"in": 27, "hand": 1, "model": 6, "hand/model": 16}.
hand-only groups: `hand:PLANT_xor`
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`, `model:PLANT_lin`, `model:PLANT_approx`

Regime all rows; and in:d09_bool == 1: affine groups by side {"in": 27, "hand": 1, "model": 6, "hand/model": 16}.
hand-only groups: `hand:PLANT_xor`
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`, `model:PLANT_lin`, `model:PLANT_approx`

Regime all rows; and in:d11_bool == 0: affine groups by side {"in": 27, "hand": 1, "model": 6, "hand/model": 16}.
hand-only groups: `hand:PLANT_xor`
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`, `model:PLANT_lin`, `model:PLANT_approx`

Regime all rows; and in:d11_bool == 1: affine groups by side {"in": 27, "hand": 1, "model": 6, "hand/model": 16}.
hand-only groups: `hand:PLANT_xor`
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`, `model:PLANT_lin`, `model:PLANT_approx`

Regime all rows; and in:d17_bool == 0: affine groups by side {"in": 27, "hand": 1, "model": 6, "hand/model": 16}.
hand-only groups: `hand:PLANT_xor`
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`, `model:PLANT_lin`, `model:PLANT_approx`

Regime all rows; and in:d17_bool == 1: affine groups by side {"in": 27, "hand": 1, "model": 6, "hand/model": 16}.
hand-only groups: `hand:PLANT_xor`
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`, `model:PLANT_lin`, `model:PLANT_approx`

Regime all rows; and in:d18_bool == 1: affine groups by side {"in": 27, "hand": 1, "model": 6, "hand/model": 16}.
hand-only groups: `hand:PLANT_xor`
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`, `model:PLANT_lin`, `model:PLANT_approx`

Regime all rows; and in:d20_bool == 1: affine groups by side {"in": 27, "hand": 1, "model": 6, "hand/model": 16}.
hand-only groups: `hand:PLANT_xor`
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`, `model:PLANT_lin`, `model:PLANT_approx`

Regime all rows; and in:d22_bool == 1: affine groups by side {"in": 27, "hand": 1, "model": 6, "hand/model": 16}.
hand-only groups: `hand:PLANT_xor`
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`, `model:PLANT_lin`, `model:PLANT_approx`

Regime all rows; and hand:q31_add[foc_park@foc_transforms.c:30].satflag == 0: affine groups by side {"in": 28, "hand": 0, "model": 6, "hand/model": 14}.
hand-only groups: none
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`, `model:PLANT_lin`, `model:PLANT_approx`

Regime all rows; and hand:q31_sub[foc_park@foc_transforms.c:31].satflag == 0: affine groups by side {"in": 28, "hand": 0, "model": 6, "hand/model": 14}.
hand-only groups: none
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`, `model:PLANT_lin`, `model:PLANT_approx`

Regime all rows; and hand:PLANT_xor == 0: affine groups by side {"in": 28, "hand": 0, "model": 6, "hand/model": 15}.
hand-only groups: none
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`, `model:PLANT_lin`, `model:PLANT_approx`

Regime all rows; and hand:PLANT_xor == 1: affine groups by side {"in": 28, "hand": 0, "model": 6, "hand/model": 12}.
hand-only groups: none
model-only groups: `model:spark.ba_s.in1`, `model:spark.bb_c.in2`, `model:spark.bb_s.in1`, `model:spark.bb_s.in2`, `model:PLANT_lin`, `model:PLANT_approx`

## Counts

- cross equality classes (x = ±y + c across hand/model): {"by-construction": 4, "beyond-asserted": 12, "asserted": 4, "conditional asserted": 2, "conditional beyond-asserted": 3}
- cross exact linear relations (not plain equalities): {"via-shared-group": 4}
- cross APPROXIMATE relations (residual in [-2, 2], not exact): {"via-shared-group": 1}
- cross XOR relations: {"via-shared-group": 1}

`pure`: the relation involves a group with only hand columns and a group with only model columns. `via-shared-group`: it is cross only because one of its groups already contains a hand and a model column (a one-sided relation restated through a known cross equality).

## Cross equality classes: beyond-asserted (15)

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
- [CONDITIONAL: all rows; and hand:q31_add[foc_park@foc_transforms.c:30].satflag == 0, 9831 rows] `model:spark.biq.satflag = hand:q31_sub[foc_park@foc_transforms.c:31].satflag`; `hand:PLANT_xor = -hand:q31_sub[foc_park@foc_transforms.c:31].satflag +1`
- [CONDITIONAL: all rows; and hand:q31_sub[foc_park@foc_transforms.c:31].satflag == 0, 9853 rows] `model:spark.bid.satflag = hand:q31_add[foc_park@foc_transforms.c:30].satflag`; `hand:PLANT_xor = -hand:q31_add[foc_park@foc_transforms.c:30].satflag +1`
- [CONDITIONAL: all rows; and hand:PLANT_xor == 0, 316 rows] `hand:q31_sub[foc_park@foc_transforms.c:31].satflag = -hand:q31_add[foc_park@foc_transforms.c:30].satflag +1`; `model:spark.bid.satflag = hand:q31_add[foc_park@foc_transforms.c:30].satflag`; `model:spark.biq.satflag = -hand:q31_add[foc_park@foc_transforms.c:30].satflag +1`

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

## Exact linear relations (4)

- [via-shared-group, all rows, 10000 rows] `hand:q31_mul[foc_park@foc_transforms.c:30/1].ret + hand:q31_mul[foc_park@foc_transforms.c:30/2].ret - hand:q31_add[foc_park@foc_transforms.c:30].wide = 0`
    - `hand:q31_mul[foc_park@foc_transforms.c:30/1].ret` aliases: `hand:q31_add[foc_park@foc_transforms.c:30].b`, `model:spark.bb_s.ret`, `model:spark.bid.in2`, `model:spark.bb_s.Out`
    - `hand:q31_mul[foc_park@foc_transforms.c:30/2].ret` aliases: `hand:q31_add[foc_park@foc_transforms.c:30].a`, `model:spark.ba_c.ret`, `model:spark.bid.in1`, `model:spark.ba_c.Out`
    - `hand:q31_add[foc_park@foc_transforms.c:30].wide` aliases: `model:spark.bid.wide`
- [via-shared-group, all rows, 10000 rows] `2*hand:q31_mul[foc_park@foc_transforms.c:30/1].ret + hand:q31_mul[foc_park@foc_transforms.c:30/2].ret - model:PLANT_lin = 0`
    - `hand:q31_mul[foc_park@foc_transforms.c:30/1].ret` aliases: `hand:q31_add[foc_park@foc_transforms.c:30].b`, `model:spark.bb_s.ret`, `model:spark.bid.in2`, `model:spark.bb_s.Out`
    - `hand:q31_mul[foc_park@foc_transforms.c:30/2].ret` aliases: `hand:q31_add[foc_park@foc_transforms.c:30].a`, `model:spark.ba_c.ret`, `model:spark.bid.in1`, `model:spark.ba_c.Out`
- [via-shared-group, all rows, 10000 rows] `hand:q31_add[foc_park@foc_transforms.c:30].satflag + hand:q31_sub[foc_park@foc_transforms.c:31].satflag + hand:PLANT_xor -1 = 0`
    - `hand:q31_add[foc_park@foc_transforms.c:30].satflag` aliases: `model:spark.bid.satflag`
    - `hand:q31_sub[foc_park@foc_transforms.c:31].satflag` aliases: `model:spark.biq.satflag`
- [via-shared-group, all rows, 10000 rows] `hand:q31_mul[foc_park@foc_transforms.c:31/1].ret - hand:q31_mul[foc_park@foc_transforms.c:31/2].ret + hand:q31_sub[foc_park@foc_transforms.c:31].wide = 0`
    - `hand:q31_mul[foc_park@foc_transforms.c:31/1].ret` aliases: `hand:q31_sub[foc_park@foc_transforms.c:31].b`, `model:spark.ba_s.ret`, `model:spark.biq.in2`, `model:spark.ba_s.Out`
    - `hand:q31_mul[foc_park@foc_transforms.c:31/2].ret` aliases: `hand:q31_sub[foc_park@foc_transforms.c:31].a`, `model:spark.bb_c.ret`, `model:spark.biq.in1`, `model:spark.bb_c.Out`
    - `hand:q31_sub[foc_park@foc_transforms.c:31].wide` aliases: `model:spark.biq.wide`

## APPROXIMATE relations (not exact) (1)

- [via-shared-group, all rows, 10000 rows] `model:PLANT_approx + 3*hand:q31_mul[foc_park@foc_transforms.c:30/1].ret - hand:q31_mul[foc_park@foc_transforms.c:30/2].ret = 0` residual histogram {"-1": 3329, "0": 3296, "1": 3375}
    - `hand:q31_mul[foc_park@foc_transforms.c:30/1].ret` aliases: `hand:q31_add[foc_park@foc_transforms.c:30].b`, `model:spark.bb_s.ret`, `model:spark.bid.in2`, `model:spark.bb_s.Out`
    - `hand:q31_mul[foc_park@foc_transforms.c:30/2].ret` aliases: `hand:q31_add[foc_park@foc_transforms.c:30].a`, `model:spark.ba_c.ret`, `model:spark.bid.in1`, `model:spark.ba_c.Out`

## XOR relations (1)

- [via-shared-group, all rows, 10000 rows] `hand:q31_add[foc_park@foc_transforms.c:30].satflag ^ hand:q31_sub[foc_park@foc_transforms.c:31].satflag ^ hand:PLANT_xor = 1`
