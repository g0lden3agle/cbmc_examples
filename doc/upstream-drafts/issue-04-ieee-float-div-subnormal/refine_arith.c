// Same quotient computed symbolically: --refine-arithmetic checks its
// abstraction against ieee_floatt::operator/= and so disagrees with the
// (correct) bit-level divider.
#include <assert.h>

int main()
{
  float g, h;
  __CPROVER_assume(g == 0x1p-149f);
  __CPROVER_assume(h == 0x1.8p-126f);
  float r = g / h;
  assert(r == 0x1.555556p-24f);
  return 0;
}
