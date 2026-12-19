#!/bin/bash
# X5 step 1: trace dump of one cone. foc_trace_dump.sh <proof> [rows=10000] [outdir=.]
# Builds the proof's harness natively (gcc, same flags as bench/foc_wired_native.sh, real sources, FOC_MUL_UF=0,
# FOC_FLOAT_UF=0) with: the trace driver (copy of foc_wired_native.c recording the nondet draws), linker wrappers
# around the hand helpers (trace_hand_wrap.c) and the cone's model blocks (generated TU), then writes
# <outdir>/trace-<proof>.csv with <rows> accepted trials, columns relabeled by call site (relabel.py).
# No CBMC, nothing outside this folder is modified.
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
BENCH=$HERE/../..
P=$1
ROWS=${2:-10000}
OUTDIR=$(cd "${3:-.}" && pwd)
DIR=$BENCH/../proofs/$P
export TMPDIR=${TMPDIR:-$HOME/cbmc-bench/tmp-exp}
mkdir -p "$TMPDIR"
B=$(mktemp -d)
eval "$(make -s -C "$DIR" FOC_MUL_UF=0 FOC_FLOAT_UF=0 --eval='printsrc: ; @echo SRC="\"$(X2C_FOC_SOURCES) $(HAND_FOC_SOURCES) $(PROOF_SOURCE)/x2c_foc_mbd_helper.c $(PROOF_STUB)/x2c_uav_scope_stub.c\""' --eval='printinc: ; @echo INC="\"$(INCLUDES)\""' printsrc printinc)"
MODEL_WRAPS=$(python3 "$HERE/gen_trace_tu.py" "$DIR" "$B/trace_tu.c")
HAND_WRAPS="q31_shift_right q31_sat q31_clamp q31_add q31_sub q31_neg q31_abs q31_neg_half q31_sin q31_cos q31_mul
 q31_scale q31_div q31_hypot q31_angle_sub q31_angle_from_phase q31_phase_from_angle q31_wide_mul q31_phase_add
 q31_acc_add q31_from_float q31_to_float foc_clarke foc_sincos foc_park foc_inv_park foc_voltage_circle
 foc_limit_voltage foc_bus_compensate foc_inv_clarke foc_min_max_inject foc_duties foc_pi_step foc_over_current
 foc_protection_step foc_speed_est_step foc_startup_step"
WRAP=""
for f in $HAND_WRAPS $MODEL_WRAPS; do WRAP="$WRAP -Wl,--wrap=$f"; done
# same flags as foc_wired_native.sh, plus: -no-pie (stable addresses for addr2line) and -fno-optimize-sibling-calls
# (a tail call would hide the real call site from __builtin_return_address); neither changes any computed value.
gcc -std=gnu11 -O2 -ffp-contract=off -fwrapv -g -w -no-pie -fno-optimize-sibling-calls -D__GENERIC_X86__ -DSCOPE_SIZE=64 \
    -include "$BENCH/foc_wired_prelude.h" $INC -I"$HERE" -DFOC_MUL_UF=0 -o "$B/native" \
    "$B/trace_tu.c" "$HERE/trace_driver.c" "$HERE/trace_hand_wrap.c" $SRC -lm $WRAP
cp "$B/trace_tu.c" "$OUTDIR/trace_tu-$P.c"
"$B/native" "$ROWS" "$B/raw.csv"
python3 "$HERE/relabel.py" "$B/native" "$B/raw.csv" "$OUTDIR/trace-$P.csv" "$OUTDIR/columns-$P.txt"
rm -rf "$B"
