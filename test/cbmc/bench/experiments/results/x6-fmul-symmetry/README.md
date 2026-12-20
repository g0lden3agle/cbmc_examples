# X6: exhaustive check that CBMC's `_Float16` multiplier CNF is symmetric

**Question** (plan X6, survey CS2). For every valid rounding mode, is `float_utilst::mul(x,y)` the same function as `mul(y,x)` on all 2^32 binary16 operand pairs, as CBMC actually encodes it?

**Code.** `~/cbmc-exp` branch `exp/basis-06-fmul-symmetry`, commit 17010f683d, `unit/solvers/floatbv/fmul_symmetry.cpp`; binary `~/cbmc-bench/exp-bins/x6/unit`. It records the CNF CBMC emits (`cnf_clause_listt`, same `set_rounding_mode` + `mul` path as `boolbvt`) and evaluates it by 256-way bit-parallel unit propagation, checking per pair that the CNF defines a total function (outputs derived, no conflict, residual assignment satisfies every clause). Checking x ≤ y suffices because f(x,y)=f(y,x) is symmetric in the pair. Simulator validated against `ieee_floatt` on 100,096 random pairs per mode, and against a planted asymmetry (caught after 512 pairs).

**Command.** `FMUL_RM=<0..4> ~/cbmc-bench/exp-bins/x6/unit "[exhaustive]"`, one mode at a time, 2026-12-19 16:23–17:03 ([exhaustive.out](exhaustive.out)).

| RM | vars / clauses per circuit | pairs checked | mismatches | non-functional | time |
|---|---|---|---|---|---|
| 0 (RNE) | 924 / 4,133 | 2,155,872,256 | 0 | 0 | 480 s |
| 1 | 942 / 4,187 | 2,155,872,256 | 0 | 0 | 526 s |
| 2 | 942 / 4,187 | 2,155,872,256 | 0 | 0 | 500 s |
| 3 | 917 / 4,099 | 2,155,872,256 | 0 | 0 | 464 s |
| 4 (away) | 939 / 4,178 | 2,155,872,256 | 0 | 0 | 407 s |

**Gate: pass.** CBMC's binary16 multiplier CNF is symmetric under all five rounding modes, a truth-table proof where CaDiCaL times out at 900 s (CS2). This machine-checks the argument behind v6, `--polynorm`'s sorted float atoms and X1b for `_Float16` mul.

**Side finding.** Under ROUND_TO_AWAY, overflow gives the largest finite value instead of ±∞ (not a symmetry issue). Draft issue/PR: `~/change-of-bases-theory/cbmc-upstream-drafts/issue-01-round-to-away-overflow/`.

**For the survey.** CS2/E9(b) done: the point basis used honestly decides the miter SAT cannot, in ~8 min per mode on one core.
