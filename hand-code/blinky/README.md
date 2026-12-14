# hand-code/blinky

Minimal, idiomatic ISO C99 / MISRA C:2012 / BARR-C:2018 hand-coded replacement for `../../mbd/blinky/generated`, formatted in `clang-format --style=Microsoft` and proven 100% bit-identical to the X2C generated model across all reachable states ($t \in [0, \infty)$).

## Design Notes
Rather than transcribing X2C's block diagram line-for-line, the controller reduces to 8 bytes of `static` state and zero lookup tables or bit-shifts:
- **LED blinker:** A 16-bit phase accumulator (`s_led_phase += 52` mod 65536) with `s_led_phase > 0x8000U` — mathematically proven by CBMC (`blinky_04_led_inductive`) to match X2C's 257-entry sine LUT, linear interpolation, amplitude scaling, and comparator across all 65,536 angles.
- **Relaxation oscillator:** A signed triangle-ramp accumulator (`s_osc_ramp`) bouncing between `±536870912` with a 1-tick output latch (`s_osc_next_out`) — proven by CBMC (`blinky_05_master_inductive`) to match X2C's `LoopBreaker` + `Negation` + `I_FiP16` + `AutoSwitch` for all $t \ge 0$.

## Files
- [blinky.h](blinky.h): Public external contract (`g_blinky_led_out`, `g_blinky_osc_out`, `blinky_init()`, `blinky_step()`).
- [blinky.c](blinky.c): Complete controller implementation.
- [Makefile](Makefile): Formatting, GCC (`-fanalyzer`), Clang, `clang-tidy`, and `cppcheck` MISRA C:2012 checks (`make check`).
