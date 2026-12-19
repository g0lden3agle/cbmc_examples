// E4: integer + with swapped operands (easy for SAT either way; checks the sharing statistics).
int main(){ unsigned a, b; unsigned x = a, y = b;
  __CPROVER_assert(a + b == y + x, "int plus, operands swapped");
  return 0; }
