# X2C case study: solver comparison (done)

Data, tables and findings are committed in `~/cbmc_examples/test/cbmc/bench/` (`results.json`, `results.md`, `README.md`); this is a pointer plus the headline.

Setup: 14 proofs (`test/cbmc/proofs/uav_*`), 900 s wall-clock timeout, 3 runs in parallel, 2.2 GB address-space limit each.

| Config | Binary | Headline |
|---|---|---|
| A0 | distro cbmc 6.6.0, eager, MiniSat | only obligations without a float multiply/divide miter |
| Au / A-cad | release 6.11.0, eager, MiniSat / CaDiCaL | same as A0; CaDiCaL also proves the washout (598 s) |
| B / B-cad | fork `--refine-dyadic` | unit miters (math blocks 13 s / 27 s, washout 0 s; PI block only with CaDiCaL, 316 s); no subsystem step proof |
| C, C1-cad, C2-cad, C-cad | fork ablations | congruence off ≈ stock; linear envelopes off changes nothing here |
| D / D-cad | fork + lazy Ackermannization | all 7 step proofs with MiniSat (1.3–3.6 min); 6 of 7 with CaDiCaL (EKF times out); math blocks time out with MiniSat, 2 s with CaDiCaL |

Mutation checks (non-vacuity), with D: three behaviour-changing mutants caught in 2–4.5 min; one (EKF term that matters only at ±0/Inf) undecided after 20 min.
