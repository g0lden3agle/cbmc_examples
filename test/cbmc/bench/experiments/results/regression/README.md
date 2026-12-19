# Regression and broader-evidence runs (not started)

Planned (see ../../docs/pr-plan.md, "Before anything is public"):

1. Upstream `regression/cbmc` float and integer-arithmetic directories with `--refine-dyadic` added: every verdict must equal the default mode; record times.
2. SV-COMP `ReachSafety-Floats` (or a subset): default vs `--refine-arithmetic` vs `--refine-dyadic`.
3. Differential fuzzing against eager mode on random float/int expressions.
4. Runtime of `unit "[dyadic]"`.

Claim a run in the top-level README's "Running now" table before starting (machine limit: 2 concurrent cbmc runs).
