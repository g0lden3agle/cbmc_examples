#!/usr/bin/env bash
# MathSAT with its ACDCL floating-point solver (interval domain; Brain et al.,
# FMSD 2014) instead of the eager bit-blasting that CBMC's --mathsat hard-codes
# (-theory.fp.mode=1). Use as: cbmc --mathsat --fpa --external-smt2-solver <this>
args=()
for a in "$@"; do
  [[ $a == -theory.fp.mode=* ]] && a=-theory.fp.mode=2
  args+=("$a")
done
exec "${MATHSAT:-mathsat}" "${args[@]}"
