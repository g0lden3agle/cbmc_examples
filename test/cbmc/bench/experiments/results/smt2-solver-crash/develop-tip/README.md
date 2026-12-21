# Signal case on current develop (2026-12-19; done)

**Why.** The draft issue ([../../../pr-drafts/issue-smt2-solver-crash.md](../../../../../../../doc/upstream-drafts/issue-03-smt2-solver-signal-crash/ISSUE.md)) was tested on develop `231236a902` ([../signal-case](../signal-case/README.md)). Scott asked for a rerun on current develop before filing.

**Setup.** A new clone, `~/cbmc-bench/develop-tip` (`git clone --single-branch --branch develop` of github.com/diffblue/cbmc, borrowing objects from the prototype clone), at develop `a48c7a531c` (2026-12-19). It is 15 commits after `231236a902`; three touch the files involved: one adds an `#include` to `run.cpp`, and two change which options `c_preprocess.cpp` passes to gcc. [run.sh](run.sh) → [run.out](run.out), 10:45:25–11:06:56, with a "Running now" claim held meanwhile.
- Build: Release, `WITH_JBMC=OFF` (the first attempt stopped at configure, because Maven is not installed: [run-attempt1.out](run-attempt1.out), `cmake-attempt1.log` (not in the repository)), ninja -j2, ccache.
- The same three builds as signal-case: A = develop, B = + PR #8378 (same diff; it applies to develop unchanged, and the CVC3/CVC4 cases are removed again), C = B + the `run()` fix.
- The same fake tools, copied from signal-case. Here the `--no-standard-checks` preprocessor cases run on every build.
- Afterwards: restore and rebuild develop, then run the draft's shell block verbatim ([draft-repro.sh](draft-repro.sh), `draft-repro.log` (not in the repository)). The clone has 0 modified files at the end.

**Result: identical to 231236a902 in every case** ([run.out](run.out)):
- A, develop: all three solver cases give a bare `VERIFICATION ERROR`. The killed preprocessor gives `VERIFICATION FAILED` only through the no-body check; with `--no-standard-checks` it gives **`VERIFICATION SUCCESSFUL`, exit 0**. The real-gcc control gives FAILED, exit 10.
- B, + #8378: SIGKILL is still silent; SIGABRT with stderr shows "exit code 0: terminate called …"; exit 3 is reported. The preprocessor cases are as in A.
- C, + fix: exit codes 137 and 134 are reported; both killed-preprocessor cases give "GCC preprocessing failed", exit 6.
- The draft's commands verbatim: `VERIFICATION FAILED`, exit 10, then `VERIFICATION SUCCESSFUL`, exit 0.

Single runs, Linux x86_64.
