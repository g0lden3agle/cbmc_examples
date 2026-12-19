/* X5 trace driver: a copy of bench/foc_wired_native.c (same generator, same edge-value mix) that records every
 * nondet draw (in: columns) and, for every trial NOT rejected by an assumption, one CSV row with every value recorded
 * through tr_rec() during the trial (hand: and model: columns from the wrappers and from trace_post_dump()).
 * Usage: native <accepted rows> <out.csv> [max trials] */
#include <math.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "trace_rt.h"

/* ---------------- recorder ---------------- */
#define TR_MAXCOL 4096
#define TR_HASH 8192
typedef struct
{
    char *key; /* tag@site/slot (no occurrence) */
    int col[16]; /* column id per occurrence (1-based occurrence), -1 unset */
    long stamp;  /* trial of the last count */
    int count;
} tr_ent_t;
static tr_ent_t tr_tab[TR_HASH];
static char *tr_names[TR_MAXCOL];
static int tr_ncol;
static long tr_trial;
static int64_t tr_val[TR_MAXCOL];
static long tr_have[TR_MAXCOL];
static int tr_drawn; /* nondet draws in this trial */
/* accepted rows: compact (col, value) pairs */
static int32_t *tr_rcol;
static int64_t *tr_rval;
static size_t tr_rn, tr_rcap;
static size_t *tr_rowstart;
static long tr_nrows;

static unsigned tr_hash(const char *s)
{
    unsigned h = 2166136261u;
    while (*s)
        h = (h ^ (unsigned char)*s++) * 16777619u;
    return h;
}

void tr_rec(const char *tag, const void *site, const char *slot, int64_t v)
{
    char key[256];
    unsigned h;
    tr_ent_t *e;
    int occ;

    if (site)
        snprintf(key, sizeof key, "%s@%p/%s", tag, site, slot);
    else
        snprintf(key, sizeof key, "%s/%s", tag, slot);
    h = tr_hash(key) & (TR_HASH - 1);
    while (tr_tab[h].key && strcmp(tr_tab[h].key, key) != 0)
        h = (h + 1) & (TR_HASH - 1);
    e = &tr_tab[h];
    if (!e->key)
    {
        e->key = strdup(key);
        for (int i = 0; i < 16; i++)
            e->col[i] = -1;
        e->stamp = -1;
    }
    if (e->stamp != tr_trial)
    {
        e->stamp = tr_trial;
        e->count = 0;
    }
    occ = e->count++;
    if (occ >= 16)
    {
        fprintf(stderr, "x5: more than 16 occurrences of %s in one trial\n", key);
        exit(3);
    }
    if (e->col[occ] < 0)
    {
        char name[300];
        if (tr_ncol >= TR_MAXCOL)
        {
            fprintf(stderr, "x5: too many columns\n");
            exit(3);
        }
        if (occ == 0)
            snprintf(name, sizeof name, "%s", key);
        else
            snprintf(name, sizeof name, "%s#%d", key, occ + 1);
        tr_names[tr_ncol] = strdup(name);
        e->col[occ] = tr_ncol++;
    }
    tr_val[e->col[occ]] = v;
    tr_have[e->col[occ]] = tr_trial;
}

static void tr_accept(void)
{
    if (!tr_rowstart || (tr_nrows % 1024) == 0)
        tr_rowstart = realloc(tr_rowstart, (size_t)(tr_nrows + 1025) * sizeof *tr_rowstart);
    tr_rowstart[tr_nrows++] = tr_rn;
    for (int c = 0; c < tr_ncol; c++)
    {
        if (tr_have[c] != tr_trial)
            continue;
        if (tr_rn == tr_rcap)
        {
            tr_rcap = tr_rcap ? 2 * tr_rcap : (1u << 20);
            tr_rcol = realloc(tr_rcol, tr_rcap * sizeof *tr_rcol);
            tr_rval = realloc(tr_rval, tr_rcap * sizeof *tr_rval);
        }
        tr_rcol[tr_rn] = c;
        tr_rval[tr_rn++] = tr_val[c];
    }
    tr_rowstart[tr_nrows] = tr_rn;
}

static void tr_write(const char *path)
{
    FILE *f = fopen(path, "w");
    int64_t *row = malloc((size_t)tr_ncol * sizeof *row);
    char *has = malloc((size_t)tr_ncol);

    if (!f)
    {
        perror(path);
        exit(3);
    }
    for (int c = 0; c < tr_ncol; c++)
        fprintf(f, "%s%s", c ? "," : "", tr_names[c]);
    fputc('\n', f);
    for (long r = 0; r < tr_nrows; r++)
    {
        memset(has, 0, (size_t)tr_ncol);
        for (size_t k = tr_rowstart[r]; k < tr_rowstart[r + 1]; k++)
        {
            has[tr_rcol[k]] = 1;
            row[tr_rcol[k]] = tr_rval[k];
        }
        for (int c = 0; c < tr_ncol; c++)
        {
            if (c)
                fputc(',', f);
            if (has[c])
                fprintf(f, "%lld", (long long)row[c]);
        }
        fputc('\n', f);
    }
    fclose(f);
}

/* ---------------- nondet (copied from bench/foc_wired_native.c), recorded ---------------- */
static void tr_in(const char *type, int64_t v)
{
    char tag[64];
    snprintf(tag, sizeof tag, "in:d%02d_%s", tr_drawn++, type);
    /* the tag string must outlive the call: tr_rec copies the key, so a stack buffer is fine */
    tr_rec(tag, NULL, "v", v);
}

static uint64_t rs = 88172645463325252ULL;
static uint64_t rnd(void)
{
    rs ^= rs << 13;
    rs ^= rs >> 7;
    rs ^= rs << 17;
    return rs;
}
static const int32_t EDGE[] = {0, 1, -1, 2, INT32_MAX, -INT32_MAX, INT32_MIN, 1288490189, 1288490188, 1288490190,
                               -1288490189, 1073741824, -1073741824, 1518500249, 0x7fff0000, 0x00010000};
static int32_t raw_int32(void)
{
    const uint64_t r = rnd();
    if ((r & 3U) == 0U)
        return EDGE[(r >> 8) % (sizeof EDGE / sizeof EDGE[0])];
    if ((r & 3U) == 1U)
        return (int32_t)((int64_t)(r >> 16) % 3000000000LL - 1500000000LL) / (1 << ((r >> 4) & 15U));
    return (int32_t)(r >> 32);
}
int32_t nondet_int32(void)
{
    const int32_t v = raw_int32();
    tr_in("int32", v);
    return v;
}
int64_t nondet_int64(void)
{
    const uint64_t r = rnd();
    int64_t v;
    if ((r & 7U) == 0U)
        v = (int64_t)raw_int32() * (int64_t)raw_int32();
    else if ((r & 7U) == 1U)
        v = (int64_t)raw_int32();
    else
        v = (int64_t)rnd();
    tr_in("int64", v);
    return v;
}
uint32_t nondet_uint32(void)
{
    const uint32_t v = (uint32_t)rnd();
    tr_in("uint32", v);
    return v;
}
uint8_t nondet_uint8(void)
{
    const uint8_t v = (uint8_t)rnd();
    tr_in("uint8", v);
    return v;
}
_Bool nondet_bool(void)
{
    const _Bool v = (rnd() >> 20) & 1U;
    tr_in("bool", v);
    return v;
}
float nondet_float(void)
{
    const uint64_t r = rnd();
    float v;
    if ((r & 3U) == 0U)
    {
        const float e[] = {0.0f, -0.0f, 0.6f, -0.6f, 0.95f, 1.0f, -1.0f, 12.0f, 19.0f, 20.0f, 1e-30f, 1e30f, 0.1f};
        v = e[(r >> 8) % (sizeof e / sizeof e[0])];
    }
    else
        v = (float)((double)(int32_t)(r >> 32) / 2147483648.0 * 30.0);
    tr_in("float_bits", tr_fbits(v));
    return v;
}

jmp_buf g_reject;

int main(int argc, char **argv)
{
    extern void harness(void);
    extern void trace_post_dump(void);
    const long want = (argc > 1) ? atol(argv[1]) : 10000;
    const char *out = (argc > 2) ? argv[2] : "trace.csv";
    const long cap = (argc > 3) ? atol(argv[3]) : 100000000L;
    long n = 0;

    while (tr_nrows < want && n < cap)
    {
        tr_trial = ++n;
        tr_drawn = 0;
        if (setjmp(g_reject) == 0)
        {
            harness();
            trace_post_dump();
            tr_accept();
        }
    }
    tr_write(out);
    printf("x5 trace: %ld trials, %ld not rejected by assumptions (rows), %d columns, no assertion failure\n", n,
           tr_nrows, tr_ncol);
    return 0;
}
