# `doc/foundations/` — Theoretical Foundations & Experiment Logs

This directory consolidates the mathematical theory, hypothesis surveys, and solver-experiment logs behind the embedded equivalence and numerical verification study in `cbmc_examples`.

## Contents

| File | Description |
|---|---|
| [dyadic_mra_theory.md](dyadic_mra_theory.md) | Spectral/Fourier limits in bit-precise SAT, Multiresolution Analysis (MRA), $M=1$ Haar and $M=2$ shift-and-add linear wavelet envelopes, Sweldens integer lifting, IEEE-754 vs. `libm` ULP bounds, and EUF congruence separation (with 18 primary literature references) |
| [change-of-basis-for-decision-procedures.md](change-of-basis-for-decision-procedures.md) | Full survey of transforms and basis changes for SAT/SMT (Walsh–Hadamard, Reed–Muller, 2-adic/LSB, dyadic/MSB wavelets, e-graphs/congruence), hypotheses `H1–H18`, case studies `CS1–CS9`, and experimental synthesis |
| [method.md](method.md) & [references.md](references.md) | Formal component-by-component soundness arguments and bibliography for structural sharing, lazy Ackermannization (modulo commutativity), dyadic intervals, `<math.h>` ULP enclosures, and linear envelopes |
| [cbmc-experiment-plan.md](cbmc-experiment-plan.md) & [cbmc-experiment-log.md](cbmc-experiment-log.md) | Plan, gates, and chronological execution log for experiments `X0–X7` + `X1b`, plus the final loose-ends & `cand/upstream-superset` pass (`Tasks 1–4`) |
| [fip32-motor-control-outline.md](fip32-motor-control-outline.md) | Design specification for the 46-proof Q31 Field-Oriented Control (`foc_*`) benchmark family |

## Empirical Evidence Locations

All benchmark harnesses, raw JSON measurements, and per-experiment `README.md` analyses live under:
- [test/cbmc/bench/](../../test/cbmc/bench/README.md) — `run_bench.py`, `reproduce.py`, `build_variants.sh`, `suites.json`, and multi-machine runs (`test/cbmc/bench/runs/`).
- [test/cbmc/bench/experiments/results/](../../test/cbmc/bench/experiments/results/README.md) — self-contained per-experiment folders (`x2c-ablation`, `refine-congruence`, `smt-solvers`, `share-float-ops`, `foc-real-sweep`, `ryzen-5800x`, `x0`–`x7`, `x1b`, etc.).

Consolidated on 2026-12-21 from the working folders `~/change-of-bases-theory/` (survey, plan, log) and `~/cbmc-dyadic-upstream/docs/` (method, references, FOC outline). The originals stay there unchanged; from now on the copies here are the live ones. The working log of the upstreaming study (`LOG.md`) is deliberately not part of this repository.
