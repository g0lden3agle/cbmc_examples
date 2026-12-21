#include <assert.h>
#include <fenv.h>
#include <math.h>
int main(void)
{
  float x = 1e30f, y = 1e30f;
  __CPROVER_rounding_mode = 4; /* ROUND_TO_AWAY in CBMC's encoding (ieee_floatt::ROUND_TO_AWAY) */
  float r = x * y;
  assert(isinf(r)); /* IEEE 754-2008: roundTiesToAway is a to-nearest mode, overflow -> +inf */
  return 0;
}
