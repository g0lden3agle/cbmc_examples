#!/usr/bin/env bash
# As smt2-bv-bitwuzla.sh, with Bitwuzla's abstraction module switched off
# (it is on by default for bit-vector terms of >= 33 bits: Niemetz, Preiner,
# Zohar, "Scalable Bit-Blasting with Abstractions", CAV 2024). Ablation only.
for a in "$@"; do [[ $a != -* && -f $a ]] && f=$a; done
exec "${BITWUZLA:-$HOME/cbmc-bench/bitwuzla/build/src/main/bitwuzla}" --no-abstraction -m --print-model "$f"
