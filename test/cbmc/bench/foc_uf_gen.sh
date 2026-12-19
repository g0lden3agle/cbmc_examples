#!/bin/bash
# Generate the multiplication-abstracted ("UF") copies of the sources the FOC step proofs use.
#
#   foc_uf_gen.sh <outdir> <X2C_ROOT> <hand-code/foc dir>
#
# The copies are the real sources with ONE mechanical change: every product of two
# non-constant 64-bit operands `a * b` becomes `foc_mul64(a, b)`, the proof-side
# uninterpreted commutative function of test/cbmc/stubs/foc_mul_uf.c, and every
# division `n / d` of two non-constant operands becomes `foc_div64(n, d)`.
# Nothing else differs (no other token of the sources changes), so a proof that holds for every
# function foc_mul64 / foc_div64 satisfying the stated facts also holds for the real `*` and `/`.
# The script fails if a pattern does not match the expected number of times, so a changed
# source cannot silently escape the abstraction.
#
# Output: <outdir>/q31.c, <outdir>/<Block>.c (X2C library blocks with products) and
# <outdir>/include/CommonFcts.h (X2C's header, whose lookupTableInt32 multiplies).
#
# Safe to run concurrently on one <outdir>: every `make` in a proof directory runs this script, and
# bench/run_bench.py -j2 can run two configs of one proof at once. The copies are built in a private
# staging directory ($OUT below) and each finished file is then renamed into <outdir>. A rename within one
# file system is atomic, so another run or the compiler sees either the old copy or the new one (they are
# identical), never a half-edited file. Editing in place made concurrent runs fail their match counts.
set -euo pipefail
DEST=$1
X2C=$2
HAND=$3
FLOAT=${4:-0} # 1: the float multiplications of the input and output conversions are abstracted too (foc_fmul)
mkdir -p "$DEST/include"
OUT=$(mktemp -d "$DEST/.foc_uf_gen.XXXXXX") # staging directory, inside DEST so that the final mv is a rename
trap 'rm -rf "$OUT"' EXIT
mkdir -p "$OUT/include"

# subst <src> <dst> <expected count> <sed -E expression> [more expressions...]
subst() {
    local src=$1 dst=$2 want=$3
    shift 3
    cp "$src" "$dst"
    local n=0
    for expr in "$@"; do
        local before after
        before=$(cksum <"$dst")
        sed -E -i "$expr" "$dst"
        after=$(cksum <"$dst")
        [ "$before" != "$after" ] || { echo "foc_uf_gen: no match for '$expr' in $src" >&2; exit 1; }
        n=$((n + 1))
    done
    [ "$n" -eq "$want" ] || { echo "foc_uf_gen: $src: $n substitutions, expected $want" >&2; exit 1; }
}

# --- hand code ---------------------------------------------------------------
subst "$HAND/q31.c" "$OUT/q31.c" 7 \
    's/\(int64_t\)mul_operand\(a\) \* \(int64_t\)mul_operand\(b\)/foc_mul64((int64_t)mul_operand(a), (int64_t)mul_operand(b))/' \
    's/\(int64_t\)a \* \(int64_t\)g,/foc_mul64((int64_t)a, (int64_t)g),/' \
    's/slope \* fraction/foc_mul64(slope, fraction)/' \
    's/wide \* wide/foc_mul64(wide, wide)/' \
    's/return \(int64_t\)a \* \(int64_t\)b;/return foc_mul64((int64_t)a, (int64_t)b);/' \
    's/\(\(int64_t\)num \* Q31_ONE_64\) \/ \(int64_t\)den/foc_div64((int64_t)num * Q31_ONE_64, (int64_t)den)/' \
    's/#include "q31.h"/#include "q31.h"\n#include "foc_mul_uf.h"/'

if [ "$FLOAT" = 1 ]; then
    sed -E -i \
        -e 's/const float scaled = x \* input->scale;/const float scaled = foc_fmul(x, input->scale);/' \
        -e 's/return \(float\)a \* scale;/return foc_fmul((float)a, scale);/' "$OUT/q31.c"
    grep -q 'foc_fmul(x, input->scale)' "$OUT/q31.c" && grep -q 'foc_fmul((float)a, scale)' "$OUT/q31.c" ||
        { echo "foc_uf_gen: float substitution failed in q31.c" >&2; exit 1; }
fi

# --- X2C library blocks --------------------------------------------------------
L=$X2C/Library
find_src() { ls "$L"/*/Controller/src/"$1".c | head -1; }
INC='s/(#include "[A-Za-z0-9_]+\.h")/\1\n#include "foc_mul_uf.h"/'
INC1='0,/#include "[A-Za-z0-9_]+\.h"/s//&\n#include "foc_mul_uf.h"/'
P='s/\(int64\)([A-Za-z0-9_]+) \* \(int64\)([A-Za-z0-9_]+)/foc_mul64((int64)\1, (int64)\2)/g'

subst "$(find_src Mult_FiP32)" "$OUT/Mult_FiP32.c" 2 "$P" "$INC1"
subst "$(find_src Gain_FiP32)" "$OUT/Gain_FiP32.c" 2 "$P" "$INC1"
subst "$(find_src L2Norm_FiP32)" "$OUT/L2Norm_FiP32.c" 2 "$P" "$INC1"
subst "$(find_src PT1_FiP32)" "$OUT/PT1_FiP32.c" 2 "$P" "$INC1"
subst "$(find_src PILimit_FiP32)" "$OUT/PILimit_FiP32.c" 2 "$P" "$INC1"
subst "$(find_src uI_FiP32)" "$OUT/uI_FiP32.c" 2 "$P" "$INC1"
subst "$(find_src Div_FiP32)" "$OUT/Div_FiP32.c" 2 \
    's/\(\(\(int64\)num\) << 31\) \/ den/foc_div64((((int64)num) << 31), (int64)den)/' "$INC1"
if [ "$FLOAT" = 1 ]; then
subst "$(find_src Real2Int_Float32_FiP32)" "$OUT/Real2Int_Float32_FiP32.c" 2 \
    's/\(float32\)\(IN \* SCALE\)/foc_fmul(IN, SCALE)/' "$INC1"
subst "$(find_src Int2Real_FiP32_Float32)" "$OUT/Int2Real_FiP32_Float32.c" 2 \
    's/OUT = \(float32\)IN \* SCALE;/OUT = foc_fmul((float32)IN, SCALE);/' "$INC1"
fi
subst "$X2C/Controller/Common/CommonFcts.h" "$OUT/include/CommonFcts.h" 2 \
    's/\(int64\)\(int32\)\(tbl - value\) \* \(int64\)\(int32\)\(uint32\)\(\(uint32\)index & 0x00FFFFFFu\)/foc_mul64((int64)(int32)(tbl - value), (int64)(int32)(uint32)((uint32)index \& 0x00FFFFFFu))/' \
    's/#include "Target.h"/#include "Target.h"\n#include "foc_mul_uf.h"/'

# --- install -------------------------------------------------------------------
# One rename per file (see the top of the script). Every file is replaced, as before, so its time stamp still
# changes on every run.
(cd "$OUT" && find . -type f) | while IFS= read -r f; do
    mv -f "$OUT/$f" "$DEST/$f"
done
