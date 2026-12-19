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

## UAV: hand-code/uav ≡ mbd/uav/generated

The same method applied to the X2C-generated Float32 flight controller (about 400 blocks: estimator with attitude EKF and GPS smoother, line/orbit guidance, successive-loop-closure and TECS autopilot) and its hand-written replacement [`hand-code/uav`](../../hand-code/uav). These proofs double as the benchmark for the dyadic CBMC fork (`--refine-dyadic`); see [bench/](bench/).

```bash
make uav                                    # all UAV proofs + Litani dashboard (slow)
make check PROOF=uav_12_step_rudder         # one proof in the terminal
make uav-diff STEPS=1000000                 # differential fuzz test (native, seconds)
make uav-bench BENCH_ARGS='-c B,D -p uav_1*'  # solver benchmark, see bench/run_bench.py --help
```

**Contract.** Outputs agree when their bits are identical, or when both are NaN (`doc/uav/controller_interface.md` §6). NaN payloads are not part of the contract: CBMC gives every arithmetic NaN result one canonical encoding, while hardware propagates operand payloads. ±Inf and NaN are ordinary data here, so the UAV proofs switch off `--float-overflow-check` and `--nan-check` ([proofs/Makefile-uav-defines](proofs/Makefile-uav-defines)).

**libm.** Both controllers call `sinf`, `cosf`, `asinf`, `atan2f`, `sqrtf` and `fmodf`. The proofs model each one as an uninterpreted function that passes a NaN argument through unchanged ([stubs/libm_uf_stub.c](stubs/libm_uf_stub.c)). Equal arguments then give equal results, so a proof holds for every deterministic libm. CBMC's own `math.c` models are nondeterministic (two calls with the same argument may differ) and cannot be used to compare two implementations.

**Induction.** [include/uav_state_map.h](include/uav_state_map.h) couples the hand code's state (`static uav_ctrl_t s_ctrl` in `uav_ctrl.c`) to the model's inter-step state, which [sources/x2c_uav_mbd_helper.c](sources/x2c_uav_mbd_helper.c) decodes:
- the inputs of the 20 LoopBreaker blocks (LoopBreakers run first in `X2C_Update`, so their inputs carry the state);
- the AutoSwitch `Status` pointers of the 26 switches whose selector can be NaN (a NaN selector keeps the previous selection);
- the PILimit integrators and the TF1 filter state.

Registers are coupled bit-exactly, except four where the hand code leaves out an identity operation the model performs (`gps * 1.0f`, `x - 0.0f`). Those are equal up to NaN payload.

**NaN-tolerant variant (solver comparisons only).** `make UAV_NAN_TOLERANT=1 <target>` builds every UAV proof with `-DUAV_NAN_TOLERANT` into `gotos-nan-tolerant/` (and `logs-nan-tolerant/`), next to the default build; `bench/run_bench.py --nan-tolerant` benchmarks it. Every register and block output is then coupled up to NaN payload (`uav_fp_same`), in the pre-state as well as the post-state ([include/uav_fp_compare.h](include/uav_fp_compare.h): `UAV_REG_SAME`, `UAV_REG_COUPLE`). This is a weaker property than the default one. It exists because solvers that use the SMT-LIB FloatingPoint theory (`cbmc --bitwuzla`, `--cvc5`, `--fpa`) have a single NaN, so CBMC leaves a NaN's bits unconstrained when it converts a float to bits, and the bit-exact couplings fail spuriously. The default build is unchanged: its goto programs are identical to the ones built before the variant was added, apart from source locations and assertion texts.

| Proof | What it proves |
|---|---|
| `uav_01_init` | Base case: the power-on states are coupled. |
| `uav_02_math_blocks` | Each `uav_math.c` helper equals the X2C block it replaces, for all inputs and parameters (uAdd, uSub, Div, Abs, Sqrt, Atan2, Saturation, Maximum, AutoSwitch as a latch). |
| `uav_03_pi_block` | `pi_step()` equals `PILimit_Float32` for all gains, limits, init values, states and inputs, on the first call and after it, with either init handling. |
| `uav_04_washout_block` | The yaw-damper washout equals `TF1_Float32`. |
| `uav_05_autoswitch_model` | Justifies the AutoSwitch proof model the step proofs use (below): it equals X2C's `AutoSwitch_Float32_Update` whenever `Status` points at `In1` or `In3`, and keeps it there. |
| `uav_10` … `uav_16_step_*` | Induction step, split by subsystem. From any coupled pre-state and any input, one step gives equal outputs and a coupled post-state. Each proof assumes the full invariant and asserts one subsystem's outputs and registers: modes, filters, rudder, EKF, GPS, lateral, longitudinal. GPS, lateral and longitudinal use compositional cuts (below). |
| `uav_20_master_inductive` | The same induction step with everything asserted at once and no cuts. No solver here finishes it; it is kept as a stress case for the benchmark. |
| `uav_30_hand_ub_strict` | Hand code alone, from any state and any input, with every check on: no undefined behaviour. It uses the same libm model, so the verdict doesn't depend on which cbmc version's math library is present. |

`uav_01_init` plus all of `uav_10`–`uav_16` proves that the two controllers agree on every output, at every step, for every input sequence. `uav_05` justifies the AutoSwitch model, and `uav_11`/`uav_13`/`uav_14` justify the cuts. (`uav_20` alone would prove it too, if it finished.)

**Proof engineering for the step proofs.** Four choices keep each step proof down to its own subsystem. Without them, every one of them carried both complete controllers to the solver.
- `--slice-formula` ([proofs/Makefile-uav-defines](proofs/Makefile-uav-defines)): only the asserted outputs' and registers' cone of influence is encoded.
- Equivalence only (`UAV_EQUIVALENCE_ONLY = 1`: no standard checks). X2C's AutoSwitch blocks dereference a data-dependent `Status` pointer, for example behind the EKF gate tests. A pointer check on each dereference would pull that data's whole cone into every proof. The hand code's memory safety is `uav_30`'s job; the generated code is the reference, not the subject.
- AutoSwitch model ([stubs/x2c_autoswitch_model.c](stubs/x2c_autoswitch_model.c)). `Status` points at `In1` or `In3`, both fields of the one global `x2cModel`. After the update, CBMC's value set only knows "somewhere in `x2cModel`", so `*Status` becomes a `byte_extract` at a symbolic offset over the whole ~2000-field struct. Each switch then depends on every field, and slicing stops working. The model reads through `In1`/`In3` instead, and `uav_05` proves it equal to the library block.
- The libm model returns a NaN argument with a select, not an `__CPROVER_assume`. Assumptions are never sliced away, so an assumption would tie every libm argument's cone (the whole EKF) into every proof.

**Compositional cuts.** GPS, lateral and longitudinal consume this step's estimate. Without a cut, each of those proofs recomputes the whole estimator, EKF included, in both implementations, and has to prove that equivalence again underneath its own miter. That stays at 1.1–1.3M variables and times out in every configuration. The cut makes the upstream subsystem's outputs **one free value shared by both sides**:
- On the model side, the helper rewires the consuming blocks' input pointers to the free value ([sources/x2c_uav_mbd_helper.c](sources/x2c_uav_mbd_helper.c): `mbd_uav_cut_ekf`, `mbd_uav_cut_estimate`). The generated code is not changed.
- On the hand side, a stub returns the same value in place of the upstream module's step function ([stubs/uav_cut_ekf.c](stubs/uav_cut_ekf.c), [stubs/uav_cut_estimator.c](stubs/uav_cut_estimator.c)). The rest of that module is compiled unchanged.

The cut proof then shows the downstream subsystem equal for *every* value the upstream could deliver. The upstream proof shows both upstreams deliver the same value, so the two compose (assume-guarantee). In this pairing, each cut proof relies on the proofs that justify its cut:

| Cut proof | Free value | Justified by |
|---|---|---|
| `uav_14_step_gps` | roll estimate fed to the GPS smoother | `uav_13_step_ekf` |
| `uav_15_step_lateral`, `uav_16_step_longitudinal` | the whole estimate (11 signals) fed to the truth/estimate selectors | `uav_11_step_filters`, `uav_13_step_ekf`, `uav_14_step_gps` |

The cut has to be two-sided. With only the hand-side stub, the model's estimator stays in the formula, and the refinement loop keeps refining its operations even though the miter doesn't depend on them (GPS: 834k variables, timeout). With both sides cut: 341k variables, a pass.

**Status.** Every proof in the chain passes with the dyadic fork plus the lazy-congruence patch (config D: `~/cbmc-lazy-congruence`, [bench/patches/](bench/patches/)). That build is what `make check`/`make uav` use for UAV proofs when it is present; override with `UAV_CBMC=... UAV_SOLVER_FLAGS=...`. `uav_02_math_blocks` is pinned to the unpatched fork, which finishes it in about 15 s; D times out on it. Stock CBMC finishes only the proofs without a float miter. Results and timings: [bench/results.md](bench/results.md), discussion: [bench/README.md](bench/README.md).

## FOC (hand-code/foc vs mbd/foc/generated)

Proofs `proofs/foc_*`, results and the list of abstractions in `bench/foc_results_minisat.md`. **Run them with
`bench/foc_run.sh <proof>`** (builds the goto binary, then runs plain `cbmc` with its default MiniSat solver in a 2 GB
cgroup, 900 s timeout, and prints one summary line). A bare `make` / `make foc` in a proof directory runs cbmc without a
memory limit.

* `foc_01_init`, `foc_02*`, `foc_03`, `foc_04`: base case and unit / block equivalences (hand helper vs the X2C block).
* `foc_10_step_modes`: the monolithic induction step for fault, latch and start-up registers. Intentionally unchanged: it
  runs out of memory at 2 GB with stock cbmc + MiniSat and serves as a benchmark for solver work. `foc_10b_step_idq`
  (id and iq as one formula, times out) and `foc_11_step_invpark_clarke` (passes at 854 s of 900) are smaller benchmarks of
  the same kind.
* **Cone proofs** (`foc_10a..g`, `foc_11a/b`, `foc_12a..c`, `foc_13`, `foc_14`, `foc_15a..c`): the induction step in pieces.
  Each uses a "wired" harness (`include/foc_wired_harness.h`) that runs only the statements of one property's cone: on the
  hand side the pieces `hc_*()` of `include/foc_wired_hand.h` (real helper calls on the real `s_ctrl`), on the model side
  the real X2C block updates of the cone in `X2C_Update_1()` order (`wired_model_*()`). Upstream values enter as cut
  values: one free value shared by both sides, each justified by the proof that asserts that signal equal (table in
  `bench/foc_results_minisat.md`). `bench/foc_wired_native.sh <proof>` runs a harness natively on the real code.
* `foc_20a_hand_glue`: the transcription gap on the hand side. The REAL `foc_ctrl_step()` against the sequence of the
  pieces (`hc_step`) with all 22 helpers replaced by uninterpreted functions (`stubs/foc_20_glue_uf.c`): outputs and
  all of `s_ctrl` equal. The model side (cone lists are closed under input wiring, in update order, every cut asserted
  elsewhere, every block of `X2C_Update_1()` in a list) is checked structurally by `bench/foc_wired_closure.py`
  (`make foc-closure` in `test/`), not by CBMC.
* **Induction argument** (there is no single foc_20 formula; `foc_10_step_modes` is the monolith that does not finish):
  `foc_01_init` (base case) + the unit proofs `foc_02*`, `foc_03`, `foc_04` + all cone proofs + `foc_20a` + the closure check
  give: for every in-contract input sequence the outputs are bit-equal at every step. The ordering of the cone proofs, the
  register and output coverage tables and the list of what is paper-only are in `bench/foc_results_minisat.md`.
* `bench/foc_mutant_proof.sh <proof> <file> <old> <new>`: applies one mutation to a `hand-code/foc` file, runs the proof
  through `foc_run.sh`, restores the file (backup + trap). Results for ten mutants are in the results file.
* `foc_30_hand_ub_strict` (monolithic, times out) and `foc_30a..j` (hand code free of undefined behaviour, per function).
* Multiplication abstraction: `include/foc_mul_uf.h`, `stubs/foc_mul_uf.c`, `bench/foc_uf_gen.sh`. Switches in
  `proofs/Makefile-foc-defines`: `FOC_MUL_UF` (products and quotients), `FOC_FLOAT_UF` (float conversions), `FOC_UF_LEAN`
  (assertion-free stub), `FOC_UF_MUL_N` / `FOC_UF_DIV_N` / `FOC_UF_FMUL_N` (table sizes). Justification: `foc_02k_mul_uf_facts`.
* Real-arithmetic variant (solver comparisons only): `make FOC_MUL_UF=0 goto` builds a proof that normally abstracts
  its products and quotients with the real `*` and `/` into `gotos-real/` (logs in `logs-real/`), leaving the default
  build alone; `bench/run_bench.py --foc-real-arith` runs it. Same property, no abstraction, a much harder formula.
