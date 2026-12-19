// E4, evidence for the float argument, run WITHOUT --share-float-ops: float_utilst::mul output bits do not
// depend on operand order, for every valid rounding mode, NaN included, on the 16-bit format (11-bit
// significand), small enough for SAT; float32 would need 24x24 multiplier equivalence.
union hu { _Float16 f; unsigned short u; };
extern int __CPROVER_rounding_mode;
int main(){ int rm; __CPROVER_assume(rm >= 0 && rm <= 4); __CPROVER_rounding_mode = rm;
  _Float16 a, b; union hu p, q; p.f = a * b; q.f = b * a;
  __CPROVER_assert(p.u == q.u, "float16 mult order-independent, bitwise, all rounding modes");
  return 0; }
