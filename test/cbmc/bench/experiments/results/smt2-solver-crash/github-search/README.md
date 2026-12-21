# GitHub search for an existing report of the silent solver crash (2026-12-19; done)

**Why.** Before filing [../../../pr-drafts/issue-smt2-solver-crash.md](../../../../../../../doc/upstream-drafts/issue-03-smt2-solver-signal-crash/ISSUE.md), check that diffblue/cbmc has no such report already. Scott approved the search on 2026-12-19 ("yes, search GitHub for an existing issue").

**Method.**
- [search.sh](search.sh) ran 22 searches with GitHub's public search API ([search.out](search.out), 10:12:54–10:15:37 EST).
  - Scope: `repo:diffblue/cbmc`, issues and pull requests, open and closed.
  - Requests were unauthenticated and sent nothing but the query.
  - The queries were exact phrases (`"external-smt2-solver"`, `"error running SMT2 solver"`, `"VERIFICATION ERROR"`), code names (`WEXITSTATUS`, `WIFEXITED`, `smt2_dec`, `read_result`, `bad_alloc`, `run.cpp`) and symptom words (`smt2 solver crash`/`killed`/`stderr`, `bitwuzla`, `z3 crash`, …).
  - Every result set was complete (`incomplete_results` false); there were 342 hits.
  - Raw responses are in `raw/` (not in the repository) (`NN.json` = query NN). [unique.tsv](unique.tsv) lists the 209 distinct items (105 issues, 104 PRs), ranked by how many queries found each.
- I read the titles of all 209. I read the text of the ten that looked relevant.
- I scanned the text of all the others for `WIFEXITED`, `WEXITSTATUS`, `WTERMSIG`, `SIGKILL`/`SIGABRT`/`SIGSEGV`, `killed by`, `temp_file_stderr`, `bad_alloc`, "solver crash/died/exit" and "error running SMT2 solver". The few matches are about crashes of CBMC itself or of CBMC's own `smt2_solver`, not about reporting an external solver that died.
- For the two PRs that matter I fetched the description, diff, conversation and reviews (`raw/detail/` (not in the repository), 10:16). I also fetched the comments and timeline of issue #8362.

**Result: no existing issue reports this problem. One open PR fixes about half of it.**

| Item | State (2026-12-19) | What it covers |
|---|---|---|
| [PR #8378](https://github.com/diffblue/cbmc/pull/8378) "SMT2 back-end: report error when invoking solver fails" | **open**, not draft, opened 2024-07-12, last updated 2026-06-29 (head `0d66e0b2d8`, +164 −3); by a maintainer (tautschnig) | Our point 2. `dec_solve` reads the solver's stderr. It reports an error when the exit code is unexpected for that solver (0 is always expected; 20 for CPROVER_SMT2 and 1 for Z3 are treated as "printed an `(error …)` on stdout"), and a warning when the exit code is expected but stderr is not empty. Adds a unit test of the exit-code table and a regression test using a missing solver binary. Its description says the old `res < 0` check was dead code. |
| [Issue #8362](https://github.com/diffblue/cbmc/issues/8362) "Simple error message if --smt2 set and no Z3 on PATH" | closed 2024-07-26, with no linked commit | The missing-solver case. #8378 says it fixes it; #8378 is still open. |
| [PR #9732](https://github.com/diffblue/cbmc/pull/9732) "`run`: start processes with `posix_spawnp` rather than `fork` and `execvp`" | **open, draft**, opened 2026-12-13; same maintainer | Rewrites `src/util/run.cpp`. Both of its `waitpid` paths still `return WEXITSTATUS(status);` with no `WIFEXITED`/`WIFSIGNALED` check (`raw/detail/pulls_9732_files.json` (not in the repository)). A fix to our point 1 would touch the same lines. |
| [PR #6779](https://github.com/diffblue/cbmc/pull/6779) "run: return interpreted exit code" | merged 2022-04-06 | Background: per its description, it added the `WEXITSTATUS` decoding to the variant of `run()` that had lacked it. |
| [Issue #6005](https://github.com/diffblue/cbmc/issues/6005) "CBMC silently ignores syntax errors from SMT solver" | closed 2021-06-22 | Background: `(error …)` lines on the solver's stdout. These are now printed as "SMT2 solver returned error message" (seen in #5977). This is not our case: our solvers print nothing on stdout. |

**What #8378 does not cover** (from reading its diff at `0d66e0b2d8`; I have not built or tested it):
1. **A solver killed by a signal.** `run()` still returns `WEXITSTATUS(status)`, which is 0 for a child that a signal terminated. #8378 treats 0 as expected for every solver, so:
   - if the solver wrote to stderr before dying, the result is a **warning** that says "SMT2 solver returned exit code 0: …";
   - if it wrote nothing (SIGKILL from the kernel's OOM killer, or our `crash.sh`), the result is still the bare `VERIFICATION ERROR` with no message.
   
   A maintainer (kroening) asked the same thing in his review of #8378 on 2024-07-12: "Should `run` not rather return a proper result?" (`raw/detail/pulls_8378_comments.json` (not in the repository)). The PR answered by checking the return value, but `run()` itself is unchanged.
2. **`read_result` stays silent** when stdout holds no answer. With #8378, a message appears beforehand in every case except point 1's silent one.

**Our two cases under #8378** (reasoning from the diff, not tested; *note, 2026-12-19 10:33: now tested, and all three predictions hold, see [../signal-case/README.md](../signal-case/README.md)*):
- `fail.sh` (exit 3 with a message on stderr) would get an **error** that quotes the message.
- `crash.sh` (SIGABRT, no output) would stay **silent**.
- The real E2 case would get a **warning** quoting `std::bad_alloc` but saying "exit code 0". In that case, [tools/smt2-bv-bitwuzla.sh](../../../tools/smt2-bv-bitwuzla.sh) `exec`s Bitwuzla, which aborted with `std::bad_alloc` on stderr and was "terminated by signal 6" ([../../foc-bitwuzla/diag/bzla.stderr](../../foc-bitwuzla/diag/bzla.stderr)).

**Consequence for the draft.** Filed as written, the draft would largely duplicate #8378. The part nobody has reported is point 1: `run()` reports a child killed by a signal as exit status 0. That affects every caller of `run()`, not only the SMT2 back end. The fix is small, but it conflicts with draft #9732, which rewrites the same function. The decision is Scott's; see the dated note at the top of the draft.
