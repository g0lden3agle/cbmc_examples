# References

Written from memory (Claude, 2026-12-17; AS04, ALS08, NPZ24, RS09, AP10 added later the same day). Authors, titles and venues are believed correct; **check every entry (and add DOIs) against the publisher before anything is public.** Mark the "Checked" column when done.

| Key | Reference | Used for | Checked |
|---|---|---|---|
| Ack54 | W. Ackermann. *Solvable Cases of the Decision Problem.* North-Holland, 1954. | Ackermann's reduction (functional consistency lemmas) | |
| BCF+06 | R. Bruttomesso, A. Cimatti, A. Franzén, A. Griggio, A. Santuari, R. Sebastiani. "To Ackermann-ize or not to Ackermann-ize? On Efficiently Handling Uninterpreted Function Symbols in SMT(EUF ∪ T)." LPAR 2006. | Lazy/dynamic Ackermannization | |
| BD94 | J. R. Burch, D. L. Dill. "Automatic Verification of Pipelined Microprocessor Control." CAV 1994. | Uninterpreted functions in equivalence checking | |
| BKO+07 | R. E. Bryant, D. Kroening, J. Ouaknine, S. A. Seshia, O. Strichman, B. Brady. "Deciding Bit-Vector Arithmetic with Abstraction." TACAS 2007. | Abstraction refinement for bit-vector arithmetic | |
| BKW09 | A. Brillout, D. Kroening, T. Wahl. "Mixed Abstractions for Floating-Point Arithmetic." FMCAD 2009. | Origin of CBMC's `--refine-arithmetic` floating-point refinement, which the fork extends | |
| BDG+14 | M. Brain, V. D'Silva, A. Griggio, L. Haller, D. Kroening. "Deciding Floating-Point Logic with Abstract Conflict Driven Clause Learning." Formal Methods in System Design, 2014. | Interval reasoning for FP inside the solver (ACDCL) | |
| HGBK12 | L. Haller, A. Griggio, M. Brain, D. Kroening. "Deciding Floating-Point Logic with Systematic Abstraction." FMCAD 2012. | Same line of work, conference version | |
| BSS19 | M. Brain, F. Schanda, Y. Sun. "Building Better Bit-Blasting for Floating-Point Problems." TACAS 2019. | Cost of FP bit-blasting (symfpu) | |
| CGI+18 | A. Cimatti, A. Griggio, A. Irfan, M. Roveri, R. Sebastiani. "Incremental Linearization for Satisfiability and Verification Modulo Nonlinear Arithmetic and Transcendental Functions." ACM Transactions on Computational Logic, 2018. | Tangent/secant lemmas from spurious models; closest analogue of §5–§6 | |
| CGJ+00 | E. Clarke, O. Grumberg, S. Jha, Y. Lu, H. Veith. "Counterexample-Guided Abstraction Refinement." CAV 2000. | CEGAR | |
| GKC13 | S. Gao, S. Kong, E. M. Clarke. "dReal: An SMT Solver for Nonlinear Theories over the Reals." CADE 2013. | Interval constraint propagation, branch-and-prune by bisection | |
| GS09 | B. Godlin, O. Strichman. "Regression Verification." DAC 2009. | Equivalence of program versions via uninterpreted functions (also the case study's compositional cuts) | |
| IEEE19 | IEEE Std 754-2019, *IEEE Standard for Floating-Point Arithmetic.* | Rounding, monotonicity, correctly rounded sqrt | |
| KS16 | D. Kroening, O. Strichman. *Decision Procedures: An Algorithmic Point of View*, 2nd ed. Springer, 2016. | Textbook treatment of Ackermann's reduction, bit-blasting, abstraction | |
| Mal89 | S. Mallat. "A Theory for Multiresolution Signal Decomposition: The Wavelet Representation." IEEE TPAMI, 1989. | Only for the MRA vocabulary in the ADR | |
| MBD+18 | J.-M. Muller et al. *Handbook of Floating-Point Arithmetic*, 2nd ed. Birkhäuser, 2018. | Directed rounding, monotonicity, libm accuracy | |
| MKC09 | R. E. Moore, R. B. Kearfott, M. J. Cloud. *Introduction to Interval Analysis.* SIAM, 2009. | Interval enclosures with outward rounding | |
| SZG22 | A. Sibidanov, P. Zimmermann, S. Glondu. "The CORE-MATH Project." ARITH 2022. | Correctly rounded libm (alternative to the ±u ULP model) | |
| ZBWR18 | A. Zeljić, P. Backeman, C. M. Wintersteiger, P. Rümmer. "Exploring Approximations for Floating-Point Arithmetic Using UppSAT." IJCAR 2018. | Approximation-refinement for FP (reduced precision) | |
| AS04 | Z. S. Andraus, K. A. Sakallah. "Automatic Abstraction and Verification of Verilog Models." DAC 2004. | CEGAR with automatic uninterpreted-function abstraction of datapath operators (closest prior art for congruence + point-lemma refinement) | |
| ALS08 | Z. S. Andraus, M. H. Liffiton, K. A. Sakallah. "Reveal: A Formal Verification Tool for Verilog Designs." LPAR 2008. | Same, tool paper; refinement by lemmas from spurious counterexamples | |
| NPZ24 | A. Niemetz, M. Preiner, Y. Zohar. "Scalable Bit-Blasting with Abstractions." CAV 2024. | Current SMT work on abstraction-refinement of expensive bit-vector operators (Bitwuzla); the frontier this should be compared against | |
| RS09 | M. Ryabtsev, O. Strichman. "Translation Validation: From Simulink to C." CAV 2009. | Prior art for the case study: proving generated code equivalent to its model | |
| AP10 | B. Akbarpour, L. C. Paulson. "MetiTarski: An Automatic Theorem Prover for Real-Valued Special Functions." Journal of Automated Reasoning, 2010. | Polynomial/rational upper and lower bounds for transcendental functions (related to the linear envelopes) | |

Also cite, without a paper: glibc manual, "Known Maximum Errors in Math Functions" (for the ±u ULP default).
