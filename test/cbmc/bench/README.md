# UAV proof solver benchmark

A/B/C(/D) comparison of stock CBMC and the dyadic multi-resolution fork (`~/cbmc`, `--refine-dyadic`) on the UAV equivalence proofs in [../proofs](../proofs) (`uav_*`, described in [../README.md](../README.md)).

| Config | Binary | Flags | What it is |
|---|---|---|---|
| **A0** | `/usr/bin/cbmc` 6.6.0 (distro) | — | baseline: eager bit-blasting |
| **B** | fork | `--refine-dyadic` | the fork, all optimisations on |
| **C** | fork | `--refine-dyadic --no-dyadic-congruence --no-dyadic-linear` | the fork with its extra optimisations isolated away |
| C1, C2 | fork | one of the two ablation flags | individual ablations |
| **D** | fork + [patches/dyadic-lazy-congruence.patch](patches/dyadic-lazy-congruence.patch) | `--refine-dyadic` | experimental: witness-driven (lazy) congruence lemmas |
| A, R, D0 | fork / patched | eager, `--refine-arithmetic`, D with `--no-dyadic-lazy-congruence` | sanity / reference |
| `*-cad` | CaDiCaL builds | `--sat-solver cadical` | same configurations with the CaDiCaL backend ([build_cadical.sh](build_cadical.sh)) |

`./run_bench.py --list-configs` lists all of them and which binaries are present.

Every run uses the proof's own cbmc arguments (`make print-cbmc-args`, exactly what `make check` and litani use) plus the configuration's flags, a wall-clock timeout and an address-space limit. Wall time includes symbolic execution: about 60–120 s per step proof (X2C init plus one `X2C_Update`), the same for every configuration. The solver time CBMC reports is shown separately.

## Results

[results.md](results.md) (table) and [results.json](results.json) (everything, including the `--refine-dyadic` statistics line and peak RSS). Logs are in `logs/`, which is git-ignored.

## Findings (MiniSat, 900 s timeout, 3 runs in parallel on 4 cores, 7.8 GB)

- **D proves the whole equivalence.** Under D, every proof in the chain passes: init, modes and the AutoSwitch model, plus all seven induction-step proofs, each in 1.3–3.6 min wall time and at most 241 MB. In the step proofs, 73–119 s of that is symbolic execution of X2C init + one `X2C_Update`, which costs the same in every configuration. Solving takes 1–96 s over 1–363 refinement iterations.
- **Eager bit-blasting (A0) only manages proofs without a float multiply/divide miter**: init, modes, the AutoSwitch model and the UB proof. Every other proof times out, including the 3-operation washout (`uav_04`).
- **The fork's optimisations are what make `--refine-dyadic` work here.** With congruence and linear reasoning switched off (C), the fork behaves like A0. With them on (B), the unit proofs pass (`uav_02` math blocks in 13 s, `uav_04` washout instantly). No subsystem step proof passes except modes, which has no float miter.
- **The lazy-congruence patch (D) closes the gap.** Structural congruence only fires when operand *literals* are identical. In an equivalence proof, the two sides' equal values sit on different literals, behind a mux or a separately computed value. The witness-driven lemmas recover those equalities. D is not uniformly better: it times out on `uav_02`, which B does in 13 s, and solver times swing a lot between runs (see below).
- **Proof structure mattered as much as the solver.** Before slicing worked (no standard checks, no assumes in stubs, AutoSwitch model), the step proofs carried both whole controllers: 1.5M variables, 18M clauses, out of memory at 2.2 GB. GPS, lateral and longitudinal also needed compositional cuts. Uncut, they stayed at 1.1–1.3M variables and timed out even under D; with two-sided cuts they are at 340–640k and pass. See [../README.md](../README.md).
- Not measured with MiniSat: the single-flag ablations C1/C2 (`./run_bench.py -c C1,C2 --skip-existing`). They were measured with CaDiCaL, below.

## Findings (CaDiCaL 3.0.0, same settings)

Configurations: Au and A-cad are the latest upstream release (`cbmc-6.11.0`) with MiniSat and CaDiCaL; B-cad, C-cad, C1-cad and C2-cad are the fork; D-cad is the patched fork. All were built by `build_cadical.sh`.

- **CaDiCaL doesn't change the overall picture.** The step proofs still need the lazy-congruence patch: D-cad passes six of the seven, and no other CaDiCaL configuration passes any step proof except modes.
- **D-cad passes everything D does except the EKF (`uav_13`), and fixes D's `uav_02` regression.** The EKF times out at 900 s after refining about 1,800 spurious operations; D with MiniSat proved it in 216 s after refining 726. On `uav_02`, D-cad takes 2 s where D times out. Each refinement step is driven by whichever spurious model the SAT solver returns, so the same configuration takes a different path with each backend. Neither backend is better on every proof, and single-run times should be read with that in mind.
- **Congruence is the optimisation that matters; linear bounds make no difference here.** C2-cad (linear bounds off, congruence on) matches B-cad on the unit proofs: math blocks in 27–30 s, PI block in 316–413 s, washout instantly. C1-cad (congruence off) behaves like C-cad and the eager configurations.
- **B-cad also passes the PI block (`uav_03`)**, which B with MiniSat doesn't (316 s against a timeout).
- **Eager CaDiCaL (A-cad) gets one more unit proof than eager MiniSat:** the washout, in 598 s. Everything else matches Au and A0.
- **The 6.11.0 release (Au) proves the same set as the distro's 6.6 (A0).** Init is faster (108 s against 163 s); nothing else changes.
- **`uav_20` (no cuts) finishes under no configuration.** In the parallel pass, the kernel's out-of-memory killer stopped the A-cad run at 2.1 GB, because three runs were sharing 7.8 GB. Re-run alone, it stayed under the 2.2 GB limit and timed out at 900 s like every other configuration.

## Running

**On another machine, or to compare machines: [RUNBOOK.md](RUNBOOK.md) (step by step) and [REPRODUCING.md](REPRODUCING.md) (details).** `reproduce.py` checks the tools, builds every CBMC variant from pinned commits, runs a suite and writes one JSON results file. The commands below are how the results in this folder were produced on the author's machine.

```bash
./run_bench.py -c D,B,A0,C -t 900 -j 3          # the MiniSat pass behind results.md
./run_bench.py -c C1,C2 --skip-existing         # add configurations to the same results
./build_cadical.sh                              # build CaDiCaL-capable binaries, then add the *-cad configurations
./build_cadical.sh --build-only                 # just the builds (~18 min for the first on 3 cores, a few minutes each after that with ccache)
BENCH_CONFIGS=D-cad,B-cad ./build_cadical.sh --bench-only   # benchmark a subset on existing builds
```

`build_cadical.sh` builds the latest upstream release (tag `cbmc-6.11.0`; the fork's merge base `231236a902` is 363 unreleased `develop` commits later), the fork, and the patched fork, each with `-Dsat_impl="minisat2;cadical"`. MiniSat stays the default backend in these builds, and `--sat-solver cadical` selects CaDiCaL at run time. Each tree is built in `<tree>/bench-cadical/build`, which the fork's `.gitignore` already covers; existing `build/` directories are not touched. The script creates `~/cbmc-lazy-congruence` (fork + patch) and `~/cbmc-bench/upstream` if they are missing. Configure downloads CaDiCaL 3.0.0, so it needs network access.

## Mutants (non-vacuity)

[mutant_proof.sh](mutant_proof.sh) runs one proof against a broken copy of the hand code in a temporary directory. It builds from the proof Makefile's own variables and defaults to the proof's cbmc. Results with D:

| Proof | Mutation | Result |
|---|---|---|
| `uav_10_step_modes` | `>` for `>=` in `uav_latch_select` | FAILED, 130–136 s |
| `uav_12_step_rudder` | washout `y = y + (B1*r - A0*y_old)` (regrouped) | FAILED, 141 s; `delta_r` differs in the last bit |
| `uav_14_step_gps` (with the EKF cut) | `safe_div(tan_phi, vg) * g` regrouped as `safe_div(tan_phi * g, vg)` | FAILED, 263 s; `est_chi` differs (overflow corner) |
| `uav_13_step_ekf` | EKF x-axis `c_theta*(theta-theta_lin)` term dropped (differs only at signed zeros / Inf) | no verdict after 1200 s |

## Why D exists

The fork's congruence sharing (`approx_cache`) reuses an approximated operation only when the operands are the same SAT literals. In an equivalence proof, the two implementations compute the same value in different ways: a switch block on one side and an `if` on the other, an uninterpreted-function result from each side. Equal values then sit on different literals, every operation downstream is a fresh miter, and miters on float multiplication are what eager bit-blasting cannot do (`a*k` against a copy of itself already times out).

The patch adds lazy functional-consistency lemmas. Whenever a SAT witness shows two approximations of the same operator with equal operand values but different results, it adds `operands equal ⇒ results equal`. The lemmas run alongside the dyadic splits, not instead of them. An earlier version returned after adding lemmas and livelocked: a witness can make unrelated operations coincide, so it kept finding new pairs. Results so far: it turns the step proofs that time out on B into proofs that pass in minutes. It is also slower than B on `uav_02_math_blocks`, where B's trajectory gets lucky. Times swing a lot with the SAT solver's trajectory (on `uav_02`, B takes 15 s with MiniSat's preprocessor and more than 120 s without it).

Patch base: fork `9cfe6859de`; working clone: `~/cbmc-lazy-congruence`, branch `exp/dyadic-lazy-congruence`, uncommitted.
