# Solver-study experiments (snapshot, 2026-12-19)

This folder is a copy of the working folder in which the solver study was run, 2026-12-17 to 2026-12-19, on the
machine described in [../reference-machine.md](../reference-machine.md). It is evidence: every number in the
experiment READMEs traces to a file here. It is not maintained; new runs go through [../reproduce.py](../reproduce.py)
(see [../REPRODUCING.md](../REPRODUCING.md)).

| Folder | Contents |
|---|---|
| [results/](results/README.md) | one folder per experiment: `README.md` (question, exact command, binaries, date, conclusion), the run scripts, `run.out`, `results.json` / `results.md` |
| [patches/](patches/) | every cbmc change the experiments used, as the diffs that were applied; each is a commit on the fork (table below) |
| [tools/](tools/) | helper scripts as they were then (the SMT solver wrappers and `build_bitwuzla.sh` now live in [../solvers/](../solvers/)) |
| `logs.tar.xz` | the 670 cbmc logs the READMEs link to (36 MB unpacked). `tar -xJf logs.tar.xz` in this folder puts them back in place (they are git-ignored once unpacked) |

[docs/](docs/) has the plan and the morning summary of the overnight experiments (E1-E7).

Not copied: `results/smt2-solver-crash/` (an upstream bug report in preparation, not benchmark data), unfiled upstream
drafts, the working folder's log and coordination README, and its other notes. Links from the experiment READMEs to
those (`../../LOG.md`, `../../docs/` other than the overnight plan and summary) do not resolve here.

## Paths in the READMEs

The READMEs name the binaries by their paths on the author's machine. [../build_variants.sh](../build_variants.sh) builds
the same code from the fork's branches:

| Path in the READMEs | build_variants.sh variant | Source |
|---|---|---|
| `~/cbmc/build`, `~/cbmc/bench-cadical/build` | `fork`, `fork-cad` | fork `feat/dyadic-mra-refinement` 9cfe6859de |
| `~/cbmc-lazy-congruence/build`, `.../bench-cadical/build` | `lazy`, `lazy-cad` | fork `bench/dyadic-lazy-congruence` b9dcf50190 (= 9cfe6859de + `dyadic-lazy-congruence.patch`) |
| `~/cbmc-bench/upstream/bench-cadical/build` | `upstream-cad` | diffblue tag `cbmc-6.11.0` 820ff0f555 |
| `~/cbmc-bench/refine-congruence/bench-cadical/build` | `proto-cad` | fork `bench/refine-congruence`, one commit per prototype version (below) |
| `~/cbmc-bench/smt2-fpa-struct/build` | `smt2fix` | fork `bench/smt2-fpa-struct` df98409328 |
| `~/cbmc-bench/bitwuzla/build/src/main/bitwuzla` | `bitwuzla` | Bitwuzla 0.11.1 via `solvers/build_bitwuzla.sh` |
| `/usr/bin/cbmc`, `/usr/bin/goto-cc` | not built | Ubuntu package cbmc 6.6.0-4ubuntu2 |

## Patches and commits

The "diff sha1" the run scripts print and the READMEs quote is `git diff | sha1sum` of the working tree, which is
the sha1 of the patch file. The commits apply each patch to the base named, so `git diff <base> <commit>` gives the
same change.

| Patch (sha1, first 12) | What | Fork commit | Base |
|---|---|---|---|
| `dyadic-lazy-congruence.patch` (6ec31d5ecd74) | lazy (witness-driven) congruence lemmas: configurations D, D-cad, E, P, Du, Pu | b9dcf50190 | 9cfe6859de |
| `refine-congruence-prototype.patch` (24222f16253d) | v1: `--refine-congruence` for upstream `--refine-arithmetic` | c4fa41a5fd | 231236a902 |
| `refine-congruence-prototype-v2.patch` (32fab0da49d6) | v2: + `--refine-no-underapprox` | 54cba3cc5a | 231236a902 |
| `refine-congruence-prototype-v3.patch` (88a2722a4c0a) | v3: + `--refine-one-shot-simplifier` | 9d45cf5ea3 | 231236a902 |
| `refine-congruence-prototype-v4.patch` (94425ac59b6e) | v4: + `--share-float-ops` (float operations) | 83b5d558c2 | 231236a902 |
| `refine-congruence-prototype-v5.patch` (d57b6ecf6af6) | v5: `--share-float-ops` also covers typecasts and integer operations | 26410a4c15 | 231236a902 |
| `refine-congruence-prototype-v6.patch` (e0d9566c5c79) | v6: commutative operands in the sharing cache | 17c7683b58 | 231236a902 |
| `pr1b-regression-tests.patch` (a269ac01d5e6) | regression tests for `--share-float-ops` (on top of v6) | 68f283592e | 17c7683b58 |
| `smt2-fpa-struct.patch` (0518a7341bec) | SMT2 back end: flatten float members of structs with FPA (Bz, Cv, Ms, Msa, Z3) | df98409328 | 231236a902 |

Each prototype version is cumulative and its flags are off by default; the configurations that do not use a
version's flag (Ru, Ruc, Ap, Bzb, Cvb, Z3b, ...) were run on whichever version was current. Where the version matters:

| Experiment | Prototype version |
|---|---|
| refine-congruence | v1 (by date: v2 was made after it; the runs did not print a hash) |
| refine-no-underapprox, refine-one-shot-simplifier | v2, v3 |
| smt-solvers, nan-tolerant | not recorded; flags of the prototype off |
| share-float-ops | As and Ap: v4; Ax, Ax-cad, Ap-cad: v5 |
| ruc-cadical, foc-hard, foc-bitwuzla | v5 (diff sha1 d57b6ecf6af6 in run.out) |
| share-commutative | v5 and v6 compared |
| foc-real-sweep, repeats | v6 (diff sha1 e0d9566c5c79 in run.out) |

## Experiments and reproduce.py suites

| Experiment | Suite that re-runs it |
|---|---|
| [x2c-bench](results/x2c-bench.md) (the committed [../results.md](../results.md)) | `uav` (and `quick`, `smoke` as subsets) |
| [refine-congruence](results/refine-congruence/README.md), [ruc-cadical](results/ruc-cadical/README.md), [share-float-ops](results/share-float-ops/README.md) | `uav-refine` |
| [smt-solvers](results/smt-solvers/README.md) | `uav-smt` |
| [nan-tolerant](results/nan-tolerant/README.md) | `uav-nan-tolerant` |
| [foc-hard](results/foc-hard/README.md) | `foc-hard` |
| the others | no suite; each README has its exact commands, which run_bench.py still accepts |

## Measurement conditions

All on one machine: 2 physical cores / 4 logical CPUs, 7.7 GiB RAM (several READMEs say "4 cores"; they mean
logical CPUs). The machine was shared with a desktop session and, at times, another agent's runs, under a rule of at
most two cbmc runs at once. Most experiments ran at `-j2` with a 2000 MB address-space limit per run. The committed
UAV table (`../results.json`) ran at `-j 3` with 2200 MB; the [repeats](results/repeats/README.md) experiment found
D and D-cad up to 1.9x slower there than at `-j2`. Each cell is a single run unless a README says otherwise; treat
differences under about 2x as noise.
