#!/bin/bash
# Mutation check for the FOC proofs: apply one mutation to a file of hand-code/foc, run one FOC proof through
# foc_run.sh (2 GB cgroup, 900 s timeout), and put the file back. Expect FAIL (the proof catches the mutant).
#
#   ./foc_mutant_proof.sh <proof> <file> <old text> <new text> [foc_run.sh flags...]
#
#   <proof>     a proof directory under ../proofs, e.g. foc_10c_step_fault
#   <file>      a file in hand-code/foc, e.g. foc_protection.c
#   <old text>  text that occurs exactly once in <file>; $'...' for newlines
#   <new text>  its replacement
#
# The file is edited IN PLACE (the proof builds read hand-code/foc and the multiplication-abstracted copies are made from
# it), so: a backup copy is kept in a temporary directory, and an EXIT/INT/TERM trap puts the original back, also when
# the run fails or is interrupted; the script then checks that the file is identical to the backup. Do not run other
# proofs at the same time (they would build against the mutant): an flock on the file below makes two mutant runs wait
# for each other, nothing stops a plain foc_run.sh.
#
# Example:
#   ./foc_mutant_proof.sh foc_10c_step_fault foc_protection.c 'q31_hypot(id, iq) >= FOC_I_TRIP' 'q31_hypot(id, iq) > FOC_I_TRIP'
set -uo pipefail

if [ $# -lt 4 ]; then
    sed -n '2,19p' "$0" | sed 's/^# \{0,1\}//'
    exit 2
fi
PROOF=$1
FILE=$2
OLD=$3
NEW=$4
shift 4

HERE=$(cd "$(dirname "$0")" && pwd)
REPO=$(cd "$HERE/../../.." && pwd)
TARGET=$REPO/hand-code/foc/$FILE
[ -f "$TARGET" ] || { echo "no file hand-code/foc/$FILE" >&2; exit 2; }
[ -f "$HERE/../proofs/$PROOF/Makefile" ] || { echo "no proof $PROOF" >&2; exit 2; }

exec 9>"${TMPDIR:-/tmp}/foc_mutant_proof.lock"
flock 9

WORK=$(mktemp -d "${TMPDIR:-/tmp}/foc-mutant.XXXXXX")
cp -p "$TARGET" "$WORK/original"
restore() {
    cp -p "$WORK/original" "$TARGET"
}
trap restore EXIT
trap 'exit 130' INT TERM

python3 - "$TARGET" "$OLD" "$NEW" <<'PY' || exit 1
import pathlib
import sys

path = pathlib.Path(sys.argv[1])
text = path.read_text()
count = text.count(sys.argv[2])
if count != 1:
    sys.exit(f"mutation site occurs {count} times in {path.name}, expected once")
path.write_text(text.replace(sys.argv[2], sys.argv[3]))
PY
diff -u "$WORK/original" "$TARGET" | sed -n '3,$p'

"$HERE/foc_run.sh" "$PROOF" "$@"
RC=$?
grep -E "FAILURE$" "$HERE/../proofs/$PROOF/logs/foc_run.log" | head -4

restore
cmp -s "$WORK/original" "$TARGET" || { echo "ERROR: $FILE was not restored" >&2; exit 3; }
echo "restored $FILE"
exit $RC
