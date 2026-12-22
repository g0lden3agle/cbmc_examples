# Mathematics & Quantitative Review of Second Draft (2026-12-22)

This note records the mathematical audit of the second draft of the paper (`doc/paper/`, dated 2026-12-22) and the rationale for every edit applied to `sections/03_math.tex`, `sections/05_fruit.tex`, `sections/06_untangle.tex`, `sections/10_conclusion.tex`, and `scripts/generate_tables.py` (regenerating `tables/tab_foc_hard.tex`, `tables/tab_negatives.tex`, and `main.pdf`).

---

## 1. Mathematical Claims Verified as Correct (Unchanged)

The following arguments in the draft were checked and needed no mathematical correction:

- **CEGAR soundness (Lemma 1, `sections/03_math.tex`):** Soundness of `UNSAT` and model-checked `SAT` verdicts once every emitted lemma is valid with respect to the ground-truth circuit encoding.
- **Two's-complement dyadic prefix cells (Definition 2 & §3.8):** For every width $w$ and depth $0 \le d \le w$ (including $d = 0$ and $d = 1$), the $w$-bit two's-complement integers sharing a top-$d$-bit prefix form a single contiguous integer interval $[\ell, u]$ with $u - \ell = 2^{w-d} - 1$.
- **IEEE-754 single-sign prefix cells (§3.8):** Fixing the sign bit and any prefix that does not reach the all-ones special exponent yields a contiguous closed interval of finite floats, because unsigned bit-pattern order coincides with magnitude order within each sign.
- **Corner extremum proof of Theorem 1 under IEEE-754 numerical order (`<=`):** Component-wise monotonicity of $+$, $-$, bilinear $\times$, and zero-free $\div$ over real boxes $I_a \times I_b$, composed with monotonicity of all five IEEE-754 rounding modes $\mathrm{rnd}_\rho$.
- **Integer modular wrap-around threshold (§3.8):** Suppressing modular product bounds when $M - m \ge 2^w - 1$ is exact because $[m, M] \cap \mathbb{Z}$ contains $M - m + 1$ consecutive integers, covering all $2^w$ residues iff $M - m \ge 2^w - 1$. When $M - m \le 2^w - 2$, $[m, M]$ crosses at most one wrap-around boundary (spaced $2^w$ apart) and therefore always reduces modulo $2^w$ to either one interval or a union of two intervals.
- **Arithmetic right shift (§3.8):** Two's-complement arithmetic right shift satisfies $x \gg 31 = \lfloor x / 2^{31} \rfloor$ for all signed 64-bit integers (negative values included), which is non-decreasing.
- **Exhaustive `binary16` pair count & rational reconstruction (§3.6, §5.4, `mine_relations.py`):** Evaluating both $f(x, y)$ and $f(y, x)$ on all $2^{16}(2^{16}+1)/2$ unordered pairs covers all $2^{32}$ ordered pairs. In `mine_relations.py`, rational reconstruction modulo $P = 2^{61}-1$ with remainder stop threshold $N = 2^{30}$ and denominator bound $D = 2^{16}$ satisfies $2 N D = 2^{47} < P$, guaranteeing exact recovery of every reduced fraction with $|n|, d \le 2^{16}$.

---

## 2. Mathematical Fixes Applied

### 2.1 Integer $\div$ and $\bmod$ semantics (`sections/03_math.tex`, §3.1)
- **Original text:** Defined $o_k \in \{+,-,\times,\div,\bmod\}$ on $w$-bit two's-complement integers via a single formula $\llbracket a \circ b \rrbracket = (a \circ b) \bmod 2^w$.
- **Why it was wrong:** Over $\mathbb{R}$ (or $\mathbb{Z}$), $a / b$ is not an integer, and C's integer `/` and `%` are neither congruence-invariant modulo $2^w$ nor Euclidean $\bmod$ (e.g., $(-7) \mathbin{\%} 2 = -1$ in C, whereas Euclidean $\bmod$ is $+1$).
- **Edit:** Separated the ring operations $+,-,\times$ ($\llbracket a \circ b \rrbracket = (a \circ b) \bmod 2^w$, identical for signed and unsigned) from $\div,\bmod$ with $b \neq 0$, where operands are first interpreted as signed values in $[-2^{w-1}, 2^{w-1}-1]$ (or $[0, 2^w-1]$ when unsigned), C's truncated-toward-zero quotient $\mathrm{trunc}(a/b)$ or remainder $a - \mathrm{trunc}(a/b)b$ is computed, and the result is reduced modulo $2^w$ (wrapping only $(-2^{w-1}) \div (-1)$).

### 2.2 Non-functional corner cases of CBMC's exact circuits & missing validity guards in Equations (2), (3), and (4) (`sections/03_math.tex`, §§3.1, 3.4–3.6)
- **Original text:** Stated that $\llbracket o \rrbracket$ is always a function, and wrote point lemmas (Eq. 2), congruence lemmas (Eq. 3), and commutativity lemmas (Eq. 4) without restricting $\rho$ to valid IEEE-754 rounding modes or $b \neq 0$ for integer $\div,\bmod$. (Section 3.4 also had a minor prose contradiction, saying upstream `--refine-arithmetic` emits $\rho_k = v_\rho$ two sentences before noting that upstream omits $\rho_k = v_\rho$ in Issue 05.)
- **Why it was wrong:** Definition 1 defines lemma validity against all satisfying assignments of CBMC's ground-truth circuits $C_o$. In two cases $C_o$ is a **nondeterministic relation**, not a function:
  1. **Invalid rounding modes ($\rho \notin \mathcal{R} = \{0,1,2,3,4\}$):** CBMC represents `__CPROVER_rounding_mode` as a 32-bit `int`. Outside $\{0..4\}$, `float_utilst::rounder` allocates a fresh unconstrained variable (`prop.new_variable()`). Two identical operations with $\rho_i = \rho_j = 5$ receive independent unconstrained rounding bits and can satisfy $C_o$ with $r_i \neq r_j$, falsifying $(a_i = a_j \land b_i = b_j \land \rho_i = \rho_j) \Rightarrow r_i = r_j$. (This is why commits A5, B1, C1, D3, and D4 guard on valid rounding modes.)
  2. **Integer division/remainder by zero ($b = 0$):** Equivalence harnesses run with `--no-standard-checks`, and `bv_utilst::divider` leaves quotient and remainder unconstrained when $b = 0$. Two divisions by zero can satisfy $C_\div$ with $r_i \neq r_j$, falsifying $(a_i = a_j \land b_i = b_j) \Rightarrow r_i = r_j$ unless $b_i \neq 0$. (Commit B1 enforces this for eager circuit sharing.)
- **Edit:** Defined $\mathcal{R} = \{0,1,2,3,4\}$ in §3.1, noted explicitly that $C_o$ is a relation outside $\rho \in \mathcal{R}$ and $b \neq 0$, added $\rho \in \mathcal{R}$ and $b \neq 0$ (for integer $\div,\bmod$) to Equations (2)–(4) and eager sharing, and fixed the Issue 05 attribution in §3.4.
- **Code follow-up to double-check:** Commit B1 checks that a divisor bit is constant-true before sharing integer `/` or `%`; confirm that `C1`, `C2`, and `D3` on the CBMC branch similarly skip integer `/, %` point and congruence lemmas when the witness has $v_b = 0$.

### 2.3 Signed zeros (`+0.0` vs. `-0.0`), "finite floats", and singleton termination in Eq. (5) (`sections/03_math.tex`, §§3.1, 3.8)
- **Original text:**
  1. §3.1 defined $\llbracket a \circ_\rho b \rrbracket = \mathrm{rnd}_\rho(a \circ b)$ "for finite floats" and placed "zeros" in the separate special-case list.
  2. §3.8 stated: *"At full depth a cell is a single point and (\ref{eq:encl}) becomes a point lemma, so the loop still terminates."*
- **Why it was wrong:**
  1. In IEEE-754, $\pm 0$ *are* finite floats, and when an operand is $\pm 0$ the output sign bit is not determined by the real number $a \circ b = 0 \in \mathbb{R}$ alone (e.g., $(-0.0) \times 1.0 = -0.0$ vs. $(+0.0) \times 1.0 = +0.0$).
  2. Theorem 1 is valid under **IEEE-754 numerical comparison** (`<=`, where $-0.0 \le +0.0$ and $+0.0 \le -0.0$), which is what CBMC's two float comparators encode. Under IEEE `<=`, however, Eq. (5) at full depth ($L = U = +0.0$, e.g. for $1.0 + (-1.0)$ in RNE) asserts $+0.0 \le r_k \le +0.0$, which permits **both** $r_k = +0.0$ and $r_k = -0.0$. Because CBMC's miter and `check_SAT` compare floats **bit-for-bit**, a spurious witness with $r_k = -0.0$ violates the exact operation yet already satisfies Eq. (5) at full depth. Termination in the implementation actually comes from emitting bit-exact equality on singleton cells (`EXACT_BITS`) and falling back to the exact circuit after a split cap on binary operations.
- **Edit:** Restricted the real-rounding rule in §3.1 to *finite nonzero* floats (noting IEEE-754's zero-sign rule when $a + (-a) = 0$); specified IEEE-754 numerical order in Eq. (5) and Theorem 1 (and clarified overflow to $\pm\infty$ or largest finite magnitude according to $\rho$); and replaced the false full-depth point-lemma claim with singleton bit-exact equality + binary split-cap fallback.

### 2.4 Bit-level commutativity of floating-point addition (`sections/03_math.tex`, §3.6; `sections/10_conclusion.tex`, §10.1)
- **Original text:** Stated Eq. (4) for $o \in \{+, \times\}$, noted that NaN payload symmetry depends on CBMC's circuit encoding, and then justified only multiplication (`binary16` exhaustive simulator).
- **Why it needed fixing:** Left $o = +$ unjustified on NaN payloads (and unlike real x86 hardware, which propagates the first NaN operand's payload and is non-commutative on two distinct NaNs, CBMC is symmetric for a structural reason).
- **Edit:** Added both pieces of evidence from `results/share-commutative`: (1) CBMC's `pack` circuit canonicalizes every NaN output to a single quiet-NaN bit pattern regardless of operand payloads, and (2) CaDiCaL directly proved CBMC's `binary32` and `binary64` addition circuits bit-for-bit commutative across all five rounding modes in $\mathcal{R}$ (221 s). Clarified in §10.1 that the remaining unproved `binary32` symmetry gap is specifically for *multiplication*.

### 2.5 Linear envelopes and `<math.h>` ULP bounds (`sections/03_math.tex`, §3.8)
- **Original text:** Described linear envelopes for "smooth univariate functions" Inside "one binade" using "a slope that is a sum of two powers of two", called `<math.h>` "the one place where validity rests on an assumption outside IEEE-754", and wrote `<math.h>` bounds as $[\mathrm{down}(f_{\min}(I)) - u\,\mathrm{ulp},\; \mathrm{up}(f_{\max}(I)) + u\,\mathrm{ulp}]$ using "glibc's documented error bounds" as default.
- **Why it needed fixing:**
  1. Smoothness alone does not make secant and tangent lines valid bounds over a cell: $f$ must be convex or concave ($f''$ of constant sign, no inflection point in the cell), and **both** the input cell and the coarse output bound must lie within a single sign and binade (otherwise the output float's mantissa grid has a $2\times$ slope kink across output binade boundaries).
  2. Decreasing functions require **signed** dyadic slopes (numerator with at most two set bits), not only positive sums of two powers of two.
  3. Linear envelopes (including on IEEE-754 `sqrt`) also use host `long double` evaluation with outward heuristic guard margins.
  4. $\mathrm{ulp}$ is not constant across a multi-binade output range $f(I)$; the engine actually steps $u$ representable floats outward ($\mathrm{pred}^u$ / $\mathrm{succ}^u$, sign-preserving across $\pm 0$) with a uniform default $u = 2$ covering glibc's bounds on the supported functions.
- **Edit:** Updated both paragraphs in §3.8 with these exact hypotheses and notation.
- **Code detail worth keeping in mind:** Right at a power of two $2^k$ (e.g., $1.0$), one `pred` step downward moves by $\frac{1}{2}\mathrm{ulp}(2^k)$ (`2^-24` for `binary32`) rather than $1\,\mathrm{ulp}(2^k)$ (`2^-23`), which the revised text notes explicitly.

### 2.6 Modular vs. integer nullspace in trace relation mining (`sections/05_fruit.tex`, §5.3)
- **Original text:** Claimed the trace miner searched for *"linear relations modulo $2^{64}$ (by nullspace search modulo a large prime with rational reconstruction, checked on all rows)"*.
- **Why it was wrong:** Because $\gcd(2^{64}, p) = 1$ for $p = 2^{61} - 1$, there is no ring homomorphism $\mathbb{Z}/2^{64}\mathbb{Z} \to \mathbb{F}_p$. A wrapping relation $\sum_j c_j x_{i,j} + c_0 \equiv 0 \pmod{2^{64}}$ satisfies $\sum_j c_j x_{i,j} + c_0 = k_i \cdot 2^{64}$ over $\mathbb{Z}$ with a row-dependent wrap count $k_i$; modulo $p = 2^{61}-1$, this reduces to $\equiv 8 k_i \not\equiv 0 \pmod p$ whenever $k_i$ varies across rows. Nullspace search modulo $2^{61}-1$ finds **non-wrapping $\mathbb{Z}$-linear relations** with small coefficients ($|c_j| \le 2^{16}$), which are then verified modulo $2^{64}$ on all rows (finding true wrapping $\mathbb{Z}_{2^{64}}$-linear relations would require 2-adic / Howell normal form).
- **Edit:** Reworded §5.3 to *"exact integer linear relations with small coefficients (found by nullspace search modulo $2^{61}-1$ with rational reconstruction, then checked modulo $2^{64}$ on all rows)"*.

---

## 3. Baseline & Table Fixes (`scripts/generate_tables.py`, `sections/05_fruit.tex`, `sections/06_untangle.tex`)

### 3.1 Table 4 (`tables/tab_negatives.tex`) and §5.7: uncommuted experimental branches vs. commuted baseline
- **Issue:** In `runs/paper-v1/results.json` (parts 8 and 9), `XD-comm` ran `['--refine-dyadic', '--dyadic-lazy-commutative']`, whereas `XD-poly`, `XD-shift`, `XD-lsb`, and `XD-class` all ran **without** `--dyadic-lazy-commutative`. Comparing them against `XD-comm` as if each option had been added *on top of* commutative matching confounded two things:
  - `XD-lsb` (`8/20`) dropped from `10/20` only because it lacked `--dyadic-lazy-commutative` (losing `foc_11a_step_invpark` and `foc_14_step_vlim`).
  - `XD-poly` and `XD-shift` (`10/20`) *did* change verdicts: they missed `invpark` and `vlim` (no commutative matching) while closing two easier cones (`foc_11b_step_invclarke` and `foc_15c_step_duty`), proving `1/6` hard cones (Park) vs. `3/6` for `XD-comm`.
- **Edit:** Updated `gen_negatives()` in `scripts/generate_tables.py` and §5.7 in `sections/05_fruit.tex` to state explicitly that the four experimental branches build on the dyadic prototype without lazy commutative matching (`no comm.`), report `(proved/6 hard)` alongside `proved/20` on FOC, and include the uncommuted `D` baseline (`10/10`, from dataset `A` part 1) on the 10 hard UAV proofs.

### 3.2 Table 6 (`tables/tab_foc_hard.tex`) and §6.2: isolating commutative matching on classic refinement
- **Issue:** Table 6's caption states that the *without*/*with* commutative columns isolate what commutative matching contributes on top of each kind of refinement, but Column 3 used `S2-refine-cad` (*tuned* refinement without commutative) while Column 4 used `Rucci-cad` (which dropped the three loop-tuning flags `--max-node-refinement 24 --refine-trivial-bypass --refine-topo-taint`, used the prototype binary, and was labeled `"Refinement with commutative"`, a name Table 1 assigns to `Rucc` *without* `--refine-int-point`).
- **Edit:** Switched Column 4 in `gen_foc_hard()` (`scripts/generate_tables.py`) to `("P", 10, "S-refine-cad")` (*Tuned refin. with commutative*, already present in `runs/paper-v1` part 10: Clarke `1298 s`, $q$-loop `71 s`, `5/6` proved) so Columns 3 and 4 differ only in commutative matching, and updated the Clarke timing reference in `sections/06_untangle.tex` from "22--29 minutes for classic refinement" to "about 22 minutes for tuned refinement".
