// E4, evidence for the float argument, run WITHOUT --share-float-ops (upstream circuits, no sharing):
// float_utilst::add_sub output bits do not depend on operand order, for every valid rounding mode, NaN included.
union fu { float f; unsigned u; };
union du { double f; unsigned long long u; };
extern int __CPROVER_rounding_mode;
int main(){ int rm; __CPROVER_assume(rm >= 0 && rm <= 4); __CPROVER_rounding_mode = rm;
  float a, b; union fu p, q; p.f = a + b; q.f = b + a;
  __CPROVER_assert(p.u == q.u, "float32 add order-independent, bitwise, all rounding modes");
  double c, d; union du r, s; r.f = c + d; s.f = d + c;
  __CPROVER_assert(r.u == s.u, "float64 add order-independent, bitwise, all rounding modes");
  return 0; }
