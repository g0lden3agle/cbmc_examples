// Constant folding of a division with a subnormal dividend.
// 0x1p-149f / 0x1.8p-126f = 2^-23 / 3 * 2 = 0x1.5555...p-24, which
// rounds (to nearest even) to 0x1.555556p-24f.
#include <assert.h>

int main()
{
  const float r = 0x1p-149f / 0x1.8p-126f;
  assert(r == 0x1.555556p-24f);
  return 0;
}
