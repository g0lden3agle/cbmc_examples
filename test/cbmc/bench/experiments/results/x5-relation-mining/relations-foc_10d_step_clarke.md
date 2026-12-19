# Relations mined for foc_10d_step_clarke

Trace `trace-foc_10d_step_clarke.csv`: 10000 rows; columns in/hand/model = 24/36/32. Mining time 22.5 s.

## Regimes

| regime | rows | columns | constant | affine groups | nullspace dim (mod p) | Boolean groups |
|---|---|---|---|---|---|---|
| all rows | 10000 | 92 | 16 | 37 | 4 | 8 |
| all rows; and in:d09_bool == 0 | 4942 | 92 | 18 | 36 | 6 | 7 |
| all rows; and in:d09_bool == 1 | 5058 | 92 | 18 | 36 | 6 | 7 |
| all rows; and in:d11_bool == 0 | 4999 | 92 | 18 | 36 | 5 | 7 |
| all rows; and in:d11_bool == 1 | 5001 | 92 | 18 | 36 | 5 | 7 |
| all rows; and in:d17_bool == 0 | 5052 | 92 | 18 | 36 | 4 | 7 |
| all rows; and in:d17_bool == 1 | 4948 | 92 | 18 | 36 | 6 | 7 |
| all rows; and in:d18_bool == 1 | 9947 | 92 | 17 | 36 | 5 | 7 |
| all rows; and in:d20_bool == 1 | 9938 | 92 | 17 | 36 | 5 | 7 |
| all rows; and in:d22_bool == 1 | 9944 | 92 | 17 | 36 | 5 | 7 |
| all rows; and hand:q31_scale[foc_clarke@foc_transforms.c:13/1].satflag == 0 | 6445 | 92 | 18 | 34 | 5 | 7 |
| all rows; and hand:q31_scale[foc_clarke@foc_transforms.c:13/1].satflag == 1 | 3555 | 92 | 18 | 36 | 4 | 7 |
| all rows; and hand:q31_add[foc_clarke@foc_transforms.c:13].satflag == 0 | 7481 | 92 | 18 | 35 | 5 | 7 |
| all rows; and hand:q31_add[foc_clarke@foc_transforms.c:13].satflag == 1 | 2519 | 92 | 18 | 36 | 5 | 7 |

Regime all rows: affine groups by side {"in": 24, "hand": 0, "model": 2, "hand/model": 11}.
hand-only groups: none
model-only groups: `model:sinp.bib_q.Out`, `model:sinp.bia_q.Out`

Regime all rows; and in:d09_bool == 0: affine groups by side {"in": 23, "hand": 0, "model": 2, "hand/model": 11}.
hand-only groups: none
model-only groups: `model:sinp.bib_q.Out`, `model:sinp.bia_q.Out`

Regime all rows; and in:d09_bool == 1: affine groups by side {"in": 23, "hand": 0, "model": 2, "hand/model": 11}.
hand-only groups: none
model-only groups: `model:sinp.bib_q.Out`, `model:sinp.bia_q.Out`

Regime all rows; and in:d11_bool == 0: affine groups by side {"in": 23, "hand": 0, "model": 2, "hand/model": 11}.
hand-only groups: none
model-only groups: `model:sinp.bib_q.Out`, `model:sinp.bia_q.Out`

Regime all rows; and in:d11_bool == 1: affine groups by side {"in": 23, "hand": 0, "model": 2, "hand/model": 11}.
hand-only groups: none
model-only groups: `model:sinp.bib_q.Out`, `model:sinp.bia_q.Out`

Regime all rows; and in:d17_bool == 0: affine groups by side {"in": 23, "hand": 0, "model": 2, "hand/model": 11}.
hand-only groups: none
model-only groups: `model:sinp.bib_q.Out`, `model:sinp.bia_q.Out`

Regime all rows; and in:d17_bool == 1: affine groups by side {"in": 23, "hand": 0, "model": 2, "hand/model": 11}.
hand-only groups: none
model-only groups: `model:sinp.bib_q.Out`, `model:sinp.bia_q.Out`

Regime all rows; and in:d18_bool == 1: affine groups by side {"in": 23, "hand": 0, "model": 2, "hand/model": 11}.
hand-only groups: none
model-only groups: `model:sinp.bib_q.Out`, `model:sinp.bia_q.Out`

Regime all rows; and in:d20_bool == 1: affine groups by side {"in": 23, "hand": 0, "model": 2, "hand/model": 11}.
hand-only groups: none
model-only groups: `model:sinp.bib_q.Out`, `model:sinp.bia_q.Out`

Regime all rows; and in:d22_bool == 1: affine groups by side {"in": 23, "hand": 0, "model": 2, "hand/model": 11}.
hand-only groups: none
model-only groups: `model:sinp.bib_q.Out`, `model:sinp.bia_q.Out`

Regime all rows; and hand:q31_scale[foc_clarke@foc_transforms.c:13/1].satflag == 0: affine groups by side {"in": 24, "hand": 0, "model": 1, "hand/model": 9}.
hand-only groups: none
model-only groups: `model:sinp.bia_q.Out`

Regime all rows; and hand:q31_scale[foc_clarke@foc_transforms.c:13/1].satflag == 1: affine groups by side {"in": 24, "hand": 0, "model": 2, "hand/model": 10}.
hand-only groups: none
model-only groups: `model:sinp.bib_q.Out`, `model:sinp.bia_q.Out`

Regime all rows; and hand:q31_add[foc_clarke@foc_transforms.c:13].satflag == 0: affine groups by side {"in": 24, "hand": 0, "model": 2, "hand/model": 9}.
hand-only groups: none
model-only groups: `model:sinp.bib_q.Out`, `model:sinp.bia_q.Out`

Regime all rows; and hand:q31_add[foc_clarke@foc_transforms.c:13].satflag == 1: affine groups by side {"in": 24, "hand": 0, "model": 2, "hand/model": 10}.
hand-only groups: none
model-only groups: `model:sinp.bib_q.Out`, `model:sinp.bia_q.Out`

## Counts

- cross equality classes (x = ±y + c across hand/model): {"asserted": 2, "beyond-asserted": 9, "conditional beyond-asserted": 2, "conditional asserted": 1}
- cross exact linear relations (not plain equalities): {"via-shared-group": 1, "conditional via-shared-group": 1}
- cross APPROXIMATE relations (residual in [-2, 2], not exact): {}
- cross XOR relations: {}

`pure`: the relation involves a group with only hand columns and a group with only model columns. `via-shared-group`: it is cross only because one of its groups already contains a hand and a model column (a one-sided relation restated through a known cross equality).

## Cross equality classes: beyond-asserted (11)

- [all rows, 10000 rows] `hand:q31_scale[foc_clarke@foc_transforms.c:13/1].a = hand:q31_from_float[hc_current_in@foc_wired_hand.h:25/2].ret`; `model:sclarke.bib_k.in = hand:q31_from_float[hc_current_in@foc_wired_hand.h:25/2].ret`; `model:sinp.bib_s.Out = hand:q31_from_float[hc_current_in@foc_wired_hand.h:25/2].ret`
- [all rows, 10000 rows] `model:sclarke.bib_k.wide = hand:q31_scale[foc_clarke@foc_transforms.c:13/1].wide`
- [all rows, 10000 rows] `model:sclarke.bib_k.shifted = hand:q31_scale[foc_clarke@foc_transforms.c:13/1].shifted`
- [all rows, 10000 rows] `hand:q31_add[foc_clarke@foc_transforms.c:13].b = hand:q31_scale[foc_clarke@foc_transforms.c:13/1].ret`; `model:sclarke.bib_k.ret = hand:q31_scale[foc_clarke@foc_transforms.c:13/1].ret`; `model:sclarke.bi_beta.in2 = hand:q31_scale[foc_clarke@foc_transforms.c:13/1].ret`; `model:sclarke.bib_k.Out = hand:q31_scale[foc_clarke@foc_transforms.c:13/1].ret`
- [all rows, 10000 rows] `model:sclarke.bib_k.satflag = hand:q31_scale[foc_clarke@foc_transforms.c:13/1].satflag`
- [all rows, 10000 rows] `model:sclarke.bia_k.wide = hand:q31_scale[foc_clarke@foc_transforms.c:13/2].wide`
- [all rows, 10000 rows] `hand:q31_scale[foc_clarke@foc_transforms.c:13/2].ret = hand:q31_scale[foc_clarke@foc_transforms.c:13/2].shifted`; `hand:q31_add[foc_clarke@foc_transforms.c:13].a = hand:q31_scale[foc_clarke@foc_transforms.c:13/2].shifted`; `model:sclarke.bia_k.shifted = hand:q31_scale[foc_clarke@foc_transforms.c:13/2].shifted`; `model:sclarke.bia_k.ret = hand:q31_scale[foc_clarke@foc_transforms.c:13/2].shifted`; `model:sclarke.bi_beta.in1 = hand:q31_scale[foc_clarke@foc_transforms.c:13/2].shifted`; `model:sclarke.bia_k.Out = hand:q31_scale[foc_clarke@foc_transforms.c:13/2].shifted`
- [all rows, 10000 rows] `model:sclarke.bi_beta.wide = hand:q31_add[foc_clarke@foc_transforms.c:13].wide`
- [all rows, 10000 rows] `model:sclarke.bi_beta.satflag = hand:q31_add[foc_clarke@foc_transforms.c:13].satflag`
- [CONDITIONAL: all rows; and hand:q31_scale[foc_clarke@foc_transforms.c:13/1].satflag == 0, 6445 rows] `hand:q31_scale[foc_clarke@foc_transforms.c:13/1].a = hand:q31_from_float[hc_current_in@foc_wired_hand.h:25/2].ret`; `model:sclarke.bib_k.in = hand:q31_from_float[hc_current_in@foc_wired_hand.h:25/2].ret`; `model:sinp.bib_q.Out = hand:q31_from_float[hc_current_in@foc_wired_hand.h:25/2].ret`; `model:sinp.bib_s.Out = hand:q31_from_float[hc_current_in@foc_wired_hand.h:25/2].ret`
- [CONDITIONAL: all rows; and hand:q31_scale[foc_clarke@foc_transforms.c:13/1].satflag == 0, 6445 rows] `hand:q31_scale[foc_clarke@foc_transforms.c:13/1].ret = hand:q31_scale[foc_clarke@foc_transforms.c:13/1].shifted`; `hand:q31_add[foc_clarke@foc_transforms.c:13].b = hand:q31_scale[foc_clarke@foc_transforms.c:13/1].shifted`; `model:sclarke.bib_k.shifted = hand:q31_scale[foc_clarke@foc_transforms.c:13/1].shifted`; `model:sclarke.bib_k.ret = hand:q31_scale[foc_clarke@foc_transforms.c:13/1].shifted`; `model:sclarke.bi_beta.in2 = hand:q31_scale[foc_clarke@foc_transforms.c:13/1].shifted`; `model:sclarke.bib_k.Out = hand:q31_scale[foc_clarke@foc_transforms.c:13/1].shifted`

## Cross equality classes: asserted (3)

- [all rows, 10000 rows] `hand:q31_scale[foc_clarke@foc_transforms.c:13/2].a = hand:q31_from_float[hc_current_in@foc_wired_hand.h:25/1].ret`; `hand:foc_clarke[hc_clarke@foc_wired_hand.h:67].alpha = hand:q31_from_float[hc_current_in@foc_wired_hand.h:25/1].ret`; `model:sclarke.bia_k.in = hand:q31_from_float[hc_current_in@foc_wired_hand.h:25/1].ret`; `model:sinp.bia_s.Out = hand:q31_from_float[hc_current_in@foc_wired_hand.h:25/1].ret`
- [all rows, 10000 rows] `hand:foc_clarke[hc_clarke@foc_wired_hand.h:67].beta = hand:q31_add[foc_clarke@foc_transforms.c:13].ret`; `model:sclarke.bi_beta.ret = hand:q31_add[foc_clarke@foc_transforms.c:13].ret`; `model:sclarke.bi_beta.Out = hand:q31_add[foc_clarke@foc_transforms.c:13].ret`
- [CONDITIONAL: all rows; and hand:q31_add[foc_clarke@foc_transforms.c:13].satflag == 0, 7481 rows] `hand:q31_add[foc_clarke@foc_transforms.c:13].ret = hand:q31_add[foc_clarke@foc_transforms.c:13].wide`; `hand:foc_clarke[hc_clarke@foc_wired_hand.h:67].beta = hand:q31_add[foc_clarke@foc_transforms.c:13].wide`; `model:sclarke.bi_beta.wide = hand:q31_add[foc_clarke@foc_transforms.c:13].wide`; `model:sclarke.bi_beta.ret = hand:q31_add[foc_clarke@foc_transforms.c:13].wide`; `model:sclarke.bi_beta.Out = hand:q31_add[foc_clarke@foc_transforms.c:13].wide`

## Cross equality classes: by-construction (0)


## Exact linear relations (2)

- [via-shared-group, all rows, 10000 rows] `hand:q31_scale[foc_clarke@foc_transforms.c:13/1].ret + hand:q31_scale[foc_clarke@foc_transforms.c:13/2].shifted - hand:q31_add[foc_clarke@foc_transforms.c:13].wide = 0`
    - `hand:q31_scale[foc_clarke@foc_transforms.c:13/1].ret` aliases: `hand:q31_add[foc_clarke@foc_transforms.c:13].b`, `model:sclarke.bib_k.ret`, `model:sclarke.bi_beta.in2`, `model:sclarke.bib_k.Out`
    - `hand:q31_scale[foc_clarke@foc_transforms.c:13/2].shifted` aliases: `hand:q31_scale[foc_clarke@foc_transforms.c:13/2].ret`, `hand:q31_add[foc_clarke@foc_transforms.c:13].a`, `model:sclarke.bia_k.shifted`, `model:sclarke.bia_k.ret`, `model:sclarke.bi_beta.in1`, `model:sclarke.bia_k.Out`
    - `hand:q31_add[foc_clarke@foc_transforms.c:13].wide` aliases: `model:sclarke.bi_beta.wide`
- [via-shared-group, CONDITIONAL: all rows; and hand:q31_scale[foc_clarke@foc_transforms.c:13/1].satflag == 0, 6445 rows] `hand:q31_scale[foc_clarke@foc_transforms.c:13/1].shifted + hand:q31_scale[foc_clarke@foc_transforms.c:13/2].shifted - hand:q31_add[foc_clarke@foc_transforms.c:13].wide = 0`
    - `hand:q31_scale[foc_clarke@foc_transforms.c:13/1].shifted` aliases: `hand:q31_scale[foc_clarke@foc_transforms.c:13/1].ret`, `hand:q31_add[foc_clarke@foc_transforms.c:13].b`, `model:sclarke.bib_k.shifted`, `model:sclarke.bib_k.ret`, `model:sclarke.bi_beta.in2`, `model:sclarke.bib_k.Out`
    - `hand:q31_scale[foc_clarke@foc_transforms.c:13/2].shifted` aliases: `hand:q31_scale[foc_clarke@foc_transforms.c:13/2].ret`, `hand:q31_add[foc_clarke@foc_transforms.c:13].a`, `model:sclarke.bia_k.shifted`, `model:sclarke.bia_k.ret`, `model:sclarke.bi_beta.in1`, `model:sclarke.bia_k.Out`
    - `hand:q31_add[foc_clarke@foc_transforms.c:13].wide` aliases: `model:sclarke.bi_beta.wide`

## APPROXIMATE relations (not exact) (0)


## XOR relations (0)

