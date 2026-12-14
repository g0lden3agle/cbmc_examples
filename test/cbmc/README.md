# test/cbmc — CBMC Starter Kit TDD Equivalence Suite

Initialized with `cbmc-starter-kit` (`litani` + `cbmc-viewer` + `universal-ctags`) to drive a Test-Driven Development (TDD) refactor of `../../mbd/blinky/generated` into `../../hand-code/blinky`.

## Quick Commands (from `test/`)

```bash
make help                                   # list all targets and proof names
make fast                                   # run all 5 fast proofs in parallel + build Litani dashboard
make dashboard                              # run all 6 proofs (incl. 220-tick osc cycle) + dashboard
make check  PROOF=blinky_02_osc_startup     # fast terminal Red/Green check for one proof
make trace  PROOF=blinky_02_osc_startup     # dump terminal --trace counterexample for one proof
make z3     PROOF=blinky_05_master_inductive# cross-check a passing proof with Z3 (--z3)
```

Or `cd` straight into any proof folder (`test/cbmc/proofs/<proof_name>`) and run `make trace`, `make check`, or `make report`.

- **Litani suite dashboard:** `test/cbmc/proofs/output/latest/html/index.html`
- **Single-proof `cbmc-viewer` report (with coverage & clickable HTML error traces):** `test/cbmc/proofs/<proof_name>/report/html/index.html`

## TDD Refactoring Progression

| Stage | Proof | Style | Horizon | Purpose |
|------:|-------|-------|---------|---------|
| 1 | `blinky_01_init` | Base case | Reset (`t = 0`) | Verifies `blinky_init()` outputs match `X2C_Init()` (and checks initial coupled state once Stage 4/5 mapping is enabled). |
| 2 | `blinky_02_osc_startup` | Pure black-box (`extern` only) | 8 ticks | Fast (~1.5 s) startup check on `g_blinky_osc_out`: catches Tick 1 (`0`) -> Tick 2 (`-32767`) unit-delay / preload / negation behavior without touching `static` state. |
| 3 | `blinky_03_osc_cycle` | Pure black-box (`extern` only) | 220 ticks | Full oscillator ramp from `+16384` past `-16384` (~Tick 202) to verify the hysteresis flip to `+32767` with zero `static` coupling. |
| 4 | `blinky_04_led_inductive` | 1-step inductive (`#include "blinky.c"`) | All $2^{16}$ phases | Verifies `g_blinky_led_out` and next-tick phase across all 65,536 Q15 angles in ~1 s (map your `static` LED phase in [include/blinky_state_map.h](include/blinky_state_map.h)). |
| 5 | `blinky_05_master_inductive` | 1-step bisimulation (`#include "blinky.c"`) | $t \in [0, \infty)$ | Master inductive proof: proves both `g_blinky_led_out` and `g_blinky_osc_out` + post-step state equivalence across every reachable state. |
| 6 | `blinky_06_hand_ub_strict` | Standalone C11/MISRA safety | Arbitrary state | Runs on `hand-code/blinky/blinky.c` *alone* with `--undefined-shift-check` and `--conversion-check` re-enabled (strictly cleaner than X2C's `DEV0002`/`DEV0003` deviations). |
