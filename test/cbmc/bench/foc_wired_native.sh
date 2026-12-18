#!/bin/bash
# Native sanity run of a wired harness: foc_wired_native.sh foc_10a_step_startup [trials]
# (no CBMC involved: gcc, real sources, random inputs).
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
P=$1
DIR=$HERE/../proofs/$P
OUT=$(mktemp -d)
eval "$(make -s -C "$DIR" FOC_MUL_UF=0 FOC_FLOAT_UF=0 --eval='printsrc: ; @echo SRC="\"$(X2C_FOC_SOURCES) $(HAND_FOC_SOURCES) $(PROOF_SOURCE)/x2c_foc_mbd_helper.c $(PROOF_STUB)/x2c_uav_scope_stub.c\""' --eval='printinc: ; @echo INC="\"$(INCLUDES)\""' printsrc printinc)"
gcc -std=gnu11 -O2 -ffp-contract=off -fwrapv -g -w -D__GENERIC_X86__ -DSCOPE_SIZE=64 -include "$HERE/foc_wired_prelude.h" $INC -DFOC_MUL_UF=0 -o "$OUT/native" "$DIR"/*_harness.c "$HERE/foc_wired_native.c" $SRC -lm
"$OUT/native" "${2:-1000000}"
rm -rf "$OUT"
