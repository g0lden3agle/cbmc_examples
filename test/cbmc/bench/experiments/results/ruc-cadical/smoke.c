int main(){unsigned a; __CPROVER_assume(a<10u); __CPROVER_assert(a*a<100u,"sq"); return 0;}
