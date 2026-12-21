#include <assert.h>
#include <math.h>
float nondet_float(void);
int main(void)
{
  float x = nondet_float(), y = nondet_float();
  __CPROVER_assume(x == 1e30f && y == 1e30f);
  __CPROVER_rounding_mode = 4; /* ROUND_TO_AWAY */
  float r = x * y;
  assert(isinf(r)); /* IEEE 754-2008: roundTiesToAway is a to-nearest mode: overflow -> +inf */
  return 0;
}
