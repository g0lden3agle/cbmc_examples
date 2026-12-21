# Targeted CBMC experiments for the change-of-basis hypotheses

*Plan, 2026-12-19. Companion to [change-of-basis-for-decision-procedures.md](change-of-basis-for-decision-procedures.md) (the "survey"). Run 2026-12-19/20: each experiment below has an **Outcome** note and a results README; summary table and proposed survey tag changes at the end of [cbmc-experiment-log.md](cbmc-experiment-log.md).*

## 0. Principles and budget

- **One question per experiment, with a go/kill criterion written down before running.** Each experiment first runs a handful of micro-tests (seconds each). Proofs from `~/cbmc_examples` are run only if the micro-tests pass the gate.
- **Machine budget about 4 hours in total, under 1 hour per experiment.** Constraints: 2 physical cores, at most 2 cbmc runs at once (`-j2`), 2000 MB address space, timeouts of 120 s for micro-tests and 300 s for suite proofs. The one exception is a single 900 s run, the EKF mutant in X4.
- **Reuse existing baselines.** `results.json` and `experiments/results/*` already hold D, Ruc-cad, Ap-cad, Ax-cad and Bzb numbers for most proofs. Only configurations that change are rerun.
- **One binary, flags off by default.** Every change sits behind its own option, so the tip build reproduces D exactly when the flags are off. That is checked once, in X0.
- **Soundness before speed.** Each code change ships with:
  - a randomized differential unit test;
  - at least one regression *mutant* that must FAIL;
  - the existing `dyadic_refinement` regressions (36 tests, about 2 min).
- **Same conventions as the existing archive.** Single runs; differences under 2× are noise; each experiment gets a `README.md` under `cbmc_examples/test/cbmc/bench/experiments/results/<name>/` with question, command, binaries, date and conclusion.

Development effort is about 4–5 working days if every gate passes, and much less if early gates kill later experiments (decision tree in Section 3).

## 1. Setup (X0): worktree, branch stack, runner, configurations

### 1.1 Worktree and branches

So that `~/cbmc` (the checked-out `feat/dyadic-mra-refinement`) and its builds stay untouched:

```bash
cd ~/cbmc
git worktree add ~/cbmc-exp -b exp/basis-00-infra bench/dyadic-lazy-congruence   # b9dcf50190 = fork + lazy congruence (config D)
cmake -S ~/cbmc-exp -B ~/cbmc-exp/build -G Ninja -DCMAKE_BUILD_TYPE=Release -DWITH_JBMC=OFF
ninja -C ~/cbmc-exp/build cbmc goto-cc goto-instrument unit
```

- **Base:** `bench/dyadic-lazy-congruence`, so the best configuration (D) and the dyadic telemetry are available from the same binary.
- **Build cost:** the first build takes 5–20 min depending on ccache hits (setting `CCACHE_BASEDIR=$HOME` helps across worktrees). After that, about 1–3 min per change, since nearly all new code lives in new files.
- **Branch stack.** Linear, one branch per experiment, each commit flag-gated, so the tip build serves every configuration:

  ```
  exp/basis-00-infra → 01-polynorm → 02-shiftnorm → 03-lsb-cells → 04-class-lemmas → 05-witness-dump → 06-fmul-symmetry
  ```

  Experiments whose gate fails are dropped from the stack. X7 needs no fork change.
- **Guardrails** (as in the dyadic design record §5): no edits to `float_utils.*`, `float_bv.*` or `math.c`. New code goes in new files:
  - `src/solvers/flattening/polynomial_normal_form.{h,cpp}`
  - `src/solvers/refinement/dyadic_lsb.cpp`
  - `src/solvers/refinement/float_class_lemmas.cpp`

  Hooks into existing files are a few lines each.

### 1.2 Micro-test folder and runner

- **Location.** `regression/cbmc/basis_experiments/` in the fork, in the same layout as `dyadic_refinement/` (several `.desc` files in one folder).
  - Tests that the baseline times out on are tagged `THOROUGH`, so default ctest never waits on them.
  - Each `.desc` pins the experiment's flag.
- **Runner.** `cbmc_examples/test/cbmc/bench/theory/run_micro.py` runs each `.c` under a list of configurations with `timeout 120`. It parses the verdict, solver time, variables/clauses and the telemetry lines (`Dyadic MRA ops:` plus the new ones below), and writes `results.json`/`results.md`. It takes about 80 lines and reuses `run_bench.py`'s config table.
- **Configurations** added to `run_bench.py` (`CBMC_EXP` defaults to `~/cbmc-exp/build/bin/cbmc`):

| Name | Flags | Purpose |
|---|---|---|
| XA | (eager) | eager baseline from the experimental binary |
| XD | `--refine-dyadic` | must equal D (invariance check) |
| XA-poly, XD-poly | `--polynorm` | X1 |
| XD-shift | `--polynorm --polynorm-shifts` | X2 |
| XD-lsb | `--refine-dyadic --dyadic-lsb-cells` | X3 |
| XD-class | `--refine-dyadic --dyadic-class-lemmas` | X4 |
| XD-dump | `--refine-dyadic --dyadic-dump-witnesses <f>` | X5 (diagnostic) |
| Bzb | existing | external comparator for the algebraic micro-tests |

- **Suites** added to `suites.json`:
  - `theory-smoke`: XD on `uav_02`, `uav_04`, `uav_10`.
  - `theory-foc9`: the 9 FOC real-arithmetic proofs that matter. These are the 3 hard ones (`foc_10`, `foc_10b`, `foc_11`) and the 6 that need the hand abstraction at 900 s (`foc_04`, `10d`, `10f`, `11a`, `12c`, `14`), all with `--foc-real-arith` at 300 s.

### 1.3 Invariance gate (about 10 min of machine time)

Run XD on `theory-smoke`. Variables and clauses before the first SAT call, and the dyadic statistics line, must equal D's values in `results.json`. Rerun this after every rebase.

---

## 2. Experiments

### X1. Word-level polynomial normal form over $\mathbb{Z}_{2^w}$ (`--polynorm`): the anchor experiment

> **Outcome (2026-12-19).** Micro-tests: all 7 identities ✓ 0.1 s (XA/XD time out; Bitwuzla misses `ssa_binomial`), all mutants FAIL. theory-foc9: K = 2–12 on 5 of 9, CNF ≤ −12%, **no flip**. Gate → X2. D itself proves `foc_10f` Park in 3 s (new). `~/cbmc_examples/test/cbmc/bench/experiments/results/x1-polynorm/README.md`.

**Theory.** Survey C4 (canonical forms), H6 (symmetry as normal form), H14 (canonical forms modulo equalities, first step), CS1. Patch v6 sorted operands and closed `foc_02l` but found nothing in real proofs. The question is whether a *ring* normal form finds equalities that syntactic sorting misses (distributivity, regrouping, constant folding across terms), and whether any occur in FOC/UAV.

**Code** (about 400–500 lines, mostly new files).
- `polynomial_normal_formt`: maps a bit-vector `exprt` of width $w$ to a canonical polynomial over $\mathbb{Z}_{2^w}$.
  - Monomials are sorted vectors of (atom id, exponent). Coefficients are kept mod $2^w$; zero coefficients are dropped.
  - Handled exactly: `+`, binary `-`, unary `-`, `*`, multiplication by a constant, `shl` by a constant ($\times 2^k$), constants, and same-width signed/unsigned typecasts (the same ring).
  - **Truncating typecasts** reduce the operand's polynomial mod $2^{w'}$. This is sound because $\mathbb{Z}_{2^w}\to\mathbb{Z}_{2^{w'}}$ is a ring homomorphism (survey §4.5).
  - Everything else (zero/sign extension, bitwise operations, right shifts, division, floats, …) becomes an **atom**, hash-consed by structural identity of its *already normalized* operands.
  - Commutative non-ring operators keep v6-style sorted operands inside atoms: floatbv `+`/`*` with the same rounding mode, `&`, `|`, `^`. This is the place where float commutativity lives. **Floats are never treated as a ring.**
  - Caps: at most 256 monomials and degree at most 4; past either cap the term becomes an atom. The normal form is sound and incomplete (vanishing polynomials are ignored).
- **Hook** in `boolbvt::convert_bv`, before the existing `bv_cache` lookup. If `--polynorm` is on and the expression is a bit-vector arithmetic term, compute its normal-form key. On a hit in a `polynorm_cache` (key → bvt), return the cached literals.
  - Equal keys mean equal functions of the atoms, so sharing is sound. Counterexamples are unaffected: sharing only identifies terms that are always equal.
  - This works in eager mode and under `bv_refinementt`, which derives from `boolbvt`. Equal-normal-form multiplications then share one approximation.
- **Telemetry:** `polynorm: terms N, cache hits H (structurally distinct K), atoms A, capped C`. **K** is the number that matters: hits that neither `bv_cache` nor v6's operand sorting would find.

**Unit tests** (Catch2, `[polynorm]`, about 10 s).
1. **Random differential.** Random expression trees, depth ≤ 5, over 3 symbols at widths 8/16/32/64 using the supported operators plus a few atom-producing ones. Evaluate the original and the normal form on 200 random assignments, by substituting constants and running `simplify_expr`. Must agree everywhere.
2. **Key soundness.** For random *pairs* with equal keys, values must agree on random assignments.
3. **Known identities give equal keys:** commutativity, associativity, distributivity, $(a+b)^2$, truncation of products.
4. **Known non-identities give different keys,** including float associativity, `(a+b)+c` vs `a+(b+c)`.

**Micro-tests** (`basis_experiments/`; expected verdict; configurations XA, XA-poly, XD, XD-poly, Bzb; 120 s each).

| Test | Expect | Why |
|---|---|---|
| `mul_comm_64.c` (= `foc_02l`) | SUCCESS | CS1; XA times out, XA-poly should be instant |
| `mul_comm_mutant.c` (`… + (a == 7)`) | FAIL | non-vacuity |
| `distrib_u32.c` `a*(b+c) == a*b + a*c` | SUCCESS | regrouped product: v6 sorting cannot see it |
| `distrib_mutant.c` (`+ (c & 1)`) | FAIL | |
| `assoc_u32.c` `(a*b)*c == a*(b*c)` | SUCCESS | |
| `binomial_u16.c` `(a+b)*(a+b) == a*a + 2*a*b + b*b` | SUCCESS | needs exponents and coefficients |
| `trunc_hom.c` `(uint16_t)(a*b) == (uint16_t)((uint16_t)a * (uint16_t)b)` (all computed in uint32) | SUCCESS | the 2-adic homomorphism |
| `float_mul_comm.c` bitwise `a*b` vs `b*a`, RNE | SUCCESS | sorted float atom |
| `float_assoc_mutant.c` `(a+b)+c` vs `a+(b+c)` bitwise | **FAIL** | **critical soundness control** |

*Budget:* about 45 runs; about 15 min of wall time, dominated by XA timeouts on 4–5 tests.

**Suite runs (only if the micro-tests pass).**
- `theory-foc9` with XD-poly at 300 s. The baseline is XD at 300 s; it is not yet in the archive, which has Ruc-cad, Ax-cad and Bzb but not D for the cones, so run XD as well. That is 18 runs, at most 45 min.
- `theory-smoke` with XD-poly: about 10 min, an overhead and regression check.

**Gates.**
- *Go to X2* if K > 0 on any FOC proof, or any FOC/UAV proof flips from timeout to pass.
- *Report as a result either way:* the micro-tests. An eager CBMC flag that closes the classic multiplier identities (commutativity, distributivity, associativity) is valuable on its own and is a candidate for upstreaming alongside PR1b.
- *Kill the FOC line* if K = 0 everywhere. Then the equalities the hard proofs need are not ring identities of syntactic terms; skip X2 and look at X5's answer.

### X2. Quotient/remainder normalization of constant right shifts (`--polynorm-shifts`): H15 (fixed-point EFT)

> **Outcome (2026-12-20): neutral.** Rule closes q31_neg_half (CNF −45%); on FOC it fires only on the neg-half pattern (02h, 11); no cone flips under XD-shift or XD-all (+ lazy commutative). K-hit listing: SSA-bound equal intermediates, `x*2^31` vs `shl`, shared tables, subtraction order; no regrouped products. `~/cbmc_examples/test/cbmc/bench/experiments/results/x2-shiftnorm/README.md`.

**Run only if X1's gate passed.**

**Theory.** Survey H15, CS3/CS4. Q31 rescaling `(int64)a*b >> 31` is where the ring structure breaks. This experiment tests whether a cheap division rule makes FOC's rescales canonical.

**Code** (about 150 lines in `polynomial_normal_form.cpp`).
- For `ashr`/`lshr` by a constant $s$: normalize the operand $p$. Split $p = 2^s P + R$ by coefficient divisibility: monomials whose coefficient is divisible by $2^s$ go into $P$, the rest into $R$.
- Bound $R$ with an interval computed from atom ranges. Ranges come from widths and extensions, e.g. `sext` of an int32 lies in $[-2^{31}, 2^{31})$.
  - If $R \in [0, 2^s)$, then `p >> s` = $P$.
  - If $R \in [-2^s, 0)$, then `p >> s` = $P - 1$ (floor semantics).
  - Otherwise `p >> s` stays an atom, keyed by the normal form of $p$. Two rescales of equal-valued products therefore still share.
- Also handle masks with low-bit constants: `a & (2^k-1)` and `a >> k` with the identity $a = 2^k(a\gg k) + (a \,\&\, (2^k-1))$, as a rewrite that introduces the two atoms.

**Micro-tests.**

| Test | Expect |
|---|---|
| `q31_neg_half.c`: `((int64)a * -(1<<30)) >> 31` vs `-(a>>1) - (a&1)` (the hand code's form, CS3 fact F4) | SUCCESS |
| `q31_neg_half_mutant.c`: `-(a>>1)` only | FAIL |
| `q15_rescale_regroup.c`: `((a*b)>>15)*c` vs `((b*a)>>15)*c` | SUCCESS |
| `shift_floor_mutant.c`: rounding-up variant | FAIL |

**Suite runs.** XD-shift on `foc_02g`, `foc_02h`, `foc_02j`, `foc_03` (real arithmetic) plus `theory-foc9`, all at 300 s. About 13 runs, at most 35 min.

**Gate.** Success means at least one of the six cones that need the hand abstraction is proved with real arithmetic. A neutral result (more K hits, no new proofs) is still worth recording: it measures how far the normal form reaches.

### X3. LSB-exact cells for integer multiplication (`--dyadic-lsb-cells`): H16, two-ended towers

> **Outcome (2026-12-20): gate fails.** blinky iterations 15/18 → 5 but fallbacks 1 → 1 (k reaches 32); Park 3 s → 37 s (8 exact fallbacks). `~/cbmc_examples/test/cbmc/bench/experiments/results/x3-lsb-cells/README.md`.

**Theory.** Survey §4.5 (2-adic causality), H16, CS5. Dyadic MSB intervals wasted 64 splits on blinky's exact integer identity. Low bits of a product depend only on low bits of the operands, so an exact low-$k$ slice is a cheap, sound lemma.

**Code** (about 200 lines, `dyadic_lsb.cpp` plus a hook in `check_SAT` for integer `ID_mult`).
- On a spurious witness, find the **lowest bit where the SAT result and the exact product differ.**
- If that bit is below $k_{\text{lsb}}$, or below $w/2$ on first contact, emit an LSB lemma instead of an MSB-interval lemma:

  $$\text{result}[0..k) = \big(\text{op0}[0..k)\cdot \text{op1}[0..k)\big)[0..k)$$

  This is built with `bv_utils.multiplier` on $k$-bit slices, so it costs $O(k^2)$ gates.
- On a re-hit, double $k$ (4 → 8 → 16 → …). At $k = w$ it *is* the exact circuit, so there is no separate fallback.
- Otherwise use the existing MSB cells. The principle: refine at the end of the word where the witness disagrees.
- **Telemetry:** `lsb lemmas L, max k`.

**Unit test.** For random widths and $k$, the slice lemma agrees with the full product's low bits on random values. Then an exhaustive check at $w = 8$.

**Micro-tests.**

| Test | Expect |
|---|---|
| `lsb_identity.c`: `((a*b) & 0xFF) == (((a&0xFF)*(b&0xFF)) & 0xFF)`, uint32 | SUCCESS |
| `parity_product.c`: `((a*b)&1) == ((a&1)&(b&1))` | SUCCESS |
| `lsb_mutant.c`: mask `0x1FF` on one side | FAIL |
| `int_q15_mult.c` (existing, an MSB-type property) | SUCCESS, no regression |

**Suite runs.** XD vs XD-lsb on `blinky_04` and `blinky_05`; compare the cells/fallback telemetry, where the baseline is 17 cells and 1 fallback. Then XD-lsb on `theory-foc9` at 300 s, reusing XD from X1. About 13 runs, at most 35 min.

**Gate.** Success means fewer cells or fallbacks on blinky, with no regression on the micro-tests. A FOC proof that flips is a bonus; none is expected, because the FOC rescales need the *high* bits.

### X4. IEEE class lemmas up front (`--dyadic-class-lemmas`): H17

> **Outcome (2026-12-20): gate fails.** Lemmas sound (UNSAT-implied for binary16/32, symbolic rm), micro-tests trivial (nan_rule by lemmas alone), smoke < 2×; **EKF mutant: no verdict at 900 s**. `~/cbmc_examples/test/cbmc/bench/experiments/results/x4-class-lemmas/README.md`.

**Theory.** Survey H17, CS6. The EKF mutant differs only at ±0/±∞ and gave no verdict in 1200 s. Class behaviour is a small finite "basis" that can be stated exactly before any interval refinement.

**Code** (about 200 lines, `float_class_lemmas.cpp`). The class literals come from `float_utilst`'s public `is_NaN`, `is_infinity`, `is_zero`, `is_normal`, `is_denormal` and the sign bit; `float_utils` itself is not edited. For each abstracted `floatbv_plus/minus/mult/div`, emit the **exact** IEEE class and sign rules for the active rounding mode at `add_approximation`. Examples for multiplication:
- NaN propagation: NaN out ↔ NaN in either operand, or $0\cdot\infty$.
- $\infty\cdot$ finite nonzero gives $\infty$.
- zero times finite gives zero.
- result sign = $s_0 \oplus s_1$ for non-NaN results.

For addition, signed-zero sums: $(+0)+(-0)=+0$ except under round-down; $x + (-x) = +0$ for finite $x$ under RNE.

These are a few dozen clauses per operation over existing literals.

**Unit test.** An exhaustive comparison over all `_Float16` *class representatives* (one value per class and sign, plus boundary values) against `ieee_floatt` for every operation and rounding mode.

**Micro-tests.**

| Test | Expect |
|---|---|
| `signed_zero_mutant.c`: bitwise `x + y*0.0f` vs `x` | FAIL (x = −0, or y = ±∞/NaN) |
| `inf_mutant.c`: `x - x` vs `0.0f` bitwise | FAIL (x = ±∞) |
| `nan_rule.c`: `isnan(a*b)` ↔ the NaN rule above | SUCCESS |
| `float_specials.c`, `float_subnormals.c` (existing) | no regression |

**Suite runs.**
- One run of `bench/mutant_proof.sh uav_13_step_ekf` (the dropped-term mutant) with XD-class at 900 s. Baseline: no verdict at 1200 s with D.
- `theory-smoke` with XD-class to check overhead.

Total at most 30 min.

**Gate.** Success means the EKF mutant FAILS within 900 s, with the smoke suite within 2× of XD.

### X5. Do the hard FOC cones contain linear relations that congruence misses? (H18): mostly offline

> **Outcome (2026-12-19): no relations beyond equalities; H18 dead for FOC.** Same operand pairs on both sides, four commuted; step 2 not run (no input). Led to X1b. `~/cbmc_examples/test/cbmc/bench/experiments/results/x5-relation-mining/README.md`.

**Theory.** Survey H18, CS4, CS9. Before building relation learning into the solver, find out whether the relations exist. Concrete executions are cleaner than spurious SAT witnesses for this, so the first step needs **no fork change**.

**Step 1 (no fork change, about 2–3 h of work, minutes of machine time).**
- Extend `bench/foc_wired_native.sh`, which already runs each wired harness natively on the real code with random inputs. After each step, dump every intermediate of the cone as CSV columns:
  - the hand side's `hc_*` outputs and `s_ctrl`;
  - the model side's block outputs from `x2cModel`.

  Use 10⁴ rows per cone, for the 6 cones.
- `mine_relations.py`:
  - exact equalities between hand and model columns, by hashing;
  - linear relations with small integer coefficients among at most 3 columns, mod $2^{64}$: Gaussian elimination mod a large prime to find candidates, then exact verification on all rows over $\mathbb{Z}_{2^{64}}$;
  - XOR relations over the bit columns of saturation and flag signals ($\mathbb{F}_2$ elimination).

  Report only relations that cross the hand/model boundary.

**Step 2 (no fork change).** Take the top 1–3 relations per cone and add them to the wired harness as a **two-sided cut**: assert the relation in one proof and assume it in the cone proof, exactly the existing cut pattern. Rerun the cone with real arithmetic under Ruc-cad or XD at 300 s.

**Step 3 (fork change, only if step 2 flips a proof).** Add `--dyadic-dump-witnesses` and a solver-side miner. That is a later project, not part of this plan.

**Gate.**
- If step 1 finds no cross-implementation linear relations beyond plain equalities, H18 is dead for FOC.
- If step 2 turns a timeout into a pass, that is strong evidence, and the step-3 design will be grounded in real relations.

### X6. Exhaustive check that CBMC's float multiplier is symmetric (CS2; validates the v6 soundness argument)

> **Outcome (2026-12-19): pass.** 0 mismatches over all 2^32 pairs in each of 5 rounding modes (407–526 s each). Side finding: ROUND_TO_AWAY overflow bug (drafts in `cbmc-upstream-drafts/`). `~/cbmc_examples/test/cbmc/bench/experiments/results/x6-fmul-symmetry/README.md`.

**Theory.** CS2 and the survey's "the point basis, used honestly". The soundness of commutative float sharing (patch v6, and X1's sorted float atoms) currently rests on reading `float_utils.cpp` field by field, because SAT cannot check the `_Float16` miter. A truth-table check of CBMC's *own circuit* closes that gap.

**Code** (about 200 lines, unit test only; no solver change).
- A gate-recording `propt` subclass (`netlist_propt`): `land`, `lor`, `lxor`, `lselect` and `new_variable` append nodes.
- Build `float_utilst::mul(x, y)` and `mul(y, x)` for `_Float16` with a constant rounding mode on it.
- Simulate both netlists 64 input pairs at a time over all $2^{32}$ pairs, and compare the outputs bitwise.

**Runtime.** About $2^{26}$ batches × about 2·2k nodes, a few minutes per rounding mode on one core. Tag the test `[.][exhaustive]` so it never runs by default. Run it once per rounding mode (5 runs).

**Gate.** Pass means the argument behind v6/X1 float sharing is machine-checked for `_Float16`, and the claim goes into PR1b. A failure would mean a real soundness bug in sorted float sharing, which is also high-value.

### X7. Acceleration of affine sub-machines with existing `goto-instrument --accelerate` (H9, CS8)

> **Outcome (2026-12-19): stopped at gate.** `--accelerate` crashes (invariant in `dense_integer_mapt`) or inserts no accelerator. `~/cbmc_examples/test/cbmc/bench/experiments/results/x7-acceleration/README.md`.

**Theory.** Survey §9.2–9.3, H9, CS8. CBMC already ships loop acceleration (`src/goto-instrument/accelerate/`). It under-approximates and is aimed at finding bugs quickly. This experiment measures whether it handles X2C-style step functions *before* anyone writes a new one.

**Work** (1–2 h, no fork change).
- Write `blinky_led_first_toggle.c`: loop over `blinky_step()`/`mbd_blinky_step()` until the LED output changes; assert that it changes within N ticks, and add a FAIL variant with a too-small N.
- Compare:
  1. `cbmc --unwind 700`;
  2. `goto-instrument --accelerate` followed by `cbmc`;
  3. the same on a stripped harness containing only the NCO phase accumulator.

**Gate.**
- If acceleration handles (3) but not (2), the obstacle is the function-call/branch structure of the step, not the arithmetic. That would justify a narrow "detect affine register, substitute closed form" pass.
- If it handles neither, record the reason and stop.

---

### X1b. Lazy congruence across commuted operands (`--dyadic-lazy-commutative`): H14, CS4 (added 2026-12-19 by Scott after X1/X5)

> **Outcome (2026-12-20): success.** Crosswise lemma `(a₀=b₁ ∧ a₁=b₀ ∧ rm) ⇒ r_a=r_b` for int/float `+`/`*`. **foc_11a invpark ✓ 2 s and foc_14 vlim ✓ 4 s with real arithmetic** (TO under every earlier config); operand mutants FAIL, commuted rewrites PASS; micro-tests TO → 0.1 s. Qloop, filters, Clarke still TO. `~/cbmc_examples/test/cbmc/bench/experiments/results/x1b-lazy-commutative/README.md`.

## 3. Order and decision tree

```
X0 setup + invariance (½ day dev, 10 min machine)
 └─ X1 polynorm (1–1½ days dev, ~70 min machine)            ← anchor; publishable on micro-tests alone
     ├─ K > 0 or a FOC flip → X2 shiftnorm (½–1 day, ~35 min)
     └─ K = 0 → skip X2
 X3 LSB cells (½–1 day, ~35 min)          independent of X1's outcome
 X4 class lemmas (½–1 day, ~30 min)       independent
 X5 relation mining (½ day, minutes)      run early: it is cheap and decides the H14/H18 direction for FOC
 X6 fmul symmetry (½ day, ~30 min)        do before proposing v6/X1 float sharing upstream
 X7 acceleration (1–2 h, minutes)         any time
```

**Suggested order:** X0 → X5 step 1 (cheap, and it tells you what FOC actually needs) → X1 → X6 → X3/X4 → X2 if gated → X7.

**Total:** about 4–5 days of development and about 4 h of machine time if everything is run. If X1's gate fails and X5 finds nothing, about 2.5 days and 2 h.

## 4. Deliberately not planned, and why

| Hypothesis | Reason |
|---|---|
| H1, H2, H10, H12 (spectral profiling, mixed-ring DDs, $\mathbb{F}_2$ variable changes, uncertainty principle) | offline theory or new data structures; not testable cheaply inside CBMC. Survey experiment E1 (Python) covers the empirical part. |
| H3 (ARX propagators) | no `bvadd`/`bvxor`-mixing benchmark in this suite |
| H7, H8 full encodings (EFT for floats, separable float multiplication) | large solver work. X4 (classes) and X6 (symmetry) are the cheap pieces. X2 tests the fixed-point analogue of EFT first. |
| H11 (random identity testing) | gives evidence, not proofs; X1's unit tests already use random evaluation where it belongs |
| H13 (proof logging) | CBMC's refinement loop has no proof output to build on |
| Bit-level backward rewriting inside CBMC (survey E2/E10) | X1 does the same job at word level, where CBMC still has the structure. Bit-level rewriting is only needed for multipliers hidden inside float circuits; X6 settles the one case that matters here (symmetry). |

## 5. What gets recorded for each experiment

In `experiments/results/<x-name>/README.md`:
- question;
- branch and commit (`git rev-parse` of the tip);
- exact commands;
- config table;
- micro-test table (verdict, time, CNF size, telemetry);
- suite table vs reused baselines (with the source file of each baseline number);
- gate decision;
- one paragraph "for the survey", saying which hypothesis moved, and in which direction.

The survey's status tags are then updated, e.g. H14 **[Hypothesis] → [Local evidence]**.
