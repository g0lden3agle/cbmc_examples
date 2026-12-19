#!/usr/bin/env bash
# Run Bitwuzla on a CBMC SMT2 problem with floats bit-blasted by CBMC.
# Use as: cbmc --boolector --external-smt2-solver <this>
# CBMC's Boolector mode writes plain QF_AUFBV (no FP theory, no datatypes) and
# calls "<solver> --smt2 <file> -m" and reads the printed model; Bitwuzla
# prints it with -m --print-model.
for a in "$@"; do [[ $a != -* && -f $a ]] && f=$a; done
exec "${BITWUZLA:-$HOME/cbmc-bench/bitwuzla/build/src/main/bitwuzla}" -m --print-model "$f"
