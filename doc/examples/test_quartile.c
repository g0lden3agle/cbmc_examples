#include <assert.h>
#include "quartile.h"

/* this is the norm -- arrange, act, assert -- one input */
void test_traditional_unit_test_1st_quartile(void)
{
    int x = 1;
    int result = quartile(x);
    assert(result == 1);
}

/* this just remove the "arrange" initializer to allow cbmc to do it 
 * cbmc will assume it is all possible inputs
 * that means this is now an example of a FAILING test because obviously we
 * don't just return 1 for every possible input
 */
void test_uninitialized_unit_test_1st_quartile(void)
{
    int x;
    int result = quartile(x);
    assert(result == 1);
}

/* how sick is this? Test every input in the range! */
void test_constrained_uninitialized_unit_test_1st_quartile(void)
{
    int x;
    __CPROVER_assume(QUARTILE_1); /* here we constrain the cbmc range */
    int result = quartile(x);
    assert(result == 1);
}

/* 2nd quartile test */
void test_constrained_uninitialized_unit_test_2nd_quartile(void)
{
    int x;
    __CPROVER_assume(QUARTILE_2); /* here we constrain the cbmc range */
    int result = quartile(x);
    assert(result == 2);
}

/* 3rd quartile test */
void test_constrained_uninitialized_unit_test_3rd_quartile(void)
{
    int x;
    __CPROVER_assume(QUARTILE_3); /* here we constrain the cbmc range */
    int result = quartile(x);
    assert(result == 3);
}

/* 4th quartile test */
void test_constrained_uninitialized_unit_test_4th_quartile(void)
{
    int x;
    __CPROVER_assume(QUARTILE_4); /* here we constrain the cbmc range */
    int result = quartile(x);
    assert(result == 4);
}

/* out of bounds */
void test_constrained_uninitialized_unit_test_out_of_bounds(void)
{
    int x;
    __CPROVER_assume(OUT_OF_BOUNDS); /* here we constrain the cbmc range */
    int result = quartile(x);
    assert(result == 0);
}

void test_no_gaps_in_test_cases(void)
{
    int x;
    assert( (QUARTILE_1 +
           QUARTILE_2 +
           QUARTILE_3 +
           QUARTILE_4 +
           // QUARTILE_4_MISSED_99 +
           OUT_OF_BOUNDS) == 1 );
}

int main(void)
{
    test_traditional_unit_test_1st_quartile();
    test_uninitialized_unit_test_1st_quartile();
    test_constrained_uninitialized_unit_test_1st_quartile();
    test_constrained_uninitialized_unit_test_2nd_quartile();
    test_constrained_uninitialized_unit_test_3rd_quartile();
    test_constrained_uninitialized_unit_test_4th_quartile();
    test_constrained_uninitialized_unit_test_out_of_bounds();
    test_no_gaps_in_test_cases();

    return 0;
}
