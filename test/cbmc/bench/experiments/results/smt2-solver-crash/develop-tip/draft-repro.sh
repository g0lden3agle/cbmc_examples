cat > prog.c <<'EOF'
void check(int x);
int main() { int x; check(x); return 0; }
int cut_here;
void check(int x) { __CPROVER_assert(x != 0, "x is non-zero"); }
EOF
mkdir fakegcc
cat > fakegcc/gcc <<'EOF'
#!/bin/sh
# preprocesses prog.c only up to the line with cut_here, then is killed; every other call goes to the real gcc
case "$*" in
  *prog.c*) /usr/bin/gcc "$@" | sed '/cut_here/,$d'; kill -KILL $$ ;;
  *) exec /usr/bin/gcc "$@" ;;
esac
EOF
chmod +x fakegcc/gcc
cbmc prog.c --no-standard-checks                            # VERIFICATION FAILED, exit 10 (correct)
PATH=$PWD/fakegcc:$PATH cbmc prog.c --no-standard-checks    # VERIFICATION SUCCESSFUL, exit 0
