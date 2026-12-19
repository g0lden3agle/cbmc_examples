/* X5 trace recorder API (bench/theory/x5). One CSV column per (tag, call site, slot, occurrence in the trial). */
#ifndef X5_TRACE_RT_H
#define X5_TRACE_RT_H
#include <stdint.h>
#include <string.h>

/* tag: "hand:q31_mul", "model:spark.ba_c", "in:int32"; site: return address of a wrapped hand call (NULL otherwise);
 * slot: "ret", "a", "wide", ... */
void tr_rec(const char *tag, const void *site, const char *slot, int64_t v);

static inline int64_t tr_fbits(float f)
{
    uint32_t u;
    memcpy(&u, &f, sizeof u);
    return (int64_t)(int32_t)u;
}
#endif
