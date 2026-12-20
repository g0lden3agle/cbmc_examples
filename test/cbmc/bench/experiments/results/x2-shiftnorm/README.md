# X2: quotient/remainder normalization of constant right shifts (`--polynorm-shifts`)

**Question** (plan X2; survey H15, CS3/CS4). Q31 rescaling, `(int64)a*b >> 31`, is where the ring structure breaks. Does a cheap division rule in the polynomial normal form make FOC's rescales canonical? The rule splits the shifted polynomial $p = 2^s P + R$, bounds $R$ by intervals, and rewrites `p >> s` to $P + \lfloor R/2^s \rfloor$ when that floor is a constant or a single bit. The goal is to flip one of the six cones that need the hand abstraction, with real arithmetic. X1 gated this in (K > 0 on 5 FOC proofs). The plan also asked for a listing of the K hits.

**Branch / commit.** `~/cbmc-exp`, `exp/basis-02-shiftnorm` f143e0f1de, stacked on X4 05d12c1e15. `polynomial_normal_form.cpp` +432: `shift_polynomial`, interval bounds `expr_range`/`atom_range` through definitions, and `a = 2^j(a>>j) + (a & (2^j−1))` splits in the narrow type. Also `--polynorm-debug` (lists K hits). ashr of an unsignedbv is excluded, because the bit-blaster and `simplify_expr` disagree on it (pre-existing; C never produces it). Snapshot `~/cbmc-bench/exp-bins/x2/` (cbmc, unit).

**Soundness checks.** These were re-run by the orchestrator on the snapshot:
- unit `[polynorm]`: 10 cases / 2,329 assertions, including a random differential over widths 8–64, signed/unsigned, ashr/lshr, extreme values and negative remainders;
- `[float_class_lemmas]` 6,166 and `[dyadic_lazy_comm]` 418;
- `basis_experiments` all pass;
- `dyadic_refinement` 36/36 plain, with `--dyadic-class-lemmas`, and with `--polynorm --polynorm-shifts`.

**Flag-off invariance:** XD on x2 is identical to x0 on uav_04 and uav_10 ([invariance.md](invariance.md)).

**Commands.** [../../../theory/x4x2_queue.sh](../../../theory/x4x2_queue.sh), output [../x2-shiftnorm-x4-run.out](../x2-shiftnorm-x4-run.out), 2026-12-20 14:49–15:40, `CBMC_EXP` = x2 snapshot, TMPDIR on disk, 2000 MB. Configs: XD-shift = `--refine-dyadic --polynorm --polynorm-shifts`; XD-dbg = XD-shift + `--polynorm-debug`; XD-all = XD-shift + `--dyadic-lazy-commutative`.

## Micro-tests (120 s; [micro/results.md](micro/results.md); first CNF vars/clauses)

| test | expect | Bzb | XD-poly | XD-shift |
|---|---|---|---|---|
| q31_neg_half (`(int64)a * −2^30 >> 31` vs `−(a>>1) − (a&1)`, CS3 F4) | ✓ | ✓ 0.1 s | ✓ 0.1 s (543/1842) | ✓ 0.1 s (**384/1023**, 1 K hit) |
| q15_rescale_regroup | ✓ | ✓ 0.1 s | ✓ 0.1 s | ✓ 0.1 s (same CNF) |
| shift_floor (3 floor identities) | ✓ | ✓ 0.1 s | ✓ 0.1 s (706/2347) | ✓ 0.1 s (**562/1676**) |
| q31_neg_half_mutant, shift_floor_mutant, shift_overflow_mutant | ✗ | ✗* | ✗ 0.1 s | ✗ 0.1 s |

\* Bzb `ERROR` is the expected `sat`. The rule closes the identities in the normal form, as the K hit and the 45% smaller CNF show. But these miters are also small enough for plain bit-blasting, so the micro-tests do not separate the configs on time.

## FOC, real arithmetic (300 s, -j2; [units.md](units.md), [foc9-real.md](foc9-real.md), [all.md](all.md))

| proof | XD | XD-comm (X1b) | XD-shift | XD-all | shift rule (rewrites / shifts seen) |
|---|---|---|---|---|---|
| foc_02g_q31_mul | ✓ 0 s | ✓ 0 s | ✓ 0 s | | 0 / 2 |
| foc_02h_q31_gain | ✓ 0 s | ✓ 0 s | ✓ 0 s | | **2** / 3 (floor-bit: the neg-half gain) |
| foc_02j_q31_phase | ✓ 0 s | ✓ 0 s | ✓ 0 s | | 0 / 2 |
| foc_03_pi_block | ✓ 20 s | ✓ 18 s | ✓ 20 s | | 0 / 2 |
| foc_10f_step_park | ✓ 3 s | ✓ 2 s | ✓ 3 s | | 0 / 8 |
| foc_11a_step_invpark | TO | ✓ 2 s | TO | | 0 / 8 |
| foc_14_step_vlim | TO | ✓ 4 s | TO | | 0 / 9 |
| foc_04_filters | TO | TO | TO | TO | 0 / 12 |
| foc_10d_step_clarke | TO | TO | TO | TO | 0 / 8 |
| foc_12c_step_qloop | TO | TO | TO | TO | 0 / 15 |
| foc_11_step_invpark_clarke | TO | TO | TO | TO | **2** / 16 (inverse Clarke's neg-half) |
| foc_10, foc_10b | TO | TO | TO | | 0 / 49, 0 / 32 |

XD on foc9 is from [../x1-polynorm](../x1-polynorm/README.md) and XD-comm from [../x1b-lazy-commutative](../x1b-lazy-commutative/README.md); both were run with the same suite, timeout and flag-off-identical binaries. The unit cones (02g–03) were run here for all three configs.

**Why the rule rarely fires.** It needs a remainder whose floor is constant or a single bit. In FOC almost every rescale is `(a*b) >> 31` of two *variable* Q31 operands. There the low 31 bits of the product are an arbitrary remainder, so the rule correctly keeps the shift as an atom (`kept-remainder`: 7–43 per proof). The only exact rescales are gains by a power of two, i.e. the neg-half pattern of CS3 fact F4. The rule does rewrite those (02h, 11), but they were never what made the cones hard.

## K-hit listing (`--polynorm-debug`, 60 s each; [khits-logs/](khits-logs/))

The structurally distinct cache hits that operand sorting would miss (7, 15, 7, 2 and 5 in foc_04, 10, 10b, 12c, 14) fall into four kinds:
- **Hand and model intermediates bound by SSA definitions to the same term.** Examples: `53299563 * cast(q31_wide_mul::b)` == `53299563 * cast(…bw_est.in_old)`; `ashr(q31_shift_right::x, 31)` == `ashr(PT1_FiP32_Update::temp, 31)`; `square::wide * square::wide` == `bvd.Out * bvd.Out` (vlim). This is the equality X5 found in traces, made syntactic once definitions are followed.
- **`x * 2^31` vs `shl(x, 31)`:** the phase conversion (`q31_phase_from_angle` vs `btheta_enc`) and the Div numerator in vlim.
- **The same lookup table reached two ways:** the `interpolate::base` cast against the constant sine/sqrt tables, and `lookupTableInt32` index arithmetic.
- **A subtraction written in two orders:** `speed_ref − slew` vs the model's `bw_ref_s − bw_ref_rl`, and qloop's error term.

None is a regrouped product. That agrees with X5: the remaining cones are not blocked by algebra the normal form could supply.

## Gate: **neutral (no new proof).**
No hand-abstraction cone flips under XD-shift, and none under XD-all, which combines it with X1b's commutative congruence. The rule is sound and closes the neg-half identity (CS3 F4) inside the normal form. On FOC it fires only on that pattern. The plan records a neutral result like this as a measure of how far the normal form reaches: here, to SSA-level equalities and power-of-two gains, not to the remaining cones.

## For the survey
H15 tested in its cheapest form, a quotient/remainder rule *inside a normal form* that only rewrites when the remainder's floor is determined: **neutral**. The exact quotient variable that H15 proposes ($a\cdot b = 2^s q + r$ with $0 \le r < 2^s$ as constraints) would be needed for the general `(a*b)>>31`, and the cones that remain unproved do not appear to need it. Per X5 and the K-hit listing, filters, Clarke and qloop differ by `INT32_MIN` fix-ups, coupled integrator state and the syntactic form of the integrator term, not by rescale algebra.
