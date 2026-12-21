# `doc/paper/` — Research Paper Workspace (`LaTeX` $\to$ `PDF`)

This folder will hold the `LaTeX` source, figures/tables generated from `test/cbmc/bench/runs/`, and compiled `PDF` for the study's comprehensive technical paper once the final Ryzen 7 5800X run lands.

## Provisional Scope & Core Thesis

**Working Theme:** *Change of Basis in Bit-Precise Software Equivalence and Numerical Model Checking: Congruence, Dyadic Wavelets, and Embedded Controller Case Studies*

Rather than pitching a single solver heuristic in isolation, the paper synthesizes the theoretical and empirical results across all three embedded controller families in `cbmc_examples` (**Blinky** Q15/Q30, **FOC** 46-proof Q31 motor controller, **UAV** Float32 flight controller & attitude EKF) and the `dyadic_refinement` / `basis_experiments` micro-benchmarks:

1. **Basis Duality (Equivalence Miters vs. Numerical Enclosures):**
   - On *equivalence miters* between model-generated (X2C) and refactored hand C code, both sides compute the same arithmetic on equal intermediate values behind different SSA/mux structures. **Lazy congruence modulo commutativity** (`D`, `XD-comm`, `Rucc`) is the decisive basis change—outperforming eager bit-blasting, external SMT solvers (Bitwuzla, cvc5, MathSAT ACDCL, Z3), and algebraic ring normal forms (`--polynorm`).
   - On *range, magnitude, and `<math.h>` obligations* where no paired circuit exists, congruence hits are zero and **MSB-first dyadic MRA wavelets** ($M=1$ Haar boxes + $M=2$ shift-and-add linear envelopes + $\pm u\text{ ULP}$ target-`libm` models) provide sound, complete reasoning and $1.4\times\text{–}11.1\times$ speedups over 0th-order boxes.
2. **Diagnostic Basis Selection Before Solver Engineering:**
   - **Offline trace relation mining (`X5`)** over native executions rapidly distinguishes whether unproved miters require linear/ring recombination (`H18`, refuted on FOC) or congruence across commuted intermediate signals (`X1b`, confirmed and proved in `2–4 s`).
   - **Exhaustive bit-parallel CNF simulation (`X6`, the "point basis")** serves as an exact decision procedure for narrow ($\le 32$-bit) operator miters (`_Float16` `mul` across all 5 IEEE-754 rounding modes) where CDCL times out, exposing real solver encoding bugs (`ROUND_TO_AWAY` overflow).
3. **Controlled Negative Results & Compositional Proof Craft:**
   - Mechanistic ablations explaining why 2-adic LSB slices (`X3`) degrade Q31 fixed-point (`>> 31` consumes MSBs), why word-level polynomial/shift normal forms (`X1`, `X2`) close algebraic identities without flipping non-regrouped controller cones, why flat IEEE class lemmas (`X4`) do not order search without a separate stage, and why **two-sided compositional cuts and cone splitting (`CS9`)** remain essential complements to solver transforms.

## Planned Directory Layout (Post-Ryzen Freeze)

```text
doc/paper/
├── README.md          # This overview & evidence map
├── future-work.md     # Open hypotheses & post-paper directions
├── Makefile           # Reproducible pdflatex/latexmk build + table generator script
├── main.tex           # Paper master file
├── sections/          # Modular LaTeX sections (intro, background, mra, congruence, bench, negative, conclusion)
├── tables/            # Auto-generated LaTeX tables directly from test/cbmc/bench/runs/*.json
└── refs.bib           # Verified BibTeX bibliography (from doc/foundations/references.md & dyadic_mra_theory.md)
```

## Future Work & Open Directions

See [future-work.md](future-work.md) for the structured list of open theoretical hypotheses, solver extensions, and upstreaming tasks intentionally deferred beyond the `paper-v1` experimental freeze.
