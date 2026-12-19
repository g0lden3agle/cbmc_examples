/* expected: VERIFICATION FAILED (distributivity does not hold for floats) */
float nondet_float(void);
int main(void)
{
  float k = nondet_float(), u = nondet_float(), v = nondet_float();
  __CPROVER_assume(k == k && u == u && v == v);
  __CPROVER_assert(k * (u + v) == k * u + k * v, "distributivity");
  return 0;
}
