# `doc/upstream-drafts/` — Staged Upstream Issues, RFCs, & PR Drafts

**Policy:** Nothing in this directory has been filed or opened on `diffblue/cbmc`, and **no upstream issue or PR will be opened until the `paper-v1` experimental freeze, Ryzen 7 5800X validation pass, and paper synthesis are complete.**

During Task 5 of [../handoff/LOOSE_ENDS_AND_CONSOLIDATION_PLAN.md](../handoff/LOOSE_ENDS_AND_CONSOLIDATION_PLAN.md), the orchestrator consolidates all upstream drafts here from `~/change-of-bases-theory/cbmc-upstream-drafts/` and `~/cbmc-dyadic-upstream/{docs/pr-plan.md,pr-drafts/}`, plus a new draft for the `ieee_floatt::operator/=` subnormal-dividend bug diagnosed in Task 1:

1. [issue-01-round-to-away-overflow/](issue-01-round-to-away-overflow/ISSUE.md): `float_utilst` and `float_bvt` overflow to `FLT_MAX` instead of `±Inf` under `ROUND_TO_AWAY` (rounding mode 4). Also has [PR.md](issue-01-round-to-away-overflow/PR.md) and [fix.patch](issue-01-round-to-away-overflow/fix.patch).
2. [issue-02-accelerate-dense-integer-map/](issue-02-accelerate-dense-integer-map/ISSUE.md): `goto-instrument --accelerate` invariant crash in `dense_integer_mapt` on a 1-variable counting loop.
3. [issue-03-smt2-solver-signal-crash/](issue-03-smt2-solver-signal-crash/ISSUE.md): an external solver or preprocessor killed by a signal (`SIGKILL`/`SIGABRT`) silently returns `0` from `run()`, bypassing PR #8378. The first draft is [draft-v1.md](issue-03-smt2-solver-signal-crash/draft-v1.md).
4. [issue-04-ieee-float-div-subnormal/](issue-04-ieee-float-div-subnormal/ISSUE.md): `ieee_floatt::operator/=` (`src/util/ieee_float.cpp`) does not normalize subnormal dividends and drops the remainder sticky bit. This causes wrong constant folding and `--refine-arithmetic` false alarms on `regression/cbmc/Float-div-subnormal`.
5. [issue-05-refine-arith-symbolic-rm/](issue-05-refine-arith-symbolic-rm/ISSUE.md): `--refine-arithmetic` ignores non-constant rounding modes in point lemmas and exact fallback circuits.
6. [issue-06-refine-arith-nonconstant-rm/](issue-06-refine-arith-nonconstant-rm/ISSUE.md): `--refine-arithmetic --no-simplify` fails a `to_constant_expr` invariant on `Float-no-simp9` (found 2026-12-21).
7. [pr-plan.md](pr-plan.md), [00-rfc-issue.md](00-rfc-issue.md), [01-congruence.md](01-congruence.md), [pr-03-commutative-sharing/](pr-03-commutative-sharing/PR.md): staged feature RFC and PR drafts, to be refreshed after the final Ryzen numbers land.

The fix for each of issues 01 and 03–06 is a commit on `cand/upstream-superset` (meowFlute/cbmc); see [the superset validation](../../test/cbmc/bench/experiments/results/upstream-superset/README.md) for the commit list.
