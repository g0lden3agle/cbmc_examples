int main(){ float f; int i; float g = f; int j = i;
  __CPROVER_assert((double)f == (double)g || f != f, "f2d"); __CPROVER_assert((float)i == (float)j, "i2f");
  __CPROVER_assert((int)(f * 0.5f) == (int)(g * 0.5f) || f != f || f > 1e9f || f < -1e9f, "f2i");
  return 0; }
