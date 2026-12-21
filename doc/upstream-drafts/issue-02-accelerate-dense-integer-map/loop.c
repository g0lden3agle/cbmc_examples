#include <assert.h>
#include <stdint.h>
void harness(void)
{
  uint32_t phase = 0U, t = 0U;
  while(phase <= 32768U)
  {
    phase = phase + 52U;
    t++;
  }
  assert(t <= 631U);
}
