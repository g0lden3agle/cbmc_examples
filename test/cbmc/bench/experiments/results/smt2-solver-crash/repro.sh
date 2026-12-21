#!/usr/bin/env bash
# Q2 (2026-12-19): reproduction for pr-drafts/issue-smt2-solver-crash.md. CBMC = the prototype build, whose
# src/util/run.cpp and src/solvers/smt2/ are unchanged from develop 231236a902 (the prototype diff does not touch
# them). Two fake solvers: crash.sh kills itself with SIGABRT; fail.sh prints to stderr and exits 3.
set -u
CB=$HOME/cbmc-bench/refine-congruence/bench-cadical/build/bin/cbmc
W=$(mktemp -d); cd "$W"
cat > main.c <<'C'
int main() { int x; __CPROVER_assert(x != 0, "x"); return 0; }
C
printf '#!/bin/sh\nkill -ABRT $$\n' > crash.sh
printf '#!/bin/sh\necho "solver: out of memory" >&2\nexit 3\n' > fail.sh
chmod +x crash.sh fail.sh
echo "prototype diff touches run.cpp/smt2: $(git -C $HOME/cbmc-bench/refine-congruence diff --stat -- src/util/run.cpp src/solvers/smt2 | wc -l) lines"
for s in crash fail; do
  echo "=== cbmc main.c --boolector --external-smt2-solver ./$s.sh"
  ( ulimit -v 2000000; timeout 60 "$CB" main.c --boolector --external-smt2-solver ./$s.sh ) 2>&1 | tail -n 8
  echo "exit ${PIPESTATUS[0]}"
done
for s in crash fail; do
  n=$( ( ulimit -v 2000000; timeout 60 "$CB" main.c --boolector --external-smt2-solver ./$s.sh --verbosity 10 ) 2>&1 |
       grep -i -c 'error running\|signal\|status\|out of memory\|stderr\|SMT2 solver returned')
  echo "$s.sh at --verbosity 10: $n lines mentioning an error, signal, status, stderr or the solver's message"
done
cd /; rm -rf "$W"
