// E4: integer a*b against y*x with x = a, y = b (different SSA symbols, operands swapped).
// Expected: TO at 60 s without --share-float-ops (multiplier commutativity is hard for SAT),
// SUCCESS with v6 (sorted operands share one multiplier); v5 keys on operand order, so TO there too.
int main(){ int a, b; int x = a, y = b;
  __CPROVER_assert(a * b == y * x, "int mult, operands swapped");
  return 0; }
