#!/usr/bin/env bash
# E3 (overnight 2026-12-18): the whole regression/cbmc CORE suite under default, --share-float-ops and
# --share-float-ops --sat-solver cadical (PR1b readiness; the earlier differential covered 87 tests in 70 dirs).
# Three chunks so a crash or a kill loses at most one chunk (diff_regression.py writes its JSON at the end).
# 2026-12-18 20:40 (overnight agent): added --include-tagged-core --exclude-tag smt-backend, so the selection matches
# regression/cbmc's default `make test` (all CORE tests except tag smt-backend): 1007 tests instead of the 767 untagged
# ones (the tool's default skipped every 'CORE <tags>' test). Tests whose arguments pick another solver/mode stay skipped.
R=$HOME/cbmc-dyadic-upstream/results/share-regression-full
set -u
UP=$HOME/cbmc-dyadic-upstream
export TMPDIR=$HOME/cbmc-bench/tmp-smt2; mkdir -p "$TMPDIR"   # /tmp is a RAM tmpfs; SMT runs write big files
B=$HOME/cbmc_examples/test/cbmc/bench; cd "$B"
PROTO=$HOME/cbmc-bench/refine-congruence
echo "start $(date "+%F %H:%M") cbmc_examples $(git rev-parse --short HEAD), prototype diff sha1 $(git -C $PROTO diff | sha1sum | cut -c1-12)"
CB=$PROTO/bench-cadical/build/bin/cbmc
for chunk in a-f g-o rest; do
  case $chunk in a-f) rx='^[a-f]';; g-o) rx='^[g-o]';; rest) rx='^[^a-o]';; esac
  echo "chunk $chunk start $(date '+%F %H:%M')"
  python3 "$UP/tools/diff_regression.py" --cbmc "$CB" --root "$PROTO/regression/cbmc" --dirs-regex "$rx" \
    --variant default= --variant share=--share-float-ops --variant share-cad="--share-float-ops --sat-solver cadical" \
    --include-tagged-core --exclude-tag smt-backend \
    -t 60 -j 2 -o "$R/regression-$chunk.json" > "$R/regression-$chunk.out" 2>&1
  # 2026-12-18 22:10 (overnight agent): the counts are under d['summary'] (the first run printed KeyError here; data fine)
  python3 -c "import json,sys;d=json.load(open(sys.argv[1]))['summary'];print('tests',d['tests'],'disagreements',len(d['verdict_disagreements']),'unexpected',len(d['unexpected_vs_desc']),{k:(v['pass_as_expected'],v['timeouts']) for k,v in d['per_variant'].items()})" "$R/regression-$chunk.json"
done
echo "end $(date '+%F %H:%M')"
