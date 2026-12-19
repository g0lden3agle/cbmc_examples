# Vacuity and encoding checks for uav_02 math blocks (2026-12-18)

Bit-precise Bitwuzla (Bzb) and cvc5 (Cvb) prove uav_02 in 0-1 s, where eager CBMC times out with MiniSat and CaDiCaL. Checks:

**Mutants** (test/cbmc/bench/mutant_proof.sh builds the goto; then the benchmark's own command line from logs/uav_02_math_blocks/{Bzb,Cvb}.log, restricted with `--property` to the assertion the mutation touches; `cmd-*.txt`, `dirs.txt`, `p-*.log`):

| mutant (hand-code/uav/uav_math.c) | property | Bzb | Cvb |
|---|---|---|---|
| `uav_abs`: `x < 0.0f` → `x < -1.0f` | harness.assertion.4 | sat (ERROR: model unreadable) 0.4 s | sat 0.5 s |
| `uav_safe_div`: `lhs / rhs` → `(lhs * 2.0f) / (rhs * 2.0f)` (differs only on overflow/underflow) | harness.assertion.3 | sat 0.6 s | sat 2.8 s |
| control: whitespace only | assertion.4 / .3 | ✓ 0.4 s / ✓ 0.4 s | ✓ 0.4 s / ✓ 0.7 s |

(The first attempt, `{abs,div}-{Bzb,Cvb}.log` and `*.bench.log`, ran all 4,398 properties of the mutant goto, including standard checks that are not in the benchmark goto's 400, so its ERRORs are not evidence; superseded by the table.)

**Same SAT solver, different encodings** (CaDiCaL 2.1.3 standalone, `cadical -q`, 2 GB, [cnf-sizes.txt](cnf-sizes.txt)):

| CNF of uav_02 (all 10 assertions) | vars / clauses | CaDiCaL |
|---|---|---|
| CBMC eager (`--dimacs`, develop prototype, flags off) | 39,431 / 160,628 | TO (600 s) |
| CBMC eager + `--share-float-ops` (1 of 13 float operations shared: the division) | 34,599 / 137,372 | 16.7 s |
| Bitwuzla, `--no-abstraction --no-preprocess --rewrite-level 0 --write-cnf` | 37,709 / 127,282 | 14.6 s |
| Bitwuzla, `--no-abstraction --write-cnf` (default preprocessing) | 11,873 / 40,393 | 0.04 s |

Bitwuzla itself: 0.03 s default, 0.04 s without abstraction, 1.7 s without variable substitution, 2.0 s without preprocessing, 0.7 s with preprocessing, rewriting and abstraction all off.

**Mechanism.** In the SMT-LIB dump the X2C division is `div(a, b, RNE)` and the hand-code division is `div(lhs, rhs, RNE)` with `lhs := a`, `rhs := b` as `define-fun`s, so after macro expansion they are one hash-consed term and one divider circuit. CBMC maps `lhs` to the same literals as `a` but caches conversions by expression, so it builds two dividers and leaves the SAT solver a division miter. Sharing that single operation in CBMC (`--share-float-ops`, results/share-float-ops) takes the same CaDiCaL from > 600 s to 17 s, matching Bitwuzla's unpreprocessed CNF; Bitwuzla's word-level preprocessing (mainly variable substitution) does the rest.
