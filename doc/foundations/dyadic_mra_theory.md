# Theoretical Foundations: Applied Wavelet Theory & Multiresolution Analysis in CBMC

This document captures the theoretical foundations explored in our initial MRA sessions—tracing why classical Fourier analysis is used in formal proofs, why **Multiresolution Analysis (MRA)** and **wavelet lifting** map onto bit-precise Bounded Model Checking (BMC), how **EUF congruence closure** separates from wavelet refinement on equivalence miters, and how those ideas connect to the `--refine-dyadic` implementation in `meowFlute/cbmc` (branch `feat/dyadic-mra-refinement`).

---

## 1. Fourier Transforms in Formal Proofs

When Fourier transforms appear in formal methods, they are almost never run numerically on sample arrays. Instead, they operate **symbolically** over functions, Boolean hypercubes, or system state spaces:

### 1.1 Boolean / Walsh–Hadamard Fourier Analysis
On the Boolean hypercube $\{-1, +1\}^n$, every real-valued function $f : \{-1, +1\}^n \to \mathbb{R}$ admits a unique multilinear polynomial expansion in the parity characters $\chi_S(x) = \prod_{i \in S} x_i$:
$$f(x) = \sum_{S \subseteq [n]} \hat{f}(S)\,\chi_S(x), \qquad \hat{f}(S) = \mathbb{E}_{x \sim \{-1,+1\}^n}[f(x)\,\chi_S(x)].$$
In circuit complexity, formal equivalence checking, and property testing, the spectrum $\{\hat{f}(S)\}$ quantifies **variable influence**, **average sensitivity**, **noise stability**, and **low-degree spectral concentration** (e.g., showing that bounded-depth $AC^0$ circuits have negligible high-frequency Fourier weight [Linial, Mansour, & Nisan 1993; O'Donnell 2014]).

### 1.2 Frequency-Domain Verification & Time-Frequency Temporal Logics
For sampled-data controllers, analog/mixed-signal circuits, and cyber-physical systems (CPS), pure time-domain assertions struggle with frequency-localized behaviors such as controller *hunting* (sustained intermittent oscillations), resonance, or harmonic distortion:
- **Linear / LTI Transfer Methods:** Mapping discrete-time recurrences into the $z$- or Fourier domain converts convolution and delay lines into rational transfer functions, exposing gain/phase margins and stability invariants algebraically.
- **Time-Frequency Logic (TFL):** Extending **Signal Temporal Logic (STL)** [Maler & Nickovic 2004] with Short-Time Fourier or wavelet transforms yields **Time-Frequency Logic** [Donzé et al. 2012], allowing formal specifications to constrain both *when* an anomaly occurs and *which frequency sub-band* carries energy.

### 1.3 Why Global Fourier Bases Clash with Bit-Precise SAT/SMT
Despite their analytical power, classical trigonometric or Walsh–Hadamard bases have **global support** across the input domain. In a bit-precise SAT/SMT solver such as CBMC [Clarke, Kroening, & Lerda 2004]:
- **Discontinuities & Non-Linearities Spread Energy Globally:** IEEE-754 floating-point edge cases (`NaN`, `±Inf`, subnormal underflow, sign-bit flips, branch cuts in `atan2`, or poles like $\tan(\pi/2)$) behave like step discontinuities or singularities, causing slow Gibbs-like decay across all global modes.
- **Dense CNF Encoding:** A truncated global Fourier series couples every input bit simultaneously and still leaves a non-zero worst-case remainder that must be soundly bounded across the entire domain, producing dense arithmetic CNF rather than sparse bit-level constraints.

---

## 2. Multiresolution Analysis (MRA) in Bounded Model Checking

Wavelet theory replaces global sinusoidal bases with **spatially and scale-localized** bases generated from nested approximation subspaces [Mallat 1989; Daubechies 1992]:
$$\cdots \subset V_{j-1} \subset V_j \subset V_{j+1} \subset \cdots, \qquad V_{j+1} = V_j \oplus W_j.$$
Here $V_j$ represents approximations at dyadic resolution $2^{-j}$, and $W_j$ captures only the localized *detail* needed to step from scale $j$ to scale $j+1$.

This nested structure aligns directly with **Counterexample-Guided Abstraction Refinement (CEGAR)** [Clarke et al. 2000] and CBMC's bit-vector/floating-point abstraction-refinement loop (`bv_refinement`) [Bryant et al. 2007, 2009; Brillout, Kroening, & Wahl 2009]:

1. **Coarse Over-Approximation First:** The solver treats arithmetic or transcendental operators as unconstrained or coarsely constrained bit-vectors, checking safety against a compact SAT instance.
2. **Localized Refinement on Spurious Counterexamples:** When a SAT model violates the true operator semantics at witness $(x^*, y^*)$, the solver only needs to split the detail space $W_j$ *in the dyadic neighborhood containing $x^*$*—leaving the rest of the domain coarse.

### 2.1 Dyadic Prefix & Ladder Cells as Zero-Gate Scaling Functions
For an $n$-bit integer or an IEEE-754 float $(s, e, m)$:
- A dyadic cell $I_{d,k}$ at depth $d$ is defined strictly by the **top $d$ bits** (sign, exponent, and leading $d - (1 + |e|)$ mantissa bits).
- Testing membership $x \in I_{d,k}$ inside a SAT formula requires **zero fresh arithmetic gates**—it is simply a conjunction of unit literals pinning those prefix bits.
- An **exponent-ladder** abstraction exploits the IEEE-754 float decomposition even earlier: splitting first by special classes (`NaN`, `±Inf`, `±0`) and exponent magnitude (`binade`) before refining individual mantissa bits.

### 2.2 0th-Order Haar ($M = 1$) Envelopes vs. 1st-Order Linear ($M = 2$) Wavelet Envelopes
- **0th-Order Haar Envelopes ($M = 1$):** Evaluating rigorous sound bounds $[f_{\min}(I), f_{\max}(I)]$ on a dyadic cell yields a piecewise-constant Haar scaling approximation. Conceptually, this connects **Interval Abstract Interpretation** [Cousot & Cousot 1977] and **Abstract CDCL (ACDCL)** [Brain et al. 2012, 2014] to lazy CEGAR refinement: whenever a witness $y^* \notin [f_{\min}(I), f_{\max}(I)]$, the solver learns the clause
  $$(x \in I) \implies \bigl(f_{\min}(I) \le y \le f_{\max}(I)\bigr).$$
- **1st-Order Piecewise-Linear Envelopes ($M = 2$):** On smooth, curved functions (e.g., $\exp(x)$, $\sin^2(x)+\cos^2(x)$), 0th-order boxes suffer from *staircasing*, requiring deep mantissa splits to satisfy tight tolerances. Once a cell lies inside a single floating-point binade, the remaining $s$ low mantissa bits form a uniform integer grid $u \in [0, 2^s - 1]$. On that uniform grid, a concave/convex 1st-order secant–tangent bound takes the affine form:
  $$y_{\text{frac}} \in \left\lfloor \frac{q \cdot u}{2^r} \right\rfloor + [c_{\text{lo}}, c_{\text{hi}}]$$
  where the slope $q / 2^r$ is snapped to a **2-bit-sparse dyadic integer**. Because multiplying $u$ by a 2-bit-sparse $q$ and dividing by $2^r$ uses only **bit-shifts and additions** (zero hardware multiplier gates), it captures affine correlations locally—echoing **Affine Arithmetic** [Stolfi & de Figueiredo 1997] and **1st-Order Taylor Models** [Makino & Berz 2003] restricted to a single dyadic cell.

### 2.3 Sweldens' Lifting Scheme & Integer-to-Integer Wavelets (Harness-Level)
Classical first-generation wavelets rely on Fourier-domain filter design over infinite regular grids. **Sweldens' lifting scheme** [Sweldens 1998; Daubechies & Sweldens 1998] constructs second-generation wavelets purely in the spatial/time domain via three in-place steps—**Split**, **Predict ($P$)**, and **Update ($U$)**:
$$d = x_{\text{odd}} - \lfloor P(x_{\text{even}}) \rfloor, \qquad s = x_{\text{even}} + \lfloor U(d) \rfloor.$$
As shown by Calderbank, Daubechies, Sweldens, and Yeo [1998], placing floor/truncation rounding inside the lifting steps produces **exact, bit-reversible integer-to-integer wavelet transforms** (such as integer Haar and Cohen–Daubechies–Feauveau **CDF 5/3**) using only integer additions and power-of-two shifts.

In formal verification harnesses (e.g., proving bounded multi-scale error or hunting absence between a plant/MBD reference and hand-written embedded C code), Sweldens lifting monitors can compute bit-precise multi-scale residuals over $k$-induction windows without introducing floating-point rounding artifacts into the monitor itself—bridging wavelet-based CPS monitoring [Donzé et al. 2012] and exhaustive SAT-based BMC.

---

## 3. Floating-Point vs. Fixed-Point & Target `libm` Semantics

### 3.1 Why Floating-Point Gains Disproportionately on Range & `<math.h>` Obligations
1. **Natural Multiscale Geometry:** IEEE-754 formats already separate scale ($e$, exponential binades) from local linear precision ($m$, fixed-width mantissa), matching MSB-first dyadic MRA coordinates directly.
2. **Transcendental `<math.h>` Coverage:** Fixed-point code typically relies on lookup tables, CORDIC, or polynomial approximations built from integer shifts/adds/multiplies. Floating-point control and aerospace code relies heavily on `<math.h>` functions (`sin`, `cos`, `tan`, `exp`, `log`, `sqrt`, `atan`, `asin`, `acos`, `atan2`, `hypot`), where naive bit-blasting is intractable or replaced by coarse uninterpreted stubs. Dyadic cell + linear wavelet abstraction gives CBMC sound, adaptive bit-precise reasoning over those functions without polynomial bit-blasting.
3. **Contrast with Q-Format Fixed-Point (`>> 31`):** Q31 fixed-point arithmetic multiplies 32-bit values into 64 bits and shifts right by 31, consuming the *most significant* half of the product while discarding low bits (breaking 2-adic LSB causality, as confirmed empirically in experiment `X3`).

### 3.2 IEEE-754 `sqrt` vs. Real-World `libm` ULP Bounds
- **Exact IEEE-754 Operations (`sqrt`/`sqrtf`):** IEEE Std 754 [IEEE 2019] requires `sqrt` to be **correctly rounded** within $0.5\text{ ULP}$ (round-to-nearest-even), making singleton point cells exact (`EXACT_BITS`).
- **Transcendental `<math.h>` Functions:** Unlike basic operations and `sqrt`, IEEE-754 *recommends*—but does not mandate—correct rounding for transcendental functions. While specialized libraries like **CR-LIBM** [Daramy et al. 2003, 2006; Muller et al. 2018] guarantee correct $0.5\text{ ULP}$ rounding via Ziv's strategy, standard system `libm`s (`glibc`, `newlib`, embedded targets) commonly allow $1\text{–}2\text{ ULP}$ error (for example, `glibc` `tanf(0x3fc90fdb)` differs by $1\text{ ULP}$ from correctly rounded `CR-LIBM`).
- **Sound ULP Padding & Zero-Crossing Guard:** Widening non-`sqrt` point and interval bounds by $\pm\text{libm\_ulp}$ ULPs before range clamps preserves soundness across real embedded `libm` implementations while still supporting `--dyadic-libm-ulp 0` for `CR-LIBM`. Near zero, ULP stepping must be **sign-preserving** across $\pm 0.0$ so tiny positive subnormals (e.g., $\sin(+\mathrm{FLT\_TRUE\_MIN})$) cannot step across zero into negative subnormals.

---

## 4. Basis Duality: Congruence Closure vs. Wavelet Refinement

When evaluating verification speedups across embedded proofs, two distinct basis changes govern two distinct classes of verification obligations:

1. **Equality with Uninterpreted Functions (EUF) / Lazy Congruence Modulo Commutativity (Equivalence Miters):**
   - Canonicalizing commutative operands (`a + b` vs. `b + a`, `a * b`, `fma`, `hypot`), structurally sharing identical DAG nodes (`approx_cache`), and emitting witness-driven lazy functional-consistency lemmas—including **crosswise pairing of commuted intermediate operands** (`X1b`)—map equivalent computations to the same congruence classes without bit-blasting multipliers [Nelson & Oppen 1980].
   - On MBD-to-hand-code equivalence miters (`uav_*` Float32 and `foc_*` Q31), where both sides compute the same products on equal intermediate values behind different control-flow/SSA nodes, congruence modulo commutativity is the decisive mechanism.
2. **Dyadic MRA Splitting ($M = 1$ Haar and $M = 2$ Linear Envelopes) (Range, Magnitude & `<math.h>` Bounds):**
   - Where no isomorphic circuit pair exists (tight `<math.h>` bounds, trigonometric/exponential identities, multi-step IIR filter envelopes), congruence hits are zero and MSB-first dyadic MRA cells + linear shift-and-add envelopes drive convergence.

Keeping both mechanisms independently toggleable (`--no-dyadic-congruence`, `--no-dyadic-linear`) prevents conflating DAG/congruence speedups on equivalence miters with numerical MRA convergence on range/transcendental proofs.

---

## 5. Tie-In to `meowFlute/cbmc`

- **`feat/dyadic-mra-refinement`:** Integer and IEEE-754 dyadic prefix/ladder cells, $M = 1$ Haar bounds, $M = 2$ shift-and-add linear mantissa envelopes, `<math.h>` lowering with `--dyadic-libm-ulp`, `cell_active_lit` clause reclamation, adaptive `fine_splits` fallback budgeting, structural commutative `approx_cache`, and ablation flags (`--no-dyadic-congruence`, `--no-dyadic-linear`).
- **`bench/dyadic-lazy-congruence` & `exp/basis-*`:** Witness-driven lazy congruence (`D`), crosswise commutative lazy congruence (`--dyadic-lazy-commutative`, `X1b`), SSA-aware ring normal form (`--polynorm` / `--polynorm-shifts`, `X1`/`X2`), 2-adic LSB slices (`--dyadic-lsb-cells`, `X3`), IEEE class lemmas (`--dyadic-class-lemmas`, `X4`), and exhaustive 256-way bit-parallel CNF verification of `_Float16` `mul` symmetry (`X6`).
- **`bench/refine-congruence`:** Standalone port of eager circuit sharing (`--share-float-ops`) and lazy congruence (`--refine-congruence`) onto upstream CBMC `--refine-arithmetic`.

---

## 6. Literature References

### Verification, Bounded Model Checking & Floating-Point Abstraction
1. **CBMC Foundations:** E. M. Clarke, D. Kroening, and F. Lerda, *"A Tool for Checking ANSI-C Programs,"* in *Tools and Algorithms for the Construction and Analysis of Systems (TACAS)*, LNCS vol. 2988, pp. 168–176, Springer, 2004.
2. **CEGAR:** E. M. Clarke, O. Grumberg, S. Jha, Y. Lu, and H. Veith, *"Counterexample-Guided Abstraction Refinement,"* in *Computer Aided Verification (CAV)*, LNCS vol. 1855, pp. 154–169, Springer, 2000.
3. **Bit-Vector Abstraction Refinement (`bv_refinement`):** R. E. Bryant, D. Kroening, J. Ouaknine, S. A. Seshia, O. Strichman, and B. Brady, *"Deciding Bit-Vector Arithmetic with Abstraction,"* in *TACAS*, 2007; extended journal version: *"An Abstraction-Based Decision Procedure for Bit-Vector Arithmetic,"* *International Journal on Software Tools for Technology Transfer (STTT)*, vol. 11, pp. 95–104, 2009.
4. **Mixed Floating-Point Abstractions:** A. Brillout, D. Kroening, and T. Wahl, *"Mixed Abstractions for Floating-Point Arithmetic,"* in *Formal Methods in Computer-Aided Design (FMCAD)*, pp. 69–76, IEEE, 2009.
5. **Abstract CDCL for Floating-Point:** M. Brain, V. D'Silva, A. Griggio, L. Haller, and D. Kroening, *"Deciding Floating-Point Logic with Abstract Conflict Driven Clause Learning,"* in *FMCAD*, 2012; extended journal version in *Formal Methods in System Design (FMSD)*, vol. 45, no. 2, pp. 213–245, 2014.
6. **Abstract Interpretation:** P. Cousot and R. Cousot, *"Abstract Interpretation: A Unified Lattice Model for Static Analysis of Programs by Construction or Approximation of Fixpoints,"* in *ACM Symposium on Principles of Programming Languages (POPL)*, pp. 238–252, 1977.
7. **Congruence Closure (EUF):** G. Nelson and D. C. Oppen, *"Fast Decision Procedures Based on Congruence Closure,"* *Journal of the ACM (JACM)*, vol. 27, no. 2, pp. 356–364, 1980.

### Fourier Analysis, Wavelet Theory & Multiresolution Analysis
8. **Multiresolution Analysis (MRA):** S. G. Mallat, *"A Theory for Multiresolution Signal Decomposition: The Wavelet Representation,"* *IEEE Transactions on Pattern Analysis and Machine Intelligence (TPAMI)*, vol. 11, no. 7, pp. 674–693, 1989.
9. **Compactly Supported Wavelets:** I. Daubechies, *Ten Lectures on Wavelets*, CBMS-NSF Regional Conference Series in Applied Mathematics, vol. 61, SIAM, 1992.
10. **Second-Generation Lifting Wavelets:** W. Sweldens, *"The Lifting Scheme: A Construction of Second Generation Wavelets,"* *SIAM Journal on Mathematical Analysis*, vol. 29, no. 2, pp. 511–546, 1998.
11. **Factoring Wavelets into Lifting Steps:** I. Daubechies and W. Sweldens, *"Factoring Wavelet Transforms into Lifting Steps,"* *Journal of Fourier Analysis and Applications*, vol. 4, no. 3, pp. 247–269, 1998.
12. **Integer-to-Integer Lifting Wavelets:** A. R. Calderbank, I. Daubechies, W. Sweldens, and B.-L. Yeo, *"Wavelet Transforms That Map Integers to Integers,"* *Applied and Computational Harmonic Analysis*, vol. 5, no. 3, pp. 332–369, 1998.
13. **Boolean Fourier Analysis:** N. Linial, Y. Mansour, and N. Nisan, *"Constant Depth Circuits, Fourier Transform, and Learnability,"* *Journal of the ACM (JACM)*, vol. 40, no. 3, pp. 607–620, 1993; and R. O'Donnell, *Analysis of Boolean Functions*, Cambridge University Press, 2014.
14. **STL & Time-Frequency Logic:** O. Maler and D. Nickovic, *"Monitoring Temporal Properties of Continuous Signals,"* in *FORMATS/FTRTFT*, LNCS vol. 3253, pp. 152–166, Springer, 2004; and A. Donzé, O. Maler, E. Bartocci, D. Nickovic, R. Grosu, and S. A. Smolka, *"On Temporal Logic and Signal Processing,"* in *Automated Technology for Verification and Analysis (ATVA)*, LNCS vol. 7561, pp. 92–106, Springer, 2012.

### Validated Numerics, IEEE-754 & Correctly Rounded `libm`
15. **Affine Arithmetic:** J. Stolfi and L. H. de Figueiredo, *Self-Validated Numerical Methods and Applications*, Brazilian Mathematics Colloquium Monograph, IMPA, 1997.
16. **Taylor Models:** K. Makino and M. Berz, *"Taylor Models and Other Validated Functional Inclusion Methods,"* *International Journal of Pure and Applied Mathematics*, vol. 4, no. 4, pp. 379–456, 2003.
17. **Correctly Rounded `libm` (`CR-LIBM`) & Computer Arithmetic:** C. Daramy, D. Defour, F. de Dinechin, and J.-M. Muller, *"CR-LIBM: A Correctly Rounded Elementary Function Library,"* *Proc. SPIE 5205*, pp. 19–26, 2003 (and LIP Research Report, ENS Lyon, 2006); and J.-M. Muller et al., *Handbook of Floating-Point Arithmetic* (2nd ed.), Birkhäuser, 2018.
18. **IEEE-754 Standard:** *IEEE Standard for Floating-Point Arithmetic*, IEEE Std 754-2019 (superseding IEEE 754-2008).
