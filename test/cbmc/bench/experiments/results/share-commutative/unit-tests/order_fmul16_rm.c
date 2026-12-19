// E4 follow-up (2026-12-19): as order_fmul16.c, but with the rounding mode fixed at compile time (-D RM=0..4),
// one SAT problem per mode instead of one with a nondeterministic mode. Run WITHOUT --share-float-ops.
union hu { _Float16 f; unsigned short u; };
extern int __CPROVER_rounding_mode;
int main(){ __CPROVER_rounding_mode = RM;
  _Float16 a, b; union hu p, q; p.f = a * b; q.f = b * a;
  __CPROVER_assert(p.u == q.u, "float16 mult order-independent, bitwise, one rounding mode");
  return 0; }
