// E4 soundness control: non-commutative operations must not be normalised. Both properties must FAIL
// with and without --share-float-ops.
union fu { float f; unsigned u; };
int main(){ int a, b; int x = a, y = b;
  __CPROVER_assert(a - b == y - x, "int minus, operands swapped (must FAIL)");
  float c, d; float u = c, v = d; union fu p, q; p.f = c / d; q.f = v / u;
  __CPROVER_assert(p.u == q.u, "float div, operands swapped (must FAIL)");
  return 0; }
