# CBMC change-of-basis experiments: orchestrator log

Plan: [cbmc-experiment-plan.md](cbmc-experiment-plan.md). Instructions: `orchestrator-prompt.md` (not in the repository).
Times are local (machine clock). Single runs; differences under 2× are noise.

## 2026-12-19

**14:13 X0 started.**
- Worktree `~/cbmc-exp`, branch `exp/basis-00-infra` from `bench/dyadic-lazy-congruence` (b9dcf50190). `~/cbmc` untouched.
- Build dir `~/cbmc-exp/build`: Release, `WITH_JBMC=OFF`, MiniSat 2.2.1 only (same `sat_impl` as the D build `~/cbmc-lazy-congruence/build`), ccache launcher, `CCACHE_BASEDIR=$HOME`, `TMPDIR=~/cbmc-bench/tmp-exp` (on disk). `nice -n 19 ninja -j2 cbmc goto-cc goto-instrument unit`.
- cbmc_examples: branch `exp/basis-theory` from `main` b17b296.
- Note for the invariance check: cbmc_examples b17b296 (13:54 today) moved the X2C sources into `third_party/x2c` (byte-identical, different paths). D's numbers in `results.json` are from 2026-12-17 gotos. So besides comparing XD with `results.json`, I also run the D binary itself on today's gotos as a control, so that a goto change cannot be mistaken for a binary change.
- 14:15 cbmc_examples `exp/basis-theory`: `run_bench.py` gains configs XA, XD, XA-poly, XD-poly, XD-shift, XD-lsb, XD-class (binary `$CBMC_EXP`, default `~/cbmc-exp/build/bin/cbmc`) and records `first_cnf` (variables/clauses before the first SAT call) and new telemetry lines; `suites.json` gains `theory-smoke` and `theory-foc9`. Uncommitted for now.
- 14:16 Subagent started on **X5 step 1** (native trace dump + relation miner; gcc/Python only, files under `bench/theory/x5/` and `experiments/results/x5-relation-mining/`).
- 14:17 Subagent started on **X1 code** (branch `exp/basis-01-polynorm`; normal form, hook, option, unit + regression tests). It builds only after the X0 binary is snapshotted to `~/cbmc-bench/exp-bins/x0/`. Benchmarks will run from per-commit binary snapshots in `~/cbmc-bench/exp-bins/<tag>/`, so a rebuild cannot change a binary under a running experiment.
- 14:19 **Machine note / question for Scott:** `/tmp/litani` (litani output, not from this session) holds 2.5 GB in the RAM tmpfs; with Chrome and the desktop, about 1.8 GB is available. Two 2000 MB runs at once could hit the system OOM killer. I am not deleting it. Until it is gone I watch `killed_by_system_oom` in the results and rerun any such cell alone.
- X7 harnesses drafted in `~/cbmc-bench/tmp-exp/x7/` (to be copied into `bench/theory/x7/` when no subagent is editing cbmc_examples). The NCO's first toggle is at tick 631 (native computation), so the bounds are 631 (SUCCESS) and 630 (FAIL).
- 14:25 Scott approved deleting `/tmp/litani`; deleted (no litani process running). Available memory 1.8 GB → 4.5 GB.

### X5 step 1 finished (14:4x): gate → H18 dead for FOC
Results: `~/cbmc_examples/test/cbmc/bench/experiments/results/x5-relation-mining/README.md` (code in `bench/theory/x5/`). Native gcc runs only, 10^4 accepted rows per cone, 6 cones, no native assertion failure. Miner sanity check: a planted exact-linear, approximate and XOR relation were all found; the asserted equalities are all found as "trivial".

| cone | cols in/hand/model | cross equalities beyond asserted | cross linear | approx (±2) | XOR |
|---|---|---|---|---|---|
| foc_04_filters | 20/45/61 | 12 (+4 conditional) | 0 | 0 | 0 |
| foc_10d_step_clarke | 24/36/32 | 9 (+2) | 0 | 0 | 0 |
| foc_10f_step_park | 28/43/42 | 12 | 0 | 0 | 0 |
| foc_11a_step_invpark | 28/39/36 | 12 | 0 | 0 | 0 |
| foc_12c_step_qloop | 30/68/84 | 16 (+8) | 0 (1 spurious-linear = equality of PI sums whose hand local was not recorded) | 0 | 0 |
| foc_14_step_vlim | 27/29/26 | 6 | 0 | 0 | 0 |

**Gate decision (plan X5):** step 1 finds no cross-implementation linear relations beyond plain equalities ⇒ **H18 is dead for FOC**; step 2 (linear cuts) has no input and is not run; step 3 not started.

**Summary paragraph (as the prompt asks after X5).** The working explanation in CS4 ("wide products of different but equal-valued signals, regrouped linear maps") is refuted for the six cones: every hand intermediate, including the int64 products before `>> 31`, pre-saturation sums and saturation flags, equals a model intermediate on every sampled row. The two implementations multiply the *same operand pairs* and truncate at the *same points*. What separates them is term structure, not algebra: (a) 4 products are **commuted** (invpark `smod.bd_s`, `smod.bq_c`; vlim `svlim.bvq_l`; qloop `scurr.bw_id`); (b) the **INT32_MIN fix-up** is a per-call select on the hand side (`mul_operand`) and an in-place store into the input block's `Out` on the model side; (c) PI/uI/PT1 compute the same integrator term in **different syntactic forms** (`q31_wide_mul(ki_ts, err)` vs `(b0*In) << (31-sfr)`). This is evidence *for* H14 (canonical forms modulo equalities that must first be proved) and against H18/H15 as the bottleneck on these cones. Prediction for X1: syntactic polynorm will likely give K = 0 on FOC (operands are different terms until their equality is proved), just as v6 did. Continuing with X1 as planned.

**Open question for Scott (does not block):** (a) suggests a cheap, untested check: does D's lazy-congruence lemma (and Ruc's) only compare operands *in order*? If so, the 4 commuted products can never get a congruence lemma, whatever the witness. A one-line "also try swapped operands for commutative ops" in the lazy-congruence pass would be a natural X1b (flag-gated). Not in the plan; I will look at the code and record the answer, but not implement it without your go-ahead. Per-product equality cuts (`__CPROVER_assume(M.blk.Out == q31_mul(a,b))`, lemma side already proved by foc_02g/02h/02d/02b/03) are listed in the README as the step-2 analogue; they are congruence-level facts (essentially the hand UF abstraction), so not a test of H18, and I am not running them.
- Checked (read-only, `bv_refinement_loop.cpp` at b9dcf50190, `add_lazy_congruence_lemmas`): the lazy-congruence key is `(tag, type, width, rm, [op0, op1, op2])` **in operand order**, and the lemma equates operands index by index. So D cannot relate the 4 commuted FOC products, whatever the witness. That makes a flag-gated "sort commutative operand values in the key, equate them crosswise in the lemma" (≈10 lines) a sharp, cheap test of H14 on these cones. **Proposed as X1b; waiting for Scott's go-ahead** (it is outside the plan). Also still unchecked from foc-hard finding 4: whether 64-bit integer products are approximated in D's loop at all.

### X0 finished (14:46–14:58): invariance gate passes
Build done 14:46 (ninja 1081 steps, rc 0); snapshot `~/cbmc-bench/exp-bins/x0/` (cbmc, goto-cc, goto-instrument; commit b9dcf50190). Invariance: XD ≡ D on uav_04 (810/962, identical stats line), uav_10 (133,304/267,798, identical stats line), uav_02 (TO; first 4 per-iteration CNF sizes identical) — against both the D binary on today's gotos and the archived `results.json`/logs. README: `cbmc_examples/test/cbmc/bench/experiments/results/x0-invariance/README.md`.

### X7 finished (15:0x): stopped at gate — acceleration handles neither harness
`goto-instrument --accelerate` (fork 6.11-based and distro 6.6.0) crashes with invariant "keys for use in dense_integer_mapt must be unique" on the full blinky harness and even on a 1-variable affine counter; on the masked NCO it runs but inserts no accelerator, so the 630-tick bug is missed. Plain BMC: NCO alone ✓/✗ correctly in 0.15 s at unwind 700; full lock-step harness TO 120 s. An apparent FAILED on the accelerated NCO at bound 631 was CBMC's default unwinding assertion, not the property (checked). README: `cbmc_examples/test/cbmc/bench/experiments/results/x7-acceleration/README.md`. Possible upstream bug report (not filed).

### X1 code, first pass (subagent, done ~15:10): commit 71a3718dbf on `exp/basis-01-polynorm`
Unit `[polynorm]` 5 cases / 208 assertions pass; all 9 X1 micro-tests give the planned verdicts with `--polynorm` (mutants FAIL, incl. the float-associativity control); `dyadic_refinement` 36/36 (also with `--polynorm`); flag-off invariance on 8 inputs vs the x0 snapshot. Planned tests `trunc_hom` and `assoc_u32` were already closed by CBMC's simplifier in their planned form and were strengthened (comments in the .c files). Division/modulo, float division, float ops with symbolic rounding mode, float typecasts and all symbols are keyed structurally (= bv_cache identity).
**Issue found before benchmarking:** symbols were opaque atoms, but `boolbv_set_equality_to_true` binds SSA symbols to their RHS literals, so v6's literal keys see through SSA definitions and polynorm did not. Sent back to add definition substitution (under `--polynorm`), with an SSA micro-test + mutant and unit-test coverage. Benchmarks wait for that commit.

### X1 code, second pass: commit 89a27ffbb7 (SSA definitions) — snapshot `~/cbmc-bench/exp-bins/x1/`
Subagent added definition substitution (only from `boolbv_set_equality_to_true`'s `map.set_literals` branch), `ite` with equal-normal-form branches, `defs D` telemetry; K now follows definitions before the v6-style comparison (stricter). New micro-tests `ssa_binomial` (✓, K=1) and `ssa_binomial_mutant` (FAIL as required). Re-verified by me on the snapshot binary (rebuilt at 15:2x; ninja relinked, so the agent's last runs were on an older link): unit `[polynorm]` 216 assertions / 7 cases pass; `basis_experiments` all pass; `dyadic_refinement` running.
- Baselines (XA, XD, Bzb from the x0 snapshot, 120 s) running at -j1. Note: Bzb reports `ERROR` on `distrib_mutant` with "SMT2 solver returned non-Boolean value for variable B0": that is Boolector mode's way of showing a `sat` answer whose model CBMC cannot parse (`foc-bitwuzla` README), i.e. the expected FAIL, not a crash.
- 15:3x Subagent started on **X6** (`_Float16` multiplier symmetry unit test, branch `exp/basis-06-fmul-symmetry` stacked on 01-polynorm; stack order follows execution order: 01 → 06 → 03 → 04 → 02 if gated). I run the five exhaustive 2^32 passes myself.
- ~15:55 X1 micro-tests done (`results/x1-polynorm/micro/`): XA-poly and XD-poly prove all 7 identities in 0.1 s; all 4 mutants FAIL under every config (float-associativity control included). Baselines: XA TO 120 s on all 7 identities; XD TO on distrib/assoc/binomial/trunc/ssa_binomial but ✓ 0.1 s on mul_comm_64 and float_mul_comm (fork's existing commutative congruence sharing); Bzb ✓ 0.1–0.2 s on the 6 single-expression identities but **TO 120 s on `ssa_binomial`** (16-bit expansion through SSA intermediates), which polynorm proves in 0.1 s. X1 invariance on the x1 snapshot: XD identical to x0 on uav_02/04/10 (CNF, stats, uav_02 trajectory). **Micro-test gate passes** → suite runs started: theory-foc9 (real arith) × {XD, XD-poly} at 300 s, -j2; then theory-smoke × XD-poly.

### X6 code (subagent, done ~16:00): commit 17010f683d on `exp/basis-06-fmul-symmetry`
One new file `unit/solvers/floatbv/fmul_symmetry.cpp` (831 lines). Design changed from the plan's gate-recording `propt`: it records the **CNF CBMC actually emits** (`cnf_clause_listt`, same `set_rounding_mode` + `mul` path as `boolbvt`) and simulates it by 256-way bit-parallel unit propagation, checking per pair that every output is derived, no conflict arises, and the residual assignment satisfies all clauses (i.e. the CNF is a total function). Reason: bv_utils' compact comparators add constrained-but-undefined variables, so a pure gate netlist would check a different artifact. Circuit per mul: 917–942 vars / 4,099–4,187 clauses (RM 0..4). Validation: 100,096 random pairs/mode match `ieee_floatt` (NaN = canonical 0x7C01); a planted asymmetry is caught after 512 pairs in every mode. Reduced check: 2^20 pairs/mode, 0 mismatches. Estimated ~7 min per rounding mode (x ≤ y half; f(x,y)=f(y,x) is symmetric in the pair) — exhaustive passes queued after the X1 suite runs.

**Side finding (verified by me, reproduced end-to-end): CBMC float overflow under ROUND_TO_AWAY is wrong.** `float_utilst::rounder` (`float_utils.cpp:1417`, same code in `~/cbmc` and in `float_bv.cpp` ~1675 per the agent) computes `overflow_to_inf = round_to_even ∨ (+inf ∧ ¬sign) ∨ (−inf ∧ sign)`, omitting `round_to_away`; IEEE 754-2008 roundTiesToAway is a to-nearest mode and overflows to ±∞. Reproducer `~/cbmc-bench/tmp-exp/rna/rna_overflow2.c` (nondet x = y = 1e30f, `__CPROVER_rounding_mode = 4`, `assert(isinf(x*y))`): **FAILURE with r = 3.402823e+38f (0x7F7FFFFF)** under both the fork (x0 snapshot) and distro cbmc 6.6.0. With constant operands (`rna_overflow.c`) the simplifier (ieee_floatt) gives +inf and the assertion holds, so CBMC is internally inconsistent. Affects only programs that set rounding mode 4 (not C's `fesetround` modes; not the X2C suite, which uses RNE). Not touched (guardrail: no float_utils edits); **candidate upstream bug report for Scott** (not filed). In X6's random validation this shows up as 12,742 of 100k pairs in mode 4 differing from ieee_floatt, counted separately; it does not affect the symmetry question (both orders overflow the same way).

### 16:0x Scott: "yes add X1b, and draft the bug report" (drafts in a folder next to the prompt)
- Drafts: `~/change-of-bases-theory/cbmc-upstream-drafts/` (README index). **01** ROUND_TO_AWAY overflow → largest finite instead of ±∞: confirmed also on upstream develop `a48c7a531c` (6.11.0-378), both `float_utilst` (SAT) and `float_bvt` (`--z3`), for `+ * /`; issue text, reproducers, 2-hunk `fix.patch` (compiles with develop's flags via `-fsyntax-only`; not built/tested), PR draft with a regression test that fails on develop today (3/4 assertions; the round-toward-zero control passes). **02** `goto-instrument --accelerate` invariant crash on a 1-variable counting loop (6.6.0 and fork; develop not built here). Nothing filed.
- **X1b approved.** Queued after the X3 subagent finishes (one editor of `~/cbmc-exp` at a time); branch `exp/basis-01b-lazy-commutative` stacked on X3's branch; flag `--dyadic-lazy-commutative` (off by default).

### X1 gate (16:3x): K > 0 on 5 FOC proofs ⇒ go to X2; no polynorm flip; D proves foc_10f park (new)
README: `cbmc_examples/test/cbmc/bench/experiments/results/x1-polynorm/README.md`. theory-foc9 (real arith, 300 s): XD and XD-poly both TO on 8/9; **both prove foc_10f_step_park in 2–3 s** (7 lazy-congruence lemmas; archive: TO for Ap/Ax/Ruc-cad/Bzb at 300 and 900 s; D never run on the cones). Park mutant (sin for cos) FAILS in 4.8 s under XD, so not vacuous. Polynorm K: foc_04 4, foc_10 12, foc_10b 7, foc_12c 2, foc_14 5 (0 on 10d, 10f, 11, 11a); CNF up to −12% clauses. UAV smoke XD-poly = XD.

**Summary paragraph (prompt asks after X1's gate).** `--polynorm` is sound on every control (unit differential, 4 mutants incl. float associativity, 36/36 dyadic regressions, flag-off invariance) and closes all seven multiplier identities in 0.1 s where eager and dyadic CBMC time out at 120 s, including an SSA-intermediate binomial that Bitwuzla also misses. On the hard FOC proofs it finds a few non-syntactic equalities (K = 2–12 in 5 of 9), which by the plan's letter means "go to X2", but none of them changes a verdict and the CNF shrinks ≤ 12%. The more consequential result of this step is that config D itself proves the Park cone (3 s) that no archived configuration proved in 900 s, consistent with X5's diagnosis that Park's two sides multiply the same operand pairs in the same order. Next: X6 exhaustive passes (running), X3 code (subagent), then X1b (lazy congruence across commuted operands; approved by Scott), X4, X2 (gated in by K > 0; will add a K-hit listing to see what the hits are).

### X3 code (subagent, done ~16:4x): commit 0f1d9a43ee on `exp/basis-03-lsb-cells` — snapshot `~/cbmc-bench/exp-bins/x3/`
New `dyadic_lsb.{h,cpp}` + hooks (refine_arithmetic.cpp +28/−4 stores the exact host product; statistics line; option). k schedule: first contact if lowest differing bit d < w/2, k = max(4, pow2 ≥ d+1); re-hit doubles; k = w calls the existing full circuit (counted as fallback and `exact`). Separate telemetry line `Dyadic LSB cells: lsb lemmas L, max k K, exact E`. Agent results: unit `[dyadic_lsb]` 2.6M assertions; micro-tests lsb_identity ✓ (2 lemmas vs 26 cells + 2 fallbacks without), parity ✓, lsb_mutant FAIL as required, int_q15_mult_lsb ✓ (3 iterations vs 18); dyadic_refinement 36/36 with and without the flag; flag-off invariance on 5 tests. Watch: `int_wrap_signed` goes to the exact circuit with the flag. Rebuild relinked again → re-verifying unit/regressions on the snapshot myself (running).
- 16:4x Subagent started on **X1b** (`--dyadic-lazy-commutative`, branch `exp/basis-01b-lazy-commutative` on top of 03).

### X6 finished (17:03): PASS — `_Float16` mul CNF symmetric, all 5 rounding modes, 0 mismatches over 2,155,872,256 pairs each (407–526 s per mode). README `results/x6-fmul-symmetry/README.md`.

### X1b code (subagent, done ~17:0x): commit 763a09cbf3 on `exp/basis-01b-lazy-commutative` (on 03)
Crosswise lazy-congruence lemma for int mult/plus and float mult/plus (rm 0..4), own dedup set, telemetry `lazy_commutative_lemmas=N` only with the flag. Agent results: lazy_comm_int/float/q31 ✓ in 0.07–0.11 s with flag vs TO 120 s without; both mutants FAIL; unit 418 assertions; basis_experiments 25/25; dyadic_refinement 36/36 with/without; flag-off invariance vs x3 on 5 tests. **Not yet snapshotted/re-verified by me, not benchmarked.**

### X3 partial (queue `bench/theory/x3_queue.sh`, still running at session stop)
Invariance on x3 binary: uav_04 ✓, uav_10 ✓, uav_02 TO (as D). Micro-tests: XD already proves lsb_identity/parity/int_q15 in 0.1–0.3 s and XD-lsb is equal (no measurable gain at this scale); lsb_mutant FAIL in both. blinky_04/05: ✓ ≤ 1 s for both (cells/fallback telemetry in `results/x3-lsb-cells/blinky-logs/`, not yet compared). theory-foc9 with XD-lsb started after X6 (results → `results/x3-lsb-cells/foc9-real.*`).

## STOP (17:0x): usage limit reached. State for resuming
- Done: X0 (pass), X5 step 1 (H18 dead for FOC), X7 (stopped at gate: --accelerate crashes), X1 (gate: K>0 → X2; D proves foc_10f park), X6 (pass).
- In progress: X3 suite (background queue; check `results/x3-lsb-cells/run.out`, compare blinky cells/fallbacks XD vs XD-lsb, write README). X1b: snapshot `~/cbmc-exp` build at 763a09cbf3 as `exp-bins/x1b`, re-verify, then run theory-foc9 with `--refine-dyadic --dyadic-lazy-commutative` (add config `XD-comm` to run_bench.py) — the key experiment for invpark/vlim/qloop.
- Not started: X4 (class lemmas), X2 (shiftnorm; gated in by K>0; add K-hit listing first).
- Final summary table and status-tag proposals: not yet written.
- cbmc_examples: results x3/x6 uncommitted on `exp/basis-theory`.
- 17:25 X3 queue finished; theory-foc9 XD-lsb results in results/x3-lsb-cells/foc9-real.md (README not written).

## 2026-12-20 (resumed after usage limit; Scott: "finish these runs, record results, update the markdown files describing the hypotheses with findings, and make sure any proposed PRs have updated drafts citing the evidence")

### X3 gate (written 14:1x): **fail, do not pursue**
README `results/x3-lsb-cells/README.md`. blinky_04/05: refinement iterations 15→5 and 18→5, and 13/16 dyadic cells → 4 LSB lemmas, but still **1 exact-circuit fallback each** (k = 32: the inductive step needs the whole product); wall time ≤ 1 s either way. Micro-tests: no regression, and no headroom either (D already ≤ 0.3 s); lsb_mutant FAILs. theory-foc9: no flip. **Park regresses from 3 s to 37 s**: 8 exact fallbacks on the 64-bit Q31 products, versus 0 under D. Flag-off invariance on x3: same CNF/iterations/statistics as x0 on uav_04 and uav_10.

### X1b (14:06–14:36): **success, two more hand-abstraction cones flip to real arithmetic**
- **Snapshot.** `exp-bins/x1b` (763a09cbf3), re-verified by me: unit `[dyadic_lazy_comm]` 418, `[polynorm]` 216, `[dyadic_lsb]` 2.6M assertions; `basis_experiments` all pass; `dyadic_refinement` 36/36 without the flag and 36/36 with it. Flag-off invariance (XD on uav_04/uav_10) identical to x0. Added config `XD-comm` to run_bench.py.
- **theory-foc9 XD-comm (300 s, -j2).**
  - **foc_11a_step_invpark ✓ 2 s** (2 commutative lemmas) and **foc_14_step_vlim ✓ 4 s** (1 commutative lemma). Both timed out under XD, XD-poly and XD-lsb, and in every archived configuration.
  - Park ✓ 2 s. The other 6 time out.
- **Mutants, all as expected.** invpark: 2 operand mutants FAIL in 4–5 s; vlim: 2 mutants FAIL. The commuted-operand rewrites (same function) PASS in 3.8 s and 4.1 s.
- **Micro-tests.** lazy_comm_int, float and q31: TO under XD, ✓ 0.1–0.2 s under XD-comm; both mutants FAIL.
- **Runner bug, found and fixed.** The first micro run did not strip `--dyadic-lazy-commutative` from the `.desc` line, so "XD" ran with the flag. Fixed `run_micro.py`, kept the invalid run in a separate folder, and reran.
- **UAV smoke.** XD-comm has the same CNF as XD.
- README: `results/x1b-lazy-commutative/README.md`.

### Upstream drafts updated (14:3x)
- **01 (ROUND_TO_AWAY):** fix **built and tested** on develop a48c7a531c, using a temporary local branch in `~/cbmc-bench/develop-tip` that was then deleted; the checkout is back on develop and rebuilt. New test OK (default and `--z3`); reproducers SUCCESS; `regression/cbmc` Float*/float* 68 OK + 3 skipped; floatbv/float_utils/ieee_float unit tests pass. Related upstream fix 136b9eb450 (RNA rounding decision in float_bvt) does not cover overflow.
- **New pr-03-commutative-sharing/PR.md (PR1c):** cites X6 as the machine check of the float argument that SAT could not settle.

### X4 + X2 code (subagent, done ~15:1x): snapshot `~/cbmc-bench/exp-bins/x2/` = f143e0f1de (contains X4)
- **X4** `exp/basis-04-class-lemmas` 05d12c1e15 (+677, 18 files).
  - **Code.** New `float_class_lemmas.{h,cpp}`, plus a hook in `add_approximation` (dyadic branch). It emits exact class and sign rules for float `+ − × ÷`, each guarded by `valid(rm)`. Telemetry line `Dyadic class lemmas: ops N, clauses C`.
  - **Unit test** `[float_class_lemmas]`, 6,166 assertions. Each lemma's negation is UNSAT against the exact circuit for binary16 and binary32 with a symbolic rm, and the class representatives are SAT with `ieee_floatt`.
  - **Mutants.** `signed_zero_mutant` and `inf_mutant` FAIL with and without the flag; `nan_rule` ✓.
  - **Regression suites.** `dyadic_refinement` 36/36 with and without the flag. In the 56 Float dirs, verdicts are identical with and without the flag.
  - **Flag-off invariance** vs x1b on 5 tests (full `--verbosity 9` output).
  - **Agent finding.** For an invalid rm, `float_utilst` is not exact even on exact results, which is why the rules are guarded.
- **X2** `exp/basis-02-shiftnorm` f143e0f1de (+1044).
  - **Code.** Shift quotient/remainder rule in polynorm (interval bound on R, floor-constant / floor-bit cases, `a = 2^j(a>>j) + (a&(2^j−1))` splits); `--polynorm-debug` lists K hits.
  - **Unit test** `[polynorm]`, 10 cases: random differential over widths 8–64, ashr/lshr.
  - **Micro-tests.** q31_neg_half ✓ (1 K hit), q15_rescale_regroup ✓, shift_floor ✓; 3 mutants FAIL.
  - **Regression and invariance.** `dyadic_refinement` 36/36 with `--polynorm --polynorm-shifts`; flag-off invariance vs x1b on 6 tests.
  - **Agent finding.** The bit-blaster and `simplify_expr` disagree on ashr of an unsignedbv; the agent excluded that case from the rule. C never produces it.
- **Not yet re-run by me** on the snapshot. The snapshot is the binary the agent tested (build current, nothing relinked since).

### Fork finding (pre-existing, NOT caused by the experiments): `--refine-dyadic` gives a wrong FAILURE on upstream's `regression/cbmc/Float-div-subnormal`
- **The test.** Assertions r6 (`__CPROVER_floatbv[7][2]`, `0x1p-8 / 0x1.8p-6`) and r7 (`floatbv[14][8]`) fail with `--refine-dyadic` but pass without it.
- **Where it happens.** It reproduces on Scott's fork build `~/cbmc/build/bin/cbmc` (9cfe6859de), on x0 (= D) and on x2.
- **The counterexample.** It gives `r6 = 0.125`; the correct quotient is `0x1.4p-3 = 0.15625`. So the dyadic path computes a wrong quotient for a subnormal dividend in tiny custom formats (a spurious counterexample, i.e. a false alarm, not a false proof).
- **Status.** Not investigated further and not worked around. **For Scott:** probably the host-side exact evaluation or the point lemma for division in formats whose `spec.f` is a power of two (the test's own comment).
- 15:2x Started `theory/x4x2_queue.sh` (invariance, X4/X2 micro, EKF mutant XD-class 900 s, smoke XD-class, K-hit listing, X2 unit cones XD/XD-shift/XD-comm, theory-foc9 XD-shift, XD-all on 4 unproved cones).

### X4 + X2 benchmarks (14:49–15:40, queue `theory/x4x2_queue.sh`, x2 snapshot)
- **Snapshot re-verified by me:**
  - unit `[float_class_lemmas]` 6,166, `[polynorm]` 2,329 and `[dyadic_lazy_comm]` 418 assertions;
  - `basis_experiments` all pass;
  - `dyadic_refinement` passes plain, with `--dyadic-class-lemmas`, and with `--polynorm --polynorm-shifts`;
  - XD on uav_04 and uav_10 is identical to x0.
- **X4: gate fails.**
  - Micro-tests decide in ≤ 0.2 s with and without the lemmas; mutants FAIL either way.
  - Smoke: XD-class uav_10 takes 72 s vs 58 s (< 2×); uav_02 times out, as under D.
  - **EKF mutant, XD-class, 900 s: no verdict** (rc 124; 1,104 refinements, 227 exact fallbacks). There was no orphaned cbmc afterwards.
  - README `results/x4-class-lemmas/README.md`.
- **X2: neutral.**
  - Micro-tests ✓ / mutants ✗. With the rule, q31_neg_half's CNF goes from 1842 to 1023 clauses.
  - The rule rewrites only the neg-half pattern, in foc_02h and foc_11. Every other `(a*b)>>31` keeps a non-constant remainder.
  - XD-shift: same verdicts as XD on the unit cones (all ✓) and on foc9 (Park ✓ 3 s, the rest TO). It loses invpark and vlim, which need X1b.
  - **XD-all (XD-shift + lazy commutative) on the 4 unproved cones (04, 10d, 12c, 11): all TO.**
  - K-hit listing: SSA-bound equal intermediates, `x*2^31` vs `shl`, the same tables reached two ways, and subtraction order. No regrouped products.
  - README `results/x2-shiftnorm/README.md`.

## Final summary (2026-12-20)

All numbers are single runs on this 2-core machine. Timeouts are 300 s unless stated. "Real arithmetic" means FOC proofs built with `FOC_MUL_UF=0`.

| Exp | Hypothesis | Verdict | Key numbers | README |
|---|---|---|---|---|
| X0 | (infrastructure) | **pass** | XD ≡ D: identical CNF/statistics on uav_04 (810/962) and uav_10 (133,304/267,798); uav_02 trajectory identical; re-checked on every later snapshot (x1, x3, x1b, x2) | `results/x0-invariance/README.md` |
| X5 | H18 (linear relations between implementations) | **refuted for FOC** | 6 hard cones × 10,000 native steps: no linear (Z_2^64), XOR or approximate relations beyond equalities; every hand intermediate equals a model intermediate; 4 products commuted | `results/x5-relation-mining/README.md` |
| X7 | H9 (accelerate affine sub-machines), CS8 | **stopped at gate** | `goto-instrument --accelerate` crashes (invariant in `dense_integer_mapt`) on 6.6.0 and the fork, or inserts no accelerator; plain BMC NCO 0.15 s | `results/x7-acceleration/README.md` |
| X1 | C4, H14 (first step), CS1: ring normal form | **micro: success; suites: no flip** (gate → X2) | 7/7 identities ✓ 0.1 s (XA/XD TO; Bitwuzla TO on ssa_binomial); K = 2–12 on 5/9 FOC proofs, CNF ≤ −12%; **D proves foc_10f Park in 3 s** (new; mutant FAILS) | `results/x1-polynorm/README.md` |
| X6 | CS2, H8 (fmul symmetry; v6 soundness) | **pass** | binary16 `mul` CNF: 0 mismatches over all 2^32 pairs × 5 rounding modes (407–526 s/mode); CaDiCaL TO 900 s on the same miter. Side finding: ROUND_TO_AWAY overflow bug | `results/x6-fmul-symmetry/README.md` |
| X3 | H16 (LSB-exact cells), CS5 | **fail** | blinky: iterations 15/18 → 5, fallbacks 1 → 1; Park 3 s → 37 s (8 exact fallbacks); no FOC flip | `results/x3-lsb-cells/README.md` |
| X1b | H14 (commutativity in congruence), CS4 | **success** | **foc_11a invpark ✓ 2 s, foc_14 vlim ✓ 4 s** with real arithmetic (TO under every earlier config); 4 operand mutants FAIL, 2 commuted rewrites PASS; micro TO → 0.1 s | `results/x1b-lazy-commutative/README.md` |
| X4 | H17 (IEEE class lemmas), CS6 | **fail** | lemmas sound (UNSAT-implied, binary16/32); nan_rule by lemmas alone (1 vs 66 iterations); smoke < 2×; **EKF mutant no verdict at 900 s** | `results/x4-class-lemmas/README.md` |
| X2 | H15 (fixed-point quotient/remainder) | **neutral** | q31_neg_half closed in the normal form (CNF −45%); rule fires only on neg-half (2 proofs); no cone flips (also with X1b); K hits = SSA equalities, shl vs ×2^k, tables, subtraction order | `results/x2-shiftnorm/README.md` |

**Net effect on the six FOC cones that needed the hand UF abstraction:** Park, inverse Park and voltage limit are now proved with real multiplication in 2–4 s (config D + `--dyadic-lazy-commutative`). Filters, Clarke and qloop still time out at 300 s under every configuration tried. X5 and the K-hit listing point at `INT32_MIN` fix-ups and the coupled PI integrator state there, not at algebra.

### Proposed survey status-tag changes (for Scott)
On 2026-12-20, Scott asked me to update the hypothesis files with findings. I added "Local result" and "Follow-up" paragraphs (CS1, CS2, CS4, CS5, CS6, CS8; H8, H9, H14, H15, H16, H17, H18) but **did not change any tags**. Proposed changes:

| Item | Current tag | Proposed | Reason |
|---|---|---|---|
| H14 | [Partial] | [Partial] + **[Local evidence]**, positive for its commutative part | X1b: commutativity inside lazy congruence flips 2 cones; the full e-graph is untested |
| H18 | [Partial] | [Partial] + [Local evidence], **negative on FOC** | X5: no relations beyond equalities |
| H16 | [Hypothesis] | [Hypothesis] + [Local evidence], **negative on this suite** | X3 |
| H17 | [Partial] | [Partial] + [Local evidence], **negative in the lemma form**; class-miter stage untested | X4 |
| H15 | [Hypothesis] | [Hypothesis] + [Local evidence], **neutral in the normal-form-rule form** | X2 |
| H8 | [Partial] | [Partial] + [Local evidence] (the symmetry fact is machine-checked for binary16) | X6 |
| H9 | [Partial] | unchanged; note that CBMC's accelerator is unusable here | X7 |
| E9(b), E12 | (planned) | done | X6, X3 |
| CS4's "working explanation" | (conjecture) | confirmed product by product | X5 |

### Upstream drafts (nothing filed or opened)
- `cbmc-upstream-drafts/issue-01-round-to-away-overflow/`: issue + PR. The fix was **built and tested on develop a48c7a531c**: new test OK under default and `--z3`; Float regressions 68 OK, 3 skipped; float unit tests pass. Before opening: the full suite, a duplicate search, and clang-format.
- `cbmc-upstream-drafts/issue-02-accelerate-dense-integer-map/`: crash; rerun on a develop build before filing.
- `cbmc-upstream-drafts/pr-03-commutative-sharing/PR.md` (PR1c): cites X6 as the exhaustive check of the float argument.
- `~/cbmc-dyadic-upstream/pr-drafts/01-congruence.md` (PR2): new section "Evidence update 2026-12-20". The prototype's lazy lemma is operand-ordered like D's. It proposes the crosswise lemma, citing X1b, X5 and X6. **Not yet measured on `--refine-congruence` itself.** That would mean editing `~/cbmc-bench/refine-congruence`, which is outside this run's allowed locations, so it is left for Scott to approve. A backup of the previous draft is in `~/cbmc-bench/tmp-exp/`.

### Open items for Scott
1. **Fork bug (pre-existing):** `--refine-dyadic` gives a wrong FAILURE on upstream `Float-div-subnormal` (r6 = 0.125 instead of 0.15625, in `__CPROVER_floatbv[7][2]`). It reproduces on `~/cbmc` 9cfe6859de. Not investigated.
2. **Approval to port the crosswise lemma** to the PR2 prototype and measure it on X2C and FOC.
3. **Next experiments the results point to:**
   - (a) the remaining three cones: canonicalize the `INT32_MIN` fix-ups (`x == INT32_MIN ? INT32_MIN+1 : x`) as a congruence-aware atom, and cut or relate the PI integrator state;
   - (b) a separate class-level miter stage for the EKF mutant (H17 proper).
4. Uncommitted work: none. The fork branches are committed locally on `~/cbmc-exp` (`exp/basis-*`); cbmc_examples `exp/basis-theory`. Nothing pushed.

## 2026-12-20 (evening): loose ends, consolidation, pre-Ryzen freeze

Plan: [../handoff/LOOSE_ENDS_AND_CONSOLIDATION_PLAN.md](../handoff/LOOSE_ENDS_AND_CONSOLIDATION_PLAN.md). From here on this copy of the log (in cbmc_examples) is the live one; `~/change-of-bases-theory/cbmc-experiment-log.md` is left as it was.

### Task 1 (L1): Float-div-subnormal under --refine-dyadic: **fixed**
- **Cause.** As diagnosed in the plan: upstream `ieee_floatt::operator/=` neither normalizes a subnormal dividend nor keeps the sticky bit. Confirmed on develop a48c7a531c:
  - constant folding of `0x1p-149f / 0x1.8p-126f` gives `0x1.555554p-24f` (gcc: `0x1.555556p-24`);
  - `--refine-arithmetic` fails r4, r6 and r7 of `Float-div-subnormal`.
- **Fix on the fork.** Commit `0f90ec32a1` on branch `fix/dyadic-div-subnormal` (parent 9cfe6859de). It adds `ieee_float_eval_div` in `dyadic_interval.cpp` and uses it for the interval corners and the dyadic witness check. `ieee_float.cpp` is unchanged.
- **Gate: pass.**
  - Float-div-subnormal under `--refine-dyadic`: 9/9 (new `test_refine_dyadic.desc`).
  - New unit test: 24,770 assertions. It checks the 9 regression cases; `float_utilst::div` in `[7][2]`, `[14][8]` and binary32 across specials and all 4 rounding modes; and 20,000 random binary32 pairs against the host FPU.
  - `unit "[dyadic]"`: 15,040,459 assertions in 17 test cases.
  - `dyadic_refinement`: 36/36.
  - Invariance: B (new) and D0 (old lazy build, flag off) give identical CNF and statistics on uav_04 (810/962) and uav_10 (133,304/267,798).
- **Upstream note.** `doc/upstream-drafts/issue-04-ieee-float-div-subnormal/ISSUE.md`, with reproducers `const_fold.c` and `refine_arith.c`. Constant folding is still wrong on the fork; that fix goes into `ieee_float.cpp` as superset commit A2.

### Task 2 (L2): crosswise congruence + integer point lemmas on the prototype: **success**
- **Code.** Branch `paper/refine-congruence` (5 commits on 68f283592e, by a worker; reviewed). It adds `--share-commutative`, which brings back v5 behaviour when off, and the opt-in flags `--refine-congruence-comm`, `--refine-int-point`, `--refine-trivial-bypass` and `--refine-topo-taint`.
- **Snapshot.** `~/cbmc-bench/exp-bins/refcong-v7/cbmc` (f34cf82a77).
- **Correction.** `~/cbmc-bench/exp-bins/refcong-v5-ref/cbmc` is a `231236a902-dirty` build with v6 sharing, not v5. Its `--refine-*` path equals v5, so it is still a valid reference for Ruc.
- **Flag-off invariance.** Ruc and Ruc-cad give identical CNF and iterations on uav_04 and uav_10 against the reference.
- **Micro-tests.** lazy_comm_float passes under Rucc. int and q31 need Rucci; under Rucc they time out, because upstream bit-blasts integer multipliers in iteration 1. All mutants FAIL.
- **6 hard FOC cones (real arithmetic, 300 s).** Rucci proves Park in 3 s, inverse Park in 2 s and vlim in 7 s; Rucci-cad takes 5, 3 and 22 s. Rucc-cad times out on all 6. On the Ryzen at 3600 s, Ruc-cad timed out on Park.
- **Mutants under Rucci-cad.** 4 operand mutants FAIL; 2 commuted rewrites PASS.
- **UAV smoke.** Unchanged.
- **README.** `results/refine-congruence-comm/README.md`.

### Task 3 (L3): gap mechanisms (first pass, 900 s)
- **Result.** Each single flag times out on EKF, GPS and longitudinal. **Ruc-gap-cad (m24 + trivial bypass + topo taint) proves EKF in 216 s and GPS in 104 s**; longitudinal times out. Ruc-gap with MiniSat proves none.
- **Soundness.** The washout mutant FAILs under Ruc-gap-cad. uav_04 and uav_10 smoke are unchanged.
- **Follow-up queue `theory/l3b_queue.sh`.** EKF mutant under Ruc-gap-cad; the pairs m24+tb, m24+tt and tb+tt; and a repeat of Ruc-gap-cad.

### Task 4 (superset), build and targeted tests
- **Stack.** A1–A5 and B1 (worker 1), then B2, C1–C4 and D1–D4 (worker 2). The stack was rebuilt from develop a48c7a531c. I fixed the following:
  - **Stale CMake glob.** A reconfigure was needed for the new sources.
  - **C1 int crosswise test hung.** Moved it to C2 with `--refine-int-point`, as Task 2 predicts.
  - **Bad worker tests.** Two of them used never-written unions (`c.u == a.u` on uninitialized unions). CBMC does not tie the `.f` view of such a member to its `.u` view, so even eager CBMC "failed" the identity. The tests now write the operands through `.u`.
  - **Completeness bug in the worker's lemma dedup.** With a symbolic rounding mode, the lemma premise fixes `rm == model value`, but dedup was per pair, so other rounding modes never got a lemma. Now the pair key includes the rm value if rm is symbolic, both in C1 and in D3's lazy congruence.
  - **refine-int-point test.** It used a 32-bit division identity, which no SAT solver proves fast. It now uses 8-bit bit-vectors.
- **Targeted tests.** All new and targeted regression directories pass: share-*, refine-congruence-*, refine-int-point*, trivial-bypass*, topo-taint*, refine-arith-symbolic-rounding, Float-div-subnormal*, Float-overflow-round-to-away and smt2-fpa-struct-float-member.

### Task 3 follow-up (`theory/l3b_queue.sh`)
- **Pairs.** m24+tt proves longitudinal (76 s), tb+tt proves GPS (104 s), and m24+tb proves none. Ruc-gap-cad repeats at 214 s (EKF) and 102 s (GPS).
- **EKF mutant.** Under Ruc-gap-cad it has no verdict in 900 s, the same as under D.
- **Conclusion.** The D-vs-Ruc gap on UAV is several small effects; dyadic intervals are not required for it. No one classic configuration proves all three of EKF, GPS and longitudinal ([refine-gap-ablation](../../test/cbmc/bench/experiments/results/refine-gap-ablation/README.md)).

## 2026-12-21: Task 4 validation, Task 5 consolidation, Task 6 wiring

### Task 4: `cand/upstream-superset` validated (tip `cec8aa5998`)
- **CBMC's own tests** (`run_superset_cbmc_tests.sh`, JOBS=2). Unit: 673 cases, all pass. CORE: 1379 tests, 0 failed. Feature directories: 79 tests. Float* differential under 4 modes (S-eager, S-refine with all C flags, S-dyadic, S-dyadic with sharing): 0 differences.
- **New upstream bug** (first run of the differential). `Float-no-simp9` with `--refine-arithmetic --no-simplify` aborts in `to_constant_expr`; develop, 6.11.0 and 6.6.0 all abort. With `--no-simplify`, the rounding mode's model value is an expression. The fix is A6 (`cec8aa5998`): simplify, and use the exact circuit if the value is still not constant. Draft issue 06.
- **Script fixes.** The two other first-run failures (`is_goto_binary`, OSX fat reader) came from the script running `unit` outside `unit/`; it now runs it from there. My `git add -A` had also committed a test output (`export-symex-ready-goto/exported.symex.ready.goto`); I removed it from the commit.
- **Mutants and controls.** All wrong mutants FAIL under S-dyadic and S-refine-cad, except `uav_14` GPS under S-refine-cad (no verdict at 900 s). The correct commuted controls PASS.
- **Smoke.** Every smoke cell matches the fork's references. The three commuted-product FOC cones are proved by S-refine-cad (5 / 3 / 22 s) and S-dyadic (3 / 2 / 3 s); S-eager-cad times out on all three.
- Full write-up: [upstream-superset](../../test/cbmc/bench/experiments/results/upstream-superset/README.md).

### Task 5: consolidation
- **Copied in.** The survey, plan, log, method, references and FOC outline are in `doc/foundations/` (the copies are live from now on). The upstream drafts are in `doc/upstream-drafts/`: issues 01–06, pr-plan and the RFCs. The originals in `~/change-of-bases-theory` and `~/cbmc-dyadic-upstream` are untouched. `LOG.md` is not copied.
- **Link check.** All relative links in the new and changed Markdown files resolve to tracked files. Links to logs and raw files that are not in the repository became plain text.

### Task 6: wiring
- **Pins.** All six revisions are pinned in `build_variants.sh`. They are all reachable in `~/cbmc`.
- **reproduce.py.** `check` passes for `superset` and `paper-ryzen-final`; only `exp-cad` is unbuilt here, and the Ryzen setup builds it. `plan --suite paper-ryzen-final` gives 592 runs.

## 2026-12-22: Ryzen paper-v1 run folded in; paper-v1.0 freeze
- **Run.** `runs/paper-v1` has 592 cells and a complete status. The first pass left 87 cells (Rucc, Rucci and Ruc-gap) as ERROR (exit 64): the Ryzen reused a stale refine-congruence build at `26410a4c15`. reproduce.py and build_variants.sh now rebuild a tree that is behind its pin, and resuming retries ERROR cells (`e756a6f`). The rerun used `f34cf82a77`, and the 505 other cells are unchanged.
- **Headline.** S-dyadic-cad and XD-comm-cad prove all 6 hard real-arithmetic FOC cones, filters, Clarke and qloop included, in 84–421 s.
  - Rucci-cad proves 18/20 real cones at 900 s, and 5/6 hard cones at 3600 s; filters is never proved.
  - S-dyadic reproduces D on UAV: 13/14, EKF in 124 s.
- **CBMC's own tests** on the Ryzen's fresh superset build give the same counts as here.
- **EKF check (local, 900 s, CaDiCaL).** Crosswise congruence costs EKF under classic refinement:
  - gap flags + int-point: ✓ 181 s;
  - gap flags + crosswise: TIMEOUT, in both the prototype and the superset.
  - To do before upstream: split crosswise out of C1 into its own opt-in flag.
- **Write-ups updated:** upstream-superset, refine-congruence-comm (correcting its "costs nothing" conclusion), refine-gap-ablation and the results index. cbmc_examples is tagged `paper-v1.0`.
