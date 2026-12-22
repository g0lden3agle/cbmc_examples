# Peer review of the second draft (2026-12-22)

**Recommendation: major revision.** The engineering is careful, the soundness argument is clear, and publishing the raw results is what made this review possible. The main problems are what the results are credited to, and one missing comparison that changes how the fixed-point half of the paper reads.

**How this was checked.** The review was prepared with an AI assistant (Claude). It compares the paper's text at `553ba1c` with the saved results and notes in this repository. No CBMC runs were repeated, and the citations and the novelty claim were not checked independently. Table and section numbers are those in `main.pdf`.

---

## Major points

### 1. The abstract credits interval enclosures for proofs that mostly do not need them

The abstract says lazy interval enclosures "proved all ten hard UAV obligations". The configuration that did so also uses lazy congruence, and the repository's own ablations point to congruence plus delayed bit-blasting instead:

| Configuration | Hard UAV proofs | Source |
|---|---|---|
| Intervals without lazy congruence, MiniSat / CaDiCaL (`B`, `B-cad`) | 3/10, 4/10 | `runs/Ryzen-7-5800X-8-8c16t-30g-20261220-0819`, part 1 |
| Intervals with lazy congruence, MiniSat (`D`) | 10/10 | same |
| Point lemmas only, no intervals, with lazy congruence (`P`) | 7 of the 8 tried, all but the EKF | [x2c-ablation](../../test/cbmc/bench/experiments/results/x2c-ablation/README.md) (2-core machine) |
| Tuned refinement, no intervals, CaDiCaL (`S2-refine-cad`) | 9/10, including the EKF | Table 2 |

The ablation's own conclusion is that the interval bounds are not what proves the step proofs. The paper never mentions it.

**Suggested change:** report ablations `B`, `E` and `P` in Section 6, and reword the abstract, Section 4.3 and the conclusion so that they credit the combination.

### 2. The "hardest" fixed-point proofs already pass with the multiplication stub

All 20 cones in Table 3, including the six hard ones, also exist in an abstracted version that replaces `*` and `/` with an uninterpreted function. Stock CBMC 6.11 with MiniSat proves every one of those in under 50 s (`runs/Ryzen-7-5800X-8-8c16t-30g-20261220-0819`, part 7, configuration `Au`):

| Cone | Stubbed, stock CBMC | Real arithmetic, best column of Table 6 |
|---|---|---|
| Speed filters | 10 s | 262 s |
| Clarke | 2.0 s | 317 s |
| Park | 11 s | 1.8 s |
| Inverse Park | 7.7 s | 1.2 s |
| q-axis current loop | 21 s | 71 s |
| Voltage limiter | 47 s | 2.2 s |

[`foc_mul_uf.c`](../../test/cbmc/stubs/foc_mul_uf.c) states that the stub over-approximates the product, so a proof with it holds for the real arithmetic. [`test/cbmc/README.md`](../../test/cbmc/README.md) describes the real-arithmetic builds as being for solver comparisons only.

A reader of the paper cannot tell any of this. The results of the 46 abstracted proofs are not tabulated, and Section 8 never suggests trying the stub first.

**Suggested change:** report the abstracted results next to Table 3, say plainly that the real-arithmetic cones are a solver stress test, and make the stub the first recommendation for Q31 code. The real-arithmetic work can then be motivated as removing the need for a hand-written stub.

### 3. SAT sweeping is missing as a baseline and as related work

Section 5.3 finds that every hand-code intermediate equals some generated-code intermediate. Finding such internal equivalences by simulation, proving them one at a time and merging them is what SAT sweeping (fraiging) does in hardware equivalence checking. It is the obvious comparison for these miters. `doc/foundations/change-of-basis-for-decision-procedures.md` already discusses it and cites Kuehlmann and Mishchenko, but the paper does not.

**Suggested change:** discuss it in Section 9, and ideally run ABC on the exported miters.

---

## Statements that contradict the paper's own data

1. **Section 6.2, speed filters.** The text says only dyadic refinement proves them within an hour. Table 6 shows bit-blasting with sharing at 1153 s (19 min) and Bitwuzla at 1838 s (31 min). The same bullet goes on to give those times.
2. **Guideline 3.** It recommends dyadic intervals with MiniSat "with commutative matching off" because matching "costs the EKF proof under both". Table 5 shows that setup proving the EKF in 124 s with matching on. The caption of Table 5 has the same problem.
3. **Table 5, the "--" cell.** The saved results do have a prototype run of dyadic refinement without matching under CaDiCaL on the default harness (`D-cad`), and it times out too. So matching is not shown to be the cause of the CaDiCaL timeout in that row.
4. **Table 8, swapped operands.** It calls matching "useless without integer points". In Table 3, the q-axis current loop is proved in 279 s with matching and without integer points.
5. **Abstract, "fixes for six upstream defects".** Section 7.2 lists fixes for five. Issue 02 is not fixed, and the A4 commit fixes something that is not on the list. Issue 02 is also called "reported", while [`doc/upstream-drafts/README.md`](../upstream-drafts/README.md) says nothing has been filed.
6. **"Prove it valid" (abstract) and "provably valid" (conclusion).** Section 10.1 says commutativity of binary32 multiplication rests on the binary16 check and the shared circuit generator. The `<math.h>` lemmas rest on an assumed library error bound. Both claims need that qualification.
7. **Section 6.4 and Guideline 1.** "Every configuration fails on the uncut whole-step proofs" is followed in the next sentence by one that is proved in 138 s.

---

## Gaps in the evidence

- **Noise is larger than stated.** Section 10.1 gives about ±4% for the UAV cells. The same dyadic + CaDiCaL binary and flags took 421 s on Clarke in Table 3 and 323 s in Table 6; the speed filters took 292 s and 262 s. Only the time and memory limits differ. Repeating the headline cells with different solver seeds would separate machine load from search luck.
- **Table 2 changes two things at once.** The step from 1 to 7 proofs in Section 5.2 compares upstream refinement under MiniSat with congruence under CaDiCaL. The saved results include congruence under MiniSat (`Ruc`), which also proves 7, so the fair comparison is available and supports the claim.
- **Section 5.1, "from 2 to 6".** Neither cited table shows the unshared CaDiCaL result. The 2/10 row in Table 7 is MiniSat *with* sharing.
- **Range and `<math.h>` properties.** Section 4.3 and Guideline 6 say enclosures are the only mechanism that helps, but the paper gives no numbers for them.

---

## What is worth keeping as it is

- The separation between soundness (Section 3) and performance (everything else).
- The section on ideas that paid off little, and the honest treatment of the unrefuted EKF mutant.
- Tables generated by a script from frozen results.
