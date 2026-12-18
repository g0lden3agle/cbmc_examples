#!/bin/bash
# Run one FOC proof with stock cbmc (default SAT solver, MiniSat) under the
# resource limits used for bench/foc_results_minisat.md: 2 GB address space,
# 900 s wall clock. Prints one summary line:
#   proof | verdict | wall s | symex s | solver s | vars | clauses
# and writes the full cbmc output to proofs/<proof>/logs/foc_run.log.
#
#   ./foc_run.sh foc_10_step_modes [extra cbmc flags...]
#
# The goto binary is built with `make goto` (litani) first, outside the
# limits' timeout; a command line override such as FOC_SOLVER_FLAGS=... in
# the environment is honoured.
set -uo pipefail
PROOF=$1
shift
HERE=$(cd "$(dirname "$0")" && pwd)
DIR=$HERE/../proofs/$PROOF
[ -f "$DIR/Makefile" ] || { echo "no proof $PROOF" >&2; exit 2; }
LOG=$DIR/logs/foc_run.log
mkdir -p "$DIR/logs"
rm -rf "$DIR/gotos"
make -s -C "$DIR" goto >"$DIR/logs/foc_goto.log" 2>&1 || { echo "$PROOF | BUILD FAILED"; exit 1; }
CMD=$(make -s -C "$DIR" show-cbmc-cmd)
CMD="$CMD --verbosity 8"
echo "$CMD $*" >"$LOG"
START=$(date +%s.%N)
# Hard cap in a transient cgroup (RAM 2 GB, no swap) on top of ulimit -v:
# the kernel kills this run, not the desktop, if cbmc outgrows it.
(
    ulimit -v 2000000
    # own process group: a timeout kills cbmc and everything below it
    exec systemd-run --user --scope --quiet -p MemoryMax=2G -p MemorySwapMax=0 \
        setsid timeout -k 10 900 bash -c "$CMD $*"
) >>"$LOG" 2>&1
RC=$?
END=$(date +%s.%N)
WALL=$(echo "$END - $START" | bc)
if grep -q "^VERIFICATION SUCCESSFUL" "$LOG"; then V=PASS
elif grep -q "^VERIFICATION FAILED" "$LOG"; then V=FAIL
elif [ $RC -eq 124 ] || [ $RC -eq 137 ]; then V=TIMEOUT
elif grep -qi "ran out of memory\|^Out of memory" "$LOG"; then V="OUT OF MEMORY (2 GB cap)"
else V="ERROR(rc=$RC)"; fi
SYMEX=$(grep -o "Runtime Symex: [0-9.]*" "$LOG" | tail -1 | awk '{print $3}')
SOLVER=$(grep -o "Runtime Solver: [0-9.]*" "$LOG" | tail -1 | awk '{print $3}')
VC=$(grep -E "^[0-9]+ variables, [0-9]+ clauses" "$LOG" | tail -1)
VARS=$(echo "$VC" | awk '{print $1}')
CLAUSES=$(echo "$VC" | awk '{print $3}')
printf '%s | %s | %.1f | %s | %s | %s | %s\n' "$PROOF" "$V" "$WALL" "${SYMEX:--}" "${SOLVER:--}" "${VARS:--}" "${CLAUSES:--}"
