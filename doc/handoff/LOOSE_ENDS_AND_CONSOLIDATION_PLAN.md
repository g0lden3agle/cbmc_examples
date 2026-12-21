# Execution Plan: Final Loose Ends, Consolidation, & Pre-Ryzen Freeze

This plan closes the remaining solver and ablation loose ends, builds and validates a unified **`cand/upstream-superset`** branch on `meowFlute/cbmc` combining every bugfix and winning feature PR planned for upstream submission, consolidates all data and documentation from `~/change-of-bases-theory` and `~/cbmc-dyadic-upstream` into `~/cbmc_examples`, freezes self-contained branches/tags in `meowFlute/cbmc`, and wires `test/cbmc/bench/reproduce.py` so Scott can execute **one command** on the Ryzen 7 5800X and push the final paper dataset.

Append dated progress entries and gate outcomes to `doc/foundations/cbmc-experiment-log.md` (or `~/change-of-bases-theory/cbmc-experiment-log.md` prior to Task 5).

---

## Task 1 (`L1`): Fix `Float-div-subnormal` Under `--refine-dyadic` (Pre-Diagnosed)

### 1.1 Root Cause (Already Diagnosed — Do Not Waste Time Re-Hunting)
Running `cbmc --refine-dyadic regression/cbmc/Float-div-subnormal/main.c` fails assertions `r6` (`__CPROVER_floatbv[7][2]`, `0x1p-8 / 0x1.8p-6`) and `r7` (`__CPROVER_floatbv[14][8]`).
- **Why:** This is **not** a dyadic cell geometry bug—it is an **upstream CBMC bug in `ieee_floatt::operator/=` (`src/util/ieee_float.cpp:1079–1095`)** on `develop` (`a48c7a531c`)! Upstream `--refine-arithmetic` *also* fails assertions `r4`, `r6`, and `r7` on `develop`, and CBMC constant folding folds `const float r = 0x1p-149f / 0x1.8p-126f;` to the wrong IEEE-754 bit-pattern (`0x1.555554p-24f` instead of `0x1.555556p-24f`).
- **Mechanism:** Upstream commits `91a9ec3f1b` and `b80a2f8862` fixed subnormal-dividend normalization in `float_bv.cpp` and `float_utils.cpp`, but forgot `ieee_floatt::operator/=`. In `ieee_floatt::operator/=`, a subnormal dividend (`fraction < 2^{spec.f}`) is multiplied by $2^{2 \cdot spec.f}$ without normalizing leading zeros first, and `fraction /= other.fraction` drops the remainder sticky bit! When a subnormal dividend has $spec.f$ leading zeros and the quotient is normal, `fraction` ends up with $\le spec.f$ bits (losing guard, round, and sticky bits before `align()`).

### 1.2 Exact Fix (Keep Guardrails: Do NOT Edit `src/util/ieee_float.cpp`)
Work in a temporary worktree or branch off `feat/dyadic-mra-refinement` (`9cfe6859de`), e.g. in `~/cbmc-exp`:
1. In `src/solvers/refinement/dyadic_interval.h` and `dyadic_interval.cpp` (right next to `ieee_float_eval_fma`), add:
   ```cpp
   ieee_float_valuet ieee_float_eval_div(
     const ieee_float_valuet &lhs,
     const ieee_float_valuet &rhs,
     ieee_floatt::rounding_modet rm);
   ```
2. **Exact algorithm for `ieee_float_eval_div`:**
   - Handle special cases identically to IEEE-754 / `ieee_floatt::operator/=`:
     - If `lhs.is_NaN() || rhs.is_NaN()` or `(lhs.is_zero() && rhs.is_zero())` or `(lhs.is_infinity() && rhs.is_infinity())` $\to$ return `ieee_float_valuet::NaN(spec)`.
     - Sign of result: `const bool res_sign = lhs.get_sign() != rhs.get_sign();`.
     - If `rhs.is_zero()` or `lhs.is_infinity()` $\to$ return `res_sign ? minus_infinity(spec) : plus_infinity(spec)`.
     - If `lhs.is_zero()` or `rhs.is_infinity()` $\to$ return signed zero (`zero(spec)` with `set_sign(res_sign)`).
   - For finite non-zero `lhs` and `rhs`:
     - Unpack via `ieee_floatt a(lhs, rm), b(rhs, rm);` (note: `a.get_fraction()` and `a.get_exponent()` already hold the unbiased exponent and integer significand scaled by $2^{spec.f}$, where normals have $2^{spec.f} \le m < 2^{spec.f+1}$ and subnormals have $1 \le m < 2^{spec.f}$).
     - Normalize `mp_integer num = a.get_fraction(); mp_integer exp = a.get_exponent() - b.get_exponent(); const mp_integer den = b.get_fraction(); const mp_integer normal_min = power(2, spec.f);`
       ```cpp
       while(num < normal_min)
       {
         num *= 2;
         exp -= 1;
       }
       ```
     - Now `normal_min <= num < 2 * normal_min` and `1 <= den < 2 * normal_min`. Shift `num` left by `2 * spec.f + 2` bits (so the quotient `q = num / den` has at least `spec.f + 3` bits—more than enough for guard, round, and sticky even when `b` is subnormal—and adjust `exp -= (spec.f + 2)` because `ieee_floatt::from_integer` / `align()` expects `fraction` scaled by $2^{spec.f}$):
       ```cpp
       const std::size_t extra_bits = spec.f + 2;
       num *= power(2, spec.f + extra_bits);
       exp -= mp_integer(extra_bits);
       mp_integer q = num / den;
       const mp_integer rem = num % den;
       if(rem != 0)
       {
         // Ensure sticky bit is preserved in LSB without altering guard/round bits:
         // Shift left by 1 more bit (exp -= 1) and set bit 0 = (rem != 0).
         q = q * 2 + 1;
         exp -= 1;
       }
       ```
       *(Even simpler and cleaner: always shift `num` by `spec.f + extra_bits + 1`, `exp -= mp_integer(extra_bits + 1)`, set `q = (num / den); if((num % den) != 0 && q.is_even()) q += 1;`! Because `num / den >= 2^{spec.f + 2}`, bit 0 of `q` is strictly below the round and guard bits even if `num / den` is in `[2^{spec.f+2}, 2^{spec.f+3})`, AND `ieee_floatt::align()` folds all bits below the target significand—including subnormal underflow shift!—into `sticky_bit`!)*
     - Construct `ieee_floatt out(spec, rm); out.set_sign(res_sign);` — check how `ieee_float_eval_fma` in `dyadic_interval.cpp` packs `(res_sign, exp, q)` into `ieee_floatt` / `align()` and use the **exact same mechanism**!
3. Wire `ieee_float_eval_div` into:
   - `dyadic_interval.cpp` `compute_float_op_bounds` (`eval_corner` when `op_id == ID_floatbv_div`).
   - `refine_arithmetic.cpp` witness evaluation (`else if(a.expr.id() == ID_floatbv_div) exact = ieee_float_eval_div(o0, o1, rounding_mode);`, unpacking `ieee_float_valuet`).
4. **Verification Gate for Task 1:**
   - Add a Catch2 `SECTION` in `unit/solvers/refinement/dyadic_refinement.cpp` testing `ieee_float_eval_div` on all cases from `Float-div-subnormal/main.c` (`float`, `double`, `__CPROVER_floatbv[28][23]`, `__CPROVER_floatbv[7][2]`, `__CPROVER_floatbv[14][8]`, RNE and downward rounding).
   - Run `cbmc --refine-dyadic regression/cbmc/Float-div-subnormal/main.c` $\to$ must report **`VERIFICATION SUCCESSFUL` (9/9 assertions pass)**.
   - Run `./build/bin/unit "[dyadic]"` and `regression/cbmc/dyadic_refinement` (`36/36` pass).
   - Record a concise upstream bug note + constant-folding C reproducer (`const float r = 0x1p-149f / 0x1.8p-126f;`) in `~/cbmc_examples/doc/upstream-drafts/issue-04-ieee-float-div-subnormal/ISSUE.md`.

---

## Task 2 (`L2`): Port Crosswise Commutative Congruence (`X1b`) + Integer Point Delay to `bench/refine-congruence`

### 2.1 Critical Architecture Note on `bench/refine-congruence` (`68f283592e`)
In `bench/refine-congruence`:
1. **Operand layout differs from the dyadic fork:** In `src/solvers/refinement/refine_arithmetic.cpp` and `bv_refinement_loop.cpp` (`lines 157–198`), `ieee_float_op_exprt` has `no_operands == 3`:
   - `op0_bv` / `op0_value` = `lhs`
   - `op1_bv` / `op1_value` = `rhs`
   - **`op2_bv` / `op2_value` = `rounding_mode`**!
   For integer `ID_mult`, `no_operands == 2` (`op0`, `op1`).
2. **Why `Ruc-cad` timed out on `foc_10f_step_park` while `D` took 3 s:** Look at `refine_arithmetic.cpp:307` on `bench/refine-congruence`: for `ID_signedbv` / `ID_unsignedbv`, `if(a.over_state == 0)` **immediately bit-blasts the full 64-bit multiplier circuit on Iteration 1**, in the *same* `check_SAT()` call right after `add_congruence_lemmas()` emits the congruence lemma! Thus `add_congruence_lemmas()` never gets a chance to discharge integer product miters before all 64-bit multipliers are blasted!

### 2.2 Exact Implementation (On a Clean Branch From `bench/refine-congruence` `68f283592e`)
Add **two** opt-in CLI flags (both **off by default** so `Ruc`, `Ruc-cad`, `Ax-cad`, `Bzb` remain 100% unchanged):

1. `--refine-congruence-comm` (`config_.refine_congruence_comm`):
   - In `bv_refinementt::add_congruence_lemmas()` (`bv_refinement_loop.cpp:157`):
     - An approximation `a` is eligible for commutative pairing when `config_.refine_congruence_comm` is true and either:
       - `a.expr.id() == ID_mult && a.no_operands == 2`, or
       - `(a.expr.id() == ID_floatbv_plus || a.expr.id() == ID_floatbv_mult) && a.no_operands == 3 && bv_utilst::is_constant(a.op2_bv) && a.op2_value >= 0 && a.op2_value < 5`.
     - For eligible ops, canonicalize the lookup key by sorting `(v0, v1) = (a.op0_value <= a.op1_value) ? (a.op0_value, a.op1_value) : (a.op1_value, a.op0_value)`, keeping `op2_value` (`rm`) in slot 3!
     - When matching `a` against representative `b`:
       - If `a.op0_value == b.op0_value && a.op1_value == b.op1_value`, emit the direct lemma `(a.op0 == b.op0 && a.op1 == b.op1 [&& a.op2 == b.op2]) => a.res == b.res` (deduped in `congruence_pairs`).
       - If `a.op0_value == b.op1_value && a.op1_value == b.op0_value`, emit the **crosswise** lemma `(a.op0 == b.op1 && a.op1 == b.op0 [&& a.op2 == b.op2]) => a.res == b.res` (deduped in a separate `congruence_comm_pairs` set so a pair can receive both if needed, incrementing `congruence_comm_lemmas`).
2. `--refine-int-point` (`config_.refine_int_point`):
   - In `refine_arithmetic.cpp` (`ID_signedbv` / `ID_unsignedbv` branch, around lines `281` and `307`):
     - When `config_.refine_int_point` is **false**, keep the exact upstream behavior (`if(a.over_state > 0) return;` and immediate multiplier at `a.over_state == 0`).
     - When `config_.refine_int_point` is **true**, mirror the float point-lemma loop (`lines 171, 222–250`):
       - Change `if(a.over_state > 0) return;` to `if(a.over_state == MAX_STATE) return;`.
       - If `a.over_state < config_.max_node_refinement`, emit the point lemma `(a.op0_bv == const(a.op0_value) && a.op1_bv == const(a.op1_value)) => a.result_bv == const(o0.pack())` (0 multiplier gates!).
       - Else (`a.over_state >= config_.max_node_refinement`), set `a.over_assumptions.clear(); a.over_state = MAX_STATE;` and emit the full `bv_utils.multiplier` / `divider` / `remainder` circuit.

### 2.3 Verification & Local Measurements (`results/refine-congruence-comm/README.md`)
1. Build MiniSat+CaDiCaL binary (`sat_impl="minisat2;cadical"`).
2. Verify flag-off invariance: `Ruc` on `uav_04` and `uav_10` must produce identical CNF variable/clause counts to `26410a4c15` / `68f283592e`.
3. Add configs to `run_bench.py`:
   - `Rucc` / `Rucc-cad`: `--refine-arithmetic --refine-congruence --refine-congruence-comm`
   - `Rucci` / `Rucci-cad`: `--refine-arithmetic --refine-congruence --refine-congruence-comm --refine-int-point`
4. Run `X1b` micro-tests (`lazy_comm_int`, `lazy_comm_float`, `lazy_comm_q31` + mutants) under `Rucc` and `Rucci`: identities must PASS in `< 1 s` and **all mutants must FAIL**.
5. Run the 6 hard real-arithmetic FOC cones (`foc_04_filters`, `foc_10d_step_clarke`, `foc_10f_step_park`, `foc_11a_step_invpark`, `foc_12c_step_qloop`, `foc_14_step_vlim` with `--foc-real-arith`, `300 s`, `-j2`) under `Rucc-cad` and `Rucci-cad` (and `Rucci` MiniSat on `park`/`invpark`/`vlim`), plus `foc_11a` and `foc_14` operand mutants under `Rucci-cad` (must FAIL!).
6. Write `test/cbmc/bench/experiments/results/refine-congruence-comm/README.md` recording exact commits, commands, tables, and conclusions.

---

## Task 3 (`L3`): Ablate the 3 Remaining `D` vs. `Ruc` Gap Mechanisms (`7/10` $\to$ `9/10` UAV)

On UAV, `Ruc` / `Ruc-cad` proves `7/10` obligations while `D` / `D-cad` proves `9/10` (`uav_13_step_ekf`, `uav_14_step_gps`, `uav_16_step_longitudinal` time out under `Ruc` / `Ruc-cad`). Two fork defaults (`--refine-no-underapprox`, `--refine-one-shot-simplifier`) were already ruled out. Test the remaining three mechanisms on the `bench/refine-congruence` branch:

1. **Higher point-lemma cap (0 lines of C++!):** Upstream CBMC *already* supports `--max-node-refinement <N>` (default `5`; `MAX_STATE` is `10000`). Add configs `Ruc-m24` / `Ruc-m24-cad` passing `--max-node-refinement 24`.
2. **`--refine-trivial-bypass` (opt-in, off by default):** In `convert_floatbv_op` (`refine_arithmetic.cpp:39`), if `config_.refine_trivial_bypass` is true and both `lhs`/`rhs` are constants, or `op` is `*`/`+`/`-`/`/` with an obvious constant `±0.0` or `1.0` operand where `SUB::convert_floatbv_op` / constant-propagation simplifies trivially (check what `feat/dyadic-mra-refinement` `convert_floatbv_op` bypasses at `refine_arithmetic.cpp:115–175` and match that exact condition!), delegate directly to `SUB::convert_floatbv_op(expr)` instead of creating an unconstrained `approximationt`.
3. **`--refine-topo-taint` (opt-in, off by default):** In `bv_refinementt::check_SAT()` (`bv_refinement_loop.cpp:133`), when `config_.refine_topo_taint` is true, track direct operand-literal dependencies between `approximationt` nodes (if `a.opK_bv` equals `u.result_bv`, `u` is an upstream dependency of `a`): in Pass 1, iterate in creation/topological order and if `u` was refined (`progress` on `u`) in this iteration, mark `u` (and any `a` depending on `u`) tainted and skip calling `check_SAT(a)` in Pass 1; if Pass 1 made zero progress across all nodes, run Pass 2 over all nodes.

### Measurement (`results/refine-gap-ablation/README.md`)
- Verify soundness on `uav_04_washout_block` + washout mutant (must FAIL) and flag-off invariance on `uav_10`.
- Run on **only the 3 gap proofs** (`uav_13_step_ekf`, `uav_14_step_gps`, `uav_16_step_longitudinal`) at `900 s`, `-j2` (CaDiCaL + MiniSat for the combined config `Ruc-gap` / `Ruc-gap-cad`, plus individual single-flag CaDiCaL runs to see which flag(s) close GPS / longitudinal).
- Write `test/cbmc/bench/experiments/results/refine-gap-ablation/README.md` summarizing whether these 3 mechanisms close the gap or whether the dyadic exponent-ladder interval cells themselves (`PR3`) are what carry GPS/longitudinal/EKF! Either answer (`closes gap` or `proves dyadic intervals are required for GPS/longitudinal/EKF`) is a high-value finding for both the paper and upstreaming!

---

## Task 4: Build & Validate the Unified `cand/upstream-superset` Branch on `meowFlute/cbmc`

Once Tasks 1–3 clarify the exact winning flags, construct a **clean, unified superset branch `cand/upstream-superset`** (to be tagged `paper-v1/upstream-superset`) representing **every soundness fix and positive feature PR we plan to submit upstream, composed together in one binary**, with **none** of the negative/neutral exploratory code (`--polynorm`, `--polynorm-shifts`, `--dyadic-lsb-cells`, `--dyadic-class-lemmas`).

### 4.1 Base & Clean Commit-Per-PR Stack
Create a worktree (e.g. `~/cbmc-bench/superset`) branched from current upstream `develop` tip **`a48c7a531c`** (already cloned at `~/cbmc-bench/develop-tip`; none of `231236a902..a48c7a531c` conflicts with `solvers/` or `ieee_float.cpp`). Apply the commits in this clean PR-aligned order (`clang-format -i` on each commit):

1. **Group A — Upstream Soundness & Reliability Fixes (direct fixes in upstream files, each with a regression test):**
   - **`A1` (`ROUND_TO_AWAY` float overflow fix):** Apply `~/change-of-bases-theory/cbmc-upstream-drafts/issue-01-round-to-away-overflow/fix.patch` (`src/solvers/floatbv/float_utils.cpp` and `float_bv.cpp`) + regression test from `pr-regression-test/`.
   - **`A2` (`ieee_floatt::operator/=` subnormal-dividend normalization + sticky-bit fix):** Fix `src/util/ieee_float.cpp` (`ieee_floatt::operator/=`) directly using the Task 1 normalization + sticky-bit logic so constant folding (`simplify_expr`), `--refine-arithmetic`, and `--refine-dyadic` all compute exact IEEE-754 subnormal quotients. Add a constant-folding subnormal division `.c`/`.desc` test alongside `regression/cbmc/Float-div-subnormal` (and add a `--refine-arithmetic` `.desc` in `Float-div-subnormal/`).
   - **`A3` (`run()` child signal death reporting):** Apply `~/cbmc-dyadic-upstream/results/smt2-solver-crash/signal-case/run-signal-fix.diff` (`if(WIFSIGNALED(status)) return 128 + WTERMSIG(status);` in both POSIX `waitpid` paths of `src/util/run.cpp`) so killed external SMT solvers or preprocessors never return `0`.
   - **`A4` (SMT2 `--fpa` flattened-struct float member fix, PR0b):** Cherry-pick `df98409328` (`bench/smt2-fpa-struct`, `src/solvers/smt2/smt2_conv.cpp`) + add a small struct-with-float FPA regression test.
   - **`A5` (`--refine-arithmetic` symbolic rounding mode & `fma` soundness fix, PR1):** In `src/solvers/refinement/refine_arithmetic.cpp` (classic `--refine-arithmetic` path) and `bv_refinement.h`:
     - Guard non-constant rounding modes: read `a.op2_value` from the SAT model; if `a.op2_value >= 4`, go straight to the exact circuit; in point lemmas, include `bv_utils.equal(a.op2_bv, bv_utils.build_constant(a.op2_value, a.op2_bv.size()))` in the premise; on fallback, set rounding mode from `float_op.rounding_mode()` literals (`set_rounding_mode` / `convert_bv`) rather than fixing `rounding_mode_bits.set(rounding_mode)` as a constant!
     - Override `convert_floatbv_fma` so `fma` participates in `bv_refinementt`.
     - Add the regression test from `~/cbmc-dyadic-upstream/results/refine-arith-rounding-bug/main.c` (`VERIFICATION FAILED` under `--refine-arithmetic`).

2. **Group B — Eager Circuit Sharing (`PR1b` + opt-in `PR1c`):**
   - **`B1` (`--share-float-ops`, patch v5 + 6 regression tests):** Port `26410a4c15` + `68f283592e` (`src/solvers/flattening/boolbv.{h,cpp}` + `regression/cbmc/share-float-ops-*`).
   - **`B2` (`--share-commutative` + exhaustive `_Float16` `mul` CNF symmetry unit test):** Gate patch v6's commutative operand sorting in `boolbv` behind `--share-commutative` (so `--share-float-ops` alone preserves v5 and `--share-float-ops --share-commutative` enables full commutative sharing), and include `unit/solvers/floatbv/fmul_symmetry.cpp` (tagged `[.fmul_symmetry_exhaustive]` for the 40-min $2^{32}\times 5$ sweep and `[fmul_symmetry]` for the fast $2^{20}$-pair smoke check so default `unit` stays fast!).

3. **Group C — Congruence & Refinement Upgrades on `--refine-arithmetic` (`PR2`):**
   - **`C1` (`--refine-congruence`):** Port `--refine-congruence` onto `bv_refinementt` **with crosswise commutative pairing (`Task 2`) built directly into `--refine-congruence`**, plus `--refine-int-point` (or enabled under `--refine-congruence` if Task 2 shows purely positive/non-regressing results!) and any Task 3 mechanism (`--refine-trivial-bypass` / `--refine-topo-taint`) that demonstrably improved the 3 UAV gap proofs without regressions (keep individual `--no-*` or opt-in switches for clean diagnostics).

4. **Group D — Dyadic Multi-Resolution Refinement & `<math.h>` Enclosures (`--refine-dyadic`, `PR3–PR5`):**
   - **`D1–D3` (`--refine-dyadic`):** Port the full dyadic MRA stack from `feat/dyadic-mra-refinement` (`dyadic_interval.*`, `lower_dyadic_math.*`, `refine_arithmetic.cpp`, `bv_refinement_loop.cpp`, `unit/solvers/refinement/dyadic_refinement.cpp`, `regression/cbmc/dyadic_refinement/*`), **with lazy congruence + crosswise commutative pairing (`D` + `X1b`) ON by default under `--refine-dyadic`** (and `--no-dyadic-congruence`, `--no-dyadic-lazy-congruence`, `--no-dyadic-linear`, `--dyadic-libm-ulp` preserved for ablations). Note: because `A2` fixes `ieee_floatt::operator/=` directly on `cand/upstream-superset`, both `ieee_floatt::operator/=` and `ieee_float_eval_div` agree 100%!

### 4.2 Thorough Local Validation of `cand/upstream-superset` (On This Machine)
Build both `build/` (`minisat2`, `cbmc` + `unit` + `goto-cc` + `goto-instrument`) and `bench-cadical/build/` (`"minisat2;cadical"`, `cbmc`) and run **all** of the following checks locally, recording every result in `~/cbmc_examples/test/cbmc/bench/experiments/results/upstream-superset/README.md`:

1. **CBMC Full Unit Suite:**
   - `./build/bin/unit` (default Catch2 suite across all of CBMC) + `./build/bin/unit "[dyadic]"` + `./build/bin/unit "[fmul_symmetry]"` $\to$ **0 failures**.
2. **CBMC CORE Regression Suite & Mode Differential (`tools/diff_regression.py` / `test.pl`):**
   - Run the full `regression/cbmc` CORE suite (`../test.pl -C -p -c .../cbmc`, ~1,007 tests, `-j2`) in **default mode** $\to$ verify 0 unexpected failures (confirming `A1–A5` break nothing across CBMC!).
   - Run `regression/cbmc/dyadic_refinement` (`36/36`), `share-float-ops-*` (`6/6`), `Float-div-subnormal` (default, `--refine-arithmetic`, `--refine-dyadic`), `Float-overflow-round-to-away`, and `refine-arith-rounding-bug`.
   - Run `diff_regression.py` across the ~87 `Float*` / `floatbv*` / arithmetic regression tests comparing default vs.:
     - `S-eager`: `--share-float-ops --share-commutative`
     - `S-refine`: `--refine-arithmetic --refine-congruence` (+ `--refine-int-point` if separate)
     - `S-dyadic`: `--refine-dyadic`
     *(Note: ignore `<math.h>` tests only if they intentionally test CBMC's coarse `math.c` stub peculiarities vs. `--refine-dyadic`'s 2-ULP `libm` contract; document any difference explicitly!)*
3. **`cbmc_examples` Non-Vacuity Mutant & Smoke Sweep:**
   - Run all UAV mutants (`test/cbmc/bench/mutant_proof.sh` for `uav_10`, `uav_12`, `uav_14`) and FOC mutants (`foc_10f`, `foc_11a`, `foc_14` operand mutants) under `S-dyadic` and `S-refine-cad` $\to$ **every mutant MUST FAIL**.
   - Run local smoke benchmarks (`300 s`, `-j2`) under `S-eager-cad`, `S-refine-cad`, `S-dyadic`, and `S-dyadic-cad` on:
     - `uav_02_math_blocks`, `uav_04_washout_block`, `uav_10_step_modes`
     - `foc_10f_step_park`, `foc_11a_step_invpark`, `foc_14_step_vlim` (`--foc-real-arith`)
     - `blinky_04_led_inductive`, `blinky_05_osc_inductive`

---

## Task 5: Consolidate All Disparate Data & Docs Into `~/cbmc_examples`

Once Tasks 1–4 finish, bring everything into `~/cbmc_examples` cleanly (leaving `~/change-of-bases-theory` and `~/cbmc-dyadic-upstream` untouched on disk as backups):

### 5.1 Clean Up Untracked Artifacts Before Merging Branches
1. Delete or move out of the git working tree the 6 large untracked trace files `test/cbmc/bench/experiments/results/x5-relation-mining/trace-foc_*.csv.gz` (add `trace-*.csv.gz` to `test/cbmc/bench/experiments/.gitignore` so `x5`'s generator script stays reproducible without bloating git). Also remove any stray `*.out` scratch files not meant to be tracked (check `git status`).
2. Prepare a unified branch `prep/paper-v1` in `~/cbmc_examples` starting from `exp/basis-theory` and merging `results/ryzen-5800x` (`git merge results/ryzen-5800x` — zero conflicts, since `results/ryzen-5800x` only adds `test/cbmc/bench/runs/Ryzen-7-5800X-*`).

### 5.2 Zero-Loss Results Sync From `~/cbmc-dyadic-upstream/results/`
Carefully sync the items that are newer or only present in `~/cbmc-dyadic-upstream/results/` into `~/cbmc_examples/test/cbmc/bench/experiments/results/` (**never copy `logs*/` or `*.log` directories!**):
1. Copy `~/cbmc-dyadic-upstream/results/ryzen-5800x/{README.md,compare-all.txt,compare-open.txt,compare-quick.txt,source.sha256}` into `test/cbmc/bench/experiments/results/ryzen-5800x/` (do **not** duplicate `runs/` there—point links to `../../../runs/Ryzen-7-5800X-*` which are already tracked from `results/ryzen-5800x`!).
2. Sync `~/cbmc-dyadic-upstream/results/smt2-solver-crash/` (excluding raw huge logs if any; keep `README.md`, `signal-case/README.md`, `develop-tip/README.md`, reproducers) into `test/cbmc/bench/experiments/results/smt2-solver-crash/`.
3. Copy the 4 newer Dec 20 18:34 READMEs that contain the `Update 2026-12-20 (second machine; ryzen-5800x)` paragraphs:
   - `foc-hard/README.md`
   - `foc-real-sweep/README.md`
   - `repro-e2e/README.md`
   - `smt-solvers/README.md`
   *(Verify with `git diff` that only additive `Update 2026-12-20` notes were added and nothing was lost!)*
4. Update `test/cbmc/bench/experiments/results/README.md` so it indexes **all** folders (`ryzen-5800x`, `x0`–`x7`, `x1b`, `refine-congruence-comm`, `refine-gap-ablation`, `upstream-superset`, `smt2-solver-crash`, etc.).

### 5.3 Consolidate Foundations & Upstream Drafts Into `~/cbmc_examples/doc/`
1. **`doc/foundations/`:**
   - Copy from `~/change-of-bases-theory/`:
     - `change-of-basis-for-decision-procedures.md` (apply the status-tag additions proposed at the end of `cbmc-experiment-log.md`, e.g., `[Partial] + [Local evidence]`, plus a short dated note on Tasks 1–4!)
     - `cbmc-experiment-plan.md`
     - `cbmc-experiment-log.md` (with Tasks 1–4 appended!)
   - Copy from `~/cbmc-dyadic-upstream/docs/`:
     - `method.md`
     - `references.md`
     - `fip32-motor-control-outline.md`
   - Update `doc/foundations/README.md` links so every file in `doc/foundations/` is linked and relative paths resolve cleanly.
2. **`doc/upstream-drafts/`:**
   - Copy `~/change-of-bases-theory/cbmc-upstream-drafts/*` (`issue-01-round-to-away-overflow/`, `issue-02-accelerate-dense-integer-map/`, `pr-03-commutative-sharing/`).
   - Copy `~/cbmc-dyadic-upstream/docs/pr-plan.md` and `~/cbmc-dyadic-upstream/pr-drafts/*` (`00-rfc-issue.md`, `01-congruence.md`, `issue-smt2-solver-crash.md` $\to$ `issue-03-smt2-solver-signal-crash/`).
   - Include `issue-04-ieee-float-div-subnormal/` from Task 1 and a short summary in `issue-05-refine-arith-symbolic-rm/` pointing to `test/cbmc/bench/experiments/results/refine-arith-rounding-bug/`.

---

## Task 6: Freeze & Stack `meowFlute/cbmc` Branches, Wire `reproduce.py` for the Final Ryzen Run, & Tag Checklist

### 6.1 Clean Branch Set in `meowFlute/cbmc` (Work in `~/cbmc-exp` / `~/cbmc-bench`, Do Not Break Existing Branches)
Prepare **6** clean, self-contained branches ready to be tagged under `paper-v1/*`:

| Proposed Tag (and Branch) on `meowFlute/cbmc` | Base & Contents | Used By `build_variants.sh` Variant |
|---|---|---|
| **`paper-v1/upstream-superset`** (`cand/upstream-superset`) | **Upstream `develop` `a48c7a531c` + full clean PR stack (`A1–A5` fixes + `B1–B2` eager sharing + `C1` `--refine-congruence` + `D1–D3` `--refine-dyadic` w/ crosswise lazy congruence)** | **NEW:** `superset`, `superset-cad` (`S-default`, `S-eager`, `S-eager-cad`, `S-refine`, `S-refine-cad`, `S-dyadic`, `S-dyadic-cad`, `S-bz`, `S-bzb`) |
| `paper-v1/dyadic-mra` (`feat/dyadic-mra-refinement` + Task 1 commit) | `9cfe6859de` + `ieee_float_eval_div` (`Float-div-subnormal` 9/9 fix + unit test) | `fork`, `fork-cad` (`A`, `R`, `B`, `C*`, `E0`, `*-cad`) |
| `paper-v1/dyadic-lazy-congruence` (updated `bench/dyadic-lazy-congruence`) | `paper-v1/dyadic-mra` + lazy congruence commit | `lazy`, `lazy-cad` (`D`, `D0`, `E`, `P`, `Du`, `Pu`, `D-cad`) |
| `paper-v1/basis-experiments` (`bench/basis-experiments`) | `paper-v1/dyadic-lazy-congruence` + cherry-picked/rebased `X1` (`polynorm`), `X6` (`fmul_symmetry`), `X3` (`dyadic-lsb-cells`), `X1b` (`dyadic-lazy-commutative`), `X4` (`dyadic-class-lemmas`), `X2` (`polynorm-shifts`) | **NEW:** `exp`, `exp-cad` (`XA`, `XD`, `XD-cad`, `XD-comm`, `XD-comm-cad`, `XD-poly`, `XD-shift`, `XD-lsb`, `XD-class`, `XD-all`) |
| `paper-v1/refine-congruence` (updated `bench/refine-congruence`) | `26410a4c15` (v5) + `pr1b-regression-tests` + `--share-commutative` (v6 gated) + Task 2 (`--refine-congruence-comm`, `--refine-int-point`) + Task 3 (`--refine-trivial-bypass`, `--refine-topo-taint`) | `proto-cad` (`Ru`, `Ruc*`, `Rucc*`, `Rucci*`, `Ruc-gap*`, `Ap*`, `Ax*`, `Bzb*`, `Cvb`, `Msb`, `Z3b`) |
| `paper-v1/smt2-fpa-struct` (`bench/smt2-fpa-struct`) | `df98409328` (unchanged) | `smt2fix` (`Bz`, `Cv`, `Ms`, `Msa`, `Z3`) |

> **CRITICAL CHECK ON `paper-v1/refine-congruence`:** Notice `68f283592e` includes `17c7683b58` (patch v6, which enabled commutative sorting inside `--share-float-ops` unconditionally). Branch from `26410a4c15` (v5) + `pr1b-regression-tests`, or gate v6's operand swap behind `--share-commutative`, so `Ax-cad`, `Ruc`, `Ruc-cad`, and `Bzb` stay 100% identical to the first Ryzen run!

### 6.2 Wire `build_variants.sh`, `reproduce.py`, `run_bench.py`, and `suites.json`
1. **`build_variants.sh` & `reproduce.py`:**
   - Add **both** new variant pairs:
     - `superset` (`build`, `minisat2`) and `superset-cad` (`bench-cadical/build`, `"minisat2;cadical"`), checked out at `$SUPERSET_REV` into `$ROOT/cbmc-superset`, exporting `CBMC_SUPERSET` and `CBMC_SUPERSET_CADICAL` in `bench-env.sh` and `root_env()`!
     - `exp` (`build`, `minisat2`) and `exp-cad` (`bench-cadical/build`, `"minisat2;cadical"`), checked out at `$EXP_REV` into `$ROOT/cbmc-exp`, exporting `CBMC_EXP` and `CBMC_EXP_CADICAL`!
   - Pin `SUPERSET_REV`, `FORK_REV`, `LAZY_REV`, `EXP_REV`, `PROTO_REV`, and `SMT2_REV` to their exact commit hashes (and document their `paper-v1/*` tag names in `build_variants.sh`).
2. **`run_bench.py`:**
   - Add the **Superset (`S-*`) configurations** (the headline combined-PR candidate column for the paper & upstream readiness):
     - `S-default` / `S-default-cad`: superset binary, default eager mode (only `A1–A5` bugfixes active)
     - `S-eager` / `S-eager-cad`: superset binary, `--share-float-ops --share-commutative`
     - `S-refine` / `S-refine-cad`: superset binary, `--refine-arithmetic --refine-congruence` (+ `--refine-int-point` / winning Task 3 flags if not defaulted inside `--refine-congruence`)
     - `S-dyadic` / `S-dyadic-cad`: superset binary, `--refine-dyadic --share-float-ops --share-commutative` (every positive feature active together!)
     - `S-bzb` / `S-bz`: superset binary driving Bitwuzla (QF_AUFBV and `--fpa`, validating `A3`+`A4` inside the superset binary)
   - Add CaDiCaL counterparts for the experiment binary (`XD-cad`, `XD-comm-cad`, `XD-poly-cad`) and the new `proto-cad` ablation configs (`Rucc`, `Rucc-cad`, `Rucci`, `Rucci-cad`, `Ruc-m24-cad`, `Ruc-gap`, `Ruc-gap-cad`).
3. **`suites.json` — Add `"superset"` Suite and One-Shot `"paper-ryzen-final"` Suite:**
   - **`"superset"` suite (standalone end-to-end test of `cand/upstream-superset` across the entire repo):**
     - **UAV all 14 proofs (`900 s`):** `uav_*` under `S-eager-cad`, `S-refine`, `S-refine-cad`, `S-dyadic`, `S-dyadic-cad`.
     - **UAV NaN-tolerant 10 hard proofs (`900 s`):** `uav_0[2-4]_*,uav_1[0-6]_*` (`--nan-tolerant`) under `S-refine-cad`, `S-dyadic`, `S-dyadic-cad`, `S-bz`.
     - **FOC all 46 proofs with UF (`900 s`):** `foc_*` under `S-eager-cad`, `S-dyadic-cad`.
     - **FOC 20 real-arithmetic cones (`900 s`):** `foc_02*,foc_03*,foc_04*,foc_10[a-f]*,foc_11[a-b]*,foc_12[a-c]*,foc_13*,foc_14*,foc_15*` (`--foc-real-arith`) under `S-eager-cad`, `S-refine-cad`, `S-dyadic`, `S-dyadic-cad`.
     - **FOC 3 hard monoliths (`900 s`, UF and `--foc-real-arith`):** `foc_10_step_modes,foc_10b_step_idq,foc_11_step_invpark_clarke` under `S-eager-cad`, `S-refine-cad`, `S-dyadic-cad`.
     - **Blinky all 6 proofs (`300 s`):** `blinky_*` under `S-default`, `S-eager-cad`, `S-refine-cad`, `S-dyadic`, `S-dyadic-cad`.
   - **`"paper-ryzen-final"` suite (one-shot Ryzen 7 5800X pass = `"superset"` + the new ablation/experiment delta cells + 3600 s / 8 GB open cells):**
     - Includes `"superset"` PLUS:
     - **Theory / PR2 ablations on FOC 20 real-arithmetic cones (`900 s`):** `XD-comm`, `XD-comm-cad`, `Rucc-cad`, `Rucci-cad`, `XD-poly`, `XD-shift`, `XD-lsb`.
     - **Theory / PR2 ablations on UAV 10 hard proofs (`900 s`):** `XD-comm`, `XD-comm-cad`, `Rucc`, `Rucc-cad`, `Ruc-m24-cad`, `Ruc-gap`, `Ruc-gap-cad`, `XD-class`.
     - **3600 s / 8000 MB `open` pass on the 6 hard real-arithmetic FOC cones (`foc_04`, `10d`, `10f`, `11a`, `12c`, `14`) and `uav_13_step_ekf` (`--nan-tolerant`):** `S-eager-cad`, `S-refine-cad`, `S-dyadic`, `S-dyadic-cad`, `XD-comm-cad`, `Rucci-cad`.
   - Also add a helper script `test/cbmc/bench/run_superset_cbmc_tests.sh` so on the Ryzen 7 5800X (with 8 cores / 16 threads!), Scott can optionally run CBMC's own `unit` (including the 8-thread `[.fmul_symmetry_exhaustive]` if desired) and `regression/cbmc` CORE + differential suites against `$ROOT/cbmc-superset` in ~3–5 minutes!
   - Verify locally with:
     ```bash
     test/cbmc/bench/reproduce.py check --suite superset --local-builds
     test/cbmc/bench/reproduce.py check --suite paper-ryzen-final --local-builds
     test/cbmc/bench/reproduce.py plan  --suite paper-ryzen-final
     ```

### 6.3 Stop-and-Confirm Gate Before Pushing Tags & Branches
Present Scott with:
1. A concise summary table of Tasks 1–4 results (including `cand/upstream-superset` unit, 1,007-test CORE regression, differential `Float*`, mutant, and smoke results) and Task 5 consolidation status (`git status` clean on both repos).
2. The exact block of `git tag -a ...` and `git push origin ...` commands for `meowFlute/cbmc` (`paper-v1/upstream-superset`, `paper-v1/dyadic-mra`, `paper-v1/dyadic-lazy-congruence`, `paper-v1/basis-experiments`, `paper-v1/refine-congruence`, `paper-v1/smt2-fpa-struct`) and `meowFlute/cbmc_examples` (`main` + pre-Ryzen tag `paper-v1-rc1`).
3. The exact command sequence Scott will run on the Ryzen 7 5800X:
   ```bash
   git pull --ff-only
   test/cbmc/bench/reproduce.py --suite paper-ryzen-final --tag Ryzen-7-5800X-paper-v1
   test/cbmc/bench/run_superset_cbmc_tests.sh   # fast 16-thread CBMC unit + CORE regression check on Ryzen
   # Then commit & push test/cbmc/bench/runs/Ryzen-7-5800X-paper-v1/{machine.md,results.json,superset-cbmc-tests.md}
   ```
   *(Once those Ryzen results are pushed back, `cbmc_examples` gets tagged `paper-v1.0` and we write the LaTeX paper in `doc/paper/`!)*
