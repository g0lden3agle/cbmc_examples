int main(){ int a, b; int x = a, y = b;
  __CPROVER_assert(a * b == x * y, "mult");
  __CPROVER_assert(a / 7 == x / 7, "div by constant");
  __CPROVER_assert((a << (b & 7)) == (x << (y & 7)), "shl");
  return 0; }
