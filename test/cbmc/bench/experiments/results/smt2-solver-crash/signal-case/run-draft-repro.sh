#!/usr/bin/env bash
# Runs draft-repro.sh, the shell block of pr-drafts/issue-smt2-solver-crash.md (v2) extracted verbatim, in a fresh
# directory, with `cbmc` = the prototype at v6 (run.cpp and c_preprocess are develop 231236a902's) on PATH.
set -u
D=$(cd "$(dirname "$0")" && pwd); W=$(mktemp -d)
mkdir "$W/bin"; ln -s "$HOME/cbmc-bench/refine-congruence/bench-cadical/build/bin/cbmc" "$W/bin/cbmc"
echo "prototype diff $(git -C $HOME/cbmc-bench/refine-congruence diff | sha1sum | cut -c1-12)"
cd "$W"
# each cbmc line of the block, with its exit status
PATH=$W/bin:$PATH bash -c "ulimit -v 2000000; $(sed 's/^\(.*cbmc prog.c[^#]*\)#.*$/\1; echo "exit \$?"/' "$D/draft-repro.sh")" 2>&1 |
  grep -E '^VERIFICATION|^exit|^\[|preprocessing failed'
cd /; rm -rf "$W"
