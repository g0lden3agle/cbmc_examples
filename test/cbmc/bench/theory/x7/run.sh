#!/bin/bash
# X7 (H9, CS8): CBMC loop acceleration (goto-instrument --accelerate) on blinky's first LED toggle.
# Usage: run.sh <outdir>. Binaries: $XBIN (default the X0 snapshot ~/cbmc-bench/exp-bins/x0).
set -uo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
OUT=${1:?outdir}; mkdir -p "$OUT"
XBIN=${XBIN:-$HOME/cbmc-bench/exp-bins/x0}
T=${T:-120}
P=$HERE/../../../proofs/blinky_04_led_inductive
eval "$(make -s -C "$P" --eval='printsrc: ; @echo SRC="\"$(X2C_BLINKY_SOURCES) $(PROOF_SOURCE)/x2c_blinky_mbd_helper.c\""' --eval='printinc: ; @echo INC="\"$(INCLUDES)\""' printsrc printinc)"
DEFS="-D__GENERIC_X86__ -DSCOPE_SIZE=64 -DCBMC=1"
ulimit -v 2048000
run() { # name, cmd...
  local name=$1; shift
  echo "## $name: $*" >> "$OUT/commands.txt"
  /usr/bin/time -f "BENCH_TIME %e %M" timeout "$T" "$@" > "$OUT/$name.log" 2>&1
  local rc=$?
  local v=$(grep -oE 'VERIFICATION (SUCCESSFUL|FAILED)' "$OUT/$name.log" | tail -1)
  [ $rc = 124 ] && v="TIMEOUT ${T}s"
  printf '%-40s rc=%-3s %-24s %s\n' "$name" "$rc" "${v:-ERROR}" "$(grep -oE 'BENCH_TIME [0-9.]+ [0-9]+' "$OUT/$name.log")" | tee -a "$OUT/summary.txt"
}
for B in 631 630; do
  # (2) full lock-step harness: X2C model + hand code
  "$XBIN/goto-cc" $DEFS $INC -DFIRST_TOGGLE_BOUND=${B}u --function harness -o "$OUT/full_$B.goto" "$HERE/blinky_led_first_toggle.c" $SRC "$HERE/../../../stubs/x2c_unused_blocks_stub.c" 2> "$OUT/full_$B.cc.log" || echo "goto-cc full $B failed" | tee -a "$OUT/summary.txt"
  # (3) stripped NCO
  "$XBIN/goto-cc" $DEFS $INC -DFIRST_TOGGLE_BOUND=${B}u --function harness -o "$OUT/nco_$B.goto" "$HERE/nco_first_toggle.c" 2> "$OUT/nco_$B.cc.log"
  for H in nco full; do
    G=$OUT/${H}_$B.goto
    [ -f "$G" ] || continue
    # 1. plain BMC, unwound past the toggle
    run "${H}_${B}_unwind700" "$XBIN/cbmc" "$G" --unwind 700 --unwinding-assertions --unwindset initRamTables.0:3,initTableStruct.0:3
    # 2. acceleration, then BMC with a small unwinding
    "$XBIN/goto-instrument" --inline --accelerate "$G" "$OUT/${H}_${B}_acc.goto" > "$OUT/${H}_${B}_accelerate.log" 2>&1
    echo "accelerate rc=$? $(grep -ciE 'accelerat' "$OUT/${H}_${B}_accelerate.log") lines mentioning acceleration" >> "$OUT/summary.txt"
    run "${H}_${B}_acc_unwind3" "$XBIN/cbmc" "$OUT/${H}_${B}_acc.goto" --unwind 3 --unwindset initRamTables.0:3,initTableStruct.0:3
  done
done
