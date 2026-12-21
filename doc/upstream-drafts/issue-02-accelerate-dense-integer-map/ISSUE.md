# Draft issue: `goto-instrument --accelerate` crashes on a one-variable counting loop

*Draft for diffblue/cbmc, 2026-12-19. Not filed. Not searched for duplicates (no network access used). Lower priority than issue 01; acceleration is rarely used.*

## Title

`goto-instrument --accelerate`: invariant violation "keys for use in dense_integer_mapt must be unique"

## Reproducer

[nco_nowrap_first_toggle.c](nco_nowrap_first_toggle.c) needs `blinky.h` for two constants; self-contained version:

```c
#include <assert.h>
#include <stdint.h>
void harness(void)
{
  uint32_t phase = 0U, t = 0U;
  while(phase <= 32768U)
  {
    phase = phase + 52U;
    t++;
  }
  assert(t <= 631U);
}
```

```
$ goto-cc --function harness -o a.goto loop.c
$ goto-instrument --accelerate a.goto b.goto
...
Invariant check failed
File: ../src/util/dense_integer_map.h:246 function: setup_for_keys
Condition: seen_keys.insert(integer_key).second
Reason: keys for use in dense_integer_mapt must be unique
```

The self-contained version ([loop.c](loop.c)) crashes with this invariant in the cbmc 6.6.0 Ubuntu package and in a 6.11.0-based fork (fork b9dcf50190 = 6.11.0 + 363 develop commits + dyadic refinement; the fork does not touch acceleration). Not run on develop tip, which has no goto-instrument build on this machine. **Before filing: rerun on a develop build.**

A variant with a `uint16_t` phase and `& 0xFFFF` does not crash on the fork but inserts no accelerator (only overflow bookkeeping), so the loop is not accelerated; on 6.6.0 it crashes the same way.

## Context

Found in experiment X7 (`~/cbmc_examples/test/cbmc/bench/experiments/results/x7-acceleration/README.md`).
