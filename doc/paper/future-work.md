# Future Work & Deferred Directions (`post-paper-v1`)

To keep the `paper-v1` experimental freeze reproducible and well-bounded, the following promising extensions are explicitly deferred as future work (and will be discussed in the paper's *Future Work* section and subsequent upstream PR planning):

---

## 1. Staged Class-Level Floating-Point Miters (`H17` Proper)
- **Motivation:** Experiment `X4` showed that adding exact IEEE-754 class/sign lemmas (`NaN`, `±Inf`, `±0`, subnormal, normal) *inside the same SAT instance* as finite value cells does not force CDCL to check special-class discrepancies first; the UAV EKF dropped-term mutant (which differs only at signed zeros / `±Inf`) still timed out at `900 s`.
- **Future Design:** Run a **separate, finite Stage-0 class-abstraction miter** before `bv_refinementt` value splitting. Abstract every floating-point wire to a small multi-valued class lattice element, check class equivalence across all IEEE-754 corner tables in milliseconds, emit concrete special-value counterexample seeds on mismatch, and restrict Stage-1 dyadic/congruence refinement to the normal/subnormal finite domain once Stage 0 passes.

## 2. Congruence Atoms for Fixed-Point Edge Fix-Ups & Coupled State
- **Motivation:** Trace relation mining (`X5`) on the three slower Q31 FOC cones (`foc_04_filters`, `foc_10d_step_clarke`, `foc_12c_step_qloop`—which required `384–1887 s` on the Ryzen 7 5800X under `Bzb`/`Ax-cad`/`Ruc-cad`) showed that their products are not algebraically regrouped. Instead, they differ in:
  1. How `INT32_MIN` negation/multiplication saturation fix-ups are written (`x == INT32_MIN ? INT32_MIN + 1 : x` per call vs. in-place block clamping), and
  2. Syntactic scaling of the PI/PT1 integrator update (`q31_wide_mul(ki_ts, err)` vs. `(b0 * In) << (31 - sfr)`) coupled with state.
- **Future Design:** Recognize canonical saturation/clamp idioms as congruence-aware atoms (or lightweight e-graph rewrite rules applied *after* witness-driven e-class merges, testing the full dynamic re-canonicalization half of `H14`).

## 3. Full Quotient/Remainder Encoding (`H15`) on Restructured Datapaths
- **Motivation:** The cheap rewrite rule (`X2`, `--polynorm-shifts`) only fires when $\lfloor R / 2^s \rfloor$ reduces to a constant or single bit (closing `q31_neg_half`). Because X2C vs. hand code in `foc_*` truncates at the exact same points, full `H15` was unnecessary on this corpus.
- **Future Design:** Construct a small benchmark family of *genuinely restructured* fixed-point filters (e.g., Direct Form I vs. Direct Form II / cascaded biquads with different intermediate shift points) and test full `H15` quotient/remainder decomposition ($a \cdot b = 2^s q + r$, $0 \le r < 2^s$) to bound accumulated multi-tap truncation drift.

## 4. Harness-Level Sweldens Integer-to-Integer Lifting Monitors
- **Motivation:** When two implementations are *intentionally not bit-identical* (e.g., a Float32 reference controller vs. a Q15/Q31 fixed-point port, or fast polynomial approximations vs. `<math.h>`), exact output equality no longer holds, and single-sample $|y_1 - y_2| \le \epsilon$ bounds miss high-frequency limit-cycle hunting.
- **Future Design:** Implement a header-only C monitor (`mra_lifting_monitor.h`) using Sweldens' reversible integer-to-integer **Haar** and **CDF 5/3** lifting steps (pure integer shifts and additions, zero float rounding in the monitor) over sliding $k$-induction windows to prove multi-scale trend and detail-band error bounds in CBMC.

## 5. Closed-Form Loop Acceleration for Modular/Piecewise-Affine Counters (`H9`)
- **Motivation:** `Blinky` (`CS8`) contains a 16-bit wrapping phase accumulator (`631` ticks to first LED toggle) and a 220-tick piecewise-affine relaxation oscillator, while CBMC's existing `goto-instrument --accelerate` crashes (`dense_integer_mapt` invariant) or fails to accelerate modular masks (`X7`).
- **Future Design:** Build a clean modular/piecewise-affine loop accelerator over $\mathbb{Z}_{2^w}$ using extended-Euclidean congruence solving inside BMC without deep loop unrolling.

## 6. Candidate-Model Replay & Upstream `diffblue/cbmc` Rollout
- **Multi-Property Failing Harnesses:** Add fast concrete candidate-model replay before refinement iterations when checking harnesses with dozens of failing assertions, plus a non-silent warning when an uncompiled `--sat-solver` backend is requested.
- **Upstream PR & Issue Sequence (Deferred Until Paper & Final Ryzen Data Are Frozen):**
  - Revisit and update the drafts in `doc/upstream-drafts/` against final Ryzen numbers and current `diffblue/cbmc` `develop`: standalone soundness bug fixes first (`ROUND_TO_AWAY` overflow, `ieee_floatt::operator/=` subnormal dividend truncation, `run()` signal exit status, `--refine-arithmetic` symbolic rounding mode), followed by eager sharing (`--share-float-ops`), refinement congruence (`--refine-congruence` + crosswise commutative pairing), and the dyadic/`<math.h>` RFC.
