# E4: commutative operand normalisation in the `--share-float-ops` cache (patch v6)

**Status: done (overnight 2026-12-18/19).** Single runs, `-j2`, one machine.

**Question.** The literal-keyed sharing cache of patch v5 (`boolbvt::convert_shared_op`, prototype `~/cbmc-bench/refine-congruence/src/solvers/flattening/boolbv.cpp`) keys on operand order, so `a*b` and `b*a` get two multipliers. Multiplier commutativity is exactly what SAT cannot prove: Scott's `foc_02l_mul_commutes` (int32 `(int64)a*(int64)b == (int64)b*(int64)a`) times out with stock cbmc, while Bitwuzla proves it in 0.07 s with its abstraction module on or off (presumably because its word-level rewriting normalises operand order; not verified) ([../foc-bitwuzla](../foc-bitwuzla/README.md)). Does normalising operand order close that, and does it help the hard FOC proofs with real arithmetic ([../foc-hard](../foc-hard/README.md))?

## Change (patch v6)

[../../patches/refine-congruence-prototype-v6.patch](../../patches/refine-congruence-prototype-v6.patch), on top of v5, about 70 more added lines than v5 (non-empty `+` lines: v5 325, v6 397; diff sha1 `e0d9566c5c79`), all under the existing experiment flag `--share-float-ops`:
- `commutative_operands(expr)`: the number of leading operands that may be permuted. Integer `ID_plus` / `ID_mult` (result type signedbv/unsignedbv/bv) whose operands all have the result type: all operands. `ID_floatbv_plus` / `ID_floatbv_mult` with both value operands of the result's floatbv type: operands 0 and 1 (operand 2 is the rounding mode, which stays in place; v5 already shares float operations only for a valid constant rounding mode).
- `convert_shared_op` converts the operands, sorts the first n (type, literal vector) pairs, and builds the key from the sorted list. On a miss it converts the expression in its original order and stores the circuit under the sorted key; on a hit it returns the stored circuit.
- Statistics: the `operations shared: h of n (...)` line gains `; found only by commutative normalisation: k (op k ...)`, the hits whose operand order had not been seen before, i.e. the ones v5's order-sensitive key would have missed. (Implemented with a set of the order-as-given keys of commutative operations; memory is one more key per commutative operation.)
- Help text of `--share-float-ops` updated. Flag off: unchanged code path, so the Ap/Ap-cad/Ruc/Ruc-cad/Bzb/Bzbn configs run the same code before and after the rebuild.

## Why the normalisation is sound

**Integers.** Two's-complement `+` and `*` of n-bit vectors are commutative and associative as functions of the bit vectors (they are + and × in Z/2ⁿ, for signed and unsigned alike). The cache returns a circuit computing `f(a,b)` where `f(b,a)` was asked for; for these f the two are the same function of the operand literals. This relies only on the circuits being correct implementations of the operation, the same assumption v5's sharing makes. (Upstream's `bv_utilst::unsigned_multiplier` itself swaps its operands when the second one is constant.) N-ary sums and products are sorted as a whole; after symex they are almost always binary.

**Floats** (`src/solvers/floatbv/float_utils.cpp` at develop `231236a902`, read for this). The claim is: for a fixed valid rounding mode, every output bit of `float_utilst::add_sub(x, y, false)` and of `float_utilst::mul(x, y)` is the same Boolean function of (x, y) as of (y, x), NaN results included.
- Both end in `round_and_pack(result)` = `pack(bias(rounder(result)))`, which depends only on the unpacked `result` (sign, exponent, fraction, NaN, infinity) and the rounding-mode bits. So it suffices that each field of `result` is symmetric in the two operands.
- `pack` (line 1527) maps every NaN to one canonical pattern: sign 0, exponent all ones, fraction 0…01, whatever the operands' payloads. So for a NaN result only the NaN flag matters, and NaN payloads cannot make the output order-dependent.
- `rounder` (line 1180) introduces a fresh variable only in `fraction_rounding_decision` for a rounding-mode value outside 0..4 (`prop.new_variable()`, "otherwise non-det"), which v5 already excludes from sharing.
- **`mul`** (line 526): fraction = `unsigned_multiplier(zext(f1), zext(f2))` at double width, i.e. the exact product, symmetric; exponent = `e1 + e2 + 1`, symmetric; sign = `s1 xor s2`; infinity = `inf1 or inf2`; NaN = `nan1 or nan2 or (zero1 and inf2) or (zero2 and inf1)`. All symmetric.
- **`add_sub`** (line 361, `subtract = false`): `src2_bigger` is the sign bit of `e1 - e2` (exponents sign-extended by one bit, so no overflow), i.e. `e1 < e2`.
  - If e1 ≠ e2, swapping the operands flips `src2_bigger`, and the selects (`bigger_exponent`, `new_fraction1/2`) pick the same values; `distance = |e1 - e2|` is the same; the shifted/stickied fraction, the sum or difference, `fraction_sign`, `result.fraction` and `result.exponent` are computed from the same values; `subtract_lit = s1 xor s2` is symmetric; `add_sub_sign = (sign of the operand with the bigger exponent) xor fraction_sign` is the same.
  - If e1 = e2, `src2_bigger` = 0 in both orders, the distance is 0, the shift is the identity with sticky bit 0. Same signs: the fraction sum is symmetric and `fraction_sign` = 0 (two guard bits on top), so the sign is s1 = s2. Different signs: the fraction is `|f1 - f2|` either way; if f1 ≠ f2, the sign is `s1 xor [f1 < f2]` in one order and `s2 xor [f2 < f1]` = `¬s1 xor ¬[f1 < f2]` in the other, the same; if f1 = f2 the fraction is 0, the zero flag is set and the sign is `zero_sign`, which is symmetric (`s1 or s2` under round-down, `s1 and s2` otherwise).
  - NaN = `(inf1 and inf2 and s1 ≠ s2) or nan1 or nan2`, symmetric; infinity = `¬NaN and (inf1 or inf2)`, symmetric; `infinity_sign = inf1 ? s1 : s2` differs between orders only when both are infinite with different signs, which is a NaN result (sign dropped by `pack`); zero flag = `¬(inf or NaN) and fraction = 0`, symmetric.
- `floatbv_minus` and `floatbv_div` are not touched (not commutative).

**Empirical check of the float argument** (unit tests `order_fadd.c`, `order_fmul16.c`, run without `--share-float-ops`, i.e. upstream circuits and no sharing, with a nondeterministic valid rounding mode, bit-for-bit comparison): see below. Float32 multiplication cannot be checked this way (24×24 multiplier equivalence is too hard for SAT), hence the 16-bit format for `mul`.

## Results

**Runs.** [run.sh](run.sh) `unit diff foc`, [run.out](run.out); 2026-12-18 23:13 – 2026-12-19 00:07. Binary: prototype rebuilt with v6 at 22:19 ([build.log](build.log): `ninja -j1`, 78 steps, no warnings), diff sha1 `e0d9566c5c79` printed by run.sh. Unit tests: MiniSat, `--no-standard-checks`, 2 GB. run.sh's `one()` did not pass `--verbosity 8`, so its logs lack the sharing statistics; I re-ran the eight `--share-float-ops` tests with it at 00:07 ([unit-tests/stats-v8.txt](unit-tests/stats-v8.txt), `logs/*.share.v8.log`; same verdicts).

**Unit tests** ([unit-tests/unit-results.txt](unit-tests/unit-results.txt), logs in [unit-tests/logs/](unit-tests/logs/)). `--show-vcc` confirms the swapped operands reach the formula: `a * b = y * x` in `comm`, `floatbv_plus(a, b, rm)` vs `floatbv_plus(b, a, rm)` in `order_fadd`, `floatbv_mult(a, b, rm)` vs `floatbv_mult(b, a, rm)` in `order_fmul16` ([logs/*.show-vcc.txt](unit-tests/logs/)), so the tests are not vacuous.

| test | what | no flag | `--share-float-ops` (v6) | shared (v6), of which found only by normalisation |
|---|---|---|---|---|
| comm | int `a*b == y*x`, `x = a`, `y = b` | TO 60 s | **✓ 0.1 s** | `*` 1 of 2; 1 |
| comm_plus | unsigned `a+b == y+x` | ✓ 0.1 s | ✓ 0.1 s | `+` 1 of 2; 1 |
| comm_fmul | float `a*b`, `y*x`, bitwise, RNE | TO 60 s | **✓ 0.1 s** | `floatbv_mult` 1 of 2; 1 |
| comm_fadd | float `a+b`, `y+x`, bitwise, RNE | ✓ 8.1 s | ✓ 0.1 s | `floatbv_plus` 1 of 2; 1 |
| comm_neg | int `a-b` vs `y-x`, float `c/d` vs `v/u` (both must FAIL) | FAILED 2 of 2 | FAILED 2 of 2 | 0 of 6; 0 (control: no wrong sharing) |
| int_ops (v5 test) | `*`, `/ 7`, shift through different symbols | – | ✓ 0.1 s | 3 of 6 (`shl`, `*`, `/`); 0. Same as v5 |
| div_var (v5 test) | nondeterministic division by zero must not be shared | – | FAILED | 0 of 0; 0. Same as v5 |
| cast (v5 test) | float typecasts | – | ✓ 0.1 s | 4 of 8 (`floatbv_typecast` 3/6 as in v5's README, plus `f*0.5f` vs `g*0.5f`, which v5's key matches too: 0 found only by normalisation) |
| order_fadd | float32 and float64 `a+b` vs `b+a`, bitwise, nondeterministic rounding mode 0..4, upstream circuits | **✓ 221 s** (2 of 2 properties) | – | – |
| order_fmul16 | `_Float16` `a*b` vs `b*a`, same | **TO 300 s** | – | – |

*Follow-up 2026-12-19 05:04–05:19* ([run-fmul16.sh](run-fmul16.sh), [run-fmul16.out](run-fmul16.out), [unit-tests/fmul16-results.txt](unit-tests/fmul16-results.txt), logs `unit-tests/logs/order_fmul16*.none.cad.log`; prototype v6 binary, upstream circuits, no `--share-float-ops`). Neither CaDiCaL nor a fixed rounding mode was enough to settle it:
- `order_fmul16.c` with `--sat-solver cadical` timed out at 900 s.
- [unit-tests/order_fmul16_rm.c](unit-tests/order_fmul16_rm.c) fixes the rounding mode with `-D RM=0..4`, giving one SAT problem per mode. All five timed out at 170 s each.
- The CNFs are small: 2,091 variables / 8,985 clauses for the nondeterministic mode, 1,916–1,966 / 8,288–8,460 for the fixed modes. Fixing the rounding mode did not help, so the rounding-mode case split is not the obstacle. Size is not either. The obstacle is presumably the multiplier miter itself: commutativity miters of multipliers are a known hard case for CDCL solvers.

**Differential** ([regression-diff-v6.json](regression-diff-v6.json), [regression-diff-v6.out](regression-diff-v6.out)): the 87 tests of v5's differential, same command: no disagreement, 87/87 as expected in default, share and share-cad, exit code 6 in the same 4 tests in every variant, each expecting 6 (`gcc_builtin_add_overflow/type-conflict*`, `pragma_cprover_enable_disable_multiple`, `saturating_arithmetric/typeconflict`), exactly as with v5 ([../share-float-ops/regression-diff.json](../share-float-ops/regression-diff.json)). The whole-suite run (E3, [../share-regression-full](../share-regression-full/README.md)) used v5, not v6.

**FOC** ([results-uf.md](results-uf.md), [results-real.md](results-real.md), logs in [logs-uf/](logs-uf/), [logs-real/](logs-real/); 900 s, `-m 2000`, CaDiCaL):

| proof | Ax-cad (v6 sharing) | Ap-cad (no sharing) | v5 Ax-cad ([../foc-hard](../foc-hard/README.md)) |
|---|---|---|---|
| foc_02l_mul_commutes (int32 `a*b == b*a`) | **✓ 0.1 s**, `*` 1 of 2 shared, found only by normalisation; CNF 6,745 vars / 36,107 clauses | TO 900 s; CNF 13,490 / 72,534 | not run (no commuted key in v5) |
| foc_10_step_modes, real | TO; 24 of 445 shared, 0 by normalisation; CNF 345,322 / 1,933,768 | – | TO; 24 of 445; same CNF |
| foc_10b_step_idq, real | TO; 12 of 244, 0 by normalisation; 164,641 / 990,098 | – | TO; 12 of 244; same CNF |
| foc_11_step_invpark_clarke, real | TO; 7 of 111, 0 by normalisation; 88,826 / 408,677 | – | TO; 7 of 111; same CNF |

**Findings.**
1. **v6 closes multiplier commutativity at the encoding level.** `a*b == b*a` (Scott's foc_02l) goes from a 900 s timeout to 0.1 s, with exactly one multiplier in the CNF (half the variables). The same holds for float `*` (comm_fmul: TO → 0.1 s). This is the one-line case Bitwuzla handles natively ([../foc-bitwuzla](../foc-bitwuzla/README.md), 0.07 s).
2. **It does nothing for the hard FOC proofs.** On the three real-arithmetic proofs the normalisation finds no extra sharing (0 hits found only by normalisation), the CNFs are identical to v5's, and all three still time out. So their products are not commuted copies of each other on identical literals; presumably the X2C and hand-written sides compute them from different intermediate signals (not checked product by product), and equal-operand matching in either order does not apply. Their hardness is elsewhere (foc-hard finding 5).
3. **No soundness problem seen.** The non-commutative controls still fail (comm_neg), the v5 unit tests give the same verdicts and statistics, and the 87-test differential is clean.
4. **Float argument, empirical support: half.** With the upstream circuits (no sharing), float32 and float64 addition are bitwise order-independent for every valid rounding mode, NaN results included (order_fadd, ✓ 221 s). The `_Float16` multiplication check did not finish in 300 s, so for `mul` the case rests on the code reading above. A run with a fixed rounding mode, or a longer timeout, would be the next step; I did not do it overnight (both slots were needed for E5). *(Note 2026-12-19 05:20: both were tried after E5 (CaDiCaL at 900 s; each of the 5 fixed modes at 170 s). All timed out, see the follow-up under the unit table. For `mul`, the argument still rests on reading the code. An exhaustive check over the 2^32 `_Float16` operand pairs, run natively in C, would be a cheap alternative; it was not done, and would test the C compiler's float16 multiplication, not CBMC's circuit.)*

**For PR1b.** v6's normalisation is small, sound by the argument above, and visible only on commuted duplicates, which the X2C proofs do not contain. Worth keeping as part of the sharing patch (it removes an obvious gap that a reviewer would ask about), but it is not a performance claim for the benchmarks.

**UAV, v6 vs v5** (`run.sh uav`, [run-uav.out](run-uav.out), 2026-12-19 03:22–04:04, [results-uav.md](results-uav.md), logs in [logs-uav/](logs-uav/); Ax-cad, 900 s, `-j2`; v5 from [../share-float-ops/results.json](../share-float-ops/results.json)). Same 6 of 10 proved (math 13 s, washout 0 s, modes 71 s, PI 244 s, filters 355 s, rudder 466 s; v5: 14, 0, 71, 243, 352, 472 s), the same 4 time out (EKF, GPS, lateral, longitudinal). In all 10 the sharing statistics and the CNF (variables and clauses before the SAT call) are identical to v5's, with 0 hits found only by normalisation. So v6 loses nothing on UAV and gains nothing there: the UAV duplicates are never commuted.
