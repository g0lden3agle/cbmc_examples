# hand-code/blinky

ISO C99 / MISRA C:2012 / BARR-C:2018 hand-coded refactor of `../../mbd/blinky/generated`, formatted in `clang-format --style=Microsoft` and proven 100% bit-identical to the X2C generated model across all reachable states ($t \in [0, \infty)$).

## Module Layout
- [blinky.h](blinky.h): Public external contract (`g_blinky_led_out`, `g_blinky_osc_out`, `blinky_init()`, `blinky_step()`).
- [blinky.c](blinky.c): Periodic LED sine-comparator and Q30/Q15 Schmitt-trigger relaxation oscillator with module-private (`static`) state.
- [q15_trig.h](q15_trig.h) / [q15_trig.c](q15_trig.c): Pure Q15 sine lookup and 8-bit linear interpolator over 16-bit Binary Angular Measurement (`BAM16`) angles.
- [Makefile](Makefile): Automated formatting, GCC (`-fanalyzer`), Clang, `clang-tidy`, and `cppcheck` MISRA C:2012 checks (`make check`).

## Verification & Simulation
- **Static analysis & formatting gates:** `make check`
- **Full CBMC equivalence & UB suite:** `cd ../../test && make dashboard`
- **Host / `simavr` ATmega328P board models:** `cd ../../model/blinky && make run IMPL=hand` or `make sim IMPL=hand`
