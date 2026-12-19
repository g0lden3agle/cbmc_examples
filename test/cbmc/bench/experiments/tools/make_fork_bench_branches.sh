#!/usr/bin/env bash
# 2026-12-19, Scott's request: put every CBMC variant the benchmarks used onto branches of his fork (~/cbmc,
# origin meowFlute/cbmc), so that they can be rebuilt on another machine. Pushing them was approved by Scott.
#
# The commits are made with git plumbing and a temporary index file, so ~/cbmc's working tree, index and
# checked-out branch are not touched. The script refuses to move a branch that already exists. Every commit's
# diff against its base is checked against the saved patch it came from (index lines ignored).
#
#   bench/dyadic-lazy-congruence  = feat/dyadic-mra-refinement 9cfe6859de + patches/dyadic-lazy-congruence.patch
#   bench/refine-congruence       = develop 231236a902 + prototype v1, v2, ..., v6 (one commit each; the tree of the
#                                   vN commit is 231236a902 + refine-congruence-prototype[-vN].patch), then the
#                                   PR1b regression tests (patches/pr1b-regression-tests.patch)
#   bench/smt2-fpa-struct         = develop 231236a902 + patches/smt2-fpa-struct.patch
set -euo pipefail
R=$HOME/cbmc
P=$HOME/cbmc-dyadic-upstream/patches
DEV=$(git -C "$R" rev-parse --verify 231236a902^{commit})
FORK=$(git -C "$R" rev-parse --verify 9cfe6859de^{commit})
TRAILER='Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>'
ZERO=0000000000000000000000000000000000000000

# commit <tree-base> <parent> <patch> <message>: tree = tree-base + patch, one parent; prints the commit id
commit() {
  local idx tree
  idx=$(mktemp)
  GIT_INDEX_FILE=$idx git -C "$R" read-tree "$1"
  GIT_INDEX_FILE=$idx git -C "$R" apply --cached "$3"
  tree=$(GIT_INDEX_FILE=$idx git -C "$R" write-tree)
  rm -f "$idx"
  printf '%s\n\n%s\n' "$4" "$TRAILER" | git -C "$R" commit-tree "$tree" -p "$2"
}
# check <base> <commit> <patch>: the commit's diff against base equals the patch, ignoring index lines
check() {
  if diff -q <(git -C "$R" diff --no-color --no-ext-diff "$1" "$2" | grep -v '^index ') <(grep -v '^index ' "$3") > /dev/null; then
    echo "  ok: $(git -C "$R" rev-parse --short=10 "$2") = $(git -C "$R" rev-parse --short=10 "$1") + $(basename "$3") ($(sha1sum "$3" | cut -c1-12))"
  else
    echo "  MISMATCH: $2 vs $3"; exit 1
  fi
}
newbranch() {  # <name> <commit>
  git -C "$R" update-ref "refs/heads/$1" "$2" "$ZERO"
  echo "branch $1 -> $(git -C "$R" rev-parse --short=10 "$2")"
}
for b in bench/dyadic-lazy-congruence bench/refine-congruence bench/smt2-fpa-struct; do
  if git -C "$R" show-ref --verify --quiet "refs/heads/$b"; then echo "branch $b exists, stop"; exit 1; fi
done

# --- lazy congruence for --refine-dyadic ------------------------------------------------------------------
c=$(commit "$FORK" "$FORK" "$P/dyadic-lazy-congruence.patch" "Dyadic refinement: lazy (witness-driven) congruence lemmas [benchmark variant]

Experimental benchmark variant, not meant for upstream as is. Applies
test/cbmc/bench/patches/dyadic-lazy-congruence.patch of meowFlute/cbmc_examples
(sha1 6ec31d5ecd74) to feat/dyadic-mra-refinement 9cfe6859de. In each spurious
round, two abstracted operations whose operands and rounding mode coincide in
the model but whose results differ get a congruence lemma. Switched on by
default under --refine-dyadic; --no-dyadic-lazy-congruence turns it off.

This is the tree behind the run_bench.py configurations D, D0, E, P, Du, Pu
(MiniSat build) and D-cad (build with sat_impl=\"minisat2;cadical\").")
check "$FORK" "$c" "$P/dyadic-lazy-congruence.patch"
newbranch bench/dyadic-lazy-congruence "$c"

# --- the --refine-congruence prototype, one commit per saved version --------------------------------------
desc=(
  "v1: --refine-congruence

Adds --refine-congruence to --refine-arithmetic: abstracted operations with the
same operator, type, rounding-mode literals and operand literals share one
result (structural sharing), and each spurious round adds a functional
consistency lemma for pairs of operations of the same operator whose operands
and rounding mode coincide in the model but whose results differ (lazy
Ackermannization)."
  "v2: --refine-no-underapprox (experiment only)

Adds --refine-no-underapprox: initialize() adds no under-approximation
assumptions, as the dyadic fork does by default. For the ablation in
cbmc-dyadic-upstream results/refine-no-underapprox (config Rucn)."
  "v3: --refine-one-shot-simplifier (experiment only)

Adds --refine-one-shot-simplifier: the MiniSat preprocessor runs only once,
as in the dyadic fork. For the ablation in results/refine-one-shot-simplifier
(config Rucs)."
  "v4: --share-float-ops (experiment only)

Adds --share-float-ops to eager bit-blasting: floating-point arithmetic
operations with identical operand literals and rounding-mode literals reuse
one circuit. Configuration As (results/share-float-ops, patch v4 results)."
  "v5: --share-float-ops covers typecasts and integer operations

One literal-keyed cache in boolbvt::convert_bv for float arithmetic, typecasts
and round-to-integral (only with a valid constant rounding mode), plain
typecasts, and integer + - * unary- shl ashr lshr; integer / and % only when
the divisor has a constant-true bit. Configurations Ax, Ax-cad. This is the
scope decided for PR1b."
  "v6: commutative operands in the --share-float-ops cache

Sorts the operands of commutative operations before the cache lookup, so that
a*b and b*a share one circuit (results/share-commutative).")
files=(refine-congruence-prototype.patch refine-congruence-prototype-v2.patch refine-congruence-prototype-v3.patch
       refine-congruence-prototype-v4.patch refine-congruence-prototype-v5.patch refine-congruence-prototype-v6.patch)
parent=$DEV
for i in 0 1 2 3 4 5; do
  c=$(commit "$DEV" "$parent" "$P/${files[$i]}" "refine-congruence prototype ${desc[$i]}

Experimental benchmark variant on diffblue develop 231236a902, not meant for
upstream as is. The tree of this commit is 231236a902 +
cbmc-dyadic-upstream patches/${files[$i]}
(sha1 $(sha1sum "$P/${files[$i]}" | cut -c1-12)); each benchmark result records
which version its binary was built from.")
  check "$DEV" "$c" "$P/${files[$i]}"
  parent=$c
done
v6=$c
c=$(commit "$v6" "$v6" "$P/pr1b-regression-tests.patch" "regression/cbmc: tests for --share-float-ops

Six tests: three check that repeated operations are shared (float
arithmetic, integer operations, typecasts), three that they are not shared
when that would be wrong (a different or nondeterministic rounding mode, a
divisor that may be zero, different operations). They pass on v5 and v6
in the default and paths-lifo profiles; the SMT profiles skip them.
From cbmc-dyadic-upstream patches/pr1b-regression-tests.patch (sha1 a269ac01d5e6).")
check "$v6" "$c" "$P/pr1b-regression-tests.patch"
newbranch bench/refine-congruence "$c"

# --- SMT2 back end: float members of structs with FPA ------------------------------------------------------
c=$(commit "$DEV" "$DEV" "$P/smt2-fpa-struct.patch" "SMT2: flatten float members of structs with FPA [benchmark variant]

Experimental benchmark variant on diffblue develop 231236a902. With the
FloatingPoint theory and a solver without datatypes (Bitwuzla, MathSAT),
struct values with float members were flattened with concat over
FloatingPoint terms, which is ill-typed. Flatten float members with
flatten2bv, define the float-to-bits helpers for struct constructors and
updates, and convert an extracted member back with to_fp.

This is the tree behind the run_bench.py configurations Bz, Cv, Ms, Msa
and Z3 (cbmc-dyadic-upstream results/smt-solvers). From
patches/smt2-fpa-struct.patch (sha1 $(sha1sum "$P/smt2-fpa-struct.patch" | cut -c1-12)).")
check "$DEV" "$c" "$P/smt2-fpa-struct.patch"
newbranch bench/smt2-fpa-struct "$c"

echo; git -C "$R" log --oneline --reverse "$DEV..bench/refine-congruence"
echo "~/cbmc working tree: $(git -C "$R" status --porcelain | wc -l) changes, on $(git -C "$R" branch --show-current)"
