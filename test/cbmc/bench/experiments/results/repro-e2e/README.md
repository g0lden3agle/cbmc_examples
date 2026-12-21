# Fresh-clone test of the one-command benchmark runner (2026-12-19)

**Question.** Does `test/cbmc/bench/reproduce.py` work from a fresh clone of cbmc_examples, building the cbmc
variants from GitHub, with nothing from the existing builds?

**Command** ([command.txt](command.txt)): a clone of the local review branch `bench/reproducibility` at 16d5e51
(not pushed) in `~/cbmc-bench/repro-e2e/cbmc_examples`, then
`test/cbmc/bench/reproduce.py --suite smoke --root ~/cbmc-bench/repro-e2e/root --build-jobs 2`.
This machine, 11:19 to 12:01, no other cbmc runs at the time.

**Result** ([run.out](run.out), [results.json](results.json), [machine.md](machine.md)): exit 0, 41 min in all.
- Dependency check: all ok.
- build_variants.sh cloned github.com/meowFlute/cbmc (13 s), checked out fork 9cfe6859de and lazy b9dcf50190, built
  each in 20 min at `ninja -j2` (11:20:01 to 11:39:47, 11:39:47 to 11:59:24). ccache was installed and partly
  warm from earlier builds. The binaries report clean versions (`9cfe6859de`, `b9dcf50190`, no `-dirty`), with
  no local changes.
- Runs (`-j2`, 2000 MB, chosen automatically): B math blocks 6.3 s, B washout 0.1 s, D modes 57.0 s, all SUCCESS,
  the same verdicts as the reference (results.json of the committed table: 12.8 s, 0.1 s, 88.6 s, at `-j 3`).
  Single runs.
- Disk under the root: 0.9 GB (clone 93 MB, each checkout 195 MB, each build 190 MB).

Not tested: the other variants' builds (upstream-cad, proto-cad, smt2fix, the CaDiCaL builds, Bitwuzla) and the
longer suites. The trees and builds are kept in `~/cbmc-bench/repro-e2e` (can be deleted).

*(Note, 2026-12-19 12:36: the trees in ~/cbmc-bench/repro-e2e were deleted at Scott's request; the evidence is in this folder.)*
