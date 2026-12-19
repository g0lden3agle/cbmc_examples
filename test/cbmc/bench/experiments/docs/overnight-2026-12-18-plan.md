# Overnight experiments, 2026-12-18 → 19: ranked plan

Written by Claude (day session) at Scott's request: "rank further overnight experiments, let's prioritize some more and have a new agent run them". The agent that runs them starts from [overnight-2026-12-18-prompt.md](overnight-2026-12-18-prompt.md). This file is the reference: why each experiment, how to run it, what to record.

## Where things stand (all numbers trace to `results/`)

UAV equivalence proofs (10 proofs: math blocks, PI, washout, and 7 induction-step proofs), default harness, 900 s, `-j2`, 2 GB:

| config | what | proved | source |
|---|---|---|---|
| D | fork + lazy congruence (`--refine-dyadic`), MiniSat | 9 (not math) | cbmc_examples `test/cbmc/bench/results.json` |
| D-cad | same, CaDiCaL 3.0.0 | 9 (not EKF) | same |
| Ruc | upstream develop + `--refine-arithmetic --refine-congruence` prototype, MiniSat | 7 (not EKF, GPS, longitudinal) | results/refine-congruence |
| Ax-cad | upstream eager + `--share-float-ops` v5, CaDiCaL | 6 | results/share-float-ops |
| Bzb | Bitwuzla 0.11.1 bit-precise (CBMC Boolector mode) | 6 | results/smt-solvers |
| Ap-cad | upstream eager, CaDiCaL | 2 | results/share-float-ops |
| FP-theory SMT (Bitwuzla, z3, MathSAT, cvc5) | NaN-tolerant harness variant only | 3–4 each, 6 together | results/nan-tolerant |

FOC (X2C FiP32 field-oriented control, Scott's 46 `foc_*` proofs): the 3 hard proofs are a negative result. Only plain CaDiCaL proves anything (foc_11, with the proofs' own UF abstraction of `*` and `/`). With real arithmetic everything times out (results/foc-hard).

Open questions this plan targets:
- Does Ruc catch up with D once both use CaDiCaL? This is the PR2 headline.
- Does the state of the art in bit-vector multiplier abstraction (Bitwuzla, CAV 2024) do what our methods cannot on FOC?
- Is `--share-float-ops` regression-clean on the whole suite (PR1b)?
- Does commutative operand order matter for sharing?
- Where does FOC stop needing the hand abstraction?
- Does the NaN-tolerant property hold on EKF?
- How noisy are the timings?

## Budget and order

About 11–12 hours (≈ 19:30 → 07:30), at most **2 concurrent cbmc runs** (an SMT solver child counts as part of its cbmc run) and 4 cores. Run in this order; each line is worst case:

| # | experiment | worst case | uses the prototype binary? |
|---|---|---|---|
| E1 | Ruc-cad on the 10 UAV proofs | 1 h 15 | yes |
| E2 | Bitwuzla (abstraction on / off) on the hard FOC proofs + `a*b == b*a` | 1 h 45 | yes (CBMC front end) |
| E3 | full regression differential for `--share-float-ops` | ~1 h (unknown; chunked) | yes |
| E4 | commutative normalisation in sharing (patch v6): code, unit tests, 4 FOC runs | ~1 h 30 (code can be written during E1–E3) | **rebuilds it** |
| E6 | NaN-tolerant EKF, D and D-cad, 3600 s | 1 h | no (fork builds) |
| E5 | FOC real-arithmetic screening sweep, 300 s | ~3 h 45 | yes |
| E7 | timing repeats (2 more reps of proved cells) | ~1–2 h | partly |

E6 can run alongside the E4 build and tests, because it uses the fork binaries, not the prototype. **Rebuild the prototype (E4) only when no run is using it.** The binary `~/cbmc-bench/refine-congruence/bench-cadical/build/bin/cbmc` is shared by Ap/Ax/Ruc/Bzb configs, and rebuilding it mid-run mixes code versions. v6 only changes the `--share-float-ops` path, so configs without that flag run the same code before and after. Say so in the READMEs.

**Stop rules.**
- Start no new run after 06:30 unless it will finish by 07:30.
- If an experiment fails to start (smoke failure, build failure), write down what happened in its README and go to the next one. Don't spend more than about 30 minutes debugging any one thing.
- Write the morning summary before ending.

## E1: Ruc with CaDiCaL on UAV (rank 1)

**Why.** D-cad proves 9/10 and Ruc (MiniSat) 7/10. CaDiCaL turned eager CBMC from 2/10 into 6/10 with sharing, so the MiniSat comparison may understate upstream + congruence. This decides the performance table of PR2 (`pr-drafts/01-congruence.md`) and a central paper table.

**Run.** `results/ruc-cadical/run.sh` (config `Ruc-cad` added to `run_bench.py` today; prototype, `--refine-arithmetic --refine-congruence --sat-solver cadical`). It smoke-tests that the refinement loop reports CaDiCaL first; it does (checked 2026-12-18 19:40). It uses the existing UAV gotos (`--no-goto`): Scott's pull did not touch UAV code, so they match every earlier UAV run.

**Record.** In `results/ruc-cadical/README.md`, a table with columns Ruc-cad, Ruc, D-cad, D and Ax-cad. Which of EKF, GPS and longitudinal fall? Refinement iteration counts where available (`refinement_iterations` in results.json).

## E2: Bitwuzla on the hard FOC proofs (rank 2)

**Why.** On FOC our methods fail because of 64-bit integer products (results/foc-hard, finding 5). Bitwuzla's abstraction module (Niemetz, Preiner, Zohar, CAV 2024; on by default, for bit-vector terms of ≥ 33 bits) abstracts exactly bvmul/bvudiv/bvurem with lemmas. Comparing abstraction on (Bzb) and off (Bzbn) on FOC is the cleanest test against the frontier. On UAV the two were similar, but UAV's products are narrower.

**Run.** `results/foc-bitwuzla/run.sh`:
- first the 3 hard proofs with the UF abstraction plus `foc_02l_mul_commutes` (int32 `a*b == b*a`; its own Makefile sets `FOC_MUL_UF = 0`, so it has one variant only);
- then the 3 hard proofs with real arithmetic (`--foc-real-arith`).

`TMPDIR` is on disk (`~/cbmc-bench/tmp-smt2`; `/tmp` is a RAM tmpfs).

**Watch for.**
- In Boolector mode CBMC cannot parse Bitwuzla's model, so a SAT answer (counterexample) comes back as ERROR. If any run says ERROR, look in the log for what the solver printed. If it is `sat` on an FOC equivalence, that contradicts Scott's cone proofs. Do not chase it overnight: write it up prominently for Scott with the log path.
- A memory-limit ERROR (peak RSS near 2 GB, no message) is "mem", as in results/smt-solvers.

**Record.**
- `results/foc-bitwuzla/README.md`, compared with results/foc-hard (same proofs, same timeout).
- If Bitwuzla proves the real-arithmetic versions where CBMC cannot, that is a headline for the paper. If it doesn't, FOC is hard for the frontier too.

## E3: full regression differential for `--share-float-ops` (rank 3)

**Why.** PR1b (sharing in the eager encoder) needs the whole CORE suite clean, not just the 87 tests in 70 float/arith/int directories checked so far.

**Run.** `results/share-regression-full/run.sh`. It runs `tools/diff_regression.py` over all of `regression/cbmc` in three chunks by directory name (the tool writes its JSON only at the end), with variants default, `--share-float-ops`, and `--share-float-ops --sat-solver cadical`; 60 s per test, `-j2`. The script prints a summary per chunk.

**Record.**
- `results/share-regression-full/README.md`: tests run, verdict disagreements between variants, unexpected-vs-`test.desc`, timeouts per variant.
- **Any disagreement between default and share is a soundness or completeness question.** Reproduce it by hand (command in the JSON), save the log, and describe it. Don't try to fix the patch overnight.
- Tests that time out only with CaDiCaL are not disagreements. List them.

## E4: commutative normalisation in the sharing cache (patch v6) (rank 4)

**Why.** The literal-keyed cache in `boolbvt::convert_shared_op` (`~/cbmc-bench/refine-congruence/src/solvers/flattening/boolbv.cpp`, about line 170) keys on operand order, so `a*b` and `b*a` get two multipliers. Multiplier commutativity is exactly what SAT cannot prove (Scott's `foc_02l_mul_commutes` times out with stock cbmc), and hash-consing SMT solvers normalise it.

**Change.**
- In `convert_shared_op`, for commutative operations, sort the operands' (type, literal vector) pairs before building the key. Sort them all for n-ary operations.
- Integer `ID_plus` and `ID_mult` whose operands all have the result's type: sound, because two's-complement + and × are commutative and associative as bit-vector functions.
- `ID_floatbv_plus` / `ID_floatbv_mult`: sort operands 0 and 1 only (operand 2 is the rounding mode), and **only if** you establish that CBMC's float circuit output bits do not depend on operand order, NaN results included. Read `src/solvers/floatbv/float_utils.cpp` (`add_sub`, `mul`, NaN handling in `pack`/rounding) and write the argument in the README. If in doubt, integers only, and say so.
- Keep it under the existing `--share-float-ops` flag. Update the help text and the statistics line if needed.

**Build and test.**
- Build: `nice -n 19 ninja -C ~/cbmc-bench/refine-congruence/bench-cadical/build -j2 cbmc` (about 3 min incremental). Only build when no run uses the binary.
- Save `git -C ~/cbmc-bench/refine-congruence diff > ~/cbmc-dyadic-upstream/patches/refine-congruence-prototype-v6.patch`.
- Unit tests in `results/share-float-ops/unit-tests/`:
  - Add `comm.c`: integer `x = a; y = b; assert(a*b == y*x)` through different SSA symbols. Expect TO at 60 s without the flag and SUCCESS with it.
  - Re-run `int_ops.c`, `div_var.c` and `cast.c` with the flag; same verdicts as v5 are expected (see results/share-float-ops/README.md).
- The 87-test differential from results/share-float-ops/run_queue3.sh, re-run on v6. Same command; write `regression-diff-v6.*`.

**Measure.**
- Ax-cad on `foc_02l_mul_commutes` and on the 3 hard FOC proofs with real arithmetic (`run_bench.py --foc-real-arith -c Ax-cad ...`). Compare with results/foc-hard and the "operations shared" line.
- Put everything in `results/share-commutative/` with its own README.
- Only if time is left at the end: Ax-cad on the 10 UAV proofs, to show v6 does not lose anything there.

## E6: NaN-tolerant EKF at 3600 s (rank 6; fills a slot during E4)

**Why.** On the NaN-tolerant variant no config proved EKF in 900 s (results/nan-tolerant, finding 5), so the bit-precise check of the variant covers only 9/10. D proves the default-harness EKF in 216 s.

**Run.** `results/nan-tolerant-ekf/run.sh` (D and D-cad in parallel, 3600 s, existing `gotos-nan-tolerant/`). Uses the fork builds, so it can run while the prototype is being rebuilt.

**Record.** `results/nan-tolerant-ekf/README.md`. If either proves it, update finding 5 of results/nan-tolerant with a dated note rather than rewriting it.

## E5: FOC real-arithmetic screening sweep (rank 5)

**Why.** Scott's 31 FOC equivalence proofs all use the hand UF abstraction. For a fair paper story we need to know for which proofs it is actually necessary. Up to now we only know the 3 monolithic ones, which fail either way.

**Run.** `results/foc-real-sweep/run.sh`: 20 proofs that pass quickly with the abstraction (cone proofs 10a..15c, plus 02g, 02h, 03, 04).
- Baseline: Ap-cad with the abstraction.
- Real arithmetic: Ap-cad, Ax-cad (v6 if E4 landed, else v5; the script prints the prototype diff hash), Ruc-cad and Bzb.
- **300 s screening timeout**, not 900 s; say so wherever the numbers are used. It builds the `gotos-real/` binaries itself (about 12 s per proof).
- If a proof fails to build with `FOC_MUL_UF=0`, run_bench stops (`check=True` on `make goto`). Remove that proof from the list, note it, and restart with `--skip-existing`.

**Record.** `results/foc-real-sweep/README.md`:
- Per proof: abstracted time vs. each real-arithmetic config.
- Which proofs need the abstraction.
- Which config does best without it.
- Whether sharing or congruence matters on integer products.

## E7: timing repeats (rank 7; whatever time is left)

**Why.** Every number so far is a single run, and MiniSat in particular was erratic (results/share-float-ops finding 2). The paper needs at least the spread of the headline cells.

**Run.** `results/repeats/run.sh` (default reps 2 and 3; `run.sh 2` for one rep only). It reruns, per config (D, D-cad, Ruc, Ruc-cad, Bzb), exactly the UAV proofs that config proved in its reference run, at 900 s. TO cells are not repeated (note that in the README: a flip from TO to ✓ would go unseen). Ruc-cad needs E1's results first.

**Record.** `results/repeats/README.md`: per cell, reference time and rep 2/3 times, min/max ratio, any verdict flips.

## Deferred (need Scott, or a day session)

- The three unmeasured fork-default loop changes (trivial-constant bypass, topological propagation, fallback cap): they need code ports into the prototype.
- Separating patch v4 from v5 with CaDiCaL: needs a second prototype build.
- Exporting each proof once as SMT-LIB and running every solver on identical files.
- Committing the harness variants: NaN-tolerant and FOC real-arithmetic are uncommitted in cbmc_examples, for Scott.

## Deliverables (for the agent)

- **Per experiment:** `results/<name>/README.md` in the style of the existing ones: question, protocol with exact commands and binaries, result table, findings, caveats. Plus a row in `results/README.md`.
- **Shared README "Running now":** claim each long run with owner, what, start and worst-case end, and clear it after.
- **`LOG.md`:** append-only; one dated entry per experiment start and result.
- **`docs/pr-plan.md`:** update PR1b/PR2 evidence cells only where E1/E3/E4 give new evidence.
- **Morning summary: `docs/overnight-2026-12-18-summary.md`.** One screen:
  - what ran and what didn't, and why;
  - headline numbers with links;
  - anything that changes an earlier conclusion;
  - anything that needs Scott's decision, with the exact question.
