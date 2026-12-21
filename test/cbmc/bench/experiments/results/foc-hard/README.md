# FOC (X2C FiP32 field-oriented control): the three hard proofs, abstracted and real arithmetic (done)

**Question.** Scott's FOC example (cbmc_examples `f0b557d`, 46 `foc_*` proofs, stock cbmc + MiniSat results in `test/cbmc/bench/foc_results_minisat.md`) is the third benchmark family. Its equivalence proofs replace every product and quotient of two non-constant operands with an uninterpreted-function memo table: the same operand pair gives the same fresh result (`FOC_MUL_UF=1`, `stubs/foc_mul_uf.c`). That is the manual version of what lazy congruence (D, Ruc) and literal sharing (Ax) do automatically. So: (1) do the methods help on the three proofs stock cbmc does not finish, and (2) can they do without the hand abstraction?

**Proofs.** `foc_10_step_modes` (monolithic induction step; stock cbmc runs out of memory at 2 GB), `foc_10b_step_idq` (id and iq as one formula; TO), `foc_11_step_invpark_clarke` (854 s of 900 in Scott's run).

**Variants.** UF = as committed. Real = the same proofs with the real `*` and `/` (`make FOC_MUL_UF=0`, gotos in `gotos-real/`; `run_bench.py --foc-real-arith`; added 2026-12-18, uncommitted in cbmc_examples, after Scott said refactoring FOC to make it more useful is fine). Same property, no abstraction. Check: the UF gotos call the stubs 20 / 17 / 5 times, the real ones 0; the cbmc arguments differ only by the stubs' unwind bounds.

**Configs.** A = fork binary `~/cbmc` (6.11.0 `a682298e0c`), eager, MiniSat (the upstream code path). Ap-cad / Ax-cad = prototype `~/cbmc-bench/refine-congruence` (develop `231236a902` + patch v5), eager, CaDiCaL 3.0.0, without / with `--share-float-ops`. D = `~/cbmc-lazy-congruence` (6.11.0 `9cfe6859de` + lazy congruence), `--refine-dyadic`, MiniSat. Ruc = prototype, `--refine-arithmetic --refine-congruence`, MiniSat. 900 s, `-j2`, `-m 2000` (address space). [run_queue.sh](run_queue.sh), [run.out](run.out); 2026-12-18 15:38–18:44.

**Result** ([results-uf.md](results-uf.md), [results-real.md](results-real.md), logs in `logs-uf/` (not in the repository), `logs-real/` (not in the repository); single runs; CNF = variables / clauses as reported before the (first) SAT call):

| proof | variant | A | Ap-cad | Ax-cad | D | Ruc |
|---|---|---|---|---|---|---|
| foc_10_step_modes | UF | OOM 21 s | OOM 18 s | OOM 18 s | OOM 20 s | OOM 19 s |
| | real | TO | TO | TO | TO | TO |
| foc_10b_step_idq | UF | TO | TO | TO | TO | TO |
| | real | TO | TO | TO | TO | TO |
| foc_11_step_invpark_clarke | UF | TO | **✓ 265 s** | **✓ 269 s** | TO | TO |
| | real | TO | TO | TO | TO | TO |

CNF sizes (thousands of variables / clauses):

| proof | variant | A (eager) | Ax-cad (sharing) | D | Ruc |
|---|---|---|---|---|---|
| foc_10_step_modes | UF | out of memory before a CNF is reported (peak RSS 1,878,548–1,942,296 kB) | | | |
| | real | 372 / 2,056 | 345 / 1,934 | 299 / 699 | 257 / 552 |
| foc_10b_step_idq | UF | 521 / 2,231 | 521 / 2,248 | 521 / 2,231 | 521 / 2,232 |
| | real | 185 / 1,079 | 165 / 990 | 88 / 177 | 150 / 360 |
| foc_11_step_invpark_clarke | UF | 160 / 575 | 160 / 585 | 160 / 575 | 160 / 576 |
| | real | 102 / 470 | 89 / 409 | 145 / 519 | 80 / 184 |

**Findings.**
1. **Negative overall: no method gets beyond plain CaDiCaL.** 2 of 30 runs succeed, both on foc_11 with the hand abstraction and CaDiCaL (265 s without sharing, 269 s with). The MiniSat configs (A, D, Ruc) time out on it; Scott's stock-MiniSat run took 854 s alone on the machine, so under `-j2` it is past the edge. On these UF formulas CaDiCaL is the only thing that helps.
2. **With the hand abstraction, the refinement configs have nothing to refine.** D's and Ruc's UF CNFs are the same size as eager (foc_10b 521 k variables in all five), because the products the methods would abstract are already memo-table lookups (if-then-else chains over the table), and those are converted eagerly. Sharing finds 21–43 operations, mostly typecasts, which cost nothing in the CNF (foc_11: identical variable count with and without).
3. **The abstraction is what exhausts memory on foc_10_step_modes.** With the UF table, all five configs die after symex (11 s), before a CNF is reported. This matches Scott's diagnosis: every product reads the one 128-entry table, so slicing keeps the whole step. With real arithmetic the same proof fits easily (eager 372 k / 2.06 M) and only times out.
4. **Without the abstraction, the methods mostly shrink the formula but do not finish.** Ruc cuts the clauses to 27–39% of eager on all three (foc_10 2.06 M → 0.55 M, foc_11 470 k → 184 k). D cuts them to 16% on foc_10b and 34% on foc_10, but its foc_11 CNF is larger than eager (519 k vs 470 k clauses). Sharing now shares integer products for the first time (`*` 4 of 56, 2 of 24, 1 of 12), plus casts, negations and the float multiplications of the Q31 conversions, and trims the CNF by 6–13%. All 15 real-arithmetic runs still time out. The refinement log lines of D and Ruc name only float operations (the float ↔ Q31 conversions); I have not checked how the 64-bit integer products are handled inside their refinement loops.
5. **Why FOC differs from UAV.** The UAV proofs are float equivalences where the two sides perform the same operations on the same operands, so structural or lazy congruence closes them. The FOC formulas are dominated by 64-bit integer products, where equal-operand matching helps little and multiplier equivalence is hard for SAT: Scott's `foc_02l_mul_commutes` (`a * b == b * a`, int32) times out with stock cbmc. The literal-keyed sharing cache does not normalise operand order, so it would not catch `b * a` against `a * b` either. *(Note, 2026-12-19 overnight: patch v6 normalises the order; it proves foc_02l in 0.1 s but finds no commuted duplicates in these three proofs, which still time out: [../share-commutative](../share-commutative/README.md). Bitwuzla on them: [../foc-bitwuzla](../foc-bitwuzla/README.md).)*

**For the paper.** FOC is a useful negative family. It shows where the methods stop: fixed-point code with wide integer products needs a hand abstraction (or something stronger than congruence) whatever the back end. It also shows a cost of hand abstraction: on foc_10 the UF table, not the arithmetic, exhausts memory. Not tried (no new runs, per Scott): commutativity-normalised sharing, the smaller FOC proofs in the real variant to find where the methods stop, CaDiCaL for D and Ruc. Caveats: single runs, `-j2`, 900 s, one machine; A, D and Ruc used MiniSat.

**Update 2026-12-20 (second machine; [../ryzen-5800x](../ryzen-5800x/README.md)).** At the same 900 s / 2 GB on a machine about 2–4× faster, foc_11 with the UF abstraction is proved by A (669 s), D (783 s) and Ruc (513 s), and by Ap-cad/Ax-cad in 134/129 s. With real arithmetic it still times out under all 5 configs. At 3600 s / 8 GB: foc_10 (UF) times out under A, D and Ruc instead of the 2 GB OOM; Ap-cad and Ax-cad still OOM (7.4 GB after 21 s); Bzb ERROR at 5.95 GB, probably Bitwuzla out of memory again. foc_10b times out under all 5 configs.
