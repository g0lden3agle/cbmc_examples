#include <assert.h>

int quartile_orig(int x);
int quartile_new(int x);

int main(void)
{
    int x;
    assert(quartile_orig(x) == quartile_new(x));
    return 0;
}
