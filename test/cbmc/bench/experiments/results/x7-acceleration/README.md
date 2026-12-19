# X7: CBMC loop acceleration on blinky's first LED toggle (H9, CS8)

**Question.** Does CBMC's existing `goto-instrument --accelerate` reach the first LED toggle of blinky (tick 631) without unrolling, (2) on the full lock-step harness (X2C model + hand code) and (3) on a stripped harness with only the NCO phase accumulator? Plan: `~/change-of-bases-theory/cbmc-experiment-plan.md`, X7.

**Date / binaries.** 2026-12-19. X0 snapshot `~/cbmc-bench/exp-bins/x0/{goto-cc,goto-instrument,cbmc}` (fork b9dcf50190, 6.11.0-based); cross-check with the distro `/usr/bin/{goto-cc,goto-instrument,cbmc}` 6.6.0. cbmc_examples `exp/basis-theory` (b17b296 + uncommitted files). 120 s timeout, 2 GB address space, runs one at a time.

**Harnesses** (`bench/theory/x7/`). True first toggle: tick 631 (computed natively: STEP = 52, OFF threshold = 32768). Bound 631 ⇒ SUCCESS expected, 630 ⇒ FAIL expected.
- `blinky_led_first_toggle.c`: `while (led unchanged) { mbd_blinky_step(); blinky_step(); assert(leds equal); t++; } assert(t <= BOUND);`
- `nco_first_toggle.c`: the hand NCO inlined: `phase = (uint16_t)((phase + STEP) & 0xFFFF); t++` while `phase <= OFF`.
- `nco_nowrap_first_toggle.c` (diagnostic, added after the first result): the same with a uint32 phase and no mask (the phase never wraps before tick 631, so the answer is the same).

**Commands.** `theory/x7/run.sh experiments/results/x7-acceleration` (plain `cbmc --unwind 700`, then `goto-instrument --inline --accelerate` + `cbmc --unwind 3`), then by hand: the accelerated NCO programs with `--no-unwinding-assertions` at unwind 3 and 10 ([acc_rerun.txt](acc_rerun.txt)), the no-wrap variant, and the distro 6.6.0 tools on both NCO variants ([distro-6.6.0.txt](distro-6.6.0.txt)). Logs: `*.log`; accelerated goto program of the NCO: [nco_631_acc.goto-functions.txt](nco_631_acc.goto-functions.txt).

**Result.**

| harness | bound | `cbmc --unwind 700` | `--accelerate` | accelerated, `--unwind 3/10 --no-unwinding-assertions` |
|---|---|---|---|---|
| full (model + hand) | 631 | TO 120 s | **crash** (invariant `dense_integer_mapt` keys unique, rc 134) | — |
| | 630 | TO 120 s | **crash** (same) | — |
| NCO, wrap (`& 0xFFFF`) | 631 | ✓ 0.14 s | runs; **no accelerator inserted** (only overflow bookkeeping, loop unchanged) | ✓ (vacuous: loop cut at 3/10) |
| | 630 | ✗ 0.16 s (correct) | same | **✓: bug missed** |
| NCO, no wrap (uint32) | 631/630 | — | **crash** (same invariant) | — |
| NCO wrap and no-wrap, distro 6.6.0 tools | 631/630 | — | **crash** (same invariant, all 4) | — |

The first `run.sh` pass reported "FAILED" for the accelerated NCO with bound 631. That was CBMC's default unwinding assertion (`[.unwind.0]`), not the property: the property itself is SUCCESS there, and the rerun without unwinding assertions confirms it. Not a soundness issue; noted because it is the kind of ERROR-like result that has to be explained before it is read.

**Gate: acceleration handles neither (2) nor (3) ⇒ stop.** Reason: `goto-instrument --accelerate` in both the 6.6.0 release and the 6.11-based fork crashes with an invariant violation (`src/util/dense_integer_map.h:246`, "keys for use in dense_integer_mapt must be unique") on the full harness and on the simplest affine counter (`phase += 52` in a while loop); on the one input where it runs (the masked NCO) it inserts no accelerator, so the loop stays and the 630 bug is missed at small unwindings. So the question of whether function-call/branch structure or arithmetic is the obstacle cannot be answered with the existing tool: the existing acceleration does not run on a 1-variable affine loop. Plain BMC handles the NCO alone instantly (0.14 s at unwind 700) but not the lock-step harness (TO 120 s).

**For the survey.** H9 stays **[Partial]**; CS8's suggestion that existing acceleration might already serve is not supported: CBMC's shipped `--accelerate` crashes or does nothing on blinky's affine NCO, in the release and the fork. A closed-form pass for affine registers would have to be written, not reused. The crash is a candidate upstream bug report (minimal reproducer: `nco_nowrap_first_toggle.c` with `goto-cc` + `goto-instrument --accelerate`); not filed (no upstream issues from this work).
