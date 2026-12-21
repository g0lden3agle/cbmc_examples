#!/usr/bin/env bash
# Follow-up to run.sh: the killed preprocessor (work/fakegcc-kill) with --no-standard-checks, which turns off the
# no-body check that made run.sh's case A fail. Binary: prototype at v6, whose run.cpp is develop 231236a902's
# (that is, build A of run.sh). Also with the real gcc as a control.
set -u
D=$(cd "$(dirname "$0")" && pwd); CB=$HOME/cbmc-bench/refine-congruence/bench-cadical/build/bin/cbmc
echo "prototype diff $(git -C $HOME/cbmc-bench/refine-congruence diff | sha1sum | cut -c1-12)"
cd "$D/work"
for g in kill real; do
  if [ $g = real ]; then path=$PATH; else path=$D/work/fakegcc-$g:$PATH; fi
  ( ulimit -v 2000000; PATH=$path timeout 60 "$CB" prog.c --no-standard-checks ) > "$D/A-gcc-$g-nsc.log" 2>&1
  echo "== A preprocessor gcc-$g, --no-standard-checks: exit $?"
  grep -E 'preprocessing failed|no body|^\*\* [0-9]+ of|^VERIFICATION|^\[' "$D/A-gcc-$g-nsc.log" | sed 's/^/   /'
done
