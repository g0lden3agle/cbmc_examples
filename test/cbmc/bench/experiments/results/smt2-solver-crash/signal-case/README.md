# `run()` and a child killed by a signal: tests for the narrowed issue draft (2026-12-19; done)

**Why.** On 2026-12-19 Scott chose to rewrite [the issue draft](../../../../../../../doc/upstream-drafts/issue-03-smt2-solver-signal-crash/ISSUE.md) around the gap found by [the GitHub search](../github-search/README.md): `run()` reports a child killed by a signal as exit status 0. That README's claims about PR #8378 came from reading its diff. This experiment tests them, plus one more caller of `run()`: the C preprocessor.

**Setup.**
- **Scripts:** [run.sh](run.sh) → [run.out](run.out), 10:29:26–10:30:26 including the restore. [run-no-standard-checks.sh](run-no-standard-checks.sh) → [run-no-standard-checks.out](run-no-standard-checks.out), 10:31.
- **Base:** the prototype clone at patch v6 (`e0d9566c5c79`). Patch v6 touches none of `src/util/run.cpp`, `src/solvers/smt2/smt2_dec.*` or `src/ansi-c/`, so those are develop 231236a902's. CBMC 6.11.0, Linux x86_64, glibc.
- **Three builds:**
  - **A:** as is.
  - **B:** A plus PR #8378's source changes ([pr8378-src.diff](pr8378-src.diff), rebuilt from the API data saved at head `0d66e0b2d8`). Its `case CVC3:` and `case CVC4:` lines were removed, because 231236a902's `solvert` enum has neither. What was compiled is in [pr8378-as-applied.diff](pr8378-as-applied.diff).
  - **C:** B plus [run-signal-fix.diff](run-signal-fix.diff): in both POSIX `waitpid` paths, `if(WIFSIGNALED(status)) return 128 + WTERMSIG(status);`.
  - Builds B and C: 0 warnings (`build-B.log` (not in the repository), `build-C.log` (not in the repository)).
- **Restore:** the script then restored the three files from git and rebuilt (`build-restore.log` (not in the repository)). The diff hash afterwards is `e0d9566c5c79` again, and the six PR1b tests pass on the restored binary (10:30).
- **Fake tools** (in `work/` (not in the repository)):
  - solvers `kill9.sh` (SIGKILL, no output), `abort-msg.sh` (the `bad_alloc` line on stderr, then SIGABRT, like E2's Bitwuzla) and `fail.sh` (a message on stderr, then exit 3);
  - preprocessors `fakegcc-kill/gcc` and `fakegcc-exit/gcc`. Each runs the real gcc on `prog.c`, drops everything from the line containing `cut_here` on, and then dies by SIGKILL or exits 1. Every other gcc call goes to the real gcc.
- **Runs:** each case is one run, under a 2 GB address-space limit. Logs are `<build>-<case>.log`.
- **The draft's own reproduction:** the shell block of draft v2 was extracted verbatim ([draft-repro.sh](draft-repro.sh)) and run with the restored binary ([run-draft-repro.sh](run-draft-repro.sh) → [run-draft-repro.out](run-draft-repro.out)). Real gcc: `VERIFICATION FAILED`, exit 10. Killed gcc: `VERIFICATION SUCCESSFUL`, exit 0.

**Results** (from [run.out](run.out) and [run-no-standard-checks.out](run-no-standard-checks.out)):

| Case | A: develop 231236a902 | B: + #8378 | C: + #8378 + fix |
|---|---|---|---|
| solver exits 3, message on stderr | bare `VERIFICATION ERROR`, exit 6 | `SMT2 solver returned exit code 3: solver: out of memory`, then the same | same as B |
| solver writes `bad_alloc` to stderr, then SIGABRT | bare `VERIFICATION ERROR` | `SMT2 solver returned exit code 0: terminate called after throwing an instance of 'std::bad_alloc'` | `… exit code 134: terminate called …` |
| solver SIGKILLed, no output | bare `VERIFICATION ERROR` | bare `VERIFICATION ERROR` | `SMT2 solver returned exit code 137` |
| preprocessor exits 1 after truncated output | `GCC preprocessing failed`, exit 6 | same | same |
| **preprocessor SIGKILLed after truncated output** | **`VERIFICATION FAILED`, exit 10, but only through `[main.no-body.check] no body for callee check`; the real assertion is never checked** | same as A | `GCC preprocessing failed`, exit 6 |
| same, with `--no-standard-checks` (build A only) | **`VERIFICATION SUCCESSFUL`, exit 0** (log (`A-gcc-kill-nsc.log`, not in the repository), 8 lines, no warning) | not run | not run |
| real gcc (control) | `[check.assertion.1] … FAILURE`, `VERIFICATION FAILED`, exit 10; also with `--no-standard-checks` | same | same |

**Findings.**
1. **#8378 does not cover a solver killed by a signal.** It gives no message for SIGKILL, and "exit code 0" for SIGABRT with stderr. This confirms the GitHub-search README's reading of the diff. The fix in `run()` closes both gaps.
2. **A killed preprocessor can produce a wrong verdict.**
   - CBMC treats a `gcc -E` killed by a signal as successful and verifies whatever text it received.
   - In this example, with `--no-standard-checks`, the result is `VERIFICATION SUCCESSFUL`, exit 0, for a program whose assertion fails. At default verbosity the log matches the real-gcc log line for line up to "Starting Bounded Model Checking", with no warning.
   - Without `--no-standard-checks`, the no-body check happens to catch it.
   - **Caveat: the example is constructed and was run once.** The fake gcc cuts exactly at a declaration boundary. A preprocessor killed at a random point would more often leave a cut-off token, and then a parse error rather than a wrong verdict. How often real preprocessors are killed (OOM killer, a timeout's SIGKILL, a CPU limit) is not known.
3. **The fix is two lines per path.** Returning `128 + signal` (shell convention) keeps the value non-zero and non-negative. That suits every caller in 231236a902 (code reading):
   - most compare the result with 0 (`!= 0` or `== 0`);
   - `gcc_version.cpp` (twice) and `ms_cl_version.cpp` test `>= 0`, so a negative return would change them;
   - `external_sat.cpp` only logs it;
   - goto-cc's `as`/`gcc`/`ld` modes pass it on as goto-cc's own exit status;
   - `console.cpp` (`stty size`) and the CodeWarrior preprocessor path ignore it.
   
   So the callers that check the result would report the failure without being changed.

**Not done:**
- not run on the current develop tip;
- CBMC's regression or unit tests were not run with the fix;
- the other callers (goto-cc's native compiler and linker, the external SAT solver, crangler) were not tested;
- macOS and the BSDs were not tested.
