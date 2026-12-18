# FOC proofs, stock cbmc 6.11 + MiniSat (default solver), phase A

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
| foc_10a_step_startup | PASS | 25.5 | 2.66 | 21.81 | 104841 | 452834 |
| foc_10b_step_idq (10d+10e+10f as one formula) | TIMEOUT | 900.1 | 4.46 | - | 520440 | 2230608 |
| foc_10c_step_fault | PASS | 7.9 | 2.28 | 4.66 | 59736 | 300316 |
| foc_10d_step_clarke | PASS | 4.1 | 1.67 | 1.84 | 38018 | 103935 |
| foc_10e_step_trig | PASS | 39.7 | 2.29 | 36.15 | 229004 | 1085811 |
| foc_10f_step_park | PASS | 26.8 | 2.49 | 23.30 | 109091 | 367925 |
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

(foc_02i and foc_10x timings vary by a few seconds between runs; the figures are from the last run of each.)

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

* The hand-code README says the sine table has no INT32_MIN entry; foc_02c with `assert(Out != INT32_MIN)` fails, i.e. `Sin`/`Cos`
  (hand and X2C, bit-equal) can return INT32_MIN for some angle. It is harmless for the equivalence (Mult applies its
  INT32_MIN fix-up on both sides), but the README sentence is wrong as stated.
* The wall time of the passing wired proofs is dominated by MiniSat on 100-230k-variable formulas, 20-40 s. Everything
  that passed did so with `FOC_UF_MUL_N` chosen small per proof (24 or 16): a 128-entry table is the main cost.
