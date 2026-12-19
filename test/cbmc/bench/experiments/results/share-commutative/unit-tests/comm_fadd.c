// E4: float a+b against y+x, bit for bit, constant rounding mode (RNE).
union fu { float f; unsigned u; };
int main(){ float a, b; float x = a, y = b;
  union fu p, q; p.f = a + b; q.f = y + x;
  __CPROVER_assert(p.u == q.u, "float add, operands swapped, bitwise");
  return 0; }
