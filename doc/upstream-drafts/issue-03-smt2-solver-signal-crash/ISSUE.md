# Draft issue (not filed): `run()` returns 0 for a child killed by a signal

Status: draft v2, 2026-12-19. Scott decided to narrow the draft to the signal case, after the GitHub search ([results/smt2-solver-crash/github-search](../../../test/cbmc/bench/experiments/results/smt2-solver-crash/github-search/README.md)) found that open PR #8378 already covers the exit-status and stderr part of v1. v1 is kept in [results/smt2-solver-crash/draft-v1.md](draft-v1.md). Every result quoted below is from [results/smt2-solver-crash/signal-case](../../../test/cbmc/bench/experiments/results/smt2-solver-crash/signal-case/README.md) (single runs, Linux x86_64).

Before filing:
- [x] Rerun both reproductions on current develop: done 2026-12-19 11:07 on develop `a48c7a531c` (2026-12-19), identical results ([results/smt2-solver-crash/develop-tip](../../../test/cbmc/bench/experiments/results/smt2-solver-crash/develop-tip/README.md)).
- [x] Check that #8378 and draft #9732 are still open, and that #9732 still ends both `waitpid` paths with `return WEXITSTATUS(status);`: true on 2026-12-19 10:43 (#8378 head `0d66e0b2d8`, #9732 head `48cc2e3599`, both unchanged since 10:16). Recheck just before filing.
- [ ] Decide whether to file the issue alone or together with a PR: the fix below plus a unit test in `unit/util/run.cpp`.
- [ ] Remove this header.

---

**Title:** `run()` returns 0 for a child killed by a signal, so a killed preprocessor or SMT solver goes unreported

**Summary.** On POSIX, both `waitpid` paths of `run()` (`src/util/run.cpp`) end with `return WEXITSTATUS(status);`. Neither checks how the child ended. For a child terminated by a signal, `WEXITSTATUS(status)` is 0, so every caller sees a crashed child as a successful one. This includes:
- a preprocessor or solver killed by the OOM killer;
- one killed by a timeout's SIGKILL;
- one that aborts on `std::bad_alloc`.

The callers include the C preprocessor, the external SMT2 and SAT solvers, and goto-cc's calls to the native compiler and linker.

**1. A killed preprocessor: CBMC verifies the truncated program.** `c_preprocess_gcc_clang` reports "GCC preprocessing failed" only when `run()` returns non-zero. If gcc is killed after writing part of its output, CBMC carries on with that part. The example below is constructed: the fake gcc cuts exactly at a declaration boundary. A cut at a random point would more likely end in a parse error.

```sh
cat > prog.c <<'EOF'
void check(int x);
int main() { int x; check(x); return 0; }
int cut_here;
void check(int x) { __CPROVER_assert(x != 0, "x is non-zero"); }
EOF
mkdir fakegcc
cat > fakegcc/gcc <<'EOF'
#!/bin/sh
# preprocesses prog.c only up to the line with cut_here, then is killed; every other call goes to the real gcc
case "$*" in
  *prog.c*) /usr/bin/gcc "$@" | sed '/cut_here/,$d'; kill -KILL $$ ;;
  *) exec /usr/bin/gcc "$@" ;;
esac
EOF
chmod +x fakegcc/gcc
cbmc prog.c --no-standard-checks                            # VERIFICATION FAILED, exit 10 (correct)
PATH=$PWD/fakegcc:$PATH cbmc prog.c --no-standard-checks    # VERIFICATION SUCCESSFUL, exit 0
```

There is no warning in the second run. At default verbosity its output matches the first run's line for line up to "Starting Bounded Model Checking". Without `--no-standard-checks`, the result is `VERIFICATION FAILED`, but only because `[main.no-body.check] no body for callee check` fails; the assertion itself is never checked. If the fake gcc ends with `exit 1` instead of `kill -KILL $$`, CBMC reports "GCC preprocessing failed", as it should.

**2. An external SMT2 solver that dies is not reported.** This is how we found the bug. Bitwuzla, run via `--boolector --external-smt2-solver` under a 2 GB memory limit, aborted on `std::bad_alloc`, and CBMC printed only `VERIFICATION ERROR`. Open PR #8378 makes `smt2_dect::dec_solve` report an unexpected exit code and the solver's stderr. That cannot cover a solver killed by a signal, because `run()` returns 0 for it. We built develop (`a48c7a531c`, and earlier `231236a902`, with the same results) with #8378's source changes (head `0d66e0b2d8`, minus its `CVC3`/`CVC4` cases, which develop no longer has) and tried three fake solvers with `cbmc main.c --boolector --external-smt2-solver ./<solver>`:

| Fake solver | develop | + #8378 | + #8378 + fix below |
|---|---|---|---|
| `echo "solver: out of memory" >&2; exit 3` | `VERIFICATION ERROR`, no message | `SMT2 solver returned exit code 3: solver: out of memory` | same |
| `echo "terminate called after throwing an instance of 'std::bad_alloc'" >&2; kill -ABRT $$` | `VERIFICATION ERROR`, no message | `SMT2 solver returned exit code 0: terminate called …` | `SMT2 solver returned exit code 134: terminate called …` |
| `kill -KILL $$` | `VERIFICATION ERROR`, no message | `VERIFICATION ERROR`, no message | `SMT2 solver returned exit code 137` |

The same point was raised in review of #8378 ("Should `run` not rather return a proper result?").

**Suggested fix:** in both POSIX paths of `run()`, report a signal the way shells do:

```diff
       if(stderr_fd != STDERR_FILENO)
         close(stderr_fd);

+      if(WIFSIGNALED(status))
+        return 128 + WTERMSIG(status); // as shells report it
+
       return WEXITSTATUS(status);
```

With this change, the killed preprocessor gives "GCC preprocessing failed" (exit 6). With #8378 as well, all three solvers above are reported. `128 + signal` is non-zero and non-negative, which suits the current callers:
- most compare the result with 0;
- `gcc_version.cpp` and `ms_cl_version.cpp` test `>= 0`, so a negative value would change them;
- goto-cc passes the value on as its own exit status, where `128 + signal` is the usual convention.

Draft PR #9732, which moves `run()` to `posix_spawnp`, keeps `return WEXITSTATUS(status);` and would need the same change.

I'm happy to open a PR with the fix and a unit test in `unit/util/run.cpp`.
