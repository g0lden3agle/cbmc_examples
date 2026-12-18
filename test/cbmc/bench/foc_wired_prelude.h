#include <math.h>
#include <setjmp.h>
extern jmp_buf g_reject;
#define __CPROVER_assume(c) do { if (!(c)) longjmp(g_reject, 1); } while (0)
#define __CPROVER_isfinitef(x) isfinite(x)
