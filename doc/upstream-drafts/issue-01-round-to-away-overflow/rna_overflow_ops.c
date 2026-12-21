#include <assert.h>
#include <math.h>
float nondet_float(void);
int main(void)
{
  float x = nondet_float(), y = nondet_float();
  __CPROVER_assume(x == 3e38f && y == 3e38f);
  __CPROVER_rounding_mode = 4; /* ROUND_TO_AWAY */
  assert(isinf(x + y));
  assert(isinf(x * y));
  assert(isinf(x / (1.0f / y)));
  return 0;
}
