#!/bin/bash
# Run one UAV equivalence proof against a deliberately broken copy of the hand
# code, to check that the proof can fail (is not vacuous) and to time how long
# the solver takes to find a real counterexample.
#
#   ./mutant_proof.sh <proof> <file> <old text> <new text> [cbmc [flags...]]
#
#   <proof>     a proof directory under ../proofs, e.g. uav_12_step_rudder
#   <file>      a file in hand-code/uav, e.g. uav_autopilot.c
#   <old text>  text that occurs exactly once in <file>; $'...' for newlines
#   <new text>  its replacement
#   cbmc        defaults to the proof's own $(CBMC) (see Makefile-uav-defines)
#
# The goto program is compiled from the proof Makefile's own variables
# (sources, includes, defines, flags) with HAND_UAV_DIR pointed at the
# mutated copy, so it matches what `make` builds except for the mutation.
# Nothing in the repository is modified: everything is written to a
# temporary directory, printed at the end. Expect FAILED with a trace.
#
# Example (regrouping the washout sum; fails in ~2-3 min with the patched fork):
#   ./mutant_proof.sh uav_12_step_rudder uav_autopilot.c \
#     $'    y = y + (YAW_DAMPER_B1 * r);\n    y = y - (YAW_DAMPER_A0 * ap->yaw_out_old);' \
#     $'    y = y + ((YAW_DAMPER_B1 * r) - (YAW_DAMPER_A0 * ap->yaw_out_old));'
set -euo pipefail

if [ $# -lt 4 ]; then
    sed -n '2,23p' "$0" | sed 's/^# \{0,1\}//'
    exit 2
fi

PROOF=$1
FILE=$2
OLD=$3
NEW=$4
shift 4

HERE=$(cd "$(dirname "$0")" && pwd)
REPO=$(cd "$HERE/../../.." && pwd)
PROOFDIR=$REPO/test/cbmc/proofs/$PROOF
[ -f "$PROOFDIR/Makefile" ] || { echo "no proof $PROOF" >&2; exit 2; }

WORK=$(mktemp -d "${TMPDIR:-/tmp}/uav-mutant-$PROOF.XXXXXX")
cp -r "$REPO/hand-code/uav" "$WORK/hand"
python3 - "$WORK/hand/$FILE" "$OLD" "$NEW" <<'PY'
import pathlib
import sys

path = pathlib.Path(sys.argv[1])
text = path.read_text()
count = text.count(sys.argv[2])
if count != 1:
    sys.exit(f"mutation site occurs {count} times in {path.name}, expected once")
path.write_text(text.replace(sys.argv[2], sys.argv[3]))
PY
diff -u "$REPO/hand-code/uav/$FILE" "$WORK/hand/$FILE" > "$WORK/mutation.diff" || true

# Ask the proof's Makefile (with the mutated HAND_UAV_DIR) for its build inputs,
# printed raw with $(info) so quoting in DEFINES survives.
mkvar() {
    make -s -C "$PROOFDIR" HAND_UAV_DIR="$WORK/hand" --no-print-directory \
        --eval "uav-mutant-print: ; @:\$(info $1)" uav-mutant-print
}
SOURCES=$(mkvar '$(PROOF_SOURCES) $(PROJECT_SOURCES)')
read -r -a CC_FLAGS <<< "$(mkvar '$(COMPILE_FLAGS) $(EXPORT_FILE_LOCAL_SYMBOLS) $(INCLUDES)')"
DEFINES=$(mkvar '$(DEFINES)')
ENTRY=$(mkvar '$(HARNESS_ENTRY)')
read -r -a CBMC_ARGS <<< "$(make -s -C "$PROOFDIR" --no-print-directory print-cbmc-args)"
if [ $# -eq 0 ]; then
    read -r -a CBMC_CMD <<< "$(mkvar '$(CBMC)')"
else
    CBMC_CMD=("$@")
fi

# DEFINES contains a quoted macro body, so it goes through eval.
eval "goto-cc ${CC_FLAGS[*]} $DEFINES --function $ENTRY $SOURCES -o \"$WORK/mutant.goto\"" \
    > "$WORK/goto-cc.log" 2>&1 || { echo "goto-cc failed, see $WORK/goto-cc.log" >&2; exit 1; }

echo "mutation:" && sed -n '3,$p' "$WORK/mutation.diff"
echo "running: ${CBMC_CMD[*]} <proof args> --trace"
set +e
/usr/bin/time -f "time %e s, peak %M KB" "${CBMC_CMD[@]}" "${CBMC_ARGS[@]}" --trace "$WORK/mutant.goto" \
    > "$WORK/cbmc.log" 2>&1
RC=$?
set -e
grep -E "^VERIFICATION|^\*\* [0-9]+ of|^time " "$WORK/cbmc.log" || true
grep -E "FAILURE$" "$WORK/cbmc.log" | head -5 || true
echo "cbmc exit $RC; full log and trace: $WORK/cbmc.log"
