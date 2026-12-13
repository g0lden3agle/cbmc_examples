#ifndef QUARTILE_H
#define QUARTILE_H

#define QUARTILE_1 (0 <= x && x < 25)
#define QUARTILE_2 (25 <= x && x < 50)
#define QUARTILE_3 (50 <= x && x < 75)
#define QUARTILE_4 (75 <= x && x <= 99)
#define QUARTILE_4_MISSED_99 (75 <= x && x < 99)
#define OUT_OF_BOUNDS (0 > x || x > 99)

/* input: integer value
 *
 * returns: integer representing the quartile (1-4 inclusive) of an integer in the inclusive range of
 * 0 to 99, and returns 0 otherwise */
int quartile(int x);

/* endif for ifndef QUARTILE_H */
#endif
