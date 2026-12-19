#!/usr/bin/env bash
# Run cvc5 on a CBMC SMT2 problem with floats bit-blasted by CBMC.
# Use as: cbmc --boolector --external-smt2-solver <this>
# (CBMC's --cvc5 mode always uses the FP theory, so this goes through the
# Boolector mode, which writes plain QF_AUFBV.)
for a in "$@"; do [[ $a != -* && -f $a ]] && f=$a; done
exec "${CVC5:-cvc5}" --lang smtlib2.6 "$f"
