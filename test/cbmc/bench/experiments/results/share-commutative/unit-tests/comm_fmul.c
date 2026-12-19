// E4: float a*b against y*x, compared bit for bit (NaN payloads included), constant rounding mode (RNE).
// Expected with v6: SUCCESS (one shared circuit). Without the flag: a hard SAT problem (24-bit multipliers).
union fu { float f; unsigned u; };
int main(){ float a, b; float x = a, y = b;
  union fu p, q; p.f = a * b; q.f = y * x;
  __CPROVER_assert(p.u == q.u, "float mult, operands swapped, bitwise");
  return 0; }
