# Current SMT solvers on the X2C equivalence proofs (v2, v3 done)

**Question.** Is the fork's speed-up on these miters new, or do current SMT solvers already get it? This decides how a paper (and the upstream pitch) is framed: if they prove these obligations quickly, the story is "CBMC catches up"; if they don't, the congruence + refinement result is a finding in its own right. Solvers chosen to cover the published approaches: Bitwuzla (word-blasting + operator abstraction-refinement, [NPZ24](../../../../../../doc/foundations/references.md)), cvc5, MathSAT with eager bit-blasting (what CBMC ships) and with **ACDCL over intervals** ([BDG+14](../../../../../../doc/foundations/references.md), the closest prior art to the fork's interval lemmas), and z3 for completeness.

## Findings (2026-12-17 23:55, updated 2026-12-18 03:10)

The first queue (run_queue.sh) was stopped at 23:28 after smoke tests and the first Bitwuzla runs showed that **CBMC's SMT2 back end does not let most of these solvers answer the same question CBMC answers.** What was found:

1. **Two semantics.** With the SMT-LIB FloatingPoint theory (`--fpa`, and always for `--bitwuzla`, `--cvc5`), NaN payloads do not exist, so when a program looks at a float's bits CBMC leaves the bits of a NaN unconstrained, separately at each conversion. The X2C harnesses compare bit patterns (`uav_bits_same`), so two copies of the same NaN input can compare unequal: Bitwuzla reported `uav_04_washout_block` FAILED in 0 s (all three assertions), a spurious counterexample. For bit-casts the FP mode over-approximates: **FAILED may be spurious, and SUCCESS is sound except in one corner:** FP theory identifies all NaNs, so an uninterpreted function (the libm stubs, e.g. `__CPROVER_uninterpreted_sqrtf`) must return equal results for two NaN arguments that bit-precise CBMC treats as different. That cannot happen in these proofs: the libm stubs return a NaN argument unchanged and only call the uninterpreted function on non-NaN arguments (cbmc_examples `test/cbmc/stubs/libm_uf_stub.c`), so FP-mode SUCCESS is sound here. Confirmed on two proofs: the washout counterexample (Bz) is all NaNs (`a=b=y=blk.Out=+NAN`), and every FP-mode FAILED is on an assertion that uses `uav_bits_same`. The block proofs compare outputs with it, and the step proofs couple all state registers bit-exactly except the four documented in `test/cbmc/include/uav_state_map.h` (the hand code reproduces X2C's NaN payloads everywhere else). The bit-precise comparison needs CBMC to bit-blast floats itself and hand the solver plain bit-vectors (QF_AUFBV).
2. **CBMC bug (FP theory, solvers without datatypes: Bitwuzla, MathSAT):** struct values with float members are flattened with `concat` applied to FloatingPoint terms, which is ill-typed (Bitwuzla: "expected bit-vector term … to 'concat'"; MathSAT: type error, then it *drops the assertion and answers sat*, which CBMC reports as ERROR). Reading a float member back out has the same problem. Prototype fix (48 lines in `smt2_conv.cpp`: flatten float members with the existing `flatten2bv`, define the float-to-bits helpers for struct constructors/updates, and `to_fp` the extracted member) in `~/cbmc-bench/smt2-fpa-struct` (branch `exp/smt2-fpa-struct` on develop `231236a902`), building at nice 19 -j1. An upstream bug-fix PR candidate.
3. **CBMC bug (bit-blasted floats, MathSAT):** CBMC emits `concat` with three arguments; SMT-LIB `concat` is binary, Bitwuzla and z3 accept it, MathSAT rejects it ("concat takes exactly 2 arguments (3 given)"). Not yet located in the source.
4. **MathSAT has no `roundNearestTiesToAway`**, which CBMC's FP-theory encoding of a *nondeterministic* rounding mode uses. The X2C proofs only use round-to-nearest-even (checked: `uav_03` exported for MathSAT contains only `roundNearestTiesToEven`), so this only affects the rounding smoke test, now marked N/A for MathSAT.
5. **No generic external solver:** `cbmc --smt2` without a named solver can only write a file (`--outfile`), so the first "Bzb" config never ran a solver. Bit-blasted runs need a named solver mode without FP theory: `--z3`, `--mathsat` (without `--fpa`), or `--boolector` with a wrapper. The Boolector route works for proofs (UNSAT) but CBMC cannot parse Bitwuzla's model (`--print-model`), so SAT answers come back as ERROR; cvc5 through it timed out on the bit-blasted `x*y == y*x` smoke test (a genuinely hard instance: plain CBMC times out on it too).

Bit-precise smoke results ([smoke/smoke-bitprecise.out](smoke/smoke-bitprecise.out)): Z3b OK; Bzb, Cvb, Msb failed for the reasons above. The first-round smoke output is in [smoke/smoke-v1.out](smoke/smoke-v1.out).

6. **CBMC bug (any SMT solver mode, SAT answers with uninterpreted functions):** when reading the model CBMC sends `(get-value (__CPROVER_uninterpreted_sqrtf))`, i.e. asks for the value of a function symbol of non-zero arity. MathSAT rejects it ("has non-zero arity"); CBMC reports ERROR. Bitwuzla, z3 and cvc5 accept it. All four Ms ERRORs below are this: MathSAT answered sat (a NaN-payload counterexample, presumably), then the model query failed.

**Queue v2** ([run_queue2.sh](run_queue2.sh), [run2.out](run2.out), 2026-12-17 23:31 – 2026-12-18 02:41): Z3b on UAV; blinky (../blinky); SMT2-fix build smoke tests ([smoke/smoke-fp.out](smoke/smoke-fp.out): Bz, Cv, Ms, Z3 OK; Msa correct but `x*y == y*x` took over 120 s, so the gate skipped it), then Bz, Cv, Ms, Z3 on UAV.

**Queue v3** ([run_queue3.sh](run_queue3.sh), [run3.out](run3.out), 02:46–05:02): one FP-theory trace (uav_11, Bz) to confirm the step-proof FAILEDs; Bzb and Bzbn (Bitwuzla bit-precise, abstraction module on/off; valid for UNSAT answers, which is every X2C proof); Msa; Cvb.

**Proposed for the paper instead (not started):** export each proof once as bit-blasted SMT-LIB (`cbmc … --z3 --outfile`, or a fixed `--smt2`), then run every solver on the identical file with the same limits, timing only the solver. That removes CBMC's per-solver differences (points 2, 3, 5), keeps the same question as CBMC (point 1), and is the usual methodology in solver comparisons. The FP-theory variant can be exported the same way with the struct fix, for the "how good is FP reasoning" question (MathSAT ACDCL in particular), with point 1 stated as a limitation.

**Front end.** The bit-precise configs use the same CBMC binary as Ru/Ruc (prototype build of upstream `develop` `231236a902`, prototype flags off); the FP-theory configs use develop `231236a902` + the struct/FPA fix. Symbolic execution is identical in both, so only the decision procedure changes. CBMC writes one SMT-LIB file per solver call and runs the solver on it.

| Config | Semantics | CBMC binary and flags | Solver | Smoke |
|---|---|---|---|---|
| Z3b | bit-precise (floats bit-blasted by CBMC) | prototype, `--z3` | z3 4.13.3 | OK |
| Bzb | bit-precise | prototype, `--boolector --external-smt2-solver tools/smt2-bv-bitwuzla.sh` | Bitwuzla 0.11.1 (abstraction module on, its default) | proofs OK; SAT answers ERROR (CBMC can't read the model); not vacuous ([vacuity](vacuity/README.md)) |
| Bzbn | bit-precise | as Bzb, wrapper `tools/smt2-bv-bitwuzla-noabs.sh` (`--no-abstraction`) | Bitwuzla 0.11.1 | as Bzb |
| Cvb | bit-precise | prototype, `--boolector --external-smt2-solver tools/smt2-bv-cvc5.sh` | cvc5 1.3.2 | failed (timeout on `x*y == y*x`) |
| Msb | bit-precise | prototype, `--mathsat` | MathSAT 5.6.20 | failed (3-argument `concat`) |
| Bz | FP theory | SMT2-fix build, `--bitwuzla --fpa --external-smt2-solver <bitwuzla>` | Bitwuzla 0.11.1 ([../../tools/build_bitwuzla.sh](../../tools/build_bitwuzla.sh)) | OK |
| Cv | FP theory | SMT2-fix build, `--cvc5` (CBMC adds `--arrays-exp --no-fmf-bound --fp-exp`) | cvc5 1.3.2 | OK |
| Ms | FP theory | SMT2-fix build, `--mathsat --fpa` (`-theory.fp.mode=1`, eager bit-blasting) | MathSAT 5.6.20 | OK (rounding test N/A) |
| Msa | FP theory | SMT2-fix build, `--mathsat --fpa --external-smt2-solver tools/mathsat-acdcl.sh` (`-theory.fp.mode=2`, ACDCL with intervals) | MathSAT 5.6.20 | correct; `x*y == y*x` > 120 s; answers `unimplemented` on 9 of 10 UAV proofs |
| Z3 | FP theory | SMT2-fix build, `--z3 --fpa` | z3 4.13.3 | OK |

"Prototype" = `~/cbmc-bench/refine-congruence/bench-cadical/build/bin/cbmc` (upstream develop `231236a902` + the congruence prototype, flags off), the same front end as Ru/Ruc. "SMT2-fix build" = `~/cbmc-bench/smt2-fpa-struct/build/bin/cbmc` (develop `231236a902` + the struct/FPA fix, nothing else). Symbolic execution is identical in both.

`--fpa` only matters where CBMC's solver mode doesn't already select FP theory (MathSAT, z3); for Bitwuzla it changes the declared logic from `QF_AUFBV` to `ALL`.

**Protocol (v1, stopped 23:28; see Status).** [run_queue.sh](run_queue.sh) waited for ../fork-underapprox, runs [smoke/smoke.sh](smoke/smoke.sh) (three tiny programs with known verdicts: commutativity holds, distributivity fails, nondeterministic rounding mode fails) for every config, then benchmarks the configs that passed, in the order Bz, Cv, Ms, Msa, Bzb, Z3: 10 proofs, 900 s, `-j2`, `-m 2000`. The 2 GB address-space limit is inherited by the solver process (separately from CBMC); a solver that runs out reports an error, which is recorded as such and is a limitation of this machine, not necessarily of the solver. `TMPDIR=~/cbmc-bench/tmp-smt2` because `/tmp` is a RAM-backed tmpfs here. References (Ru, Ruc, P, D; MiniSat) are copied into results.json.

**Result, queue v2** ([results.md](results.md); F† = FAILED on a `uav_bits_same` assertion, i.e. the NaN-payload gap, not a bug; mem = hit the 2 GB limit (peak RSS 1.8–2.0 GB; z3 prints no message, CBMC says ERROR); E-gv = MathSAT answered sat, then CBMC's model query failed (finding 6). References: Ruc and D from ../refine-congruence and the committed X2C benchmark, MiniSat.)

| proof | Z3b (bit-precise) | Bz (FP) | Cv (FP) | Ms (FP) | Z3 (FP) | Ruc | D |
|---|---|---|---|---|---|---|---|
| uav_02 math blocks | TO | **✓ 1 s** | **✓ 8 s** | **✓ 3 s** | **✓ 26 s** | ✓ 102 s | TO |
| uav_03 PI | TO | F† 1 s | TO | F† 5 s | F† 14 s | ✓ 1 s | ✓ 1 s |
| uav_04 washout | TO | F† 0 s | F† 1 s | F† 0 s | F† 1 s | ✓ 0 s | ✓ 0 s |
| uav_10 step, modes | ✓ 171 s | ✓ 63 s | ✓ 68 s | ✓ 64 s | ✓ 72 s | ✓ 66 s | ✓ 89 s |
| uav_11 step, filters | mem 440 s | F† 70 s | F† 88 s | E-gv 67 s | F† 822 s | ✓ 64 s | ✓ 115 s |
| uav_12 step, rudder | mem 713 s | F† 177 s | TO | TO | F† 168 s | ✓ 64 s | ✓ 76 s |
| uav_13 step, EKF | mem 141 s | TO | OOM 95 s | TO | mem 79 s | TO | ✓ 216 s |
| uav_14 step, GPS | mem 240 s | TO | TO | E-gv 193 s | mem 833 s | TO | ✓ 143 s |
| uav_15 step, lateral | mem 181 s | TO | TO | E-gv 236 s | TO | ✓ 115 s | ✓ 178 s |
| uav_16 step, longitudinal | mem 369 s | TO | TO | E-gv 110 s | TO | TO | ✓ 144 s |

- **Bit-precise z3 is far behind CBMC's own SAT back end:** 1/10 (modes, 53 s in the solver), 3 timeouts, 6 out of memory at 2 GB.
- **FP theory can be compared on two proofs only.** The other eight assert bit-exact NaN payloads, which FP theory cannot express, so they can only come out FAILED† or TO.
- **On math blocks, word-level FP reasoning beats every bit-level method by one to three orders of magnitude:** Bitwuzla 1 s, MathSAT 3 s, cvc5 8 s, z3 26 s vs upstream + congruence 102 s, the fork's points-only setup 645 s, the full fork TO. This proof checks nine X2C blocks against their hand-code helpers (angle-wrapped add and subtract, safe division, abs, sqrt, atan, saturation, maximum, hysteresis switch) on nondeterministic floats, with the NaN-tolerant `uav_fp_same`. The fork counts 11 float operations in it. Modes is symbolic execution (~60 s) for everyone.
- On blinky (integer only) every SMT config proves everything: [../blinky](../blinky/README.md).

**Result, queue v3** (bit-precise unless marked; [run3.out](run3.out)):

| proof | Bzb: Bitwuzla | Bzbn: no abstraction | Cvb: cvc5 | Z3b: z3 | Ruc | D | A-cad: eager CBMC, CaDiCaL |
|---|---|---|---|---|---|---|---|
| uav_02 math blocks | **✓ 0 s** | **✓ 0 s** | **✓ 1 s** | TO | ✓ 102 s | TO | TO |
| uav_03 PI | ✓ 348 s | ✓ 292 s | TO | TO | ✓ 1 s | ✓ 1 s | |
| uav_04 washout | **✓ 0 s** | **✓ 0 s** | **✓ 0 s** | TO | ✓ 0 s | ✓ 0 s | ✓ 598 s |
| uav_10 step, modes | ✓ 70 s | ✓ 67 s | ✓ 67 s | ✓ 171 s | ✓ 66 s | ✓ 89 s | |
| uav_11 step, filters | ✓ 74 s | ✓ 67 s | TO | mem | ✓ 64 s | ✓ 115 s | |
| uav_12 step, rudder | ✓ 158 s | ✓ 276 s | TO | mem | ✓ 64 s | ✓ 76 s | |
| uav_13 step, EKF | TO | TO | OOM | mem | TO | ✓ 216 s | |
| uav_14 step, GPS | TO | TO | TO | mem | TO | ✓ 143 s | |
| uav_15 step, lateral | TO | TO | TO | mem | ✓ 115 s | ✓ 178 s | |
| uav_16 step, longitudinal | TO | TO | TO | mem | TO | ✓ 144 s | |
| **proved** | 6 | 6 | 3 | 1 | 7 | 9 | |

(A-cad from the committed X2C benchmark, release 6.11.0; blank = not quoted here. Msa: `unimplemented` from MathSAT on 9 proofs, PI TO; MathSAT's ACDCL mode cannot be used through CBMC on these proofs.)

- **Bit-precise Bitwuzla proves 6 of 10, cvc5 3, z3 1.** On math blocks and washout, Bitwuzla and cvc5 are instant where eager CBMC times out or needs 598 s. The [vacuity checks](vacuity/README.md) pass: both find mutants in under 3 s, including one that needs a real division overflow, and prove the unmutated control.
- **Bitwuzla's abstraction module (NPZ24) makes no difference here** (Bzb vs Bzbn: same six proofs, times within 2×).
- **The reason is sharing, not solver cleverness.** Same SAT solver on uav_02: CBMC's CNF > 600 s, Bitwuzla's unpreprocessed CNF 14.6 s, CBMC's CNF with the one shared division 16.7 s ([vacuity](vacuity/README.md)). After `define-fun` expansion the two sides' divisions are one term; CBMC's expression-keyed cache misses that the operands are the same literals. Test on all ten proofs: ../share-float-ops.
- **The fork (D, 9/10) is still ahead of every solver** on the step proofs (EKF, GPS, lateral, longitudinal), where the two sides are not syntactically identical after substitution and equalities have to be found semantically (lazy congruence through muxes and state). That gives the paper a clean split: syntactic sharing, which any SMT solver gets from hash-consing and CBMC lacks, versus semantic congruence, which neither upstream CBMC nor these SMT solvers do and the fork does.

**What this means for the paper.** The valid comparison is bit-precise; Bitwuzla (6/10) is the strongest SMT baseline, so the export-once methodology matters less than thought: Boolector mode gives Bitwuzla and cvc5 the same question as CBMC. FP theory: only math blocks and modes are comparable (see v2), unless the NaN-tolerant harness variant is used: Scott approved it 2026-12-18, see [../nan-tolerant](../nan-tolerant/README.md).

**Update 2026-12-20 (second machine; [../ryzen-5800x](../ryzen-5800x/README.md)).** At 900 s / 2 GB, the same ERROR cells as here (z3 memory, Ms E-gv on the same 4 proofs, Msa `unimplemented` on 9), and the same 12 F† cells. With 8 GB and 3600 s: Cv/Cvb on EKF, Z3 on GPS and Z3b on filters time out instead of failing on memory; Z3b on rudder, EKF, GPS, lateral, longitudinal and Z3 on EKF still fail at 6.9–7.7 GB peak RSS. None of the SMT configurations gains a proof on the UAV step proofs from the extra memory. At 900 s the faster machine proves Bz on rudder with the NaN-tolerant harness (531 s; TO here).
