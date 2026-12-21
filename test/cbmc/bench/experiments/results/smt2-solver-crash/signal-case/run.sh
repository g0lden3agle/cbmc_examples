#!/usr/bin/env bash
# Narrow issue "run() reports a child killed by a signal as exit status 0" (2026-12-19): evidence.
# Builds the prototype CBMC three ways and runs the same fake tools through each:
#   A  as is: src/util/run.cpp and src/solvers/smt2/ are develop 231236a902's (patch v6 does not touch them)
#   B  A + PR #8378's src changes (pr8378-src.diff, from ../github-search/raw/detail/pulls_8378_files.json, head
#      0d66e0b2d8), minus its `case CVC3:` / `case CVC4:` lines, which do not exist in 231236a902's solvert enum
#   C  B + the suggested run() fix (run-signal-fix.diff, written by this script): 128 + signal number, as shells do
# Then restores the three files from git (none of them is in patch v6), rebuilds and checks the v6 diff hash.
# Shares the prototype binary with the Ap/Ax/Ruc/Bzb configs: run only when "Running now" shows no use of it.
set -u
D=$(cd "$(dirname "$0")" && pwd)
P=$HOME/cbmc-bench/refine-congruence
CB=$P/bench-cadical/build/bin/cbmc
FILES="src/solvers/smt2/smt2_dec.cpp src/solvers/smt2/smt2_dec.h src/util/run.cpp"
V6=e0d9566c5c79
REALGCC=$(command -v gcc)

h=$(git -C "$P" diff | sha1sum | cut -c1-12)
echo "start $(date '+%F %T'); prototype diff $h (want $V6); files touched by v6 among ours: $(git -C "$P" diff --name-only -- $FILES | wc -l)"
[ "$h" = "$V6" ] || { echo "prototype is not at v6, stop"; exit 1; }

restore() {
  git -C "$P" checkout -- $FILES
  ninja -C "$P/bench-cadical/build" cbmc > "$D/build-restore.log" 2>&1; echo "restore build rc=$?"
  echo "prototype diff after restore: $(git -C "$P" diff | sha1sum | cut -c1-12) (want $V6)"
}
trap restore EXIT

W=$D/work; rm -rf "$W"; mkdir -p "$W/fakegcc-kill" "$W/fakegcc-exit"; cd "$W"
cat > main.c <<'C'
int main() { int x; __CPROVER_assert(x != 0, "x is non-zero"); return 0; }
C
# prog.c: the assertion is in check(), which the preprocessed text defines after the line with cut_here
cat > prog.c <<'C'
void check(int x);
int main() { int x; check(x); return 0; }
int cut_here;
void check(int x) { __CPROVER_assert(x != 0, "x is non-zero"); }
C
printf '#!/bin/sh\nkill -KILL $$\n' > kill9.sh
printf '#!/bin/sh\necho "terminate called after throwing an instance of '"'"'std::bad_alloc'"'"'" >&2\nkill -ABRT $$\n' > abort-msg.sh
printf '#!/bin/sh\necho "solver: out of memory" >&2\nexit 3\n' > fail.sh
for how in kill exit; do
  if [ $how = kill ]; then die='kill -KILL $$'; else die='exit 1'; fi
  cat > fakegcc-$how/gcc <<EOF
#!/bin/sh
# preprocesses prog.c only up to the line with cut_here, then $die; every other call goes to the real gcc
case "\$*" in
  *prog.c*) $REALGCC "\$@" | sed '/cut_here/,\$d'; $die ;;
  *) exec $REALGCC "\$@" ;;
esac
EOF
done
chmod +x ./*.sh fakegcc-*/gcc
grep -c 'case smt2_convt::solvert::CVC[34]:' "$D/pr8378-src.diff" > /dev/null

KEEP='SMT2 solver returned|error running|exit code|terminate|signal|preprocessing failed|no body|out of memory|^\*\* [0-9]+ of|^VERIFICATION|^\[main|^\[check'
cases() {  # $1 = build name
  for s in kill9 abort-msg fail; do
    ( ulimit -v 2000000; timeout 60 "$CB" main.c --boolector --external-smt2-solver ./$s.sh ) > "$D/$1-$s.log" 2>&1
    echo "== $1 solver $s.sh: exit $?"; grep -E "$KEEP" "$D/$1-$s.log" | sed 's/^/   /'
  done
  for g in kill exit real; do
    if [ $g = real ]; then path=$PATH; else path=$W/fakegcc-$g:$PATH; fi
    ( ulimit -v 2000000; PATH=$path timeout 60 "$CB" prog.c ) > "$D/$1-gcc-$g.log" 2>&1
    echo "== $1 preprocessor gcc-$g: exit $?"; grep -E "$KEEP" "$D/$1-gcc-$g.log" | sed 's/^/   /'
  done
}
build() {  # $1 = build name
  ninja -C "$P/bench-cadical/build" cbmc > "$D/build-$1.log" 2>&1; rc=$?
  echo "build $1 rc=$rc $(date '+%T'), $(grep -c 'warning:' "$D/build-$1.log") warnings"
  [ $rc = 0 ] || { tail -n 20 "$D/build-$1.log"; exit 1; }
}

echo; echo "##### A: develop 231236a902's run.cpp and smt2_dec"
cases A

echo; echo "##### B: A + PR #8378"
git -C "$P" apply "$D/pr8378-src.diff" || exit 1
sed -i '/case smt2_convt::solvert::CVC3:/d; /case smt2_convt::solvert::CVC4:/d' "$P/src/solvers/smt2/smt2_dec.cpp"
git -C "$P" diff -- src/solvers/smt2 > "$D/pr8378-as-applied.diff"
build B; cases B

echo; echo "##### C: B + run() fix"
n=$(grep -c '^      return WEXITSTATUS(status);$' "$P/src/util/run.cpp"); echo "WEXITSTATUS returns found: $n (want 2)"
[ "$n" = 2 ] || exit 1
sed -i 's/^      return WEXITSTATUS(status);$/      if(WIFSIGNALED(status))\n        return 128 + WTERMSIG(status); \/\/ as shells report it\n\n      return WEXITSTATUS(status);/' "$P/src/util/run.cpp"
git -C "$P" diff -- src/util/run.cpp > "$D/run-signal-fix.diff"
build C; cases C

echo; echo "end $(date '+%F %T')"
