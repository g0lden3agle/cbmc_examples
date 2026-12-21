#!/usr/bin/env bash
# Read-only search of diffblue/cbmc issues and pull requests (all states) for an existing report of
# pr-drafts/issue-smt2-solver-crash.md. Uses GitHub's public search API without authentication
# (limit 10 searches/minute, hence the sleep). Raw JSON responses go to raw/NN.json, one table line per hit to stdout.
set -euo pipefail
cd "$(dirname "$0")"
queries=(
  '"external-smt2-solver"'
  'external smt2 solver'
  '"VERIFICATION ERROR" smt2'
  '"VERIFICATION ERROR" solver'
  'smt2 solver crash'
  'smt2 solver killed'
  'smt2 solver stderr'
  'smt solver exit code'
  '"error running SMT2 solver"'
  'WEXITSTATUS'
  'WIFEXITED'
  'smt2_dec'
  'smt2 read_result'
  'bitwuzla'
  'boolector crash'
  'z3 crash'
  'z3 segfault'
  'cvc5 crash'
  'smt2 "out of memory"'
  'bad_alloc'
  'run.cpp signal'
  'solver "no result"'
)
echo "# search run $(date '+%F %T %Z'), ${#queries[@]} queries, repo:diffblue/cbmc, issues and PRs, all states"
i=0
for q in "${queries[@]}"; do
  i=$((i+1)); n=$(printf '%02d' "$i")
  url=$(python3 -I -c 'import sys,urllib.parse; print("https://api.github.com/search/issues?per_page=100&q="+urllib.parse.quote("repo:diffblue/cbmc "+sys.argv[1]))' "$q")
  code=$(curl -sS -o "raw/$n.json" -w '%{http_code}' -H 'Accept: application/vnd.github+json' "$url")
  python3 -I - "raw/$n.json" "$n" "$q" "$code" <<'PY'
import json, sys
path, n, q, code = sys.argv[1:]
d = json.load(open(path))
if code != "200":
    print(f"## {n} {q}: HTTP {code}: {d.get('message')}"); sys.exit()
items = d["items"]
print(f"## {n} {q}: total_count={d['total_count']} incomplete={d['incomplete_results']} returned={len(items)}")
for it in items:
    kind = "PR" if "pull_request" in it else "issue"
    print(f"{n}\t#{it['number']}\t{kind}\t{it['state']}\t{it['created_at'][:10]}\t{it['title']}")
PY
  sleep 7
done
