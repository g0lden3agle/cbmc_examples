# FOC proofs, stock cbmc 6.11 + MiniSat (default solver), phases A and B

Every row is one run of `bench/foc_run.sh <proof>`: `make goto`, then cbmc in a systemd cgroup (MemoryMax 2 GB, no swap,
`ulimit -v`, timeout 900 s), 4-core desktop. `symex` and `solver` are cbmc's "Runtime Symex" / "Runtime Solver"; `-` =
none reported (solved before SAT, or never reached). Full logs: `proofs/<proof>/logs/foc_run.log`.

| proof | verdict | wall s | symex s | solver s | vars | clauses |
|---|---|---|---|---|---|---|
| foc_01_init | PASS | 4.2 | 3.45 | - | - | - |
| foc_02_q31_blocks (all of 02e..02j in one formula) | TIMEOUT | 900.1 | 0.50 | - | 54391 | 217231 |
| foc_02b_q31_div | PASS | 0.2 | 0.05 | 0.05 | 2780 | 7813 |
| foc_02c_q31_trig | PASS | 2.0 | 0.38 | 1.43 | 20734 | 137020 |
| foc_02d_q31_hypot | PASS | 4.9 | 0.60 | 3.97 | 43720 | 203247 |
| foc_02e_q31_float (Real2Int + Saturation) | PASS | 18.8 | 0.03 | 18.67 | 3604 | 9778 |
| foc_02f_q31_float_out (Int2Real) | PASS | 0.4 | 0.03 | 0.23 | 2897 | 8824 |
| foc_02g_q31_mul | PASS | 0.3 | 0.17 | 0.05 | 5305 | 15198 |
| foc_02h_q31_gain | PASS | 1.0 | 0.31 | 0.49 | 11780 | 51673 |
| foc_02i_q31_addsat (add, sub, neg, clamp) | PASS | 22.4 | 0.01 | 22.24 | 3409 | 11244 |
| foc_02j_q31_phase (uSub, uI) | PASS | 0.5 | 0.20 | 0.12 | 6777 | 20504 |
| foc_02k_mul_uf_facts | PASS | 0.3 | 0.00 | 0.22 | 8117 | 40331 |
| foc_02l_mul_commutes (benchmark, F0) | TIMEOUT | 900.0 | 0.00 | - | 13490 | 72401 |
| foc_03_pi_block | PASS | 23.4 | 0.35 | 22.82 | 20363 | 96011 |
| foc_04_filters | PASS | 27.9 | 4.33 | 22.09 | 272509 | 1057347 |
| **foc_10_step_modes (monolithic benchmark, unchanged)** | OUT OF MEMORY (2 GB cap) | 25.0 | 14.51 | - | - | - |
| foc_10a_step_startup | PASS | 28.2 | 2.66 | 24.44 | 105038 | 453267 |
| foc_10b_step_idq (10d+10e+10f as one formula) | TIMEOUT | 900.1 | 4.46 | - | 520440 | 2230608 |
| foc_10c_step_fault | PASS | 8.2 | 2.31 | 4.81 | 59867 | 300520 |
| foc_10d_step_clarke | PASS | 5.4 | 2.24 | 2.31 | 38146 | 104191 |
| foc_10e_step_trig | PASS | 51.1 | 3.13 | 46.40 | 229360 | 1086263 |
| foc_10f_step_park | PASS | 30.1 | 2.45 | 26.55 | 109349 | 368567 |
| foc_10g_step_speed | PASS | 7.2 | 2.33 | 3.86 | 80116 | 356035 |
| foc_11_step_invpark_clarke (11a + 11b as one formula; benchmark) | PASS (marginal) | 853.9 | 2.57 | 850.25 | 160171 | 575266 |
| foc_11a_step_invpark | PASS | 24.1 | 2.37 | 20.72 | 95538 | 319898 |
| foc_11b_step_invclarke | PASS | 4.0 | 1.90 | 1.28 | 19743 | 40550 |
| foc_12a_step_radius | PASS | 2.8 | 1.83 | 0.17 | 22089 | 48809 |
| foc_12b_step_dloop | PASS | 11.5 | 2.39 | 8.13 | 91599 | 304249 |
| foc_12c_step_qloop | PASS | 49.8 | 2.68 | 45.99 | 134234 | 473351 |
| foc_13_step_speedpi | PASS | 3.4 | 2.20 | 0.43 | 24901 | 59025 |
| foc_14_step_vlim | PASS | 154.5 | 2.50 | 150.80 | 140659 | 517217 |
| foc_15a_step_buscomp | PASS | 2.9 | 1.83 | 0.30 | 21673 | 49016 |
| foc_15b_step_minmax | PASS | 7.1 | 1.92 | 4.43 | 18505 | 38781 |
| foc_15c_step_duty | PASS | 23.2 | 2.89 | 19.09 | 95850 | 618423 |
| foc_20a_hand_glue (real foc_ctrl_step vs the composed pieces, helpers as uninterpreted functions) | PASS | 6.2 | 4.15 | 1.74 | 55881 | 121837 |
| **foc_30_hand_ub_strict (monolithic benchmark)** | TIMEOUT | 900.1 | 0.24 | - | 801496 | 4311446 |
| foc_30a_ub_arith | PASS | 0.1 | 0.02 | 0.02 | 5709 | 17300 |
| foc_30b_ub_tables | PASS | 2.0 | 0.02 | 1.50 | 113903 | 635370 |
| foc_30c_ub_floats | PASS | 0.3 | 0.01 | 0.14 | 16784 | 69045 |
| foc_30d_ub_transforms | PASS | 3.7 | 0.04 | 2.49 | 313210 | 1726177 |
| foc_30e_ub_modulation | PASS | 2.8 | 0.06 | 1.96 | 203025 | 1102059 |
| foc_30f_ub_protection | PASS | 0.8 | 0.01 | 0.44 | 80822 | 447602 |
| foc_30g_ub_pi | PASS | 0.7 | 0.01 | 0.37 | 68779 | 370010 |
| foc_30h_ub_loops | PASS | 0.3 | 0.03 | 0.16 | 26697 | 153535 |
| foc_30i_ub_glue | PASS | 0.4 | 0.06 | 0.20 | 30456 | 113614 |
| foc_30j_ub_products | PASS | 1.0 | 0.01 | 0.49 | 124702 | 680018 |

(foc_02i and foc_10x timings vary by a few seconds between runs; the figures are from the last run of each. Phase B rows, and the re-run of 10a, 10c..f after their harness was refactored onto foc_wired_hand.h, were measured with one other cbmc run active at times, so the wall times are upper bounds.)

## Non-PASS results

* **foc_10_step_modes: OUT OF MEMORY at 2 GB.** Kept exactly as written (harness, Makefile, flags) as the hard benchmark
  for solver work. Whole `foc_ctrl_step()` against the whole `X2C_Update()` under the state coupling, multiplication and
  division abstraction on (`FOC_MUL_UF=1`, 128-entry product table), asserting fault, latch and start-up registers. Symex
  finishes in 14.5 s (264 VCCs, 218 left after simplification; 28912 assignments sliced), the process dies while
  converting to CNF. Cause: every product of the step is one call of the same memo table, so `--slice-formula` cannot
  slice any call site away (the table is read by every later call); with each foc_mul64 call a 128-iteration loop the cone
  is the whole step. Reproduce: `bench/foc_run.sh foc_10_step_modes` (the bare `make` in that directory runs cbmc
  unbounded, do not).
* **foc_10b_step_idq: TIMEOUT.** The wired (cone-explicit, see below) version of "id and iq are equal" as one formula. It is
  the conjunction of foc_10d + foc_10e + foc_10f, which each pass in under 40 s; the one-piece formula has 520k variables
  and MiniSat does not finish in 900 s. It is kept as a second, smaller benchmark; the three pieces replace it.
* **foc_02_q31_blocks: TIMEOUT.** The first agent's combined unit proof (all units in one formula). Kept as is. Its parts
  are foc_02e..02j below, which all pass; the combination only repeats them in one SAT problem (the miter of the
  multiplication-free float and saturation units is the hard part: foc_02e 19 s and foc_02i 22 s alone).
* **foc_30_hand_ub_strict: TIMEOUT.** Whole hand step, all standard checks, 800k variables, 4.3 M clauses. Replaced by
  foc_30a..j (function by function with arbitrary arguments, plus the glue). Before the split, the products-and-shifts
  unit (q31_mul, q31_scale, q31_shift_right in one formula with q31_neg_half, angle and phase helpers) timed out too; split
  as foc_30a (no products, 0.1 s) and foc_30j (products, 1 s).
* **foc_02l_mul_commutes (F0, a * b == b * a for int32 operands): TIMEOUT (expected).** Two different multiplier circuits for
  the same product. It is arithmetic (ring law of Z / 2^64), not an obligation: the abstraction needs exactly this fact,
  which is true of C `*`. Kept as the minimal hard SAT case for the solver work (see the first line of the harness).

## What is proven, and under which abstractions and assumptions

The equivalence proofs use `FOC_MUL_UF=1`: in both the hand code (q31.c) and the X2C blocks Mult, Gain, L2Norm, PT1,
PILimit, uI, Div, and `lookupTableInt32` in CommonFcts.h, every product of two non-constant operands is replaced by
`foc_mul64(a, b)` and every quotient by `foc_div64(n, d)` (`bench/foc_uf_gen.sh` makes the copies by sed, fails loudly if a
pattern no longer matches, and nothing else in the sources changes). With `FOC_FLOAT_UF=1` also the one float
multiplication of each float <-> Q31 conversion is `foc_fmul(x, y)`. All three are stateful memo tables
(`stubs/foc_mul_uf.c`): the same operand pair gives the same fresh arbitrary result. A proof of "hand == model" under
these functions holds for every function with the stated properties, in particular for the real operators, which are such
functions. What is assumed of the functions, and where each assumption is justified:

| abstraction | properties assumed | justification |
|---|---|---|
| `foc_mul64(a, b)` | a function of the unordered pair; F1 zero, F2 sign, F3 bounds, F4 `-2^30` rule; only for int32 operands (non-int32 operands get no facts: lean mode) | F1-F4 on real `*`: foc_02k_mul_uf_facts (PASS). Commutativity: arithmetic (foc_02l is the SAT version, TIMEOUT). Operands are int32 at every site: asserted at each call in the unit proofs (non-lean stub), covered by "no facts" in the step proofs |
| `foc_div64(n, d)` | a function of (n, d); nothing else | none needed (no facts). Callers' `d == 0` tests are in the real code |
| `foc_fmul(x, y)` | a function of the two operand bit patterns | none needed. Hand and X2C feed it the same operands: that is what 02e/02f and the step proofs establish. The input contract (finite, `|x * scale| < 2^63`) is assumed on the abstract product `foc_fmul(x, scale)`, which equals the rounded float product for the real operator (see foc_contract.h) |
| table capacity | a full table stops recording (more behaviours, never fewer) | by construction; the non-lean stub additionally asserts it, the lean one cannot fail |
| fresh arbitrary result bit patterns of `foc_fmul` | may be NaN or infinity outside the contract | only the in-contract floats reach (int64) casts: `foc_in_contract` |

Per proof:

* foc_01_init: base case, power-on states are coupled; the generated Real2Int scales and the PI parameters equal the hand code's. No abstraction.
* foc_02b..02j: unit equivalence of each hand helper against the X2C block it replaces (div, sin/cos table, L2Norm, Real2Int +
  Saturation, Int2Real, Mult, Gain incl. gain -0.5, Add/Sub/Negation/Saturation, uSub + uI). All are built with the
  abstraction on (02e/02f also with the float multiplication abstracted). Assumptions:
  02d needs not both inputs INT32_MIN (the model's int64 sum of squares overflows; the step never feeds INT32_MIN to
  L2Norm: foc_02i asserts that Add and Sub never return INT32_MIN); gain shift `<= 62`; 02e/02f any scale, finite in-contract x,
  `-INT32_MAX <= lo <= hi <= INT32_MAX`.
* foc_02k: facts of the product abstraction on the real multiplication.
* foc_03_pi_block: hand PI step against PILimit_FiP32 for any gains, limits, state, input, enable and enable edge;
  assumes Init == 0, initHandling == 0, sfrb0 == 31, which foc_01_init now asserts on all three generated PI blocks (it also
  asserts that the generated Kp / Ki Ts / shifts are the hand code's FOC_*_KP / KI_TS constants). Abstraction: foc_mul64.
* foc_04_filters: speed estimate (Delay_Bool, TypeConv, Delay, uSub, AutoSwitch, Gain, PT1) and start-up generator
  (RateLimiter + uI) driven through the model's own blocks, for any state and input. Abstraction: foc_mul64, foc_div64.
* foc_10a/10c/10d/10e/10f (wired harnesses, `include/foc_wired_harness.h`): one-step equivalence of the start-up
  registers (10a); fault output and latch for any shared (id, iq) (10c, cut); ia/ib conversion + Clarke (10d); angle
  selection + sin/cos (10e); Park + id/iq float outputs for any shared (alpha, beta, sin, cos) (10f, cut). All under the
  full coupling invariant of `include/foc_state_map.h` (any hand state, model state coupled bit-exactly, PI integrals
  coupled through enable_old) and any in-contract input. 10d + 10e + 10f give id and iq equal; with 10c that gives
  fault and latch equal; with 10a, the start-up registers; this covers the claim of the monolithic foc_10_step_modes.
  Each wired harness runs only the statements of the property's cone, hand side as in `foc_ctrl_step()`, model side as in
  `X2C_Update_1()` (same order, only blocks of the cone). That restriction is a transcription; it is cross-checked by
  `bench/foc_wired_native.sh <proof>`, which runs the same harness natively with random inputs and states on the real
  code (no assertion failed in 200k to 300k trials per harness), not by CBMC.
  Extra assumptions: 10c: id, iq != INT32_MIN (both are saturating Add/Sub outputs: foc_02i). 10f: none beyond
  contract (INT32_MIN allowed everywhere; the generated Mult's in-place fix-up is applied by the next consumer anyway,
  the other readers of the Park outputs being Mult blocks too).
* foc_30a..30j: hand code is free of undefined behaviour (bounds, pointers, signed overflow, float overflow, NaN, shifts,
  division, with unsigned overflow and conversion checks off as in foc_30_hand_ub_strict: they flag modular arithmetic that
  is defined C), function by function for every int32 argument (shifts `< 63`, finite in-contract floats, PI shift `< 63`);
  foc_30i checks the glue of `foc_ctrl_step()` itself with the callee modules replaced by stubs that return arbitrary
  values. No abstraction. Together they bound the same code as foc_30_hand_ub_strict for a larger set of contexts, but the
  composition argument is on paper (every call is by value and the callee's argument domain is the full type), not in CBMC.

## Observations worth keeping

* The hand-code README said the sine table has no INT32_MIN entry; foc_02c with `assert(Out != INT32_MIN)` fails, i.e. `Sin`/`Cos`
  (hand and X2C, bit-equal) can return INT32_MIN for some angle. It is harmless for the equivalence (Mult applies its
  INT32_MIN fix-up on both sides), and the sentence is corrected in hand-code/foc/README.md. The `q31_mul` fix-up is therefore
  live, not dead code: removing it is caught by foc_10f (phase B mutants below).
* The wall time of the passing wired proofs is dominated by MiniSat on 100-230k-variable formulas, 20-40 s. Everything
  that passed did so with `FOC_UF_MUL_N` chosen small per proof (24 or 16): a 128-entry table is the main cost.

## Phase B: the rest of the step, the glue, and the induction argument

### Cone proofs (all `FOC_MUL_UF=1`, `FOC_FLOAT_UF=1`, `FOC_UF_LEAN=1`, as phase A; table sizes per proof in the Makefile)

Each is a wired harness (`include/foc_wired_harness.h`): the hand side is the pieces `hc_*()` of `include/foc_wired_hand.h`
(real helper calls on the real `s_ctrl`), the model side is a function `wired_model_*()` listing the X2C block updates of the
cone in `X2C_Update_1()` order. Cut values are one `nondet` value shared by both sides (the model's producing blocks are not
run, their `.Out` is set). Pre-state: any hand state, model state coupled (`foc_state_map.h`); input: any in-contract sample.
`bench/foc_wired_native.sh <proof>` runs each harness natively (200k trials each, no failure).

| proof | asserted | cuts (shared free values) and where they are established | assumptions beyond the contract |
|---|---|---|---|
| foc_10g_step_speed | `w_est` Q31 (`sspeed.bw_est.Out`) and float (`bw_est_f`); speed registers primed, theta_prev, raw_prev, speed | none (inputs only) | none |
| foc_12a_step_radius | `vmax == foc_voltage_circle(q31_from_float(vdc))`, `vmin == q31_neg(radius)` | none | none |
| foc_12b_step_dloop | `scurr.bvd` (= PI_d + feed-forward), PI_d register coupled | id, iq (10d/10e/10f via 10a), w_est (10g), radius (12a), fault (10c) | none |
| foc_12c_step_qloop | `scurr.bvq`, PI_q register coupled | id, iq, w_est, radius, fault as above; iq_ref (13) | none |
| foc_13_step_speedpi | `scurr.sw.bpi.Out` (iq_ref), speed-PI register coupled; the two limit constants equal `+-FOC_IQ_REF_LIMIT` | ramp output `sangle.bw_ref_rl.Out` (10a), w_est (10g), fault (10c) | none |
| foc_14_step_vlim | `svlim.bvd_l`, `bvq_l` (L2Norm, Div, Mult; Div saturation order is that of the real `Div_FiP32_Update`) | vd, vq (12b, 12c), radius (12a) | vd, vq != INT32_MIN: both are saturating Add outputs, foc_02i asserts Add / Sub never return INT32_MIN (L2Norm's int64 sum of squares overflows for two INT32_MIN) |
| foc_15a_step_buscomp | `svlim.bmd`, `bmq` (two Div) | limited vd, vq (14), radius (12a) | none |
| foc_11a_step_invpark | `smod.bm_alpha`, `bm_beta` (four Mult, Sub, Add) | md, mq (15a), sin, cos (10e) | none (INT32_MIN allowed everywhere; the Mult fix-up is applied on both sides) |
| foc_11b_step_invclarke | `smod.bm_alpha` (= a), `bvb`, `bvc` (Gain, Gain, Add, Sub) | m_alpha, m_beta (11a) | none |
| foc_11_step_invpark_clarke | 11a + 11b as one formula | md, mq, sin, cos | none. Benchmark: passes at 854 s of the 900 s limit |
| foc_15b_step_minmax | `bva_zs`, `bvb_zs`, `bvc_zs` (Maximum, Minimum, Add, Gain -0.5, Add) | m_alpha, vb, vc (11b) | none |
| foc_15c_step_duty | `bda`, `bdb`, `bdc` (Q31) and `bduty_a_f`, `bduty_b_f`, `bduty_c_f` (floats); includes the `active = enable && !fault` chain (Not, And, TypeConv) and the three gains, adds, saturations and AutoSwitches | injected phase voltages (15b), fault (10c) | none |

Notes on the cuts: a value shared by both sides and otherwise arbitrary covers every value the upstream could deliver; the
upstream proof says that in the real step both sides do deliver the same value (assume-guarantee, as the UAV proofs). The cut
of `id`, `iq` is asserted by 10f (`M.spark.bid.Out == i_dq.d`, with 10d and 10e feeding it), `fault` by 10c, `w_est` by 10g, the ramp by 10a
(new assertion `bw_ref_rl.Out == startup.speed_ref`), sin and cos by 10e, the rest as listed. `bench/foc_wired_closure.py`
checks that every cut block is asserted by another proof.

Cost: the formulas are 20k-160k variables each. The slowest are foc_14 (L2Norm table lookups, Div, two Mult: 155 s),
foc_12c (PI_q with its products: 50 s) and the 4-Mult blocks (11a 24 s, 10f 30 s); the combination foc_11 = 11a + 11b takes 854 s
although 11b alone is 4 s, the same effect as foc_10b vs 10d..f.

### The transcription gap

The wired harnesses execute a subset of the statements of `foc_ctrl_step()` and `X2C_Update_1()`. Two checks cover the
subsetting, one per side.

**Hand side, in CBMC: `foc_20a_hand_glue` (PASS, 6 s).** `include/foc_wired_hand.h` defines the pieces `hc_*()` (input
conversion, speed estimate, start-up, angle, Clarke / Park, fault, active, speed PI, radius, d loop, q loop, limit, bus
compensation, inverse Park, inverse Clarke, injection, duties) and their sequence `hc_step()`; the cone proofs call the
pieces, and nothing else retypes the glue (phase A's harnesses were refactored onto them and re-run, all PASS).
`foc_20a_hand_glue` links only `foc_ctrl.c` (`#include`d), and `stubs/foc_20_glue_uf.c`, where each of the 22 helpers that
`foc_ctrl.c` and the pieces call (`q31_from_float`, `q31_to_float`, `q31_add/sub/neg/mul/scale`, `foc_speed_est_step`,
`foc_startup_step`, `foc_sincos`, `foc_clarke`, `foc_park`, `foc_over_current`, `foc_protection_step`, `foc_pi_step`,
`foc_voltage_circle`, `foc_limit_voltage`, `foc_bus_compensate`, `foc_inv_park`, `foc_inv_clarke`, `foc_min_max_inject`,
`foc_duties`) is an uninterpreted function: a fresh arbitrary result per call, equal to the result of any earlier call with
the same arguments (Ackermann reduction; the stateful helpers also key on the state they read and return the new state as a
second result). From one arbitrary `s_ctrl` and one input, the harness runs the real `foc_ctrl_step()`, restores `s_ctrl`, runs
`hc_step()`, and asserts all seven outputs (bit patterns) and all eleven registers of `s_ctrl` equal. It passes for every
behaviour of the helpers, so `foc_ctrl_step()` is `hc_step()`: same helpers, same arguments, same order, same state objects.
Mutant check: swapping the operands of the speed-error subtraction in foc_ctrl.c is caught (below).
Not covered by it: the `static const` configuration structs inside `hc_iq_ref` / `hc_vd` / `hc_vq` repeat the constants of
`foc_ctrl.c`; a wrong constant there would change the key of the PI call in one run and not the other, and is caught.

**Model side, structural, not CBMC: `bench/foc_wired_closure.py` (`make foc-closure`).** The generated model's blocks are
called through pointers wired in `X2C_Init()`, with dozens of block types; stubbing every `*_Update` as an uninterpreted function
needs one stub per block type plus decoding of its pointers, and it would prove nothing beyond the following facts, which
the script checks mechanically from the generated `X2C.c` and the harness text: (1) every block in a cone list is one of
the 100 blocks of `X2C_Update_1()`, listed once; (2) every input of every listed block comes from an inport, a constant
block, a block of the same list, a cut, or is a stale read (producer updated later than consumer: the `LoopBreaker`, which
reads the coupled pre-state); (3) for each wiring edge inside a list, the list order equals the `X2C_Update_1()` order;
(4) a cut block is not updated in its list and its `.Out` is asserted by another proof; (5) the 100 blocks are all in some
list. Result: 100 / 100 blocks, no problem. Remaining paper argument: the block update functions only read their own state, their
input pointers' targets and constants (read in the sources of the block library) and the only in-place write is Mult's fix-up
of an INT32_MIN input, whose other readers are all Mult blocks (sin, cos, the Park and inverse Park products). The native check
(`foc_wired_native.sh`, `make foc-diff` against the real library) remains as the independent test of the same facts.

### foc_20: the induction argument

Claim: for every state s of the hand code and every model state coupled to it (`foc_state_map.h`), and every in-contract
input, one step gives bit-identical outputs and coupled post-states. Together with the base case (foc_01_init: the power-on
states are coupled), by induction on the step number: for every in-contract input sequence the two controllers have bit-equal
outputs at every step. The proofs combine as follows.

1. Real step = composition of pieces (foc_20a, hand) and real `X2C_Update_1` = union of the cone lists in dependency order
   (foc_wired_closure.py, model).
2. Take the signals of the step in dependency order. At each cone, the proof of that cone holds for ANY shared values on its cuts;
   by the previous cones the real hand and model values on each cut are equal; so the cone's outputs and registers are equal in
   the real step. The order is: 10a, 10g, 10d, 10e (angle, sin, cos, ia, ib) -> 10f (id, iq) -> 10c (fault) ->
   12a (radius), 13 (iq_ref) -> 12b, 12c (vd, vq) -> 14 -> 15a -> 11a -> 11b -> 15b -> 15c (duties).
3. Cuts whose values are `INT32_MIN`-restricted (10c: id, iq; 14: vd, vq) are saturating Add / Sub outputs, equal on both sides and
   never INT32_MIN (foc_02i).
4. The unit proofs (foc_02b..02j, 03, 04) justify the abstraction operators; foc_02k the facts of `foc_mul64`; the fmul / div
   abstractions need no facts (see above). foc_01 asserts the Real2Int scales and the PI parameters equal the hand constants;
   the other block parameters (gains, limits, thresholds) are exercised by the cone proofs' equality assertions themselves.

Coverage of the 11 hand registers (post-step equal / coupled):

| hand register (model counterpart) | proof |
|---|---|
| `startup.ramp` (`sangle.bw_ref_rl.Out`), `startup.phase` (`btheta_ol.i_old`), `startup.running` (both `enable_old`) | foc_10a (with the speed estimate it reads, cut-free) |
| `speed.theta_prev`, `speed.primed`, `speed.raw_prev`, `speed.speed` | foc_10g |
| `speed_pi.integral` (`scurr.sw.bpi` i_old / enable_old) | foc_13 |
| `d_pi.integral` (`scurr.bpi_d`) | foc_12b |
| `q_pi.integral` (`scurr.bpi_q`) | foc_12c |
| `protection.latched` (`sprot.bfault.Out`) | foc_10c |

Outputs:

| output | proofs |
|---|---|
| `id`, `iq` (float) | foc_10d (Clarke), foc_10e (angle, sin, cos), foc_10f (Park, conversion) (10b = their conjunction, benchmark) |
| `w_est` (float) | foc_10g |
| `fault` | foc_10c (any shared id, iq) with 10d..f |
| `duty_a`, `duty_b`, `duty_c` (float) | foc_15c, with 12a, 12b, 12c, 13, 14, 15a, 11a, 11b, 15b upstream (all registers and outputs above feed it) |

Input conversions: ia, ib 10d; w_ref 10a; vdc 12a; theta_enc, enable, closed_loop appear in the harnesses' `wired_set_inports`
and in the pieces; closed_loop is 10e.

Honest list of what is NOT a single CBMC formula: (a) the model-side subset is the structural script, not CBMC (above);
(b) the composition of the cone proofs (order of the substitutions above) is on paper. The only glue that CBMC could close
is the hand side (foc_20a); there is no foc_20 monolith and `foc_10_step_modes` stays as the benchmark.

### Mutants (`bench/foc_mutant_proof.sh`: applies one mutation to a hand-code/foc file with a backup and an EXIT trap, runs one proof through foc_run.sh, restores; `git status hand-code` clean afterwards except the README edits)

| mutant | proof | result (wall s) | failing assertion |
|---|---|---|---|
| `q31_mul`: truncation (`/ 2^31`) instead of floor | foc_02g_q31_mul; foc_11a_step_invpark | FAIL 0.3; FAIL 4.4 | `blk.Out == q31_mul(a, b)`; `bm_alpha`, `bm_beta` |
| over-current `>=` -> `>` | foc_10c_step_fault | FAIL 2.9 | `bfault.Out == fault`, latch coupling |
| PI anti-windup removed (`if (!hold)` -> `if (true)`) | foc_13_step_speedpi; foc_12b_step_dloop | FAIL 2.5; FAIL 7.0 | PI register coupling |
| latch without the hold term (`enable && over_current`) | foc_10c_step_fault | FAIL 2.9 | `bfault.Out == fault`, latch coupling |
| ramp restart from 0 instead of `w_est` | foc_10a_step_startup | FAIL 5.0 | `foc_startup_coupled`, `bw_ref_rl.Out == startup.speed_ref` |
| min-max injection sign flip (`offset + a` -> `a - offset`) | foc_15b_step_minmax | FAIL 5.1 | `bva_zs.Out == z.a` |
| duty upper bound `FOC_DUTY_MAX - 1` | foc_15c_step_duty | FAIL 17.9 | `bda`, `bdb`, `bdc` |
| Clarke `ib` gain shift + 1 | foc_10d_step_clarke | FAIL 2.7 | `bi_beta.Out == ab.beta` |
| (extra) `q31_mul` INT32_MIN fix-up removed | foc_10f_step_park; foc_11a | FAIL 4.6; FAIL 4.0 | `bid`, `biq` |
| (extra) glue: `q31_sub(w_est, speed_ref)` in foc_ctrl.c | foc_20a_hand_glue | FAIL 3.9 | duties, speed-PI register |

Each of the eight required mutants is caught by the proof that owns its cone, in under 20 s; the two extras show that the
INT32_MIN fix-up is live code and that foc_20a is not vacuous.
