int main(){ unsigned a, c; unsigned x = a, y = c;
  unsigned q1 = a / c, q2 = x / y;
  __CPROVER_assert(q1 == q2 || c != 0, "x/0 via different symbols (CBMC: nondet, must FAIL)");
  return 0; }
