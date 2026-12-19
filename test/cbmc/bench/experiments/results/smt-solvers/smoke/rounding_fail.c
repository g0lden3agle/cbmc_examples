int main(void)
{
  int rm;
  __CPROVER_assume(rm == 0 || rm == 3); // to nearest (even) or toward zero
  __CPROVER_rounding_mode = rm;
  float x, y;
  __CPROVER_assume(x == 0x1.001p0f && y == 0x1.001002p0f);
  float r = x * y; // nearest: 0x1.002004p0, toward zero: 0x1.002002p0
  __CPROVER_assert(r == 0x1.002004p0f, "one rounding mode only");
  return 0;
}
