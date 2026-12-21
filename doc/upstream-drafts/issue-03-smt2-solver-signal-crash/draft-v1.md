# Draft issue (not filed): a crashed or failing external SMT solver is reported as a bare VERIFICATION ERROR

Status: draft, 2026-12-19. Scott decided (one-line answer to Q2 of docs/overnight-2026-12-18-summary.md) to draft this.

**Note, 2026-12-19 10:18: do not file this as written.** The GitHub search found no existing issue. It did find **open PR #8378** (a maintainer's, open since 2024-07-12, last updated 2026-06-29), which fixes point 2 below: exit status and stderr. Point 1, `run()` reporting a child killed by a signal as exit status 0, is not covered by #8378. It is also unchanged in draft PR #9732, which rewrites `run()`. Details and links: [results/smt2-solver-crash/github-search/README.md](../../../test/cbmc/bench/experiments/results/smt2-solver-crash/github-search/README.md). Scott to decide how to rescope; the text below is unchanged.

Before filing:
- [x] Search diffblue/cbmc issues for an existing report. Done 2026-12-19, see the note above.
- [ ] Check that develop after 231236a902 still has the code quoted below.
- [ ] Rerun the reproduction on current develop. It was run on 2026-12-19 with a build whose `run.cpp` and `src/solvers/smt2/` are those of develop 231236a902: results/smt2-solver-crash/repro.sh and repro.out.
- [ ] Remove this header.

---

**Title:** SMT2 back end: a crashed or failing external solver gives a bare `VERIFICATION ERROR` (exit status, signal and stderr are dropped)

**What happens.** In CBMC's SMT2 back end, the external solver can die. Examples: an uncaught `std::bad_alloc` under a memory limit, killed by SIGABRT, or an exit with an error status and a message on stderr. In those cases CBMC prints no diagnostic:
- every property reports `ERROR`;
- the summary is `VERIFICATION ERROR`;
- the exit code is 6.

The solver's exit status, the signal and its stderr are all discarded. The user cannot tell a solver crash from a problem in their model without rerunning the solver by hand on an `--outfile` dump.

We hit this on a large bit-vector problem: about 12 MB of QF_AUFBV, run with `--boolector --external-smt2-solver <wrapper around bitwuzla>` under a 2 GB address-space limit. CBMC's whole report was:

```
Running SMT2 QF_AUFBV using Boolector
Runtime Solver: 38.8588s
...
** 0 of 8 failed (1 iterations)
VERIFICATION ERROR
```

Running the solver by hand on the same problem showed:

```
terminate called after throwing an instance of 'std::bad_alloc'
  what():  std::bad_alloc
```

**Reproduction** (Boolector mode with a fake solver; any external-solver SMT2 mode should behave the same, since they share `smt2_dect::dec_solve`):

```sh
cat > main.c <<'EOF'
int main() { int x; __CPROVER_assert(x != 0, "x"); return 0; }
EOF
printf '#!/bin/sh\nkill -ABRT $$\n' > crash.sh                  # solver killed by a signal
printf '#!/bin/sh\necho "solver: out of memory" >&2\nexit 3\n' > fail.sh   # solver fails with a message
chmod +x crash.sh fail.sh
cbmc main.c --boolector --external-smt2-solver ./crash.sh; echo "exit $?"
cbmc main.c --boolector --external-smt2-solver ./fail.sh;  echo "exit $?"
```

Both commands give exactly the same output, and nothing in it says that the solver died or what it said. This holds even at `--verbosity 10`:

```
Running SMT2 QF_AUFBV using Boolector

** Results:
main.c function main
[main.assertion.1] line 1 x: ERROR

** 0 of 1 failed (1 iterations)
VERIFICATION ERROR
exit 6
```

**Where** (develop 231236a902):

1. `src/util/run.cpp`, POSIX branch of `run()`: after `waitpid`, it returns `WEXITSTATUS(status)` without checking `WIFEXITED(status)`. For a child that a signal terminated, glibc's `WEXITSTATUS` is 0. So a solver killed by SIGABRT, SIGKILL (including the OOM killer) or SIGSEGV looks like a clean exit.
2. `src/solvers/smt2/smt2_dec.cpp`, `smt2_dect::dec_solve`: only `res < 0` is treated as an error ("error running SMT2 solver"). A positive exit status is ignored. The solver's stderr is captured in `temp_file_stderr` but never read.
3. `smt2_dect::read_result`: when stdout holds no `sat`, `unsat`, `unknown` or `(error ...)`, it returns `D_ERROR` without logging anything.

**Suggested fix** (small, no behaviour change for working solvers):

- In `run()`, report termination by a signal distinctly. Either return `128 + WTERMSIG(status)`, as shells do, or return a negative value with a message naming the signal.
- In `dec_solve`, if `read_result` finds no result:
  - log an error saying the solver produced no result;
  - include its exit status, or the signal;
  - include the first lines of its stderr.
- When the solver did answer, ignore a non-zero exit status, because some solvers exit non-zero after printing a result. Still logging stderr at a debug level would help.

I'm happy to open a PR with this if it sounds reasonable.
