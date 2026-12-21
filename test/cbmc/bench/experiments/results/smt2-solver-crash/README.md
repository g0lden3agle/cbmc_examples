# SMT2 back end hides a crashed solver: reproduction for the draft issue (Q2, 2026-12-19; done)

**Why.** E2's foc_10 "ERROR" was Bitwuzla dying of `std::bad_alloc` ([../foc-bitwuzla/diag](../foc-bitwuzla/diag/)). CBMC showed nothing about it. Scott decided (Q2) to draft an upstream issue: [../../pr-drafts/issue-smt2-solver-crash.md](../../../../../../doc/upstream-drafts/issue-03-smt2-solver-signal-crash/ISSUE.md). It has not been filed. *(Note, 2026-12-19 10:18: a GitHub search found no existing issue, but open PR #8378 covers the exit-status/stderr part; see [github-search/README.md](github-search/README.md). Note, 2026-12-19 10:33: the draft was rewritten as v2, narrowed to `run()` returning 0 for a child killed by a signal; tests in [signal-case/README.md](signal-case/README.md); v1 kept as [draft-v1.md](../../../../../../doc/upstream-drafts/issue-03-smt2-solver-signal-crash/draft-v1.md).)*

**Reproduction.** [repro.sh](repro.sh), [repro.out](repro.out). It uses the prototype build; the prototype diff touches neither `src/util/run.cpp` nor `src/solvers/smt2/`, so that code is develop 231236a902's. Two fake solvers in Boolector mode (`--boolector --external-smt2-solver`):
- one kills itself with SIGABRT;
- one prints "solver: out of memory" to stderr and exits 3.

Both give `[main.assertion.1] ... ERROR`, `VERIFICATION ERROR`, exit 6. At `--verbosity 10`, neither run's output has a line mentioning an error, a signal, an exit status, stderr or the solver's message.

**Cause** (code reading, develop 231236a902):
1. `run()` (`src/util/run.cpp`) returns `WEXITSTATUS(status)` without checking `WIFEXITED`, so a child killed by a signal reports 0.
2. `smt2_dect::dec_solve` treats only a negative result as an error. It never reads the stderr file it captures.
3. `read_result` returns `D_ERROR` silently when stdout holds no result.
