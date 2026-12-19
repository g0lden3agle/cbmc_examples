# Blinky family: X2C FiP16 (Q15 fixed-point) model vs hand code (done)

**Question.** Scott asked whether the blinky family can serve as a second benchmark family. Blinky is the repo's first case study: a small X2C model (SinGen, Sin3Gen, I, Negation, AutoSwitch, Constant blocks, all FiP16 = Q15 16-bit fixed point; `mbd/blinky/generated/X2C.c`, 286 lines) and hand code proved equivalent by `test/cbmc/proofs/blinky_01`–`06`. Expected role: a **control** family (integer-only, small, 16-bit multipliers are cheap to bit-blast), checking that the refinement and congruence changes do no harm on integer code and that each SMT back end handles it; probably too easy to show differences.

**Configs.** A (fork binary, no flags = eager MiniSat), Ru, Ruc (upstream develop prototype), D, P (fork + lazy congruence), and the SMT back ends Bz, Cv, Ms, Msa, Z3 that pass the smoke tests in ../smt-solvers. 900 s, `-j2`, `-m 2000`. Run 2026-12-18 00:14–02:41 as phase B (SAT-based configs and Z3b) and phase C (FP-theory configs) of [../smt-solvers/run_queue2.sh](../smt-solvers/run_queue2.sh) (the first [run_queue.sh](run_queue.sh) was stopped before it started). Msa was not run (smoke test too slow, see ../smt-solvers).

**Result** ([results.md](results.md); its title says "UAV" because the generator is shared):

| proof | A, Ru, Ruc, D, P (SAT-based) | Z3b | Bz | Cv | Ms | Z3 |
|---|---|---|---|---|---|---|
| blinky_01 init | ✓ 0 s | ✓ 0 s | ✓ 0 s | ✓ 0 s | ✓ 0 s | ✓ 0 s |
| blinky_02 oscillator start-up | ✓ 1 s | ✓ 1 s | ✓ 1 s | ✓ 1 s | ✓ 1 s | ✓ 1 s |
| blinky_03 oscillator cycle (221 steps) | ✓ 20–21 s, no solver call | ✓ 21 s | ✓ 21 s | ✓ 22 s | ✓ 22 s | ✓ 21 s |
| blinky_04 LED inductive step | ✓ 1 s (solver 0 s) | ✓ 3 s | ✓ 2 s | ✓ 10 s | ✓ 9 s | ✓ 3 s |
| blinky_05 master inductive step | ✓ 1 s (solver 0 s) | ✓ 3 s | ✓ 2 s | ✓ 16 s | ✓ 16 s | ✓ 3 s |
| blinky_06 hand code UB check | ✓ 0 s | ✓ 0 s | ✓ 0 s | ✓ 0 s | ✓ 0 s | ✓ 0 s |

- Every configuration proves all six, so neither the refinement methods nor the congruence prototype nor the SMT back ends break anything on integer code. (Blinky has no floats, so the FP-theory configs are plain bit-vector runs here and the NaN-payload gap does not arise.)
- **It does not discriminate.** blinky_03 is symbolic execution only (52,596 VCCs, all simplified away before the solver); in the others the SAT-based configs spend under a second in the solver. The only visible spread is solver overhead: cvc5 and MathSAT take 9–16 s on the two inductive steps where MiniSat takes under 1 s.
- Use in the paper: one sentence as a sanity/control family, not as a benchmark. This is the case for a harder integer family (FiP32 multiply/divide/lookup tables, [../../docs/fip32-motor-control-outline.md](../../docs/fip32-motor-control-outline.md)).
