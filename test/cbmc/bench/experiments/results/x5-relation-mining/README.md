# X5 step 1: relation mining on the six hard FOC cones (H18; done 2026-12-19)

**Question.** The six FOC cone proofs that no solver proves with real multiplication in 900 s (foc_04_filters, 10d clarke, 10f park, 11a invpark, 12c qloop, 14 vlim) pass only with the hand UF abstraction of products. Do these cones contain **linear relations between hand-code and model intermediates** (c1·x + c2·y + c3·z + c0 = 0 over Z_{2^64}, XOR over GF(2), or "approximate" ones within the truncation error of a rescale) that congruence and equality-only sweeping would miss (survey H18, CS4/CS9; plan X5 step 1)?

**Answer: no.** All six cones have no cross-implementation linear relation beyond plain equalities. Every hand intermediate that is not a copy of an input has an **exactly equal** model intermediate, value vector for value vector on all 10^4 rows. This includes the int64 product before `>> 31` / `>> shift`, the pre-saturation sums and the saturation flags. The two implementations multiply **the same operand pairs** and truncate at **the same points**. Up to value equality, the only differences are that operands are sometimes commuted, and that `INT32_MIN` is fixed up differently: the hand code uses a per-call select in `mul_operand()`, while the model does an in-place store in `Mult_FiP32` that later Mults then read. The "different-but-equal-valued intermediate signals / regrouped linear maps" explanation is **refuted** for these cones. **Gate: H18 is dead for FOC.**

## Setup

- Date 2026-12-19. cbmc_examples `b17b29647511825e9aaff07a49dd1776f6164cec`, branch `exp/basis-theory`, with uncommitted changes (`bench/run_bench.py`, `bench/suites.json`, and these new folders). No CBMC, goto-cc or solver was run. gcc (same flags as `bench/foc_wired_native.sh`, plus `-no-pie -fno-optimize-sibling-calls`) and Python 3 + numpy 2.3.5. Everything ran under `nice -n 19`, one process at a time.
- Code: [`bench/theory/x5/`](../../../theory/x5/)
  - `foc_trace_dump.sh <proof> [rows] [outdir]`: builds the proof natively against the real hand and X2C sources (`FOC_MUL_UF=0 FOC_FLOAT_UF=0`). It writes `trace-<proof>.csv` with one row per trial that no assumption rejected, and `columns-<proof>.txt`, which maps each column to its call site and inline chain.
  - `trace_driver.c` is a copy of `foc_wired_native.c`: the same xorshift generator and the same edge-value mix. Every `nondet_*` draw is recorded as `in:dNN_<type>`, numbered in draw order. One change: `nondet_int64` draws its two int32 values internally, so it is one column, but it consumes the same random sequence as before.
  - `trace_hand_wrap.c`: `-Wl,--wrap` wrappers around 22 `q31_*` helpers and 15 `foc_*` functions. Each wrapper records the arguments, the result, and wherever there is one the **wide value before rescale or saturation**: `q31_mul.wide` = product of the fixed-up operands, `q31_scale.wide` / `.shifted`, `q31_add/sub.wide`, `q31_hypot.sumsq`, the PI integral before and after, and `satflag`. Columns are keyed by **call site**: the return address is resolved by `relabel.py` with `addr2line -i`, `/k` separates several calls on one source line, and `#k` marks a repeated execution.
  - `gen_trace_tu.py`: generates the trace TU (copied here as `trace_tu-<proof>.c`). It `#include`s the proof's own harness unchanged and parses the cone's `*_Update(&M.…)` list and cut assignments from the proof's `FOC_WIRED_*` sections (from the harness itself for foc_04). It adds `--wrap` wrappers for the arithmetic block types (Mult, Gain, Add, Sub, L2Norm, Div, PILimit, Negation, PT1, uI, RateLimiter), which record inputs, the wide/pre-shift/pre-saturation values and Out. It also adds `trace_post_dump()`, which records every scalar field of every cone block (field list parsed from the X2C headers) and every `s_ctrl` field after `harness()` returns.
  - `mine_relations.py <csv> <proof> <outdir> [--plant]`: see the next section. `operand_order.py` is a helper that checks whether matched products have their operands in the same order.
- Commands (from `bench/theory/x5`):
  ```
  export TMPDIR=$HOME/cbmc-bench/tmp-exp
  R=../../experiments/results/x5-relation-mining
  for p in foc_04_filters foc_10d_step_clarke foc_10f_step_park foc_11a_step_invpark foc_12c_step_qloop foc_14_step_vlim; do
    nice -n 19 ./foc_trace_dump.sh $p 10000 $R
    nice -n 19 python3 mine_relations.py $R/trace-$p.csv $p $R
    nice -n 19 python3 operand_order.py $R/trace-$p.csv
  done
  nice -n 19 python3 mine_relations.py $R/trace-foc_10f_step_park.csv foc_10f_step_park $R/sanity --plant
  ```
  Each trace build and run takes 5–7 s. Mining takes 9–233 s per cone (qloop is the slowest), and no search hit its time cap. The CSVs are 62 MB in total, so they are gzipped here (`trace-*.csv.gz`).
- No native assertion failure in any cone. Acceptance (rows / trials): 04 10,000/10,000; 10d 10,000/85,716; 10f 10,000/83,945; 11a 10,000/83,945; 12c 10,000/85,029; 14 10,000/87,320. The rejections come from the float input contract and the state-coupling assumptions.

**What the miner does.**
1. **Constant columns** are dropped (parameters, shifts, gains).
2. **Affine groups.** Columns are grouped by x = ±y + c, by hashing value vectors.
3. **Exact linear relations.** On group representatives: nullspace mod 2^61−1 on a row sample (n+40 rows), then every support of 2 or 3 columns plus a constant inside the nullspace support. Coefficients are lifted by rational reconstruction (|c| ≤ 2^16) and verified on all rows mod 2^64. Relations implied by ones already listed are dropped.
4. **Approximate relations.** Float least squares over all pairs as regressors, for every target, with multipliers 1–4. Coefficients are rounded, the residual is checked exactly, and only relations whose residual is always in [−2, 2] but not always 0 are kept.
5. **XOR relations** of 3–4 Boolean groups.

Regimes: rows where a branch-only column is present, and every 0/1 value of every Boolean group (e.g. enable, the saturation flags). In a sub-regime, only relations that **do not** already hold on the parent rows are reported, labeled CONDITIONAL. A group that contains an `in:` column is a copy of an input or cut, and counts for neither side.
- Categories:
  - `pure`: the relation involves a hand-only group and a model-only group. This is what H18 is about.
  - `via-shared-group`: the relation is cross only because one of its groups already holds a hand and a model column. It is a one-sided relation restated through a cross equality, e.g. `q31_add.wide = mul1 + mul2`.
  - Equality classes are `asserted` (they contain a column the proof asserts), `by-construction` (they contain an input), or `beyond-asserted`.

**Not instrumented:**
- Calls inside `q31.c` itself (`q31_add → q31_sat`, `q31_mul → mul_operand / q31_shift_right`, `q31_div → q31_abs`): `--wrap` does not redirect calls within one object file. Their values are visible through the outer call's wide/ret/satflag columns.
- Locals that are not helper returns, e.g. the hand PI's int64 `y` in `foc_pi_step` and `diff` in `slew()`.
- Internals of the non-arithmetic X2C blocks (AutoSwitch, Delay, TypeConv, Saturation, Real2Int); only their fields are recorded.
- Float values are recorded as raw bits only.
- The model block columns marked `.wide`, `.yp`, `.y_pre`, `.iterm`, `.drive`, `.decay`, `.pre_sat` are **recomputed by the wrapper** from the block's inputs and pre-state with the block's own formula. They are not read out of the block.

**Sanity check** ([sanity/relations-foc_10f_step_park-planted.md](sanity/relations-foc_10f_step_park-planted.md)). Three columns were planted into the park trace. All three were found, in equivalent forms through group representatives:
- `PLANT_lin = model:spark.ba_c.ret + 2·hand:q31_mul[...:30/1].ret`, found as exact linear;
- `PLANT_approx = ba_c.ret − 3·mul.ret + U{−1,0,1}`, found as approximate with residual histogram {−1: 3329, 0: 3296, 1: 3375};
- `PLANT_xor = hand add.satflag ^ model biq.satflag ^ 1`, found as XOR.

Separately, in every cone all the asserted equalities show up as `asserted` classes. For park, for example, those are `foc_park.d = q31_add.ret = model:spark.bid.Out`, the same for q, and the two float-bit outputs.

## Results

Columns per side are raw CSV columns (in / hand / model). Affine groups are counted on all rows, as in-only / hand-only / model-only / shared. The equality, linear, approximate and XOR counts are cross relations, given as "all-rows + conditional".

| cone | rows | columns in/hand/model | affine groups in/H/M/shared | cross equality classes beyond asserted | asserted | by construction | cross linear: pure | cross linear: via-shared | approximate | XOR |
|---|---|---|---|---|---|---|---|---|---|---|
| foc_04_filters | 10,000 | 20/45/61 | 20/0/2/15 | 12 + 4 | 3 + 3 | 3 + 6 | **0** | 1 + 3 | 1 (via-shared) | 0 |
| foc_10d_step_clarke | 10,000 | 24/36/32 | 24/0/2/11 | 9 + 2 | 2 + 1 | 0 | **0** | 1 + 1 | 0 | 0 |
| foc_10f_step_park | 10,000 | 28/43/42 | 28/0/4/16 | 12 | 4 + 2 | 4 | **0** | 2 | 0 | 0 |
| foc_11a_step_invpark | 10,000 | 28/39/36 | 28/0/4/14 | 12 | 2 + 2 | 4 | **0** | 2 | 0 | 0 |
| foc_12c_step_qloop | 10,000 | 30/68/84 | 30/1/8/18 | 16 + 8 | 2 + 3 | 6 + 4 | **0 + 1** (an equality in disguise, see below) | 3 + 2 | 2 (via-shared) | 0 |
| foc_14_step_vlim | 10,000 | 27/29/26 | 27/0/1/8 | 6 | 2 | 3 | **0** | 0 | 0 | 0 |

Per cone: `relations-<proof>.md` / `.json` (full lists, with aliases and the regime each relation was verified on) and `columns-<proof>.txt`.

**The hand-only and model-only groups are almost empty**, which is why there is nothing for H18 to find. On all rows, there is no hand-only group in any cone except qloop, which has one: the PI `integral_after`, coupled to the model's `i_old` only when `enable`. The model-only groups are:
- `Mult` inputs after the in-place `INT32_MIN` fix-up (park, invpark, and in qloop the cut values `spark.bid.Out` / `sspeed.bw_est.Out`, which `bw_id` rewrites in place);
- `Real2Int` raw outputs before saturation (clarke);
- `L2Norm`'s `sumsq >> 31` (vlim);
- RateLimiter `diff` and uI `iterm` (04);
- PILimit internals and the coupled state (qloop).

## Most interesting relations per cone (all are equalities)

- **foc_10f_step_park**: each of the four products matches its block, both in the wide int64 value and in the result:
  - `hand:q31_mul[foc_park@foc_transforms.c:30/2].wide = model:spark.ba_c.wide` (α·cos);
  - `q31_mul[…:30/1] = spark.bb_s` (β·sin);
  - `q31_mul[…:31/1] = spark.ba_s` (α·sin);
  - `q31_mul[…:31/2] = spark.bb_c` (β·cos).

  The add/sub wide sums and saturation flags match as well: `q31_add[…:30].wide = spark.bid.wide`, `.satflag = spark.bid.satflag`. Operands are in the same order, up to the INT32_MIN fix-up (`operand_order.py`).
- **foc_11a_step_invpark**: `foc_inv_park` (foc_transforms.c:39–40) against `smod.bd_c / bq_s / bd_s / bq_c`, with all wides equal. Two products are **commuted**: hand `q31_mul(sc.sin, in.d)` (line 40/2) against `smod.bd_s = Mult(md, sin)`, and hand `q31_mul(sc.cos, in.q)` (40/1) against `smod.bq_c = Mult(mq, cos)`.
- **foc_10d_step_clarke**: `q31_scale(ia, FOC_K_CLARKE_A, 31)` = `Gain sclarke.bia_k` (wide, shifted, ret, satflag), and `q31_scale(ib, K_B, K_B_SHIFT)` = `sclarke.bib_k` (foc_transforms.c:13). Beyond the assertion, `q31_from_float(ib)` = `sinp.bib_s.Out`.
- **foc_14_step_vlim** (foc_modulation.c:16–20):
  - `q31_hypot(v.d, v.q).sumsq = L2Norm svlim.bv_mag.sumsq`, and the results are equal;
  - `q31_div(radius, |v|) = Div svlim.bscale`, including the saturation flag;
  - `q31_mul(v.d, factor).wide = svlim.bvd_l.wide` (same order);
  - `q31_mul(factor, v.q).wide = svlim.bvq_l.wide`, where the hand code is **commuted** against `Mult(vq, scale)`.
- **foc_12c_step_qloop** (foc_wired_hand.h:115–120, foc_pi.c):
  - `q31_mul(i.d, w_est)` = `scurr.bw_id = Mult(w_est, id)`, **commuted**;
  - `q31_scale(…, FOC_K_DECOUPLE_L/PSI)` = `Gain bff_q_l / bff_q_psi`;
  - `q31_sub(iq_ref, i.q)` = `berr_q`;
  - `foc_pi_step.ret` = `bpi_q.Out`;
  - CONDITIONAL (enable): `q31_shift_right(q31_wide_mul(kp, err), kp_shift)` (foc_pi.c:17) = `bpi_q.yp = (b1·In) >> sfrb1`;
  - CONDITIONAL (integrating branch): `q31_wide_mul(ki_ts, err)` (foc_pi.c:38) = `bpi_q.iterm = (b0·In) << (31 − sfrb0)`. These are syntactically different terms: one constant multiply against a multiply plus shift.
  - The single `pure` linear relation is `hand:q31_shift_right[foc_pi.c:17].ret + hand:q31_shift_right[foc_pi.c:18].ret − model:scurr.bpi_q.y_pre = 0` (446 rows, regime "final add saturates"). That is model y = y_p + (integral >> 31). It is the equality of the two PI pre-limit sums. It only looks linear because the hand's int64 local `y` (foc_pi.c:18) is not a helper return and was not recorded.
- **foc_04_filters**:
  - PT1 (foc_speed.c:77–80): `q31_wide_mul(B0, raw_prev)` = `bw_est.b0_term`, `>>31` = `.drive`; `q31_wide_mul(A0, speed)` = `.a0_term`, `>>31` = `.decay`; `q31_sat.x = .pre_sat`. The model's `b1·u(k)` term is constant 0.
  - `q31_scale(step, K_SPEED, …)` = `Gain bw_raw` (foc_speed.c:75).
  - CONDITIONAL (active): `q31_wide_mul(FOC_OPEN_LOOP_KI_TS, ramp)` (foc_speed.c:57) = `uI btheta_ol.iterm = (b0·In) << (31 − sfr)`, and `phase_after` = `i_old_after`.
  - The linear "relations" found are the one-sided integrator and PT1 updates (`drive − decay = pre_sat`, `phase_before + iterm = i_old_after`), restated through these equalities.
- The approximate relations are both one-sided: in qloop, `q31_neg(r) ≈ −r` (off by one at INT32_MIN) and `4·q31_scale(m, K_L) ≈ 3·m` (K_DECOUPLE_L ≈ 0.75); in foc_04, PT1 `Out ≈ pre_sat` (8 saturated rows). No cross approximate relation, and no XOR relation, in any cone.

## Gate (step 1)

**Step 1 finds no cross-implementation linear relation beyond plain equalities, so H18 is dead for FOC.** No exact, approximate or XOR relation among `pure` hand-only and model-only groups exists in any of the six cones. The one formal exception, in qloop, is the PI pre-limit sum, i.e. an equality of an unrecorded hand local. Step 2 as specified (cuts from linear relations) therefore has no input.

What the data say instead is relevant to why the cones are hard. Each hand product has a **value-equal** model product with **value-equal operands**. Yet the terms are not structurally equal, for three reasons:
1. the INT32_MIN fix-up is a select in `mul_operand` on the hand side and an in-place store on the model side, read by later Mults;
2. 4 of the products are commuted (invpark `bd_s` and `bq_c`, vlim `bvq_l`, qloop `bw_id`);
3. the integrator and proportional terms are computed as a constant multiply on the hand side and as a multiply plus shift on the model side (PI, uI, PT1).

That is consistent with patch v6's commutative normalisation finding nothing in these proofs: the operands are not syntactically equal terms. If the orchestrator wants a step-2-like test, the natural cuts are **per-product equalities**, not linear relations. For each matched pair, a cut would assume `M.<blk>.Out == q31_mul(a, b)` in the cone, recomputing the hand product on the operands the cone already holds. The lemma side of the cut is already proved by the block-level unit proofs: `foc_02g_q31_mul` (Mult ≡ q31_mul), `foc_02h_q31_gain` (Gain ≡ q31_scale), `foc_02d_q31_hypot`, `foc_02b_q31_div` and `foc_03_pi_block`. Candidates:
- park: `ba_c, ba_s, bb_c, bb_s`;
- invpark: `bd_c, bd_s, bq_c, bq_s`;
- clarke: `bia_k, bib_k`;
- vlim: `bv_mag, bscale, bvq_l`;
- qloop: `bw_id, bff_q_l, bpi_q`;
- 04: `bw_raw` and the PT1 `b0_term` / `a0_term`.

These are congruence-level facts (equal values of equal operand values) and do not test H18.

*Note (orchestrator, 2026-12-19):* the `trace-*.csv.gz` files (16 MB) are not committed. They are regenerated deterministically by `bench/theory/x5/foc_trace_dump.sh` (fixed xorshift seed of the native driver) and kept on disk in this folder.
