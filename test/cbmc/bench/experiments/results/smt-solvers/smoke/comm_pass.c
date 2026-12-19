/* expected: VERIFICATION SUCCESSFUL (float multiplication is commutative, NaN-aware) */
float nondet_float(void);
int main(void)
{
  float x = nondet_float(), y = nondet_float();
  float a = x * y, b = y * x;
  __CPROVER_assert(a == b || (a != a && b != b), "x*y == y*x");
  return 0;
}
