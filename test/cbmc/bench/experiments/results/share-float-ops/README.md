# Eager CBMC with circuit sharing on operand literals (patches v4 and v5 done)

**Question.** Bit-precise Bitwuzla proves uav_02 (math blocks) and uav_04 (washout) instantly, where eager CBMC times out (MiniSat, CaDiCaL) or takes 598 s (CaDiCaL, washout). On uav_02 the cause is that CBMC builds two division circuits over the same literals, one per side of the miter, because `bv_cache` is keyed by expression and the hand-code operands are different SSA symbols mapped to the same literals ([../smt-solvers/vacuity](../smt-solvers/vacuity/README.md)). How much of the X2C gap, and of the fork's advantage, does plain sharing close in the eager path?

**Change** (experiment flag `--share-float-ops`, off by default; in the prototype clone `~/cbmc-bench/refine-congruence`, [../../patches/refine-congruence-prototype-v4.patch](../../patches/refine-congruence-prototype-v4.patch), about 40 lines of it): `boolbvt::convert_floatbv_op` keeps a map (operation, type, lhs literals, rhs literals, rounding-mode literals) → result literals and returns the existing circuit on a hit. A float circuit is a function of its input literals, so reuse is sound. Also set for `--dimacs`. Prints `float operations shared: h of n`. Not covered: typecasts, integer multiply/divide, the refinement path (`--refine-arithmetic` has its own conversion; `--refine-congruence` does the lazy version there).

**Already measured** (uav_02 CNF, CaDiCaL 2.1.3 standalone): without the flag 39,431 vars / 160,628 clauses, TO at 600 s; with it 34,599 / 137,372, 1 of 13 float operations shared (the division), UNSAT in 16.7 s ([math-dimacs-share.log](math-dimacs-share.log), [math-cnf-share-size.txt](math-cnf-share-size.txt)).

**Configs.** Same binary for both (`~/cbmc-bench/refine-congruence/bench-cadical/build/bin/cbmc`, develop `231236a902` + patch v4, MiniSat): As = eager + `--share-float-ops`, Ap = eager, flags off (control). 10 UAV proofs, 900 s, `-j2`, `-m 2000`. [run_queue.sh](run_queue.sh), [run.out](run.out).

**Result, MiniSat** (2026-12-18 05:22–07:37, one run per cell; [results.md](results.md), [run.out](run.out)):

| proof | float ops shared (As) | As: eager + sharing | Ap: eager | Bzb: Bitwuzla bit-precise | A-cad: eager, CaDiCaL (6.11) | D: fork |
|---|---|---|---|---|---|---|
| uav_02 math blocks | 1 of 13 | **✓ 181 s** | TO | ✓ 0 s | TO | TO |
| uav_03 PI | 2 of 11 | TO | TO | ✓ 348 s | TO | ✓ 1 s |
| uav_04 washout | 5 of 10 | **✓ 0 s** | TO | ✓ 0 s | ✓ 598 s | ✓ 0 s |
| uav_10 step, modes | 0 of 45 | ✓ 67 s | ✓ 68 s | ✓ 70 s | ✓ 101 s | ✓ 89 s |
| uav_11 step, filters | 18 of 85 | TO | TO | ✓ 74 s | TO | ✓ 115 s |
| uav_12 step, rudder | 5 of 62 | TO | TO | ✓ 158 s | TO | ✓ 76 s |
| uav_13 step, EKF | 19 of 381 | TO | TO | TO | TO | ✓ 216 s |
| uav_14 step, GPS | 4 of 110 | TO | TO | TO | TO | ✓ 143 s |
| uav_15 step, lateral | 1 of 113 | TO | TO | TO | TO | ✓ 178 s |
| uav_16 step, longitudinal | 4 of 122 | TO | TO | TO | TO | ✓ 144 s |
| **proved** | | 3 | 1 | 6 | 2 | 9 |

- **Sharing alone turns two timeouts into proofs.** Washout collapses completely (5 of 10 operations shared, 0 s). Math blocks needs only the shared division, then 181 s of MiniSat; standalone CaDiCaL on the same CNF took 17 s, hence the CaDiCaL follow-up.
- **It does not explain Bitwuzla's PI, filters and rudder proofs** *(under MiniSat; superseded: with CaDiCaL, sharing does close all three, see the v5 result below)*. There 2–18 operations are shared and eager CBMC still times out, while Bitwuzla needs 74–348 s. The remaining candidates are Bitwuzla's word-level preprocessing (on uav_02 it cut the CNF 4× and the time from 15 s to 0.04 s), sharing CBMC still misses (typecasts and integer operations are not covered), and the SAT solver.
- **The fork's 9/10 stays out of reach** of both eager sharing and Bitwuzla on the four big step proofs: those need equalities found semantically, not syntactically.

## Patch v5: typecasts and integer operations (Scott, 2026-12-18: "extend --share-float-ops to typecasts and integer ops")

**Change** ([../../patches/refine-congruence-prototype-v5.patch](../../patches/refine-congruence-prototype-v5.patch); the float-only code in `boolbv_floatbv_op.cpp` is back to upstream). One literal-keyed cache in `boolbvt::convert_bv`: on a `bv_cache` miss for a shareable expression, convert the operands, look up (operation, result type, operand types, operand literals), and reuse the circuit on a hit. Shareable, all on signed/unsigned/bv/float types only:
- float `+ - * /` (`floatbv_*`), `floatbv_typecast`, `floatbv_round_to_integral`: only with a **valid constant rounding mode**. The float rounder returns a fresh unconstrained bit for a rounding-mode value outside 0..4, so with a symbolic rounding mode the circuit is not a function of its inputs. This also tightens v4, which did not check. In these proofs the rounding mode is always the constant 0 after symex.
- plain `typecast` between those types;
- integer `+ - *`, unary minus, `<< >> >>>`;
- integer `/ %` only when a divisor bit is the constant-true literal. CBMC's divider leaves quotient and remainder unconstrained for a zero divisor, so two divisions by zero may differ, and sharing them would hide behaviour.
- Not shared: if-then-else, comparisons and Boolean structure (literals). In uav_03 (PI) these block further sharing: both sides compute `yp + i_old` in the same order, but the integrator operand is a merge (first call or not), and each side's if-then-else is a separate multiplexer over differently built conditions.
Statistics line: `operations shared: h of n (shared/total: <op> h/n ...)`.

**Unit tests** ([unit-tests/](unit-tests/), prototype binary, `--no-standard-checks`): `int_ops.c` (multiply, divide by 7, shift, through different SSA symbols): no sharing TO at 60 s; with sharing 3 of 6 shared, SUCCESS instantly. `div_var.c` (`a / c` and `x / y` with `x = a`, `y = c`, assert equal or `c != 0`): FAILED with and without the flag, i.e. the non-deterministic division by zero is not shared. `cast.c`: 3 of 6 float typecasts shared, SUCCESS.

**Sharing on the block proofs** (CNF dumps): uav_02 math 9 of 45 shared (division 1/2, typecasts 8/31; v4: 1 of 13), CNF 32,415 vars / 128,444 clauses (v4 34,599 / 137,372); uav_03 PI 2 of 12 (the two multiplications); uav_04 washout 5 of 10 (as v4).

**Protocol** ([run_queue3.sh](run_queue3.sh), [run3.out](run3.out), 2026-12-18 12:45–15:36). Regression differential (default, `--share-float-ops`, `--share-float-ops --sat-solver cadical`), then on the 10 UAV proofs, all with the same prototype binary: Ax-cad (sharing, CaDiCaL 3.0.0), Ap-cad (same-binary control: no sharing, CaDiCaL), Ax (sharing, MiniSat). 900 s, `-j2`, `-m 2000`.

**Regression differential** ([regression-diff.json](regression-diff.json), [regression-diff.out](regression-diff.out)): 87 CORE tests in the 70 matching directories (float, arithmetic, integer, cast, shift, overflow; an earlier version of this README said 151 directories, which was wrong). All 87 as expected in all three variants, no verdict disagreements. The 4 tests counted as "errors" expect exit code 6 and get it.

**Result, v5** ([results.md](results.md), [results.json](results.json), [logs/](logs/); wall time in s, single runs; As and Bzb from above):

| proof | shared ops (v5) | **Ax-cad**: sharing, CaDiCaL | Ap-cad: no sharing, CaDiCaL | Ax: sharing, MiniSat | As: v4 sharing, MiniSat | Bzb: Bitwuzla bit-precise |
|---|---|---|---|---|---|---|
| uav_02 math blocks | 9 of 45 | **✓ 14** | TO | TO | ✓ 181 | ✓ 0 |
| uav_03 PI | 2 of 12 | **✓ 243** | TO | TO | TO | ✓ 348 |
| uav_04 washout | 5 of 10 | ✓ 0 | ✓ 456 | ✓ 0 | ✓ 0 | ✓ 0 |
| uav_10 step, modes | 0 of 160 | ✓ 71 | ✓ 73 | ✓ 66 | ✓ 67 | ✓ 70 |
| uav_11 step, filters | 18 of 212 | **✓ 352** | TO | TO | TO | ✓ 74 |
| uav_12 step, rudder | 5 of 179 | **✓ 472** | TO | TO | TO | ✓ 158 |
| uav_13 step, EKF | 31 of 503 | TO | TO | TO | TO | TO |
| uav_14 step, GPS | 19 of 227 | TO | TO | TO | TO | TO |
| uav_15 step, lateral | 17 of 204 | TO | TO | TO | TO | TO |
| uav_16 step, longitudinal | 4 of 215 | TO | TO | TO | TO | TO |
| **proved** | | **6** | 2 | 2 | 3 | 6 |

**Findings.**
1. **Sharing triples what eager CBMC proves with CaDiCaL:** 6/10 against 2/10 for the same binary and solver without it. These are exactly the 6 proofs bit-precise Bitwuzla proves, at comparable cost: faster on PI (243 s vs 348 s), slower on math (14 s vs 0 s), filters (352 s vs 74 s) and rudder (472 s vs 158 s). So on these proofs the eager-CBMC-to-Bitwuzla gap is sharing plus the SAT solver. That corrects the v4 MiniSat conclusion above, which put PI, filters and rudder down to something else.
2. **The SAT solver matters as much as sharing, and MiniSat is erratic here.** On identical CNFs, sharing with MiniSat (Ax) proves 2/10. On uav_02 the v5 CNF (32,415 variables) times out under MiniSat, while v4's larger one (34,599) took 181 s; CaDiCaL proves v5's in 14 s. These are single runs, so the MiniSat difference is not evidence about v4 vs v5. *(Note, 2026-12-19 overnight: repeats of identical runs vary by ≤ 4%, MiniSat configs included ([../repeats](../repeats/README.md)); so this is MiniSat reacting to the small change in the formula, not run-to-run noise. It is still not evidence about v4 vs v5 as such.)*
3. **v5's additions barely touch the UAV proofs.** The only newly shared operations are float typecasts (uav_02 8, EKF 12, GPS 15, lateral 16). No integer operation or plain typecast is shared in any UAV proof. With no v4 + CaDiCaL run, the UAV gain cannot be split between v4→v5 and MiniSat→CaDiCaL. The integer part is exercised only by the unit tests here, and by the FOC runs in [../foc-hard](../foc-hard/).
4. **Cost.** Where nothing is shared (modes, 0 of 160) the CNF is identical and peak RSS is the same (259 MB vs 260 MB). Washout's CNF halves (16,556 → 8,566 variables) and its peak RSS drops from 60 MB to 20 MB.
5. **Still out of reach:** EKF, GPS, lateral and longitudinal. Up to 31 operations are shared and every eager config times out; the fork (D) proves all four. These need equalities found semantically, not syntactically.

**For the paper / PR1b.** A change of about 130 lines to the eager encoder, with no refinement, takes eager CBMC from 2/10 to 6/10 on the X2C proofs with CaDiCaL and matches bit-precise Bitwuzla. The remaining 4 are where CEGAR with lazy congruence earns its keep. Caveats: single runs, `-j2`, 900 s, one machine.
