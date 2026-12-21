#!/usr/bin/env bash
# Rerun of ../signal-case on the current develop tip, in a clone made for this on 2026-12-19:
#   ~/cbmc-bench/develop-tip (git clone --single-branch --branch develop of github.com/diffblue/cbmc).
# Builds cbmc there (Release, WITH_JBMC=OFF like the other bench builds (no Maven here), ninja -j2, ccache) three ways, as ../signal-case/run.sh did on 231236a902:
#   A develop as is; B A + PR #8378's src changes (../signal-case/pr8378-src.diff, head 0d66e0b2d8, minus the
#   CVC3/CVC4 cases develop lacks); C B + the run() fix (128 + WTERMSIG).
# Same fake tools (copied from ../signal-case/work); here the --no-standard-checks preprocessor cases run on every
# build. Then restores the three files, rebuilds A and runs the draft's shell block verbatim
# (extracted from pr-drafts/issue-smt2-solver-crash.md now).
set -u
D=$(cd "$(dirname "$0")" && pwd)
P=$HOME/cbmc-bench/develop-tip
B=$P/build
CB=$B/bin/cbmc
S=$D/../signal-case
FILES="src/solvers/smt2/smt2_dec.cpp src/solvers/smt2/smt2_dec.h src/util/run.cpp"

echo "start $(date '+%F %T'); develop-tip HEAD $(git -C "$P" rev-parse --short=10 HEAD) ($(git -C "$P" log -1 --format=%cs)); modified tracked files: $(git -C "$P" status --porcelain --untracked-files=no | wc -l)"
[ -z "$(git -C "$P" status --porcelain --untracked-files=no)" ] || { echo "clone not clean, stop"; exit 1; }

build() {  # $1 = build name
  ninja -C "$B" -j2 cbmc > "$D/build-$1.log" 2>&1; rc=$?
  echo "build $1 rc=$rc $(date '+%T'), $(grep -c 'warning:' "$D/build-$1.log") warnings"
  [ $rc = 0 ] || { tail -n 20 "$D/build-$1.log"; exit 1; }
}
trap 'git -C "$P" checkout -- $FILES' EXIT

if [ ! -f "$B/build.ninja" ]; then
  cmake -S "$P" -B "$B" -G Ninja -DCMAKE_BUILD_TYPE=Release -DWITH_JBMC=OFF -DCMAKE_CXX_COMPILER_LAUNCHER=ccache > "$D/cmake.log" 2>&1 ||
    { echo "cmake failed"; tail -n 20 "$D/cmake.log"; exit 1; }
fi
echo; echo "##### A: develop $(git -C "$P" rev-parse --short=10 HEAD) as is"
build A
"$CB" --version

W=$D/work; rm -rf "$W"; cp -r "$S/work" "$W"; cd "$W"
KEEP='SMT2 solver returned|error running|exit code|terminate|signal|preprocessing failed|no body|out of memory|^\*\* [0-9]+ of|^VERIFICATION|^\[main|^\[check'
cases() {  # $1 = build name
  for s in kill9 abort-msg fail; do
    ( ulimit -v 2000000; timeout 60 "$CB" main.c --boolector --external-smt2-solver ./$s.sh ) > "$D/$1-$s.log" 2>&1
    echo "== $1 solver $s.sh: exit $?"; grep -E "$KEEP" "$D/$1-$s.log" | sed 's/^/   /'
  done
  for g in kill exit real kill-nsc real-nsc; do
    case $g in real*) path=$PATH ;; *) path=$W/fakegcc-${g%-nsc}:$PATH ;; esac
    case $g in *-nsc) extra=--no-standard-checks ;; *) extra= ;; esac
    ( ulimit -v 2000000; PATH=$path timeout 60 "$CB" prog.c $extra ) > "$D/$1-gcc-$g.log" 2>&1
    echo "== $1 preprocessor gcc-$g${extra:+ ($extra)}: exit $?"; grep -E "$KEEP" "$D/$1-gcc-$g.log" | sed 's/^/   /'
  done
}
cases A

echo; echo "##### B: A + PR #8378"
git -C "$P" apply "$S/pr8378-src.diff" || exit 1
sed -i '/case smt2_convt::solvert::CVC3:/d; /case smt2_convt::solvert::CVC4:/d' "$P/src/solvers/smt2/smt2_dec.cpp"
git -C "$P" diff -- src/solvers/smt2 > "$D/pr8378-as-applied.diff"
build B; cases B

echo; echo "##### C: B + run() fix"
n=$(grep -c '^      return WEXITSTATUS(status);$' "$P/src/util/run.cpp"); echo "WEXITSTATUS returns found: $n (want 2)"
[ "$n" = 2 ] || exit 1
sed -i 's/^      return WEXITSTATUS(status);$/      if(WIFSIGNALED(status))\n        return 128 + WTERMSIG(status); \/\/ as shells report it\n\n      return WEXITSTATUS(status);/' "$P/src/util/run.cpp"
git -C "$P" diff -- src/util/run.cpp > "$D/run-signal-fix.diff"
build C; cases C

echo; echo "##### restore develop, rebuild, run the draft's shell block verbatim"
git -C "$P" checkout -- $FILES
echo "modified tracked files after restore: $(git -C "$P" status --porcelain --untracked-files=no | wc -l)"
build A2
awk '/^```sh$/{f=1;next} /^```$/{f=0} f' "$D/../../../pr-drafts/issue-smt2-solver-crash.md" > "$D/draft-repro.sh"
R=$(mktemp -d); mkdir "$R/bin"; ln -s "$CB" "$R/bin/cbmc"; cd "$R"
PATH=$R/bin:$PATH bash -c "ulimit -v 2000000; $(sed 's/^\(.*cbmc prog.c[^#]*\)#.*$/\1; echo "exit \$?"/' "$D/draft-repro.sh")" > "$D/draft-repro.log" 2>&1
grep -E '^VERIFICATION|^exit|^\[|preprocessing failed' "$D/draft-repro.log"
cd /; rm -rf "$R"
echo; echo "end $(date '+%F %T')"
