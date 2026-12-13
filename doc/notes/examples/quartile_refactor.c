#include "quartile.h"

/* this is my refactor of the quartile function
 *
 * In a git repo under active development, you don't even need two .c files!
 * a Makefile can pull the old version with `git show HEAD:quartile.c` and prove 
 * your working-tree refactor is equivalent to the last commit.
 *
 * Think of the possibilities!!! OH MY!!!
 */
int quartile(int x)
{
    if (QUARTILE_1)
    {
        return 1;
    }
    else if (QUARTILE_2)
    {
        return 2;
    }
    else if (QUARTILE_3)
    {
        return 3; 
    }
    else if (QUARTILE_4)
    {
        return 4;
    }
    else
    {
        return 0;
    }

}
