# Change of Basis for Decision Procedures

### An exploratory survey of transforms, representations and algebraic embeddings that make hard verification problems easier

*Working notes, December 2026. Exploratory and theoretical in intent, written so that an experimental researcher can reproduce or extend each idea.*

---

## Contents

0. [How to read this document](#0-how-to-read-this-document)
1. [The analogy made precise](#1-the-analogy-made-precise)
2. [Why the default (bit-level, clausal) basis is bad for arithmetic](#2-why-the-default-bit-level-clausal-basis-is-bad-for-arithmetic)
3. [Function-space bases for Boolean functions](#3-function-space-bases-for-boolean-functions)
4. [Algebraic embeddings: changing the ring](#4-algebraic-embeddings-changing-the-ring)
5. [The proof-complexity view: every basis is a proof system](#5-the-proof-complexity-view-every-basis-is-a-proof-system)
6. [Number-representation transforms: changing how words are encoded](#6-number-representation-transforms-changing-how-words-are-encoded)
7. [The group-theoretic view: two group structures on the same bits](#7-the-group-theoretic-view-two-group-structures-on-the-same-bits)
8. [Floating point](#8-floating-point)
9. [Transforms on transition systems (model checking proper)](#9-transforms-on-transition-systems-model-checking-proper)
10. [Hypotheses and open directions](#10-hypotheses-and-open-directions)
11. [Experimental toolkit and protocols](#11-experimental-toolkit-and-protocols)
12. [Case studies from an embedded-controller equivalence suite](#12-case-studies-from-an-embedded-controller-equivalence-suite)
13. [References](#13-references)

---

## 0. How to read this document

**Motivating question.** In continuous mathematics, a well-chosen change of basis can turn a hard problem into an easy one. The Fourier and Laplace transforms turn convolution into multiplication and differential equations into algebraic ones. Diagonalizing a matrix turns a coupled system into independent scalar equations. *Is there a discrete analogue that makes hard verification queries easy?* Examples of such queries are proving `a*b == b*a` for a bit-blasted multiplier, proving distributivity of floating-point-free integer arithmetic, and proving properties of floating-point code.

**Short answer.** Yes, in many specific and documented cases. No, in general: unless NP = coNP, no single efficiently computable transform makes every unsatisfiable instance easy (Section 5). The useful research questions are therefore:

- Which transforms are known?
- What structure does each one exploit?
- How do you detect that structure automatically?
- How do you combine transforms when a problem contains several kinds of structure?

**Status tags.** Each idea carries one of three tags:

| Tag | Meaning |
|---|---|
| **[Established]** | Published, implemented, evaluated. References given. |
| **[Partial]** | Pieces exist in the literature, but not in the form or generality described here. |
| **[Hypothesis]** | My own conjecture or proposal. I did not find it documented in a targeted search, which is weak evidence that it is new. Treat it as a starting point and do a literature check before investing. |
| **[Local evidence]** | Measured in the author's own CBMC equivalence suite (`~/cbmc_examples/test`) and its dyadic CBMC fork. Unpublished. Single runs on one machine unless stated. See Section 12. |

**Citation confidence.** References marked † in Section 12 were cited from memory and were *not* re-verified by web search while writing this document. Check them before you rely on them in print. Everything else was checked against a bibliographic record or the paper's abstract.

**Notation.**

- $\mathbb{B} = \{0,1\}$.
- $\mathbb{F}_2$ is the two-element field, where addition is XOR.
- $\mathbb{Z}_{2^n} = \mathbb{Z}/2^n\mathbb{Z}$ is the ring of $n$-bit machine words.
- For a bit vector $x = (x_0,\dots,x_{n-1})$, the word value is $X = \sum_i 2^i x_i$.
- $f\colon\mathbb{B}^m\to R$ is a function into some ring $R$.

---

## 1. The analogy made precise

### 1.1 What a "good transform" does in the continuous world

Why is the Fourier transform so effective on linear time-invariant (LTI) systems? It has four properties at once:

1. **Diagonalization.** The operators of interest, convolution and differentiation, are diagonal in the Fourier basis, because complex exponentials are their eigenfunctions.
2. **Sparsity.** Signals of interest, such as band-limited ones or sums of a few sinusoids, have few significant coefficients.
3. **Cheap transform.** The FFT costs $O(N\log N)$, which is negligible next to the work saved.
4. **Faithfulness.** The transform is invertible (or at least injective on the signals that matter), so an answer in the transformed domain is an answer in the original domain.

The Laplace transform adds a fifth property:

5. **Questions become syntactic.** Stability becomes "where are the poles?", and solving an ODE becomes partial-fraction decomposition.

### 1.2 The discrete version: five criteria

The transform analogue for a decision procedure is a map $T$ from problem instances (formulas, circuits, transition systems) to some other representation. A good $T$ satisfies:

| # | Criterion | Discrete meaning |
|---|---|---|
| C1 | Faithful | $T$ preserves the answer: sat/unsat, or equivalence/non-equivalence. Ideally $T$ is an isomorphism of the relevant semantics, or at least sound in the direction you need. |
| C2 | Cheap | $T$ itself takes polynomial time, and ideally its output is polynomial size. |
| C3 | Sparse | The objects of interest (specification, circuit, constraint) have small descriptions after $T$. |
| C4 | Decidable-by-normal-form | In the new representation the question becomes syntactic: a canonical form, so equivalence is equality of representations; or linear algebra; or another polynomial-time procedure. |
| C5 | Certifiable | The result can be justified by a proof checkable in the original semantics. This matters for trust and for integration with proof-producing solvers. |

The criteria are listed this way because most failures in this area come from satisfying C3 and C4 *for the specification* but not for the *intermediate* objects produced while computing $T$. Section 4.1 has a concrete case of this ("vanishing monomials").

C1 also fails in less obvious ways. Translating bit-exact float comparisons into the SMT-LIB FloatingPoint theory, which has a single NaN, is a quotient map. It produced spurious counterexamples within seconds in the local suite (Section 12, CS7).

### 1.3 A taxonomy of transforms

The ideas surveyed fall into five families. The same mathematical object often appears in several of them.

1. **Representation bases.** Write a fixed Boolean function in a different basis of the function space: truth table, $\mathbb{F}_2$ polynomials (ANF), integer multilinear polynomials, Walsh/Fourier, Haar. See Section 3.
2. **Algebraic embeddings.** Map the problem into a different algebraic structure: $\mathbb{F}_2$, $\mathbb{F}_{2^k}$, $\mathbb{Z}$, $\mathbb{Z}_{2^n}$, $\mathbb{Q}$, $\mathbb{R}$, the 2-adic integers. Then reason with that structure's tools: Gaussian elimination, Gröbner bases, cylindrical algebraic decomposition, Hensel lifting. See Section 4.
3. **Proof-system changes.** Switch from resolution to polynomial calculus, cutting planes or extended resolution. Formally this is the "same" change seen through proof complexity. See Section 5.
4. **Number-representation changes.** Encode words differently: carry-save, signed-digit, residue number systems, logarithmic, order/unary encodings. See Section 6.
5. **State-space transforms for transition systems.** Change variables in the dynamics: eigen-decomposition and Jordan forms of linear loops, closed-form recurrence solving (the discrete Laplace/Z-transform analogue), acceleration. See Section 9.

---

## 2. Why the default (bit-level, clausal) basis is bad for arithmetic

A short recap of the hardness facts that motivate the search, since these are the "before" pictures that any transform must improve on.

### 2.1 BDDs for multiplication are exponential under any variable order — **[Established]**

Bryant (1991) proved that for an $n$-bit multiplier, the OBDD of a middle output bit needs $\Omega(1.09^{n})$ vertices *for every variable ordering*. The same argument gives a VLSI area–time lower bound $AT^2 = \Omega(n^2)$. The reason is communication complexity: however you split the input bits into "left" and "right" groups along an ordering, the middle product bits need a lot of information to cross the cut. [Bryant 1991]

### 2.2 Resolution and CDCL on multiplier miters — **[Established]**

For a long time it was folklore that resolution proofs of multiplier commutativity must be exponential in the bit width, because CDCL solvers fail on these instances at around 16 bits.

Beame and Liew (2017/2019) showed this is *false for the proof system*. Regular resolution has proofs of size $n^{O(1)}$ for arbitrary degree-2 identities (commutativity, distributivity and others) on array, diagonal and Booth multipliers, and size $n^{O(\log n)}$ for Wallace-tree multipliers. Their construction decomposes the verification into narrow "critical strips". [Beame & Liew 2019]

So the barrier is in **proof search**, not proof existence. The local suite has a minimal instance: `(int64)a*(int64)b == (int64)b*(int64)a` for int32 operands times out at 900 s in stock CBMC with MiniSat (Section 12, CS1). CDCL's heuristics do not find these structured proofs. This matters for the transform question: in principle a transform does not have to add proof power. It can instead *expose* structure that guides search toward short proofs that already exist.

Liew's thesis extends the line of work and reports that pseudo-Boolean (cutting-planes-style) solvers can verify multiplier commutativity and architecture equivalence at both word level and bit level. [Liew 2020]

### 2.3 Parity is exponentially hard for resolution — **[Established]**

Tseitin formulas are XOR constraints over the edges of a graph, encoded in CNF. Over expander graphs they require exponential-size resolution refutations [Urquhart 1987]. In $\mathbb{F}_2$ they are a linear system and Gaussian elimination solves them in polynomial time. This is the textbook example of "the right basis makes an exponential problem polynomial".

### 2.4 Where the difficulty concentrates

Three structural sources of difficulty recur throughout this document:

- **Carries.** Carries mix $\mathbb{F}_2$-linear structure (the sum bit $s = a\oplus b\oplus c$) with $\mathbb{Z}$-linear structure (the word sum $A + B$). Section 7 makes this precise: the carry is a group 2-cocycle.
- **Multiplication.** Multiplication has dense interaction: every output bit in the middle depends on most input bits through $\Theta(n^2)$ partial products.
- **Rounding (floating point).** Rounding is a piecewise-constant function with an astronomical number of pieces. It destroys algebraic laws, so most algebraic transforms stop being faithful (C1).

---

## 3. Function-space bases for Boolean functions

A Boolean function $f\colon\mathbb{B}^m\to R$ is a vector in the $2^m$-dimensional space $R^{\mathbb{B}^m}$. Every "representation" is a choice of basis for that space. This section lists the documented bases, their fast transforms, and what each one makes sparse.

### 3.1 The point basis: truth tables, Shannon expansion, BDDs — **[Established]**

The basis vectors are the indicator functions of single points (minterms). Shannon expansion

$$ f = \bar x\, f|_{x=0} \;+\; x\, f|_{x=1} $$

applied recursively and shared gives OBDDs [Bryant 1986†]. OBDDs are canonical for a fixed variable order (C4), but they are not sparse (C3) for multiplication (Section 2.1).

### 3.2 The $\mathbb{F}_2$ monomial basis: ANF, Reed–Muller, Davio expansions — **[Established]**

Every $f\colon\mathbb{B}^m\to\mathbb{F}_2$ has a unique *algebraic normal form* (ANF, also called the Zhegalkin polynomial or Reed–Muller expansion):

$$ f(x) = \bigoplus_{S\subseteq[m]} a_S \prod_{i\in S} x_i, \qquad a_S = \bigoplus_{T\subseteq S} f(\mathbf{1}_T). $$

The map from truth table to the coefficients $a_S$ is the **binary Möbius transform**. It has a butterfly algorithm costing $O(m\,2^m)$, analogous to the FFT (code in Section 11.2).

Recursive expansions give the decision-diagram analogues:

- **Positive Davio:** $f = f|_{x=0} \oplus x\,(f|_{x=0}\oplus f|_{x=1})$
- **Negative Davio:** $f = f|_{x=1} \oplus \bar x\,(f|_{x=0}\oplus f|_{x=1})$

Functional Decision Diagrams (FDDs) use Davio expansions [Kebschull, Schubert & Rosenstiel 1992†]. **Ordered Kronecker FDDs (OKFDDs)** let each variable independently choose Shannon, positive Davio or negative Davio. They are provably the most general ordered DD in that family [Drechsler et al. 1994; Drechsler & Becker 1998].

*What it makes sparse.* XOR and other linear functions: $x\oplus y$ has two monomials. Parity is trivial. Crypto-style XOR-heavy logic, and arithmetic over $\mathbb{F}_{2^k}$, are also sparse here (Section 4.3).

*What it makes dense.* Carries. With $c_{k+1} = a_k b_k \oplus c_k(a_k\oplus b_k)$ and $c_0 = 0$, the carry into bit $k$ has ANF degree $k+1$ and exactly $2^{k}-1$ monomials. The recurrence $|c_{k+1}| = 1 + 2|c_k|$ holds because all the monomials are distinct. So integer addition is **exponentially dense in the $\mathbb{F}_2$ basis**, the mirror image of how parity behaves in the clausal basis.

### 3.3 The integer multilinear ("moment") basis — **[Established]**

Every $f\colon\mathbb{B}^m\to R$, for *any* commutative ring $R$, has a unique multilinear representation

$$ f(x) = \sum_{S\subseteq[m]} c_S \prod_{i\in S} x_i, \qquad c_S = \sum_{T\subseteq S} (-1)^{|S\setminus T|}\, f(\mathbf 1_T). $$

This is Möbius inversion over the subset lattice. It is again an $O(m\,2^m)$ butterfly, with subtraction in place of XOR. Uniqueness holds over $\mathbb{Z}$, $\mathbb{Q}$ and $\mathbb{Z}_{2^n}$ alike, because the inversion formula only uses coefficients $\pm1$. **This canonicity is what makes the basis a decision procedure (C4):** two circuits are equivalent iff their multilinear polynomials are identical.

Gate translations into this basis (with $x^2 = x$ applied implicitly):

| Gate | Polynomial over $\mathbb{Z}$ |
|---|---|
| $\lnot x$ | $1 - x$ |
| $x\wedge y$ | $xy$ |
| $x\vee y$ | $x + y - xy$ |
| $x\oplus y$ | $x + y - 2xy$ |
| $\mathrm{MAJ}(x,y,z)$ (full-adder carry) | $xy + xz + yz - 2xyz$ |
| $\mathrm{MUX}(s,a,b)$ | $sa + (1-s)b$ |

*What it makes sparse.* **Word-level arithmetic specifications.**

- The word $X = \sum_i 2^i x_i$ is *linear*.
- The adder specification $\sum_k 2^k s_k + 2^n c_{\text{out}} = A + B$ is linear.
- The product $A\cdot B = \sum_{i,j} 2^{i+j} a_i b_j$ has $n^2$ monomials, all of degree 2.

The individual output bits $s_k$ are still dense in this basis. The sparsity lives in the *word-level linear functional* $\sum_k 2^k s_k$ of the outputs, not in each bit separately.

**Key insight:** you choose a basis for the *specification*, not for each signal, and then check membership of the circuit's behaviour against that specification.

**Binary Moment Diagrams.** This basis as a decision diagram is the **Binary Moment Diagram (BMD)**. It uses the moment decomposition $f = f|_{x=0} + x\cdot(f|_{x=1} - f|_{x=0})$, the integer analogue of positive Davio. **\*BMDs** add multiplicative edge weights, which makes word-level multiplication *linear-size*. Bryant and Chen verified multipliers of up to 256 bits this way using hierarchical (module-by-module) verification against word-level specs [Bryant & Chen 1995; Chen 1998].

This is the cleanest historical example of the "change of basis" idea. The same author who proved BDDs are exponential for multipliers found a basis where multiplication is linear. Two later extensions:

- **\*PHDDs** add power-of-2 edge weights to handle floating-point exponents [Chen & Bryant 1997†].
- **Hybrid decision diagrams** mix decomposition types per variable [Clarke, Fujita & Zhao 1995†; Chen 1998].

*Caveat (C2).* Building a \*BMD bottom-up from a *gate-level* netlist can blow up in the intermediate steps even when the final result is small. That is why Bryant and Chen verified hierarchically.

### 3.4 The Walsh–Hadamard (Fourier) basis — **[Established]**

Map bits to signs, $b\mapsto(-1)^b$, so XOR becomes multiplication. The characters $\chi_S(x) = (-1)^{\sum_{i\in S} x_i}$ form an orthonormal basis, and

$$ F(x) = \sum_{S\subseteq[m]} \hat F(S)\,\chi_S(x), \qquad \hat F(S) = 2^{-m}\sum_{x} F(x)\,\chi_S(x). $$

This is the Fourier transform on the group $(\mathbb{Z}_2)^m$. It has an FFT-style butterfly, $(u,v)\mapsto(u+v,\,u-v)$, costing $O(m 2^m)$. The standard reference is [O'Donnell 2014†].

In the $\pm1$ convention, with $-1$ meaning true:

- $\mathrm{XOR}(x,y) = xy$, a single character.
- $\mathrm{AND}(x,y) = \tfrac12(1 + x + y - xy)$.
- Parity of $S$ is $\chi_S$, a single coefficient.

*Uses in verification and solving:*

- **Spectral transforms for large functions.** Clarke, McMillan, Zhao, Fujita and Yang showed how to compute Walsh spectra of functions with hundreds of variables using multi-terminal BDD (MTBDD) representations, and applied them to technology mapping [Clarke et al. 1993/1997].
- **FourierSAT.** It represents each constraint (XOR, cardinality, not-all-equal, CNF) by its Fourier expansion and reduces satisfiability to continuous optimization over $[-1,1]^m$, then applies gradient methods. It is incomplete, so it can only find solutions, but it handles hybrid constraints uniformly [Kyrillidis, Shrivastava, Vardi & Zhang 2020].
- **Gray-box optimization.** Whitley, Chicano and collaborators use the Walsh decomposition of $k$-bounded pseudo-Boolean functions (MAX-$k$SAT, NK landscapes) to find improving moves in constant time: on average a bit flip touches only a constant number of Walsh terms [Chicano, Whitley et al.].

*What it makes sparse.* Parity-like and low-correlation-order functions. Linear cryptanalysis is entirely the study of large Walsh coefficients.

*Known limit.* An uncertainty principle on finite abelian groups says $|\mathrm{supp}\,F|\cdot|\mathrm{supp}\,\hat F| \ge |G|$ [Donoho & Stark 1989†; Meshulam 1992†]. A function cannot be sparse in both the point basis and the Walsh basis.

### 3.5 Other spectral bases — **[Established]** (classical, under-used in modern solvers)

Haar, arithmetic (integer Reed–Muller), Reed–Muller–Fourier and other transforms of Boolean functions have been studied extensively in logic design. Standard references are [Hurst, Miller & Muzio 1985†] and [Thornton, Drechsler & Miller 2001†]. These transforms, and the decision diagrams built on them, are a largely unmined source of alternative bases for solver research.

### 3.6 Summary: what each basis makes sparse

| Function | Point / BDD | $\mathbb{F}_2$ ANF | $\mathbb{Z}$ moment | Walsh |
|---|---|---|---|---|
| Parity of $m$ bits | $O(m)$ BDD; CNF needs auxiliary variables | $m$ terms | $2^m - 1$ terms (dense) | 1 coefficient |
| AND of $m$ bits | $O(m)$ | 1 term | 1 term | $2^m$ coefficients |
| Carry into bit $k$ | $O(k)$ BDD (good order) | $2^k - 1$ terms | dense | dense |
| Word sum spec $\sum 2^k s_k - A - B$ | n/a (word-level) | n/a | $O(n)$ terms, linear | n/a |
| Product spec $\sum 2^k s_k - AB$ | n/a | n/a | $n^2 + O(n)$ terms | n/a |
| Middle bit of $A\cdot B$ | exponential for every order | dense | dense | dense |

(The "n/a" entries are word-level specifications that take values in $\mathbb{Z}$, so they have no $\mathbb{F}_2$ or $\pm1$ form.)

**Takeaway.** No single basis is sparse for everything. The integer moment basis is the only one in which *word-level arithmetic specifications* are sparse. That is why it underlies the most successful multiplier-verification methods (Section 4.1).

> **Experiment E1 (sparsity profiling).** For $n\le 10$, compute the truth tables of every output bit of: ripple-carry adder, array multiplier, Booth multiplier, a barrel shifter, an LFSR step, and the S-box of a block cipher. Transform each into the three bases (ANF, $\mathbb{Z}$-moment, Walsh) and plot the number of nonzero coefficients against $n$. Then do the same for word-level linear combinations of outputs, $\sum 2^k s_k$. This calibrates intuition and is the empirical basis for Hypotheses H1 and H12. Code is in Section 11.2.

---

## 4. Algebraic embeddings: changing the ring

### 4.1 Pseudo-Boolean polynomials over $\mathbb{Z}$: backward rewriting / Gröbner reduction — **[Established]**

This is currently the most effective known "transform" for gate-level multiplier verification.

**Setup.** Assign a variable to every circuit signal. Each gate $g = \mathrm{op}(u,v)$ contributes a polynomial $g - P_{\mathrm{op}}(u,v)$, using the table in 3.3. Each variable $x$ contributes the Boolean constraint $x^2 - x$. Let $J$ be the ideal these polynomials generate. The circuit implements the specification $\sigma = \sum_k 2^k s_k - \sum_{i,j}2^{i+j}a_ib_j$ iff $\sigma \in J$ (restricted to the inputs).

**The term order is free.** Take a lexicographic order in which every gate output is larger than its inputs, i.e. reverse topological order. Then the leading term of $g - P(u,v)$ is $g$ itself. All leading terms are distinct single variables, so they are pairwise coprime, and by Buchberger's criterion the gate polynomials *already form a Gröbner basis*. No Buchberger completion is needed. Ideal membership is just multivariate division, which here means **substituting each gate's polynomial for its output variable, in reverse topological order**. Practitioners call this *backward rewriting*.

**Algorithm.**

```
σ := Σ_k 2^k s_k − spec(inputs)          # e.g. spec = Σ_{i,j} 2^{i+j} a_i b_j
for g in gates, in reverse topological order:
    σ := σ[g ↦ P_g(inputs of g)]           # substitute, then reduce x² → x
    (optionally reduce coefficients mod 2^N)
return σ == 0                               # canonical (3.3), so this is a decision
```

**Commutativity becomes trivial.** For `a*b == b*a`, both circuits reduce to the same polynomial $\sum 2^{i+j}a_ib_j$ in the input bits. Polynomial-ring commutativity does the rest.

**Why it can still blow up (the C2 failure).** The final remainder is tiny, but intermediate $\sigma$ can be huge. The main mechanism is *vanishing monomials*: products of signals that are always 0 on reachable values, such as the AND and XOR outputs of the same half adder. These appear and later cancel. Optimized multipliers produce exponential intermediate blow-up if rewritten naively. Examples are Booth encoding, parallel-prefix final-stage adders (Kogge–Stone, Brent–Kung), and logic-synthesized "dirty" netlists.

**Remedies in the literature:**

| Technique | Idea | Reference |
|---|---|---|
| Function extraction | Backward rewriting from output signature to input signature on gate-level circuits | [Ciesielski et al. 2015; Yu et al. 2016] |
| Column-wise verification | Split the word-level spec into per-column slices with carry "interfaces"; XOR-rewriting, common-rewriting, vanishing-monomial elimination | [Ritirc, Biere & Kauers 2017; Kaufmann, Biere & Kauers 2020] |
| Adder substitution (AMulet 2) | Detect the final-stage adder, replace it by a ripple-carry adder, check that replacement by SAT, and verify the rest algebraically. Scales to 2048-bit inputs | [Kaufmann, Biere & Kauers 2019; Kaufmann & Biere 2023] |
| Reverse engineering / atomic blocks (RevSCA) | Recover half/full adders as atomic blocks to locate vanishing-monomial sources. Verifies "dirty" 1024-bit-output multipliers | [Mahzoon, Große & Drechsler 2019; RevSCA-2.0 2022] |
| Dual variables (TeluMA) | Add dual variables $\bar x = 1-x$ plus tail substitution and carry rewriting, removing the need for a SAT side-solver | [Kaufmann, Beame, Biere & Nordström 2022] |
| Algebraic spectrum | Use the coefficient distribution of monomials to identify the arithmetic function, and propagate coefficients on the AIG without explicit rewriting. Up to 1024 bits / 12M gates | [Yu, Su, Yasin & Ciesielski 2019] |
| Parameterized framework (Arisca) | Unifies prior techniques as configurations of one algebraic-reduction parameter space; covers MACs and dot products | [Li & Li 2026] |

**Lesson for the transform question.** The transform is *cheap at the boundary* (specification and inputs) but can be *expensive in the middle*. The successful tools are hybrids:

- **Structure recovery** finds adders, i.e. a local basis change (Section 10, H1).
- **Basis switching per region**: algebra for the partial-product array, SAT for the final adder.
- **Extended variables**: duals, carry rewriting.

> **Experiment E2 (backward rewriting from scratch).** Implement the 40-line backward rewriter in Section 11.3. Run it on array multipliers of width 4–64 generated with a hardware tool (e.g. Yosys `synth` of `assign p = a*b;` followed by `abc` mapping), and on the commutativity miter. Measure peak polynomial size per substitution step. Repeat after logic optimization (`abc` `resyn2`) and observe the vanishing-monomial blow-up. Compare against Kissat on the same miter (as AIGER → CNF).

### 4.2 $\mathbb{F}_2$ linear algebra: Gaussian elimination inside SAT — **[Established]**

- **Recovering XORs.** Detect XOR constraints hidden in CNF: a $k$-ary XOR appears as $2^{k-1}$ clauses. Keep them as rows of a matrix over $\mathbb{F}_2$ and run Gaussian (Gauss–Jordan) elimination *during* search, propagating and producing conflicts from the matrix [Soos, Nohl & Castelluccia 2009]. CryptoMiniSat implements this.
- **Certifying it.** The proofs have to be translated back to the clausal basis, which is the C5 problem.
  - Direct translation of XOR reasoning into DRAT blows up exponentially.
  - Extension-variable translations are polynomial [Philipp & Rebola-Pardo 2016].
  - Pseudo-Boolean proof logging in VeriPB is much cheaper still [Gocht & Nordström 2021].
- **Why it works.** Tseitin and parity families are exponentially hard for resolution [Urquhart 1987] but polynomial-time in $\mathbb{F}_2$.

This is the cleanest documented "in-solver change of basis". The solver detects a substructure, moves it to a representation where it is linear, and moves the conclusions back.

### 4.3 Galois fields $\mathbb{F}_{2^k}$ — **[Established]**

For circuits that implement arithmetic over binary extension fields (elliptic-curve and AES hardware), the natural ring is $\mathbb{F}_{2^k}$, not $\mathbb{Z}$.

- Gröbner-basis reduction modulo the circuit ideal together with the field's vanishing polynomials $x^{2^k} - x$ verifies Mastrovito and Montgomery multipliers.
- The reduction can be cast as Gaussian elimination à la F4.
- Circuits up to 163 bits were verified where contemporary methods were infeasible [Lv, Kalla & Enescu 2012/2013].

*Lesson.* The *right* ring depends on what the circuit computes, not on the fact that it is built from bits. Hardware for $\mathbb{F}_{2^k}$ and hardware for $\mathbb{Z}_{2^n}$ use the same gates but live in different algebras.

### 4.4 The word ring $\mathbb{Z}_{2^n}$ — **[Established]** / **[Partial]**

Bit-vector arithmetic is arithmetic in $\mathbb{Z}_{2^n}$. This ring is **not a field and not a domain** ($2\cdot2^{n-1}=0$), so classical Gröbner theory does not transfer directly.

- **Polynomial functions vs polynomials.** Distinct polynomials can define the same function on $\mathbb{Z}_{2^n}$. For example, $8Y^3 - 8Y^2 + 16Y$ vanishes identically mod 16. The structure of polynomial *functions* mod $m$ was characterized by Singmaster (1974), and extended to maps $\mathbb{Z}_n\to\mathbb{Z}_m$ by Chen (1995†) and Bhargava (1997†).
- **Ideal membership with vanishing ideals.** Word-level datapath equivalence reduces to membership in $J + J_0$, where $J_0$ is the ideal of vanishing polynomials [Shekhar, Kalla & Enescu 2007].
- **Strong Gröbner bases over $\mathbb{Z}_{2^d}$.** Song, Fu and Zhang (2024) solve *equational* bit-vector problems at word level with strong Gröbner bases.
- **PolySAT.** A word-level bit-vector theory solver in Z3 that extends CDCL(T) with a bit-vector plugin to the e-graph and a solver for nonlinear polynomial constraints over $\mathbb{Z}_{2^n}$ [Rath, Eisenhofer, Kaufmann, Bjørner & Kovács 2024].

**Subtlety.** At *bit* level (variables are bits, $x^2 = x$), the multilinear representation over $\mathbb{Z}_{2^n}$ is canonical (Section 3.3) and vanishing polynomials are not an issue. At *word* level (variables are whole words), vanishing polynomials are essential. So choosing between bit-level and word-level variables is itself a choice of basis, with different normal-form theories.

### 4.5 2-adic lifting / Hensel structure — **[Established]** (old) / **[Hypothesis]** (modern use)

The ring operations $+,\ -,\ \times$, left shift, and multiplication by constants are **triangular** (or *causal*): bit $k$ of the result depends only on bits $0..k$ of the operands. Equivalently, reduction mod $2^k$ is a ring homomorphism $\mathbb{Z}_{2^n}\to\mathbb{Z}_{2^k}$. The words form a tower of rings

$$ \mathbb{Z}_2 \leftarrow \mathbb{Z}_4 \leftarrow \mathbb{Z}_8 \leftarrow \cdots \leftarrow \mathbb{Z}_{2^n} $$

whose limit is the 2-adic integers $\mathbb{Z}_2^{\wedge}$.

Consequences that an implementer can use directly:

1. **Sound refutation from low width.** A *conjunction of equalities* between ring terms that is unsatisfiable mod $2^k$ is unsatisfiable mod $2^n$ for every $n\ge k$, because any solution projects down. Disequalities, unsigned comparisons, division and right shifts break this.
2. **Lifting solutions (Hensel).** If $f(x_0)\equiv0 \pmod{2^k}$ and the Jacobian is invertible mod 2 (for one variable: $f'(x_0)$ odd), then $x_0$ lifts uniquely to a solution mod $2^{k+1}$, and so on up to $2^n$. Newton iteration on 2-adics doubles the number of correct bits per step.
3. **Disequalities by induction.** $t_1\ne t_2 \pmod{2^n}$ iff there is a *lowest* differing bit $k$, with $t_1\equiv t_2 \pmod{2^k}$ and bit $k$ differing. So an identity proof can proceed by induction on $k$: assume agreement mod $2^k$ and prove agreement of bit $k$. This is the abstract shape of *column-wise* multiplier verification (Section 4.1), seen as 2-adic induction.

*Literature.* Babić and Musuvathi (2005) used **Newton's $p$-adic iteration** to decide nonlinear modular arithmetic constraints mod $2^k$ for increasing $k$, in a Nelson–Oppen-style procedure. Their report claims it was the first to handle bounded-integer multiplication without bit-blasting the whole problem [Babić & Musuvathi 2005]. Work on **bit-width-independent proofs** [Niemetz et al. 2019] and **incremental bit-width abstraction** [Teuber et al.† 2020, arXiv 2008.10061] is related but not 2-adic in this sense.

The hypothesis is that this tower structure is under-exploited in modern CDCL(T) solvers. See H5.

### 4.6 Unbounded integers: int-blasting — **[Established]**

Instead of bit-blasting, translate bit-vector constraints into (nonlinear) integer arithmetic with explicit modular wrap-around: $\mathrm{bvadd}(x,y) = (x+y) \bmod 2^n$, encoded with fresh integer quotients. Bitwise operators are the awkward part. They are handled by sum-of-bits expansions or uninterpreted-function abstractions with lemmas.

- Implemented in cvc5. It is complementary to bit-blasting and particularly strong at large widths [Zohar et al. 2022].
- A 2024 follow-up proposes a lazy, modular int-blasting [Springer DOI 10.1007/978-3-031-65627-9_9].
- `lazybv2int` competed at SMT-COMP 2020 [arXiv 2105.09743].

*Transform view.* Int-blasting is a change of ring from $\mathbb{F}_2^n$ (bit vectors as tuples of bits) to $\mathbb{Z}$ (bit vectors as numbers with wrap-around). It makes arithmetic sparse and bitwise operations dense. This is the dual of bit-blasting.

### 4.7 Real closed fields: CAD, SOS, Positivstellensatz — **[Established]**

For nonlinear real arithmetic (relevant to hybrid systems and to real relaxations of floating point):

- **Cylindrical algebraic decomposition** [Collins 1975†] decides real arithmetic in doubly exponential time.
- **NLSAT / MCSAT** interleaves CAD-style projection with CDCL [Jovanović & de Moura 2012†].
- **Sum-of-squares certificates** (Positivstellensatz, Parrilo 2003†) are a striking change of basis. Polynomial nonnegativity becomes *semidefinite feasibility* by writing $p(x) = m(x)^\top Q\, m(x)$ with $Q\succeq0$ over a monomial vector $m(x)$. This is a "Gram-matrix basis", and the certificate $Q$ is checkable (C5).
- **Incremental linearization** abstracts multiplication as an uninterpreted function and refines it with tangent planes and monotonicity lemmas [Cimatti et al. 2018†].

Nonlinear *integer* arithmetic is undecidable (Hilbert's tenth problem; Matiyasevich†), so no transform of NIA can be a complete decision procedure.

---

## 5. The proof-complexity view: every basis is a proof system

A precise way to state "change of basis" for unsatisfiability: **choosing a representation and its inference rules is choosing a proof system**, and proof complexity tells us, rigorously, which families each system finds easy.

| Proof system | Representation ("basis") | Inference | Corresponding solver technology |
|---|---|---|---|
| Resolution | clauses | resolution | CDCL |
| Nullstellensatz [Beame et al. 1994] | polynomials over a field | single linear combination: $\sum_i g_i f_i = 1$ | linear algebra on a degree-bounded Macaulay matrix |
| Polynomial Calculus (PC) [Clegg, Edmonds & Impagliazzo 1996] | polynomials over a field | linear combination and multiplication by a variable | Gröbner bases (degree-bounded) |
| Cutting Planes (CP) [Cook, Coullard & Turán 1987] | linear inequalities over $\mathbb{Z}$ | addition, scaling, rounding division | pseudo-Boolean solvers (e.g. RoundingSat†) |
| Extended Resolution (ER) [Tseitin 1968†] | clauses plus definitions of new variables | resolution plus extension | BVA [Manthey, Heule & Biere 2012†], DRAT/PR proofs |

**Separations relevant to the transform question:**

- **Pigeonhole principle.** Exponential for resolution [Haken 1985†], polynomial for cutting planes [Cook, Coullard & Turán 1987]. Counting is "diagonal" in the $\mathbb{Z}$-inequality basis.
- **Tseitin / parity.** Exponential for resolution [Urquhart 1987]. Easy for PC over $\mathbb{F}_2$, where it is linear algebra. Hard (linear degree) for Nullstellensatz and PC over fields of characteristic $\ne 2$ [Grigoriev 1998; Buss, Grigoriev, Impagliazzo & Pitassi†]. **The characteristic of the field is part of the basis choice.**
- **Multipliers.** Polynomial-size regular resolution proofs exist [Beame & Liew 2019], but CDCL fails to find them. Algebraic methods over $\mathbb{Z}$ (not a field, so not PC in the textbook sense) find proofs quickly for clean architectures. Pseudo-Boolean methods also work [Liew 2020].
- **Groebner proofs vs resolution.** Some tautologies have polynomial-size Gröbner proofs but need exponential resolution [Clegg, Edmonds & Impagliazzo 1996].

**The no-free-lunch theorem.** Cook and Reckhow (1979†) showed that NP = coNP iff some propositional proof system has polynomial-size proofs of all tautologies. A universal efficiently computable transform $T$ that makes every UNSAT instance easy (C2–C4) would give such a proof system. So **no universal transform exists unless NP = coNP**. The realistic program is a **portfolio of transforms with structure detection**.

**Extension variables are the universal mechanism.** In proof-complexity terms, a change of basis inside a clausal solver means introducing *extension variables*: new variables $y \leftrightarrow \phi(x)$ that name the new basis functions. Examples are the $\pm1$ characters, Davio terms, carry signals and dual variables. Extended Resolution can then simulate reasoning "in the new basis". This gives a uniform recipe for C5 (certification): log the transform as extension definitions (DRAT/PR/VeriPB), log the reasoning in the new basis as derivations over those definitions, and check everything in the original semantics. Polynomial proof formats for algebraic reasoning also exist, such as the Practical Algebraic Calculus checked by Pacheck/Pastèque [Kaufmann, Fleury & Biere 2020†].

---

## 6. Number-representation transforms: changing how words are encoded

A separate axis from Section 3. Instead of changing the basis of the *function space*, change the *encoding of the numbers themselves*.

| Encoding | What becomes easy | What becomes hard | Status |
|---|---|---|---|
| Binary positional (standard) | compact; bitwise operations | carry propagation; comparison is a carry chain | default |
| **Carry-save** (redundant: two words $S,C$ with value $S+C$) | addition is carry-free and $O(1)$ depth (a column of full adders) | equality and comparison need normalization (a real adder) | **[Established]** in hardware (Wallace/Dadda trees); **[Hypothesis]** as a solver normal form (H4) |
| **Signed-digit / Booth recoding** (digits in $\{-1,0,1\}$ or $\{-2..2\}$) | fewer partial products; carry-free addition (Avizienis) | non-unique representation | **[Established]** in hardware; a known source of algebraic-verification blow-up (4.1) |
| **Residue number system (RNS / CRT)** with pairwise coprime moduli | $+,-,\times$ independent per residue, with no carries between residues | comparison, division, overflow detection | **[Established]**; **caveat:** $\mathbb{Z}_{2^n}$ is a prime power and does *not* split by CRT |
| **Order (unary / ladder) encoding** $x\ge 1, x\ge2,\dots$ | comparisons and linear inequalities over small domains propagate well in CDCL | size is linear in the domain, not logarithmic | **[Established]** in CSP-to-SAT [Tamura et al. 2009†] |
| **One-hot / direct encoding** | table constraints, equality | arithmetic | **[Established]** |
| **Logarithmic number system** (store $\log_2\lvert x\rvert$) | multiplication and division become addition | addition needs a nonlinear correction ($\log(1+2^{d})$) | **[Established]** in DSP hardware; **[Hypothesis]** as a floating-point abstraction (H8) |
| **Multi-modular / random evaluation** (Schwartz–Zippel) | polynomial identity testing over $\mathbb{Z}$ in randomized polynomial time | gives only probabilistic evidence, no certificate | **[Established]** (PIT); **[Hypothesis]** as a fast filter after int-blasting (H11) |

*Key structural remark.* The CRT caveat matters. Mod-$2^n$ arithmetic cannot be decomposed into independent small problems by CRT, because its "independent components" are the 2-adic digits, which are coupled by carries. The 2-adic tower of Section 4.5 is the substitute for CRT in this ring. Carries are exactly the coupling between levels of the tower (Section 7).

---

## 7. The group-theoretic view: two group structures on the same bits

This is the most "Fourier-like" perspective. The bits are the same, but there are two natural group structures on $\mathbb{B}^n$:

- $G_\oplus = (\mathbb{Z}_2)^n$, the group of bitwise XOR.
- $G_+ = \mathbb{Z}_{2^n}$, the group of modular addition.

Each finite abelian group has its own Fourier transform, whose characters diagonalize that group's convolution.

| Group | Characters | Transform | Diagonalizes |
|---|---|---|---|
| $(\mathbb{Z}_2)^n$ | $\chi_S(x) = (-1)^{S\cdot x}$ | Walsh–Hadamard | XOR-convolution, XOR-shifts |
| $\mathbb{Z}_{2^n}$ | $\psi_k(x) = e^{2\pi i\,kx/2^n}$ | DFT of length $2^n$ | addition-convolution, $x\mapsto x+c$ |

**Bit-vector formulas mix both groups**: `bvadd` and `bvxor` act on the same variables. No single Fourier basis diagonalizes both. In the analogy, this is the *source* of the difficulty of bit-vector reasoning.

**Carries are a 2-cocycle — [Established] (mathematics).** The extension $0\to\mathbb{Z}_2\to\mathbb{Z}_4\to\mathbb{Z}_2\to0$ and its iterates are non-split. Representing $\mathbb{Z}_{2^n}$ as $n$ copies of $\mathbb{Z}_2$ ("digits") forces a correction term, the carry, and that term is a group 2-cocycle [Isaksen 2002]. Phrased this way, "the carry is what you pay for pretending that $\mathbb{Z}_{2^n}$ is $(\mathbb{Z}_2)^n$". It measures the obstruction to a basis that simultaneously diagonalizes both group structures.

**Cryptanalysis already computes the cross terms — [Established].** Linear and differential cryptanalysis of ARX ciphers (Add–Rotate–XOR, e.g. ChaCha and SPECK) needs exactly the Walsh spectrum of modular addition. There are efficient algorithms and closed forms:

- differential probabilities of addition [Lipmaa & Moriai 2001†];
- linear approximations (correlations) of addition mod $2^n$ [Wallén 2003];
- later closed formulas [Schulte-Geers†; see ePrint 2015/026].

These results are, literally, descriptions of how the $G_+$ operation looks in the $G_\oplus$ Fourier basis. They are computable in $O(n)$ by a carry automaton. They are a ready-made "change-of-basis library" that solver research has not, as far as I can find, imported. See H3.

---

## 8. Floating point

### 8.1 Why floating point defeats most transforms

Every IEEE-754 operation is "compute exactly, then round". Rounding breaks:

- **Algebraic laws:** associativity, distributivity, cancellation, $x + 0 = x$ (fails for $x=-0$), reflexivity of `fp.eq` (fails for NaN).
- **Faithfulness (C1)** of real-number relaxations.
- **Sparsity (C3)**, because of normalization and alignment shifters.

### 8.2 Documented approaches, viewed as transforms

| Approach | Transform | Reference |
|---|---|---|
| Bit-blasting via SymFPU | FP → BV circuit (the "point basis") | [Brain, Schanda & Sun 2019], adopted by CVC4/cvc5, Bitwuzla and STP |
| Abstract CDCL (ACDCL) | FP → lattice of intervals; CDCL generalized to abstract domains | [Brain, D'Silva, Griggio, Haller & Kroening 2014], in MathSAT5 |
| Mixed abstractions | alternating over- and under-approximation | [Brillout, Kroening & Wahl 2009] |
| Reduced precision | FP(e, s) → FP(e', s') with smaller widths, then refine | [Zeljić, Wintersteiger & Rümmer 2014]; UppSAT [arXiv 1711.08859] |
| Sign/exponent abstraction (SELTZO) for FP accumulation networks | FP → precision-independent abstraction checked in QF_LIA | [Zhang & Aiken, arXiv 2505.18791] |
| \*PHDD | decision diagrams with power-of-2 edge weights for FP exponents | [Chen & Bryant 1997†; Chen 1998] |
| Real relaxation with error model $\mathrm{fl}(x\circ y) = (x\circ y)(1+\delta)$, $\lvert\delta\rvert\le u$ | FP → $\mathbb{R}$ with bounded perturbation | standard model [Higham 2002†]; used by roundoff analyzers (Gappa†, FPTaylor†, Daisy†) |
| Dyadic multi-resolution (Haar / hat-wavelet) cells, refined locally per operator, comparator-only lemmas | FP and fixed point → wavelet hierarchy of IEEE intervals | **[Local evidence]**: the author's CBMC fork `--refine-dyadic`, Section 12 CS5 |

### 8.3 Error-free transformations as a change of basis — **[Partial]**

For rounding to nearest, the rounding error of $+$ and $\times$ is itself exactly representable (barring underflow and overflow). So

$$ a + b = s + e,\quad s = \mathrm{fl}(a+b) \qquad\text{and}\qquad a\cdot b = p + e',\quad p=\mathrm{fl}(a b) $$

hold *exactly* over $\mathbb{R}$, with computable $e, e'$: TwoSum (Knuth†, Møller†), FastTwoSum (Dekker 1971†), and TwoProduct via Dekker splitting or a single FMA [Ogita, Rump & Oishi 2005†].

In transform language, this re-expresses an FP value as an *unevaluated sum* (a double-word basis) in which the operation is exact. Rounding then becomes a *constraint on the pair* $(s,e)$: $s$ representable, $|e|\le\tfrac12\mathrm{ulp}(s)$, $s$ and $e$ do not overlap. It is no longer an opaque function.

Zhang and Aiken's verification of FP accumulation networks with SMT is the closest documented use in automated reasoning [arXiv 2505.18791]. The broader hypothesis is H7.

### 8.4 What happens to `fp.mul(a,b) == fp.mul(b,a)`

IEEE multiplication is commutative, including NaN handling under SMT-LIB's single NaN. A word-level rewriter can simply sort operands. If commutativity is hidden, though, for example in a model-checking unrolling or behind conversions, bit-blasting produces two 53×53-bit significand multipliers plus normalization and rounding logic. That is strictly harder than the integer case of Section 2.

Locally, a `_Float16` version of this miter (2,091 variables, 8,985 clauses) was not proved in 900 s by CaDiCaL (Section 12, CS2).

A *structured* decomposition would make it easy:

- sign: XOR, commutative;
- exponent: integer addition, commutative and linear in $\mathbb{Z}$;
- significand: integer product, commutative by algebraic methods (4.1);
- rounding: a function of the *exact* product only, so symmetric for free.

See H8.

---

## 9. Transforms on transition systems (model checking proper)

The most direct analogue of the Laplace/Z-transform appears not in single queries but in the **dynamics** of transition systems.

### 9.1 Linear loops: eigenvalues, Jordan forms, closed forms — **[Established]**

For a loop $x_{t+1} = A x_t$ over $\mathbb{Q}$ or $\mathbb{R}$, diagonalize $A$ (or put it in Jordan form) to get closed forms $x_t = P J^t P^{-1} x_0$. This is exactly the continuous engineer's move.

- **Termination of linear loops over the reals** is decidable via eigenvalues and eigenvectors, analogous to stability in control theory [Tiwari 2004]. Over the integers, see Braverman (2006†).
- **Polynomial invariants from eigenvectors.** Invariants of linear loops are generated from eigenvectors (of $A^\top$ acting on polynomial spaces), and polynomial loops reduce to linear ones under conditions. Implemented in the Frama-C plugin Pilat [de Oliveira, Bensalem & Prevosto 2016].
- **Closed-form recurrence solving.** C-finite (linear recurrences with constant coefficients) and Gosper-summable recurrences are solved symbolically, and the algebraic relations among the closed forms give the full polynomial invariant ideal. The tool is Aligator [Kovács 2008; Humenberger, Jaroschek & Kovács 2017†]. C-finite sequences are exactly those with *rational generating functions*, i.e. rational Z-transforms. This is literally the discrete Laplace transform at work.
- **Abstract interpretation with ideals.** Polynomial invariants are computed with Gröbner-basis operations in an abstract domain of ideals [Rodríguez-Carbonell & Kapur 2007].

### 9.2 Acceleration — **[Established]**

Replace $k$ iterations of a transition by a closed-form $k$-step relation (e.g. $x' = x + k\cdot c$) so that BMC and IC3 need not unroll. This is studied under "loop acceleration" for affine relations [Bozga, Iosif & Konečný 2010†, and others].

### 9.3 Machine-arithmetic dynamics — **[Partial]** / **[Hypothesis]**

Hardware designs contain sub-machines that are linear in some ring:

- counters (linear in $\mathbb{Z}_{2^n}$);
- LFSRs, CRCs and scramblers (linear over $\mathbb{F}_2$);
- accumulators.

For each, the $k$-step map has a closed form: $x_k = x_0 + k$ in $\mathbb{Z}_{2^n}$, or $x_k = A^k x_0$ over $\mathbb{F}_2$, where $A^k$ comes from repeated squaring or from the minimal polynomial via Berlekamp–Massey†.

Detecting such sub-machines in a netlist and accelerating them is a direct "eigen-decomposition for hardware model checking". See H9, and Section 12, CS8 for a 16-bit phase accumulator and a ramp oscillator in the local suite.

---

## 10. Hypotheses and open directions

Each hypothesis below lists the idea, why it is plausible, what is nearby in the literature, a minimal experiment, and the most likely way it fails.

### H1. Spectral profiling to choose a basis per sub-circuit — **[Hypothesis]**

- **Idea.** Partition a netlist into regions (cones, cuts, or detected blocks). For each region, cheaply *measure* sparsity in each candidate basis: ANF over $\mathbb{F}_2$, the $\mathbb{Z}$-moment basis, Walsh, and clausal (CNF size). Use the measurements to pick the reasoning engine for that region: Gaussian elimination, backward rewriting, BDD, or CDCL. Exchange constraints only at region boundaries.
- **Why plausible.** The successful multiplier tools (4.1) already do this by hand-built pattern recognition (adder detection, final-stage-adder substitution). Measured spectra could generalize it beyond multipliers, e.g. to mixed crypto/arithmetic designs.
- **Nearby.** OKFDDs choose a decomposition per variable (3.2). Yu et al.'s "algebraic spectrum" uses coefficient distributions to classify functions (4.1). Arisca parameterizes reduction strategies.
- **Experiment.** Use small cuts (≤ 16 inputs) so that exact transforms are affordable. For each cut, compute the three spectra and record which engine solved the parent problem fastest. Fit a classifier and test it on held-out designs.
- **Failure mode.** Local sparsity may not predict global behaviour, as with vanishing monomials, which are a non-local cancellation phenomenon.

### H2. Mixed-ring decision diagrams — **[Hypothesis]**

- **Idea.** OKFDDs mix Shannon and Davio decompositions *over $\mathbb{F}_2$*. \*BMDs use moment decompositions *over $\mathbb{Z}$*. Hybrid DDs mix decomposition types. A diagram whose nodes are typed by *ring* could use $\mathbb{F}_2$-Davio for XOR-heavy variables and $\mathbb{Z}$-moment for arithmetic variables, with explicit conversion nodes. The conversion between $\mathbb{F}_2$ and $\mathbb{Z}$ multilinear forms is known: $x\oplus y \mapsto x+y-2xy$, and $\mathbb{Z}$ values are read mod 2 for the reverse direction.
- **Why plausible.** Section 3.6 shows that typical designs contain both kinds of sub-function.
- **Nearby.** KFDDs [Drechsler et al. 1994], hybrid DDs [Clarke, Fujita & Zhao 1995†; Chen 1998].
- **Experiment.** Prototype on top of a multi-terminal DD package (CUDD's ADDs or Sylvan). Measure DD size on adders, multipliers, AES MixColumns and ARX rounds.
- **Failure mode.** Canonicity across ring boundaries may be lost, which would break C4.

### H3. Importing ARX cryptanalysis as propagators: the $\mathbb{Z}_{2^n}$ ↔ $(\mathbb{Z}_2)^n$ dictionary — **[Hypothesis]**

- **Idea.** Constraints that mix `bvadd` and `bvxor` are the hardest bit-vector fragment. Cryptanalysis already has $O(n)$ algorithms for the Walsh spectrum and differential behaviour of modular addition [Wallén 2003; Lipmaa & Moriai 2001†]. Use them as (a) *propagators* in a word-level solver, e.g. "given known XOR-differences of the inputs, which output XOR-differences are possible", and (b) *lemma generators* in PolySAT-style CDCL(T).
- **Why plausible.** These are exact, closed-form "change of group" formulas for the operation that causes the trouble (Section 7).
- **Nearby.** Bit-vector differential models of modular addition used in automated cryptanalysis tools (e.g. ASIACRYPT 2020 work on additive constants). I found no import into general SMT solving.
- **Experiment.** Take SMT-LIB QF_BV benchmarks with dense `bvadd`/`bvxor` mixtures (hash and crypto categories). Implement a propagator that enforces Lipmaa–Moriai differential feasibility, and measure conflicts and time.
- **Failure mode.** Probabilistic and correlation information does not translate directly into *sound* propagation. Only the support (possible vs impossible) is usable.

### H4. Carry-deferred (carry-save) normal form for word-level rewriting — **[Hypothesis]**

- **Idea.** Represent bit-vector sums not as nested `bvadd` terms but as a *multiset of addends plus a deferred-carry obligation*, i.e. normalize to a canonical carry-save form. Associativity and commutativity of addition, and distributivity over constant multiplication, then become syntactic. Carry resolution is forced only at comparisons and bitwise operations.
- **Why plausible.** Hardware multipliers *are* carry-save trees. Column-wise algebraic verification (4.1) is effectively reasoning on a carry-save form.
- **Nearby.** AC-normalization in SMT rewriters; polynomial normal forms in Bitwuzla, Z3 and cvc5 rewriters; column-wise verification.
- **Experiment.** Implement as a preprocessing rewrite for QF_BV and measure how many benchmarks gain syntactic equalities that were previously proved by bit-blasting.
- **Failure mode.** Most of this is probably subsumed by existing polynomial normalization over $\mathbb{Z}_{2^n}$. The gain may only appear when sums are interleaved with bitwise operations.

### H5. 2-adic tower solving in modern CDCL(T) — **[Hypothesis]** (revisiting Babić & Musuvathi 2005)

- **Idea.** Use the homomorphisms $\mathbb{Z}_{2^n}\to\mathbb{Z}_{2^k}$ (Section 4.5) systematically:
  1. *Refute* equality-only sub-problems at low width, which is sound by projection.
  2. *Lift* candidate models bit by bit with Hensel and Newton steps when the Jacobian is odd. Fall back to search when it is even, which is exactly where the hard cases concentrate.
  3. *Prove identities* by induction on the lowest differing bit, generalizing column-wise verification from multipliers to arbitrary ring-term identities, including $a(b+c) = ab+ac$ and associativity.
- **Why plausible.** Each level is small, and lemmas learned at level $k$ remain valid at level $k+1$ for equalities. The 2-adic tower is the CRT substitute for prime powers (Section 6).
- **Nearby.** Babić & Musuvathi (2005); bit-width independence [Niemetz et al. 2019]; incremental width abstraction [arXiv 2008.10061].
- **Experiment.** On the distributivity and associativity miters of widths 8–64, implement "prove bit $k$ assuming bits $<k$ agree" with each step as a separate SAT call on the cone of bit $k$. Compare against monolithic SAT.
- **Failure mode.** The per-bit problems are not independent. The induction hypothesis "bits $<k$ agree" may need to be strengthened with carry information to be inductive, which is the analogue of the vanishing-monomial problem.

### H6. Symmetry properties as linear constraints on spectra — **[Hypothesis]** (elementary, but not framed this way in the solver literature)

- **Idea.** Commutativity says $f(a,b) = f(b,a)$, i.e. $f$ is invariant under a permutation $\sigma$ of the input bits. In any *permutation-equivariant* basis (ANF, $\mathbb{Z}$-moment and Walsh all are), invariance is the linear condition $c_S = c_{\sigma(S)}$ on coefficients. More generally, any property "f is invariant under a group $G$ of input transformations" is a linear condition, *provided the basis is $G$-equivariant*.
  - Bit negation $x\mapsto 1-x$ is equivariant (a sign flip) in Walsh, but mixes coefficients in the $\mathbb{Z}$-moment basis.
  - Affine maps over $\mathbb{F}_2$ are equivariant in Walsh, permuting characters with signs.
  - **So the right basis depends on the symmetry group of the property.**
- **Why plausible.** This is the discrete analogue of "pick eigenfunctions of the symmetry operator". It would also suggest *reducing* the problem to the orbit space, $G$-averaging with the Reynolds operator, before solving.
- **Nearby.** Symmetry breaking in SAT; \*BMD canonicity; representation theory of Boolean functions.
- **Experiment.** For commutativity, negation-symmetry ($f(\bar x) = \overline{f(x)}$ for self-dual functions) and rotation-equivariance properties of small circuits, compare the cost of checking the coefficient constraint in each basis against SAT on the miter.
- **Failure mode.** Computing the spectrum of a large circuit is the hard part. This only helps when the spectrum is obtainable incrementally, as by backward rewriting.

### H7. Error-free-transformation encoding for floating-point identities — **[Hypothesis]**

- **Idea.** Encode each FP operation $s = \mathrm{fl}(a\circ b)$ by the exact real identity $a\circ b = s + e$, plus *local* constraints on $(s,e)$ (representability, $|e|\le \tfrac12\mathrm{ulp}(s)$, tie-breaking). Use nonlinear real arithmetic (or exact rationals with an integer ulp grid) to prove identities. Many FP "algebraic" facts then become polynomial identities plus inequality reasoning about $e$ terms, instead of bit-blasted circuits. Examples are commutativity, $x\cdot 1 = x$, Sterbenz's lemma ($y/2\le x\le 2y \Rightarrow x-y$ exact), and the correctness of compensated algorithms.
- **Why plausible.** The FP literature proves such facts by hand in exactly this way. Zhang & Aiken show an abstraction in this spirit works for accumulation networks.
- **Nearby.** [Zhang & Aiken, arXiv 2505.18791]; Gappa†; real relaxations [Brillout et al. 2009].
- **Experiment.** Pick 20 classical FP lemmas (Sterbenz, TwoSum correctness, FastTwoSum preconditions). Encode them via EFT in QF_NRA or NIA and compare against QF_FP solvers (Bitwuzla, cvc5, Z3) at binary32 and binary64.
- **Failure mode.** Representability of $s$ ("$s$ lies on the FP grid") is itself an integer-divisibility constraint, which reintroduces nonlinear integer reasoning. Underflow and overflow need case splits.

### H8. Separable decomposition of FP multiplication (exponent ⊕ significand ⊕ rounding) — **[Partial] + [Local evidence]** (symmetry fact machine-checked for binary16, X6)

- **Idea.** Rewrite `fp.mul` as three parts: an integer-linear exponent constraint, an integer significand product handled by a word-level or algebraic engine, and a rounding predicate on the exact product. Verify each in its natural basis.
- **Status.** Hardware FP-multiplier verification has done versions of this with \*PHDDs and hierarchical methods [Chen & Bryant 1997†; Chen 1998]. SMT-level FP solving (SymFPU) instead bit-blasts the composite circuit. A word-level FP theory solver that keeps this decomposition is not something I found.
- **Experiment.** Hidden-commutativity and associativity-with-exact-cases FP benchmarks, decomposition vs SymFPU bit-blasting.
- **Local result (2026-12-19, [Local evidence]).** The symmetry argument that the decomposition gives for CBMC's binary16 multiplier was checked exhaustively on CBMC's own CNF: all $2^{32}$ operand pairs × 5 rounding modes, 0 mismatches, about 8 min per mode (CS2, experiment X6). That establishes the fact; mechanizing the decomposition itself is still open.

### H9. Detect-and-accelerate linear sub-machines in hardware model checking — **[Partial]** (CBMC's accelerator unusable here, X7)

- **Idea.** Find state-variable groups whose next-state function is affine over $\mathbb{F}_2$ (LFSR, CRC) or over $\mathbb{Z}_{2^n}$ (counters, accumulators). Replace their unrolled copies in BMC/IC3 by closed-form $k$-step maps: matrix powers over $\mathbb{F}_2$, or $x_0 + kc$ over $\mathbb{Z}_{2^n}$.
- **Status.** Loop acceleration is established for affine integer relations (9.2). Detection in bit-level netlists, and $\mathbb{F}_2$ matrix-power acceleration inside hardware model checkers, appear less explored.
- **Experiment.** HWMCC benchmarks with counters and CRCs. Measure BMC depth reached within a fixed time.
- **Local result (2026-12-19, [Local evidence]).** CBMC's existing `goto-instrument --accelerate` crashes or does nothing on blinky's phase accumulator (CS8, experiment X7). Testing H9 needs a new accelerator.

### H10. Learned or searched linear changes of variables over $\mathbb{F}_2$ — **[Hypothesis]**

- **Idea.** Search for an invertible $A\in GL_m(\mathbb{F}_2)$ such that substituting $x = Ay$ minimizes ANF size, CNF size, or BDD size of the problem. Then solve in $y$.
- **Why plausible.** This generalizes variable *reordering* (permutation matrices) for BDDs, which is already known to be decisive. Linear transforms of variables for BDDs/DDs have been studied in logic synthesis ("linear transformations of decision diagrams"†). Cryptanalysis routinely uses affine equivalence.
- **Experiment.** Greedy elementary row operations ($y_i \leftarrow y_i\oplus y_j$) guided by CNF size after re-encoding. Test on crypto and arithmetic SAT instances.
- **Failure mode.** Re-encoding a clause under a linear map makes it an XOR-of-literals constraint, which is dense in CNF. The method is only useful with native XOR support (CryptoMiniSat-style).

### H11. Randomized identity testing as a fast filter after int-blasting — **[Hypothesis]**

- **Idea.** Once a bit-vector identity has been int-blasted into polynomials over $\mathbb{Z}$ with mod-$2^n$ wrap terms, evaluate it at random points modulo several large *odd* primes (Schwartz–Zippel). Non-identities are refuted cheaply. Identities give strong evidence and a candidate *normal form*, which is then certified by exact symbolic normalization.
- **Caveat.** Wrap-around terms make the integer polynomial carry extra quotient variables, so the right identity to test is over $\mathbb{Z}_{2^n}$, where Schwartz–Zippel does not apply directly because of zero divisors. The randomized test applies cleanly only to the overflow-free part.
- **Experiment.** On SMT-LIB QF_BV equivalence queries, measure the fraction refuted by random evaluation vs total.

### H12. A cross-ring uncertainty principle — **[Hypothesis]** (theoretical)

- **Conjecture (informal).** Let $s_{\mathbb{F}_2}(f)$ be the number of monomials of $f$ in ANF and $s_{\mathbb{Z}}(f)$ the number in the $\mathbb{Z}$-moment basis. Then for "mixed" functions, such as bits of $A+B$ or $A\cdot B$, the product or sum of these sparsities is large. More strongly, perhaps no function family that combines carry structure with parity structure is sparse in both bases.
- **Why interesting.** It would turn the empirical observation of Section 3.6 ("each basis is bad at something") into a theorem. That would justify hybrid architectures and give lower bounds for single-basis algebraic verifiers.
- **Nearby.** The Donoho–Stark / Meshulam uncertainty principle (point vs Walsh) is established. Relations between $\mathbb{F}_2$-degree, real degree and Fourier sparsity are studied in Boolean-function complexity, and characteristic-dependent separations are known in proof complexity (Section 5). I found no statement comparing $\mathbb{F}_2$-ANF sparsity against $\mathbb{Z}$-multilinear sparsity in the verification context.
- **Starting point.** The conversion $x\oplus y = x + y - 2xy$ shows how a single XOR doubles the support in $\mathbb{Z}$. Bound the growth of $s_\mathbb{Z}$ under composition with XOR, and of $s_{\mathbb{F}_2}$ under composition with majority (carry). Experiment E1 gives empirical curves to aim at.

### H13. Transform-aware proof logging as a unifying architecture — **[Partial]**

- **Idea.** Treat every transform in this document as a pair: (extension definitions, inference system). Standardize on one certificate format, e.g. VeriPB, which handles extension variables and integer linear reasoning, and can embed $\mathbb{F}_2$ reasoning [Gocht & Nordström 2021]. Then a portfolio solver can switch bases freely and remain checkable.
- **Status.** The pieces exist separately: DRAT for XOR reasoning, PAC for algebraic multiplier proofs, VeriPB for parity. A *unified* multi-basis certificate pipeline is the missing piece.

---

## 11. Experimental toolkit and protocols

### 11.1 Tools

| Purpose | Tools |
|---|---|
| CDCL baseline | Kissat, CaDiCaL |
| $\mathbb{F}_2$ / XOR reasoning | CryptoMiniSat (Gauss–Jordan) |
| Pseudo-Boolean / cutting planes | RoundingSat†, VeriPB (proof checker) |
| SMT (BV/FP) | Bitwuzla, cvc5 (bit-blasting and int-blasting modes), Z3 (including PolySAT development builds) |
| Algebraic multiplier verification | AMulet2, TeluMA, RevSCA, Arisca ([github.com/LittleBlackCQ/arisca](https://github.com/LittleBlackCQ/arisca)) |
| Gröbner bases / computer algebra | SageMath, Singular, Macaulay2, PolyBoRi (ZDD-based Boolean polynomials) [Brickenstein & Dreyer 2007/2009] |
| Decision diagrams | CUDD (BDD/ADD/ZDD), Sylvan |
| Circuit generation and manipulation | Yosys (RTL → netlist), ABC (AIG optimization; `resyn2`, `&fraig`), AIGER tools |

### 11.2 Reference code: the three fast transforms

All three take a truth table `tt` of length $2^m$, indexed so that bit $i$ of the index is $x_i$. Each runs in $O(m\,2^m)$.

```python
def anf(tt, m):
    """Binary Möbius transform: truth table -> ANF coefficients over F2.
    a[S] = coefficient of the monomial prod_{i in S} x_i (S encoded as a bitmask)."""
    a = list(tt)
    for i in range(m):
        b = 1 << i
        for x in range(1 << m):
            if x & b:
                a[x] ^= a[x ^ b]
    return a

def moebius_Z(tt, m):
    """Integer Möbius transform: function values in Z -> unique multilinear coefficients.
    Also works for word-valued functions, e.g. tt[x] = A(x) * B(x)."""
    a = list(tt)
    for i in range(m):
        b = 1 << i
        for x in range(1 << m):
            if x & b:
                a[x] -= a[x ^ b]
    return a

def walsh(tt, m):
    """Walsh–Hadamard: Boolean truth table -> Fourier coefficients of F(x) = (-1)^f(x)."""
    a = [1 - 2 * v for v in tt]
    for i in range(m):
        b = 1 << i
        for x in range(1 << m):
            if x & b:
                u, v = a[x ^ b], a[x]
                a[x ^ b], a[x] = u + v, u - v
    return [c / (1 << m) for c in a]

def sparsity(coeffs):
    return sum(1 for c in coeffs if c != 0)
```

**Sanity checks.**

- `moebius_Z` of the word function $A\cdot B$ (with $m = 2n$ inputs) has exactly $n^2$ nonzero coefficients, $2^{i+j}$ on $a_ib_j$.
- `anf` of a carry bit $c_k$ has $2^k - 1$ nonzero coefficients.
- `walsh` of $m$-bit parity has exactly one nonzero coefficient.

### 11.3 Reference code: backward rewriting over $\mathbb{Z}$ (or $\mathbb{Z}_{2^N}$)

A polynomial is a dict mapping `frozenset` of variable names (a multilinear monomial) to an integer coefficient. Multilinearity ($x^2 = x$) is automatic because monomials are sets.

```python
from collections import defaultdict

def norm(p, mod=None):
    out = {}
    for m, c in p.items():
        if mod is not None:
            c %= mod
        if c:
            out[m] = c
    return out

def mul(p, q, mod=None):
    r = defaultdict(int)
    for m1, c1 in p.items():
        for m2, c2 in q.items():
            r[m1 | m2] += c1 * c2          # set union implements x*x = x
    return norm(r, mod)

def var(x):   return {frozenset([x]): 1}
def const(c): return {frozenset(): c} if c else {}

GATE = {  # output polynomial in terms of input variables
    'AND': lambda u, v: mul(var(u), var(v)),
    'XOR': lambda u, v: {frozenset([u]): 1, frozenset([v]): 1, frozenset([u, v]): -2},
    'OR':  lambda u, v: {frozenset([u]): 1, frozenset([v]): 1, frozenset([u, v]): -1},
    'NOT': lambda u:    {frozenset(): 1, frozenset([u]): -1},
}

def substitute(poly, g, gp, mod=None):
    out = defaultdict(int)
    for m, c in poly.items():
        if g in m:
            for m2, c2 in mul({m - {g}: c}, gp, mod).items():
                out[m2] += c2
        else:
            out[m] += c
    return norm(out, mod)

def backward_rewrite(spec_poly, gates_topo, mod=None, trace=None):
    """gates_topo: list of (out, op, *inputs) in topological order.
    spec_poly: Σ 2^k s_k − spec(inputs). Returns the remainder (empty dict iff correct)."""
    sigma = norm(spec_poly, mod)
    for out, op, *ins in reversed(gates_topo):
        sigma = substitute(sigma, out, GATE[op](*ins), mod)
        if trace is not None:
            trace.append(len(sigma))       # peak size = the C2 cost to watch
    return sigma
```

**Usage for an $n\times n$ multiplier with $2n$ output bits:**

```
spec = Σ_k 2^k·var(s_k) − Σ_{i,j} 2^{i+j}·var(a_i)·var(b_j)
```

Use `mod=2**(2*n)`, or `mod=2**n` for a truncated multiplier. To test commutativity of a design `M`, rewrite `M(a,b)` and `M(b,a)` separately to input polynomials and compare. Both should equal $\sum 2^{i+j}a_ib_j$.

Parsing AIGER: each AND node becomes `('AND', lhs, rhs)`, and inverted edges are wrapped with `NOT` nodes.

### 11.4 Benchmark families and protocols

| ID | Family | What it tests | Protocol |
|---|---|---|---|
| E1 | Small-function spectra (adders, multipliers, shifters, LFSR, S-boxes) | sparsity per basis (3.6, H1, H12) | Section 3.6 box. Plot log(sparsity) vs $n$ per basis. |
| E2 | Multiplier commutativity miters, widths 4–64, clean and ABC-optimized | algebraic vs CDCL (2.2, 4.1) | Kissat time vs backward-rewriting time and peak polynomial size. |
| E3 | Distributivity $a(b+c)=ab+ac$ and associativity $(ab)c=a(bc)$ miters | H5 (2-adic induction), H4 | Monolithic SAT vs per-bit SAT calls with the hypothesis "lower bits agree". |
| E4 | Tseitin formulas on random 3-regular graphs | $\mathbb{F}_2$ vs clausal (2.3, 4.2) | Kissat vs CryptoMiniSat with Gauss–Jordan enabled. Scaling in the number of vertices. |
| E5 | Pigeonhole and cardinality | $\mathbb{Z}$-inequality basis (Section 5) | Kissat vs RoundingSat. |
| E6 | Mixed ARX (bvadd/bvxor/rotate) QF_BV | H3 | Baseline Bitwuzla; then with a differential-feasibility propagator. |
| E7 | FP lemmas (Sterbenz, TwoSum, hidden commutativity) | H7, H8 | QF_FP solvers vs an EFT encoding in QF_NRA/NIA. |
| E8 | HWMCC designs with counters/CRCs | H9 | BMC depth in fixed time, with and without acceleration. |

**Methodological notes.**

- Always report *peak intermediate size*, not just final size or time. C2 failures happen in the middle (4.1).
- Separate *proof existence* (proof-system power) from *proof search* (heuristics). Beame & Liew show these can diverge dramatically.
- When a transform wins, check whether the win survives logic optimization of the input, since synthesis destroys structure. This is the "dirty multiplier" lesson of RevSCA.
- Insist on certificates (C5) for any claimed UNSAT result in a new basis. VeriPB and PAC exist for exactly this.

---

## 12. Case studies from an embedded-controller equivalence suite

**Source.** `~/cbmc_examples/test` proves that hand-written C controllers are equivalent to X2C model-generated code using CBMC k-induction. It has three families:

- **blinky:** Q15/Q30 integer arithmetic.
- **foc:** a Q31 fixed-point field-oriented motor controller.
- **uav:** a Float32 flight controller with an attitude EKF.

Alongside the suite is a CBMC fork with dyadic multi-resolution abstraction refinement (`--refine-dyadic`, design record in `~/cbmc/doc/ADR/dyadic_mra_refinement.md`), plus an experiment archive under `test/cbmc/bench/experiments/results/`.

All numbers below are **[Local evidence]**: single runs on one 2-core / 7.7 GiB machine, typically 900 s and 2 GB limits. The experiment READMEs treat differences under about 2× as noise.

Each case study gives what it shows, the numbers, which sections of this document it illustrates, and what it suggests. New hypotheses H14–H18 and experiments E9–E13 are collected at the end.

### CS1. Integer multiplier commutativity (`foc_02l_mul_commutes`)

**Property.** For `int32_t a, b`:

```c
assert((int64_t)a * (int64_t)b == (int64_t)b * (int64_t)a);
```

This is the bit-vector miter of Section 2 in its smallest real-world form. Two 64-bit multiplier circuits with swapped operands come from sign-extended 32-bit inputs. The suite needs this fact because the FOC multiplication abstraction (CS3) orders its operands. The harness was kept as a benchmark, not discharged as a proof obligation.

| Method | Result | CNF (vars / clauses) | Source |
|---|---|---|---|
| Stock CBMC 6.11 + MiniSat | TIMEOUT 900 s | 13,490 / 72,401 | `bench/foc_results_minisat.md` |
| CBMC prototype, eager, CaDiCaL (Ap-cad) | TIMEOUT 900 s | 13,490 / 72,534 | `results/share-commutative` |
| Same, with sharing cache keyed on **sorted operands** (patch v6) | **✓ 0.1 s** | 6,745 / 36,107 (one multiplier) | `results/share-commutative` |
| Bitwuzla 0.11.1, bit-precise via CBMC, abstraction module on or off | **✓ 0.07 s** | n/a | `results/foc-bitwuzla` |
| cvc5 via bit-blasted SMT2; MathSAT ACDCL | timeout on the `x*y == y*x` smoke test (>120 s for ACDCL) | n/a | `results/smt-solvers` |

**Illustrates.**

- **2.2.** CDCL fails on a miter for which polynomial-size resolution proofs exist [Beame & Liew 2019].
- **C4 (normal forms).** The cheapest transform of all, sorting the operands of commutative operators, settles it at once. Bitwuzla presumably wins the same way, through word-level rewriting; the experiment did not verify this.

**The catch.** Sorting found **zero** additional shared operations in every real FOC and UAV proof. That covers the three hard FOC proofs, the 20 cone proofs and all 10 UAV proofs. Where CNFs were compared (the hard FOC proofs and UAV), they were identical with and without it.

The two implementations never compute `x*y` and `y*x` on the *same* operand literals. They multiply *different intermediate signals that happen to carry equal values*. A syntactic normal form only helps when the equalities it needs are syntactic. Real equivalence proofs need canonical forms *modulo equalities that must first be proved*. This is H14.

**Follow-up (2026-12-19/20, experiments X1, X5, X1b; [Local evidence]).**
- **A ring normal form closes every classic identity but changes no real verdict.** `--polynorm` is a word-level polynomial normal form over $\mathbb{Z}_{2^w}$ that follows SSA definitions. It proves commutativity, distributivity, associativity, the binomial and truncation-homomorphism miters in 0.1 s, where eager and dyadic CBMC time out at 120 s. That includes a binomial through SSA intermediates on which Bitwuzla also times out. On the real FOC proofs it finds 2–12 structurally distinct equal terms in 5 of 9 proofs, beyond what operand sorting finds, but flips none of them. CNFs shrink by at most 12% (`~/cbmc_examples/test/cbmc/bench/experiments/results/x1-polynorm/README.md`).
- **The equal operands are equal intermediate signals, not equal literals, as conjectured.** Relation mining over native traces of the six hard cones (X5) found **every hand-code intermediate equal to a model intermediate**, and no linear or XOR relations beyond equalities. Four products differ only in **operand order** (`~/cbmc_examples/test/cbmc/bench/experiments/results/x5-relation-mining/README.md`).
- **So the step that pays is commutativity inside lazy congruence.** That is H14's "AC-normalization per e-class", restricted to commutativity and applied lazily. See CS4.

### CS2. `_Float16` multiplication commutativity: small but hard

**Property.** `a*b` and `b*a` are bit-identical for `_Float16` under every valid rounding mode (`order_fmul16.c` in `results/share-commutative`).

| Variant | Result |
|---|---|
| MiniSat, nondeterministic rounding mode | TIMEOUT 300 s |
| CaDiCaL, nondeterministic rounding mode | TIMEOUT 900 s |
| CaDiCaL, each of the 5 rounding modes fixed | all 5 TIMEOUT at 170 s |
| CNF size | 2,091 vars / 8,985 clauses (fixed mode: about 1,900–1,970 / 8,300–8,500) |
| Control: float32 and float64 `a+b` vs `b+a`, all rounding modes | ✓ 221 s |
| Control: float32 `a*b` vs `b*a`, RNE, upstream circuits | TIMEOUT 60 s (✓ 0.1 s with sorted-operand sharing) |

**Illustrates.**

- **Hardness is not size (Section 2).** A sub-10k-clause CNF is beyond CaDiCaL. The core is an 11×11-bit significand multiplier miter. Addition is not a multiplier, so it goes through, slowly.
- **H8 done by hand.** Since SAT could not confirm that CBMC's float multiplier is symmetric, the experiment README proves it by reading `float_utils.cpp` field by field:
  - sign is `s1 xor s2`;
  - exponent is `e1 + e2 + 1`;
  - the fraction is the exact double-width product `unsigned_multiplier(zext(f1), zext(f2))`;
  - the NaN and infinity flags are symmetric Boolean formulas;
  - `round_and_pack` depends only on the unpacked result and the rounding mode;
  - `pack` canonicalizes NaN payloads.

  This is exactly the "exponent ⊕ significand ⊕ rounding" decomposition of Section 8.4. Mechanizing that argument is the H8 proposal.

**Suggests.** Two cheap and complete alternatives (E9):

1. **Algebraic.** Extract the 11×11 significand multiplier pair and run backward rewriting (Section 11.3). It should take milliseconds.
2. **The point basis, used honestly.** The miter has only 32 input bits, plus 3 rounding-mode bits. Exhaustive *bit-parallel simulation of the CBMC-generated circuit* (not of the C compiler's `_Float16`, which would test a different artifact) is about $2^{32}$ evaluations of a ~2k-gate AIG, 64 at a time: minutes. For narrow miters, the truth-table basis is a legitimate decision procedure that SAT does not exploit.

**Done (2026-12-19, experiment X6 = E9(b); [Local evidence]).** A unit test records the CNF that `float_utilst::mul` emits for binary16 (924–942 variables) and evaluates it by 256-way bit-parallel unit propagation on **all $2^{32}$ ordered operand pairs**, once per rounding mode. For each pair it checks that the CNF defines a total function and that $f(x,y)=f(y,x)$ bit for bit.
- **Result: 0 mismatches and 0 non-functional pairs in each of the 5 rounding modes**, 407–526 s per mode on one core. CaDiCaL times out at 900 s on the same miter. The simulator was validated against `ieee_floatt` on 100k random pairs per mode, and against a planted asymmetry, which it caught after 512 pairs.
- **The point basis, used honestly, is a complete decision procedure here.**
- **Side finding.** In rounding mode 4 (ROUND_TO_AWAY), CBMC's bit-blasted float `+`, `*` and `/` overflow to the largest finite value instead of ±∞. This holds for both `float_utilst` and `float_bvt`, and also on upstream develop. CBMC's constant folder gives ∞. A two-line fix was built and tested on develop; the issue and PR are drafted in `~/change-of-bases-theory/cbmc-upstream-drafts/` (`~/cbmc_examples/test/cbmc/bench/experiments/results/x6-fmul-symmetry/README.md`).

### CS3. Hand abstraction of multiplication as a coarse basis (`stubs/foc_mul_uf.c`)

To make the FOC proofs tractable, every product of two non-constant Q31 operands is replaced by `foc_mul64(a, b)`. This is an uninterpreted function implemented as a 128-entry memo table, constrained only by facts proved separately against the real product (`foc_02k_mul_uf_facts`, PASS in 0.3 s):

| Fact | Content | Algebraic reading |
|---|---|---|
| F0 | function of the *unordered* pair | commutativity, the one ring law kept (justified by CS1, not by SAT) |
| F1 | $a=0 \lor b=0 \Rightarrow ab=0$ | annihilator |
| F2 | sign rule | homomorphism to the sign monoid $\{-,0,+\}$ |
| F3 | $\lvert ab\rvert\le 2^{62}$, and $\le$ `INT32_MAX`$^2$ on the symmetric range | magnitude bound (coarsest dyadic/interval cell) |
| F4 | $a=-2^{30}\Rightarrow ab = -(b\cdot2^{30})$ | the one exact *dyadic* product, needed because the hand code writes the gain $-0.5$ as a shift: `q31_neg_half(a) = -(a>>1) - (a&1)` |

**Illustrates.**

- **Abstraction as a change to a coarser basis.** The product is projected onto a *sign × magnitude-class × congruence* abstraction, which is exactly what the proofs need. The sign homomorphism (F2) and the interval (F3) are the coarsest levels of the dyadic hierarchy in CS5. F4 says that multiplication by a power of two must stay exact, because it is the one product whose transform (a shift) the other implementation uses.
- **C2: the encoding of the abstraction has its own cost.** On `foc_10_step_modes`, *every* product reads the same table, so formula slicing cannot remove any call site. All five configurations tried ran out of memory at 2 GB before a CNF existed. With *real* multiplication the same proof fits in memory (372k vars / 2.06M clauses eager) and merely times out. An eager memo table is Ackermann's reduction for uninterpreted functions, with $O(n^2)$ pairwise comparisons. The lazy alternatives (CS4, CS5) add only the congruence instances that witnesses demand.

### CS4. Removing the hand abstraction: congruence vs algebra on Q31 products

The `foc-real-sweep` experiment reran 20 FOC cone proofs with **real** `*` and `/`. They pass in 0–78 s with the hand abstraction.

| Configuration | Proved (300 s) | Mechanism |
|---|---|---|
| eager bit-blasting, CaDiCaL (Ap-cad) | 3 / 20 | none |
| eager + literal-keyed operation sharing (Ax-cad) | 7 / 20 | structural sharing (CNF 23–42% smaller) |
| Bitwuzla, bit-precise (Bzb) | 8 / 20 | word-level preprocessing, abstraction module |
| `--refine-arithmetic` + lazy congruence, CaDiCaL (Ruc-cad) | 11 / 20 (14 at 900 s) | products start abstract; witness-driven $\text{operands equal}\Rightarrow\text{results equal}$ lemmas |
| any configuration | 12 / 20 at 300 s; 6 remain unproved at 900 s by Ax-cad, Ruc-cad and Bzb | |

The six that still need the hand abstraction are filters, Clarke, Park, inverse Park, q loop and voltage limit. The experiment READMEs' working explanation, not yet checked product by product, is that the two sides compute **wide products of different but equal-valued intermediate signals**, followed by Q31 rescaling (`(int64)a*b >> 31`, then saturation).

**Illustrates.**

- **Section 5.** Congruence (EUF) and algebra are different proof systems. Lazy congruence wins whenever the two implementations perform *the same multiplications on equal values*. It cannot help when the products are regrouped or restructured. That needs ring reasoning.
- **Section 4.5, the limits of the 2-adic tower.** The right shift `>> 31` is exactly the operation that breaks the "low bits depend only on low bits" triangularity. Q-format arithmetic is ring arithmetic *followed by a truncation*, which is the fixed-point counterpart of floating-point rounding.

**Suggests.** H15: a quotient/remainder normal form for fixed-point code, the fixed-point analogue of the error-free transformations of Section 8.3.

**Follow-up (2026-12-19/20, experiments X5, X1, X1b; real Q31 arithmetic, 300 s; [Local evidence]).**
- **The working explanation was checked product by product and confirmed** (X5). In all six cones the two sides multiply the same operand pairs; there is no regrouping. What differs is the following:
  - four products are **commuted**;
  - the `INT32_MIN` fix-ups differ;
  - in qloop, the PI integrator term has a different syntactic form and the integrator state is coupled.

  No linear, approximate or XOR relation beyond equalities exists, so H18 has nothing to find in these cones.
- **Results on the six hard cones.**
  - **Park (`foc_10f`) is proved by the fork's lazy congruence (config D) in 3 s.** D had never been run on the cones.
  - **Inverse Park (`foc_11a`, 2 s) and voltage limit (`foc_14`, 4 s) are proved once the lazy congruence lemma may also pair operands crosswise for commutative operators** (`--dyadic-lazy-commutative`, X1b). Each needed 1–2 crosswise lemmas, and these are exactly X5's commuted products.
  - Operand mutants of both FAIL, and commuted rewrites PASS.
  - The other three (filters, Clarke, qloop) still time out.
- **Algebra did not help.** The ring normal form (X1) proves none of the six. Section 5's dichotomy resolves toward congruence on this suite: the products are *not* regrouped. What congruence lacked was commutativity (`~/cbmc_examples/test/cbmc/bench/experiments/results/x1b-lazy-commutative/README.md`).

### CS5. The dyadic multi-resolution fork: a wavelet basis for abstraction refinement

`--refine-dyadic` (CBMC fork `feat/dyadic-mra-refinement`; design record `~/cbmc/doc/ADR/dyadic_mra_refinement.md`) is an explicit **wavelet / multi-resolution-analysis** change of basis, applied to *over-approximations* rather than exact representations.

- **Scaling subspaces on the bit grid.** Fixing the top $j$ bits of a $w$-bit integer gives a Haar scaling cell $V_j$: an interval of width $2^{w-j}$. For IEEE floats, (sign, exponent) is the octave and the top $k$ mantissa bits are dyadic translations within it. So $(s, e, m_{1..k})$ is an exact closed IEEE interval.
- **Local refinement, wavelet style.** When a SAT witness makes an abstracted operator disagree with concrete evaluation, the fork emits a lemma for the cell containing the witness's operands. Re-hits split that cell locally ($k \leftarrow k+\Delta k$): detail is added only where the proof needs it.
- **Comparator-only lemmas.** Each lemma has the form $\text{in\_cell}(\text{operands}) \Rightarrow r_{lo}\le \text{result}\le r_{hi}$. The cell test is a conjunction of existing bit literals. Bounds are computed on the host with directed rounding and encoded with comparators only, so no multipliers or barrel shifters enter the CNF.
- **Completeness for unary libm.** One-dimensional cells for `sin`, `exp`, `log`, `sqrt`, `atan` and others refine down to a single float. The procedure is therefore sound and complete for transcendental functions without any transcendental circuit.
- **Higher-order wavelets (Phase 6).** Haar cells ($M=1$ vanishing moment) are joined by piecewise-linear "hat" (Faber–Schauder) envelopes with dyadic shift-and-add slopes ($M=2$). These converge as $O(2^{-2j})$ instead of $O(2^{-j})$.

**Measured effects** (design record §6–§10 and `bench/README.md`):

| Benchmark | Stock CBMC | `--refine-dyadic` |
|---|---|---|
| `math_sin_cos`, `math_exp_log`, `math_sqrt_atan`, `math_identities` (tight libm bounds) | FAIL (coarse `math.c` stubs) | ✓ 0.1–3 s |
| `double_iir_10tick` (10-tick IIR) | ✓ 2.77 s | ✓ 0.50 s (5.5×) |
| `float_add_commutativity` | — | ✓ 0.05 s; 9.81 s with congruence sharing disabled (196×) |
| UAV step proofs (7 subsystems) | eager: only proofs without float miters | all pass with the lazy-congruence patch (D), 1.3–3.6 min each |
| `blinky_04/05` (exact integer identity) | ✓ 0.4–0.5 s | ✓, but first burned 64 cell splits on an exact multiply before falling back to the circuit |

**Ablation result.** On the UAV proofs, *congruence is the optimization that matters, and the linear-wavelet bounds make no difference* (C2-cad matches B-cad; C1-cad, with congruence off, behaves like eager). That holds for equivalence checking, as opposed to bound checking. `foc-hard` finding 5 gives the reason: the two UAV implementations perform the same operations on the same operands, so the term DAG modulo congruence (an e-graph) is the right basis there. Interval cells are the right basis for *magnitude* questions (tight libm bounds, IIR envelopes) and the wrong one for *exact-identity* questions, as the 64 wasted splits on blinky show.

**Illustrates.**

- **Section 8.2.** This belongs in the floating-point table alongside ACDCL intervals [Brain et al. 2014] and reduced precision [Zeljić et al. 2014]. Its distinguishing features are local (per-cell) rather than global precision, a wavelet hierarchy with vanishing-moment upgrades, and comparator-only CNF.
- **Section 4.5, dual view.** Dyadic cells are **MSB-first** prefixes. The 2-adic tower of Section 4.5 is **LSB-first**. The same bits support two refinement hierarchies:
  - *LSB-first* is exact for ring operations ($+,-,\times$ are causal upward).
  - *MSB-first* is natural for order, magnitude, monotone functions and rounding (comparisons are causal downward).

  This is H16.

**Follow-up: LSB-first cells (2026-12-20, experiment X3 = E12; [Local evidence]).** Exact low-$k$-bit slices for integer `*` (`--dyadic-lsb-cells`, with $k$ doubling 4→8→16→32 on re-hits) replace blinky's interval walk.
- **blinky:** 13–16 cells become 4 slice lemmas and refinement iterations drop 3×. But the walk still ends at $k=32$, the exact multiplier, because the inductive step needs the whole product. There is 1 fallback with or without the slices, and wall time is under 1 s either way.
- **FOC Park:** the slices escalate the 64-bit Q31 products to 8 exact circuits, where D's MSB cells needed none, and the proof slows from 3 s to 37 s.

The LSB end is sound and cheap, but on this suite it is the wrong end: blinky needs all the bits, and Q31 consumes the *high* half (`~/cbmc_examples/test/cbmc/bench/experiments/results/x3-lsb-cells/README.md`).

### CS6. Mutants that break algebraic laws (UAV, FOC)

Mutation testing in the suite deliberately *applies* algebraic laws that do not hold in floating point:

| Mutant | Law assumed | Result |
|---|---|---|
| washout `y = y + (B1*r - A0*y_old)` regrouped | associativity of `+` | FAILED in 141 s: `delta_r` differs in the **last bit** |
| `safe_div(tan_phi, vg) * g` → `safe_div(tan_phi * g, vg)` | $(x/y)\cdot g = (x g)/y$ | FAILED in 263 s: differs at an **overflow corner** |
| EKF term `c_theta*(theta-theta_lin)` dropped | term is zero | differs only at **signed zeros / Inf**: **no verdict after 1200 s** |
| `>` for `>=` in the latch select (UAV); operands of the speed-error subtraction swapped (FOC) | — | FAILED; caught by the proof owning the cone |

**Illustrates.**

- **C1 for real relaxations (Section 8.2, H7).** A transform into $\mathbb{R}$ would "prove" the first two mutants equivalent. They are not, and the counterexamples sit exactly where rounding or overflow lives. Any EFT or real-relaxation encoding must keep the error and overflow terms explicit.
- **Special-value classes are their own basis.** The third mutant differs only on $\{\pm0, \pm\infty\}$. A refinement procedure that starts from finite intervals (CS5) has to *reach* the special-class cells before it can see the difference. This suggests treating the IEEE class lattice {NaN, ±∞, ±0, subnormal, normal} as a separate, finite first stage. The dyadic fork already emits special-case classification lemmas; a dedicated class-level miter is H17.

**Follow-up (2026-12-20, experiment X4; [Local evidence]).** Exact class and sign lemmas for every abstracted float operation, stated up front in the same SAT problem, do **not** find the EKF mutant: there is still no verdict at 900 s (1,104 refinements, 227 exact-circuit fallbacks). Being in the same problem as the finite cells is not enough. The class stage has to be *separate* and come *first* (`~/cbmc_examples/test/cbmc/bench/experiments/results/x4-class-lemmas/README.md`).

### CS7. NaN payloads: a transform that is not faithful (C1)

The UAV contract compares outputs bit-exactly, except that two NaNs are equal. SMT-LIB's FloatingPoint theory has **one** NaN, so CBMC leaves a NaN's bits unconstrained at each float-to-bits conversion. Consequences measured in `results/smt-solvers` and `results/nan-tolerant`:

- With FP theory, Bitwuzla reported the washout proof FAILED in **0 s**. The counterexample is all NaNs: spurious.
- With FP theory, FAILED may be spurious. SUCCESS is sound except in one corner: uninterpreted functions must then return equal results for NaN arguments that bit-precise semantics distinguishes. That corner is excluded here because the libm stubs pass NaN arguments through.
- A "NaN-tolerant" harness that quotients by payload is the *fair* comparison for FP-theory solvers. There, the best single SMT solver proved 4/10, all four together 6/10, and each CEGAR-with-congruence configuration 8/10.

**Illustrates C1 precisely.** Moving to the FP theory is a *quotient* map, $\text{bits} \to \text{bits}/\!\sim_{\text{NaN}}$. It is faithful for properties invariant under $\sim_{\text{NaN}}$ and unfaithful otherwise. Before choosing a transform, check that the property is invariant under the equivalence the transform introduces.

### CS8. Blinky: linear sub-machines and the value of a time-domain change of variables

**Hand-code structure.** `hand-code/blinky/blinky.c` has two parts:

- an LED blinker: a 16-bit wrapping phase accumulator, `phase' = (phase + STEP) mod 2^16`;
- a relaxation oscillator: a Q30 triangle ramp `ramp' = ramp + GAIN*out` with hysteresis at ±`OSC_THRESHOLD`.

| Proof | Style | Cost |
|---|---|---|
| `blinky_03_osc_cycle` | BMC, 220 ticks unrolled | ~20 s |
| `blinky_04_led_inductive` | 1-step induction over all $2^{16}$ phases | ~0.4–1 s |
| (comment in harness) | reaching the first LED toggle by unrolling would take 630+ ticks | >60 s |

**Illustrates Sections 9.2–9.3 and H9.**

- The phase accumulator is affine in $\mathbb{Z}_{2^{16}}$, with closed form $\text{phase}_k = \text{phase}_0 + k\cdot\text{STEP} \bmod 2^{16}$. "When does the LED first toggle?" is then a linear congruence, solvable with the extended Euclidean algorithm. No unrolling is needed.
- The oscillator is piecewise-affine: two modes, each with a closed-form ramp, switched by a threshold. Its 220-tick cycle reduces to two linear inequalities in $k$.
- Induction (`blinky_04/05`) gets the same effect by a different change of variables, from time to invariant. Acceleration would keep BMC's counterexample-finding power and gain the closed form's depth independence.

Blinky is the smallest realistic testbed for H9 (E13).

**Follow-up: CBMC's own acceleration (2026-12-19, experiment X7; [Local evidence]).** `goto-instrument --accelerate` crashes with an invariant violation ("keys for use in dense_integer_mapt must be unique") on the full first-toggle harness and on a one-variable counting loop. This happens on 6.6.0 and on the 6.11-based fork. On the masked NCO it inserts no accelerator and misses the bug at bound 630. Plain BMC decides the 630-tick NCO query in 0.15 s; the full blinky harness times out at 120 s. H9 needs a new accelerator, not the existing one. A crash report is drafted in `cbmc-upstream-drafts/` (`~/cbmc_examples/test/cbmc/bench/experiments/results/x7-acceleration/README.md`).

### CS9. Cuts and cones: the complement of a transform

Two practices dominate tractability in this suite.

- **Cone splitting.** `foc_10b_step_idq` (id and iq as one formula) times out at 900 s with 520k variables. Its three pieces, 10d (Clarke), 10e (trig) and 10f (Park), each pass in under 40 s.
- **Two-sided compositional cuts.** An upstream value becomes one free variable *shared by both implementations*. With a cut on only one side, UAV GPS stayed at 834k variables and timed out. With both sides cut: 341k variables, PASS.

**Illustrates.** These are *internal equivalence points*, the structure SAT sweeping exploits [Kuehlmann et al.†; Mishchenko et al.† (fraiging)]. Section 4.1 says algebraic multiplier verification wins because *no* such points exist between `a*b` and `b*a`. This suite shows the converse: when they exist, cutting at them beats every transform. The two-sided requirement corresponds to "both sides must be expressed in the same basis". A cut on one side leaves the other side's representation, here the estimator, in the formula.

**Suggests.** H18: learn the cut points automatically from witnesses, including *linear* relations between signals, not just equalities.

### New hypotheses from the case studies

**H14. Canonical forms modulo proved equalities (e-graphs + AC) — [Partial] + [Local evidence], positive for its commutative part (X1b)**
- *Idea.* CS1 shows that syntactic operand sorting finds nothing in real proofs, because the equal operands are different terms. Maintain an e-graph of the miter's terms. Merge classes as equalities are proved (cuts, lazy congruence lemmas, SAT-sweeping candidates). Apply AC-normalization *per e-class* so that `x*y` and `y'*x'` share once `x≡x'` and `y≡y'`.
- *Nearby.* Equality saturation and e-graphs [Willsey et al. 2021†]; congruence closure inside SMT solvers; the lazy-congruence patch D (CS4/CS5), which already derives the equalities from witnesses but does not re-canonicalize downstream terms.
- *Experiment.* Instrument D or Ruc on the six FOC proofs that still need the hand abstraction (CS4). Count products whose operands are *congruent modulo learned equalities* but not identical literals.
- *Local result (2026-12-19/20, [Local evidence]; experiments X1, X5, X1b).*
  - **Commutativity: supported.** Commutativity inside the lazy congruence lemma (crosswise operand pairing) flips 2 of the 6 cones to real arithmetic in 2–4 s (inverse Park and voltage limit, CS4); D alone already proves a third (Park).
  - **Full ring normal form: not needed here.** A full ring normal form over $\mathbb{Z}_{2^w}$ (associativity, distributivity, SSA-aware) closes every micro identity but none of the cones.
  - **On this suite, the AC part of H14 reduces to the C part.** The products are the same pairs, sometimes commuted, and never regrouped.
  - **Still to test.** The full e-graph variant, which re-canonicalizes downstream terms after merges, is still untested. The remaining three cones fail for other reasons: `INT32_MIN` fix-ups and coupled integrator state.

**H15. Quotient/remainder normal form for fixed-point code — [Hypothesis] + [Local evidence], neutral in the normal-form-rule form (X2)**
- *Idea.* Encode every Q-format rescale $y = (a\cdot b) \gg s$ as the exact integer identity $a\cdot b = 2^s q + r$, with $0\le r<2^s$ (floor semantics; adjust for the rounding mode used), and saturation as an explicit clamp. Equivalence of two fixed-point datapaths then becomes:
  1. a polynomial identity over $\mathbb{Z}$ in the inputs and quotient variables, decidable by the normal forms of Section 4.1; plus
  2. interval constraints on the remainders, a small linear problem.

  This is the fixed-point counterpart of error-free transformations (Section 8.3). Int-blasting [Zohar et al. 2022] introduces similar quotient variables for wrap-around but not for intentional truncation.
- *Test cases.* `q31_mul` vs `Mult_FiP32`, `q31_scale` vs `Gain_FiP32`, `q31_neg_half` (gain $-2^{30}\gg31$ vs $-(a\gg1)-(a\&1)$), then the six hard FOC cones.
- *Failure mode.* Restructured code may truncate at *different* points, so the remainders no longer cancel. Then the proof needs bounds on accumulated truncation error, which is the fixed-point version of a roundoff analysis.
- *Local result (2026-12-20, [Local evidence]; experiment X2): neutral in the cheap form.* The cheap form is a rule inside the word-level normal form that rewrites `p >> s` to $P + \lfloor R/2^s\rfloor$ when the remainder's floor is a constant or one bit. It closes `q31_neg_half` (CS3 F4) and shrinks its CNF by 45%. On FOC it fires only on that pattern, in 2 proofs. Every other rescale is `(a*b)>>31` of two variable operands, whose remainder is unconstrained, so it stays an atom. No cone flips, also in combination with commutative congruence. The full H15 encoding, with exact quotient and remainder variables, is untested; the remaining cones do not seem to need rescale algebra (CS4).

**H16. Two-ended bit towers: LSB-first exact × MSB-first interval — [Hypothesis] + [Local evidence], negative on this suite (X3)**
- *Idea.* Each bit vector is abstracted by a pair $(k, j)$: the low $k$ bits are tracked *exactly*, which is sound for ring operations by 2-adic causality (Section 4.5), and the top $j$ bits as a *dyadic interval* (CS5). Refinement increases whichever index the conflict implicates. Products get exact low bits from low operand bits plus magnitude bounds from high bits. Exact-identity questions (blinky's wasted 64 splits) are served from the low end, magnitude questions (libm bounds) from the high end.
- *Nearby.* The dyadic fork (MSB-first only); Babić & Musuvathi 2005 (LSB-first only); known-bits and interval domains in abstract interpretation and LLVM (both ends, but non-relational and without refinement).
- *Experiment.* Add LSB-exact cells to the dyadic fork for integer `*`. Measure blinky_04/05 split counts and the six hard FOC cones.
- *Local result (2026-12-20, [Local evidence]; experiment X3): negative on this suite.* LSB slices cut blinky's refinement iterations 3×, but still end at the exact 32-bit multiplier. The inductive step needs the full word. On FOC Park they *add* 8 exact circuits, and the proof slows from 3 s to 37 s, because Q31 code consumes the high half. The two-ended tower remains plausible for code that consumes low bits (hashes, CRC-like mixing, modular counters); this suite has none that the solver struggles with.

**H17. Class-level FP miters before value-level refinement — [Partial] + [Local evidence], negative in the lemma form; class-miter stage untested (X4)**
- *Idea.* Abstract each float to its IEEE class (NaN, ±∞, ±0, ±subnormal, ±normal) and prove the miter on classes first, using the exact class-propagation tables of each operation. This is a small, finite problem. Then refine only the normal-normal region with intervals or wavelets. CS6's EKF mutant, which differs only at signed zeros and infinities, would be found at the class level at once instead of timing out.
- *Nearby.* The dyadic fork's special-case classification lemmas; ACDCL's interval domain [Brain et al. 2014].
- *Local result (2026-12-20, [Local evidence]; experiment X4): negative for the EKF mutant in the cheap form.* The cheap form adds exact class and sign rules as lemmas for every abstracted float op, next to the interval cells. These lemmas were checked UNSAT-implied by CBMC's circuit for binary16 and binary32. They make class-level micro-questions trivial: a NaN-propagation property is proved by the lemmas alone, with 1 iteration instead of 66. Overhead on UAV is below 2×. But the EKF dropped-term mutant still has no verdict at 900 s; the solver keeps refining finite-value cells. A separate class-level *miter stage* before any value refinement (the idea as stated) is untested and is the next step.

**H18. Learning linear relations between implementations from witnesses — [Partial] + [Local evidence], negative on FOC (X5)**
- *Idea.* SAT sweeping proposes *equalities* between signals from random simulation. Generalize: collect simulation vectors or SAT witnesses of corresponding signals from the two sides as matrix rows. Compute the kernel over $\mathbb{F}_2$ (XOR relations) and over $\mathbb{Z}_{2^n}$ (word-linear relations such as $u = 2v - w$). Each kernel vector is a candidate invariant. Prove it with a small SAT/SMT call, then use it as a cut or lemma.
- *Why plausible.* If CS4's hard FOC cones contain signals that are equal only *after linear recombination* (a conjecture: Clarke/Park-style transforms are linear maps, and the two implementations may group them differently), equality-only sweeping and congruence would miss them.
- *Nearby.* SAT sweeping/fraiging (equalities); linear-invariant mining from traces in program analysis (e.g. Daikon-style and nullspace-based invariant inference†); Section 9.1's eigenvector-based loop invariants.
- *Local result (2026-12-19, [Local evidence]; experiment X5): refuted for the FOC cones.* The experiment mined native traces of the six hard cones (10,000 steps each) for word-linear relations over $\mathbb{Z}_{2^{64}}$, XOR relations over $\mathbb{F}_2$, and approximate relations within rescale truncation error. It found **none** beyond plain equalities. Every hand intermediate equals some model intermediate. The conjecture that the implementations group the linear transforms differently is false here: they compute the same products, some commuted. H18 stays open for code that is really restructured.

### New experiments

| ID | Uses | What | Expected outcome if the theory is right |
|---|---|---|---|
| E9 | CS2 `order_fmul16` | (a) backward-rewrite the extracted 11×11 significand miter; (b) exhaustive 64-way bit-parallel simulation of CBMC's CNF/AIG over all $2^{32}$ operand pairs × 5 rounding modes | both finish in seconds to minutes, where CaDiCaL times out at 900 s |
| E10 | CS1 `foc_02l` | export the 64×64 miter (`cbmc --dimacs`, or re-express in Verilog → Yosys/ABC → AIGER) and run the Section 11.3 rewriter and AMulet2/TeluMA | sub-second proof; peak polynomial size $O(n^2)$ |
| E11 | CS3/CS4, H15 | quotient/remainder encoding of `q31_mul`, `q31_scale`, `q31_neg_half`, then the six hard FOC cones, with real arithmetic | unit blocks immediate; cones show whether truncation points align |
| E12 | CS5, H16 | add LSB-exact cells to `--refine-dyadic` integer multiplication | fewer wasted splits on blinky_04/05; progress on FOC real-arithmetic cones |
| E13 | CS8, H9 | closed-form acceleration of the blinky NCO and oscillator modes inside BMC | depth-independent BMC: the 630-tick LED query without unrolling |

### What the experiments taught us (2026-12-20)

*Synthesis of the experiment run X0–X7 + X1b (`cbmc-experiment-plan.md`, `cbmc-experiment-log.md`; results READMEs under `~/cbmc_examples/test/cbmc/bench/experiments/results/x*`). **[Local evidence]**: one suite, one 2-core machine, single runs, 300 s unless stated. No new literature search was done for the novelty column; it repeats this document's earlier searches, which are weak evidence.*

**1. On real equivalence proofs, congruence beats algebra.** The two implementations in this suite (the X2C model against the hand code) compute the *same* operations on *equal values*. For UAV this was already the ablation's finding (CS5); for FOC it is now measured. Trace mining (X5) found every hand intermediate equal to some model intermediate, with no linear, XOR or approximate relation beyond that. The only structural differences were commuted operands, different `INT32_MIN` fix-ups and differently written integrator terms. Of the five solver features tested, the one that changed verdicts was the smallest: allowing the lazy congruence lemma to pair operands crosswise (X1b). That proved inverse Park and the voltage limit in 2–4 s with real Q31 multiplication. The algebraic features were sound and worked on their micro-tests, but changed no verdict on real proofs:
- a ring normal form over $\mathbb{Z}_{2^w}$ (X1);
- a fixed-point quotient/remainder rule (X2);
- 2-adic LSB cells (X3);
- IEEE class lemmas (X4).

The Section 5 dichotomy ("congruence when the same multiplications are performed, ring reasoning when they are regrouped") resolves to the congruence side for code generated from a model and then hand-written to match it. Regrouped products did not occur.

**2. "Same basis on both sides" is the operative principle.** CS9 found it for cuts: a cut on one side does not help. X1b and the K-hit listing (X2) show it again inside the solver. The equalities a solver needs are those between the two sides' *intermediate signals*, and they are reachable by congruence once operand order and SSA definitions are normalized away. In this corpus a change of basis pays when it puts both sides in the same representation (congruence classes). It does not pay when it puts the problem in an algebraically nicer one.

**3. The change-of-basis framing earned its keep as a diagnostic lens more than as a source of solver features.** Asking "in which basis are these two sides equal?" and measuring the answer cheaply before building anything is what found X1b. X5 did this offline, on native traces, in minutes. The framing also predicted where *not* to look: 2-adic structure is irrelevant once Q31 code consumes the high half (X3).

**4. Narrow-but-hard miters: the point basis is a complete decision procedure.** A 2,000-variable `_Float16` multiplier miter that CaDiCaL cannot decide in 900 s was settled by exhaustive bit-parallel simulation of CBMC's own CNF, at about 8 minutes per rounding mode (X6). Checking the actual artifact (CBMC's circuit, not a C compiler's `_Float16`) also exposed a real upstream bug: ROUND_TO_AWAY overflow.

**5. Lemmas in the same SAT problem do not impose an order of search.** The class lemmas (X4) are exact and cheap, yet the EKF signed-zero mutant still has no verdict at 900 s; the solver keeps refining finite-value cells. If a coarse basis is meant to be decided *first*, it has to be a separate stage, not extra clauses. This applies to H17 and to any staged-abstraction idea in this document.

#### Novelty and promise of each result

| Result | Novelty | Promise | Notes |
|---|---|---|---|
| X1b: lazy congruence modulo commutativity (H14, C part) | **Known technique**: congruence closure modulo AC, e-graphs and lazy Ackermannization are all established. New here: the diagnosis that CBMC's refinement lemma was operand-ordered, and that this was the blocker | **High, practical.** Small patch, real verdicts flip, ports directly to the upstream PR2 prototype (`--refine-congruence` has the same ordered key) | A strong PR, not a research contribution on its own. Float soundness: exhaustive for binary16 `*` (X6), argued for other formats |
| X5: relation mining from native traces before building solver features | Known ingredients (Daikon-style invariant mining, SAT sweeping). Using it to *choose* which change of basis to implement for an equivalence miter is, to our knowledge, not a documented practice | **High as methodology.** Cheap, and it decided the direction of this whole round | Worth writing up as part of any paper on the case study |
| X6: exhaustive simulation of the solver's own CNF for narrow miters (E9b) | Exhaustive testing is old; the point is using it as a *decision procedure* where SAT fails, on the solver's own encoding | **Medium.** Only applies to ≤ ~36 input bits, but those cases do occur (operator-level lemmas, soundness of sharing) | Found a real bug; the test could go upstream as a hidden unit test |
| X1: SSA-aware ring normal form (`--polynorm`) | Normal forms over $\mathbb{Z}_{2^w}$ are established (Section 4.1) | **Low on this corpus, medium elsewhere.** Closes identities that Bitwuzla misses through SSA intermediates; useful for code that really regroups arithmetic | Candidate eager-mode flag; no benchmark here needs it |
| X2: shift quotient/remainder rule (H15, cheap form) | The cheap form is a modest extension of the normal form. The full H15 encoding (exact quotient variables) remains a hypothesis | **Low here**; untested where truncation points differ | |
| X3: LSB-exact cells (H16, LSB end) | Babić & Musuvathi 2005 did LSB-first; the two-ended combination remains a hypothesis | **Low here** (wrong end of the word for Q31) | Might matter for hashing/CRC-like code |
| X4: class lemmas (H17, lemma form) | The fork already had classification lemmas; the exact rules are new code but not a new idea | **Low** in this form | The staged class-miter version is the real H17 and is untested |
| X5: H18 | — | **Dead for FOC** | Stays open for code that is truly restructured (different linear groupings) |

#### Ranked next steps

1. **Port the crosswise congruence lemma to the upstream PR2 prototype and measure it** on X2C and FOC with MiniSat and CaDiCaL. This is the highest expected value and is ready now.
2. **The three cones still unproved** (filters, Clarke, qloop). X5 names the differences: canonicalize `INT32_MIN` fix-ups (`x == INT32_MIN ? INT32_MIN+1 : x`) as congruence-aware atoms, and relate the coupled PI integrator state. This is the same "same basis on both sides" principle, one level up.
3. **H17 as a separate class-level stage** for floats: decide class equivalence of the miter with class tables only, then refine finite values. This is the most plausibly *new* solver idea left, and it has a concrete target, the EKF mutant.
4. **Write up the case study** (congruence beats algebra; trace mining as basis selection; the point basis for narrow miters), with repeated runs and a second SAT solver before any claim is made public.
5. Lower priority: the full H15 encoding, the full e-graph re-canonicalization of H14, and H2/H12/H13. These are the speculative, possibly frontier directions in this document, but nothing in this suite currently needs them.


---

## 13. References

Links point to an author copy, publisher page or arXiv where one was found. † = cited from memory; not re-verified by web search for this document.

**Decision diagrams and spectral representations**

- R. E. Bryant. Graph-based algorithms for Boolean function manipulation. *IEEE Trans. Computers* 35(8), 1986. †
- R. E. Bryant. On the complexity of VLSI implementations and graph representations of Boolean functions with application to integer multiplication. *IEEE Trans. Computers* 40(2):205–213, 1991. DOI 10.1109/12.73590. [CMU record](https://kilthub.cmu.edu/articles/journal_contribution/On_the_Complexity_of_VLSI_Implementations_and_Graph_Representations_of_Boolean_Functions_with_Application_to_Integer_Multiplication/6624854)
- R. E. Bryant, Y.-A. Chen. Verification of arithmetic circuits with binary moment diagrams. *DAC 1995*. [PDF](https://www.cs.cmu.edu/~bryant/pubdir/dac95a.pdf)
- Y.-A. Chen. *Arithmetic Circuit Verification Based on Word-Level Decision Diagrams.* PhD thesis, CMU-CS-98-131, 1998. [PDF](https://www.csd.cmu.edu/sites/default/files/phd-thesis/CMU-CS-98-131.pdf)
- Y.-A. Chen, R. E. Bryant. \*PHDD: An efficient graph representation for floating point circuit verification. *ICCAD 1997*. †
- E. M. Clarke, K. L. McMillan, X. Zhao, M. Fujita, J. Yang. Spectral transforms for large Boolean functions with applications to technology mapping. *DAC 1993*, pp. 54–60; journal version *Formal Methods in System Design* 10:137–148, 1997. [FMSD](https://link.springer.com/article/10.1023/A:1008695706493)
- E. M. Clarke, M. Fujita, X. Zhao. Hybrid decision diagrams: overcoming the limitations of MTBDDs and BMDs. *ICCAD 1995*. †
- U. Kebschull, E. Schubert, W. Rosenstiel. Multilevel logic synthesis based on functional decision diagrams. *EDAC 1992*. †
- R. Drechsler, A. Sarabi, M. Theobald, B. Becker, M. A. Perkowski. Efficient representation and manipulation of switching functions based on ordered Kronecker functional decision diagrams. *DAC 1994*, pp. 415–419. DOI 10.1145/196244.196444.
- R. Drechsler, B. Becker. Ordered Kronecker functional decision diagrams — a data structure for representation and manipulation of Boolean functions. *IEEE TCAD* 17(10):965–973, 1998.
- S. L. Hurst, D. M. Miller, J. C. Muzio. *Spectral Techniques in Digital Logic.* Academic Press, 1985. †
- M. A. Thornton, R. Drechsler, D. M. Miller. *Spectral Techniques in VLSI CAD.* Kluwer, 2001. †
- R. O'Donnell. *Analysis of Boolean Functions.* Cambridge University Press, 2014. †
- D. L. Donoho, P. B. Stark. Uncertainty principles and signal recovery. *SIAM J. Appl. Math.* 49(3), 1989. †
- R. Meshulam. An uncertainty inequality for groups of order pq. *European J. Combin.* 13, 1992. †

**Algebraic verification of arithmetic circuits**

- M. Ciesielski, C. Yu, W. Brown, D. Liu, A. Rossi. Verification of gate-level arithmetic circuits by function extraction. *DAC 2015*. DOI 10.1145/2744769.2744925.
- C. Yu, W. Brown, D. Liu, A. Rossi, M. Ciesielski. Formal verification of arithmetic circuits by function extraction. *IEEE TCAD* 35, 2016. [HAL](https://hal.archives-ouvertes.fr/hal-01404976v1)
- C. Yu, T. Su, A. Yasin, M. Ciesielski. Spectral approach to verifying non-linear arithmetic circuits. 2019. [arXiv 1901.02950](https://arxiv.org/abs/1901.02950)
- D. Ritirc, A. Biere, M. Kauers. Column-wise verification of multipliers using computer algebra. *FMCAD 2017*, pp. 23–30. [PDF](https://cs.utexas.edu/~hunt/FMCAD/FMCAD17/preprints/s1p3.pdf)
- D. Kaufmann, A. Biere, M. Kauers. Incremental column-wise verification of arithmetic circuits using computer algebra. *Formal Methods in System Design* 56:22–54, 2020. [PMC](https://pmc.ncbi.nlm.nih.gov/articles/PMC7691315)
- D. Kaufmann, A. Biere, M. Kauers. Verifying large multipliers by combining SAT and computer algebra. *FMCAD 2019*. (Also Paper C of [Kaufmann's PhD thesis, 2020](https://fmv.jku.at/papers/Kaufmann-PhD-Thesis-2020.pdf).)
- D. Kaufmann, A. Biere. Improving AMulet2 for verifying multiplier circuits using SAT solving and computer algebra. *STTT* 25(2):133–144, 2023. DOI 10.1007/s10009-022-00688-6.
- D. Kaufmann, P. Beame, A. Biere, J. Nordström. Adding dual variables to algebraic reasoning for gate-level multiplier verification. *DATE 2022*, pp. 1431–1436. [PDF](https://par.nsf.gov/servlets/purl/10342985)
- D. Kaufmann, M. Fleury, A. Biere. The proof checkers Pacheck and Pastèque for the practical algebraic calculus. *FMCAD 2020*. †
- A. Mahzoon, D. Große, R. Drechsler. RevSCA: Using reverse engineering to bring light into backward rewriting for big and dirty multipliers. *DAC 2019*. DOI 10.1145/3316781.3317898. [PDF](https://vxproxy02.ics.jku.at/files/2019DAC_RevSCA.pdf)
- A. Mahzoon, D. Große, R. Drechsler. RevSCA-2.0: SCA-based formal verification of nontrivial multipliers using reverse engineering and local vanishing removal. *IEEE TCAD*, 2022. [PDF](https://media.suub.uni-bremen.de/bitstream/elib/6979/1/Mahzoon-Grosse-Drechsler_RevSCA-2.0_SCA-Based_Formal_Verification_2022_accepted-version_PDF-A-2b.pdf)
- K. Li, M. Li. Arisca: A parameterized symbolic algebra framework for arithmetic circuit verification. 2026. [arXiv 2607.10257](https://arxiv.org/abs/2607.10257)
- J. Lv, P. Kalla, F. Enescu. Efficient Gröbner basis reductions for formal verification of Galois field arithmetic circuits. *IEEE TCAD*, 2013 (DATE 2012 conference version). [PDF](https://my.ece.utah.edu/~kalla/papers/kalla_gf_verify_gb_tcad.pdf)
- N. Shekhar, P. Kalla, F. Enescu. Equivalence verification of polynomial datapaths using ideal membership testing. *IEEE TCAD*, 2007. [PDF](https://my.ece.utah.edu/~kalla/papers/tcad3367.pdf)
- M. Brickenstein, A. Dreyer. PolyBoRi: A framework for Gröbner-basis computations with Boolean polynomials. *J. Symbolic Computation* 44(9), 2009 (Fraunhofer ITWM report 2007). [Report](https://kluedo.ub.rptu.de/frontdoor/index/index/docId/1976)
- D. Singmaster. On polynomial functions (mod m). *J. Number Theory* 6:345–352, 1974. DOI 10.1016/0022-314X(74)90031-6.
- Z. Chen. On polynomial functions from $\mathbb{Z}_n$ to $\mathbb{Z}_m$. *Discrete Math.* 137, 1995. †
- M. Bhargava. Congruence preservation and polynomial functions from $\mathbb{Z}_n$ to $\mathbb{Z}_m$. *Discrete Math.* 173, 1997. †

**Proof complexity**

- P. Beame, V. Liew. Towards verifying nonlinear integer arithmetic. *CAV 2017*; *J. ACM*, 2019. [arXiv 1705.04302](https://arxiv.org/abs/1705.04302)
- V. Liew. *A Path Paved by Proof Complexity Towards Verifying Nonlinear Integer Arithmetic.* PhD thesis, University of Washington, 2020. [Record](https://digital.lib.washington.edu/researchworks/items/c1ea8a38-ecf6-45b1-b4de-7d38c83e5f78)
- A. Urquhart. Hard examples for resolution. *J. ACM* 34(1):209–219, 1987.
- A. Haken. The intractability of resolution. *Theoretical Computer Science* 39, 1985. †
- P. Beame, R. Impagliazzo, J. Krajíček, T. Pitassi, P. Pudlák. Lower bounds on Hilbert's Nullstellensatz and propositional proofs. *FOCS 1994*; *Proc. London Math. Soc.* 73, 1996. [PDF](https://homes.cs.washington.edu/~beame/papers/nsatz.pdf)
- M. Clegg, J. Edmonds, R. Impagliazzo. Using the Groebner basis algorithm to find proofs of unsatisfiability. *STOC 1996*, pp. 174–183. [PDF](https://www.eecs.yorku.ca/~jeff/research/proof_systems/grobner.pdf)
- D. Grigoriev. Tseitin's tautologies and lower bounds for Nullstellensatz proofs. *FOCS 1998*, pp. 648–652.
- S. Buss, D. Grigoriev, R. Impagliazzo, T. Pitassi. Linear gaps between degrees for the polynomial calculus modulo distinct primes. *STOC 1999 / JCSS 2001*. † [PDF](https://mathweb.ucsd.edu/~sbuss/ResearchWeb/lineargaps/journalfinal.pdf)
- W. Cook, C. R. Coullard, G. Turán. On the complexity of cutting-plane proofs. *Discrete Applied Math.* 18(1):25–38, 1987.
- S. A. Cook, R. A. Reckhow. The relative efficiency of propositional proof systems. *J. Symbolic Logic* 44(1), 1979. †
- G. S. Tseitin. On the complexity of derivation in propositional calculus. 1968 (English 1970). †
- N. Manthey, M. J. H. Heule, A. Biere. Automated reencoding of Boolean formulas. *HVC 2012*. †

**SAT/SMT solving with alternative bases**

- M. Soos, K. Nohl, C. Castelluccia. Extending SAT solvers to cryptographic problems. *SAT 2009*, LNCS 5584, pp. 244–257. DOI 10.1007/978-3-642-02777-2_24.
- T. Philipp, A. Rebola-Pardo. DRAT proofs for XOR reasoning. *JELIA 2016*, LNCS 10021. DOI 10.1007/978-3-319-48758-8_27.
- S. Gocht, J. Nordström. Certifying parity reasoning efficiently using pseudo-Boolean proofs. *AAAI 2021*, pp. 3768–3777. [PDF](https://www.csc.kth.se/~jakobn/research/CertifyingParityReasoning_AAAI.pdf)
- A. Kyrillidis, A. Shrivastava, M. Y. Vardi, Z. Zhang. FourierSAT: A Fourier expansion-based algebraic framework for solving hybrid Boolean constraints. *AAAI 2020*. [arXiv 1912.01032](https://arxiv.org/abs/1912.01032)
- F. Chicano, D. Whitley, et al. Gray-box optimization via Walsh decompositions of $k$-bounded pseudo-Boolean functions (several papers, 2014–2018). E.g. [Chicano et al.](https://riuma.uma.es/xmlui/bitstream/handle/10630/7737/pap429-chicano.pdf?sequence=1)
- Y. Zohar, A. Irfan, M. Mann, A. Niemetz, A. Nötzli, M. Preiner, A. Reynolds, C. Barrett, C. Tinelli. Bit-precise reasoning via int-blasting. *VMCAI 2022*, pp. 496–518. [PDF](https://cs.stanford.edu/~niemetz/publications/2022/ZoharIMNNPRBT-VMCAI22.pdf)
- Lazy, modular int-blasting (2024 follow-up). DOI [10.1007/978-3-031-65627-9_9](https://link.springer.com/chapter/10.1007/978-3-031-65627-9_9).
- lazybv2int at the SMT Competition 2020. [arXiv 2105.09743](https://arxiv.org/abs/2105.09743)
- J. Rath, C. Eisenhofer, D. Kaufmann, N. Bjørner, L. Kovács. PolySAT: Word-level bit-vector reasoning in Z3. *VSTTE 2024* (LNCS 2025). [arXiv 2406.04696](https://arxiv.org/abs/2406.04696)
- J. Song, H. Fu, C. Zhang. Equational bit-vector solving via strong Gröbner bases. 2024. [arXiv 2402.16314](https://arxiv.org/abs/2402.16314)
- D. Babić, M. Musuvathi. Modular arithmetic decision procedure. Microsoft Research Tech. Report MSR-TR-2005-114, 2005. [MSR](https://www.microsoft.com/en-us/research/?p=152875)
- A. Niemetz, M. Preiner, A. Reynolds, Y. Zohar, C. Barrett, C. Tinelli. Towards bit-width-independent proofs in SMT solvers. *CADE 2019*. [arXiv 1905.10434](https://arxiv.org/abs/1905.10434) (author list †)
- An incremental abstraction scheme for solving hard SMT-instances over bit-vectors. 2020. [arXiv 2008.10061](https://arxiv.org/abs/2008.10061) (authors †: Teuber, Kleine Büning, Sinz)
- N. Tamura, A. Taga, S. Kitagawa, M. Banbara. Compiling finite linear CSP into SAT. *Constraints* 14(2), 2009. †
- G. E. Collins. Quantifier elimination for real closed fields by cylindrical algebraic decomposition. 1975. †
- D. Jovanović, L. de Moura. Solving non-linear arithmetic. *IJCAR 2012*. †
- P. A. Parrilo. Semidefinite programming relaxations for semialgebraic problems. *Math. Programming* 96, 2003. †
- A. Cimatti, A. Griggio, A. Irfan, M. Roveri, R. Sebastiani. Incremental linearization for satisfiability and verification modulo nonlinear arithmetic and transcendental functions. *ACM TOCL* 19(3), 2018. †

**Floating point**

- M. Brain, F. Schanda, Y. Sun. Building better bit-blasting for floating-point problems. *TACAS 2019*, LNCS 11427, pp. 79–98. [PDF](https://openaccess.city.ac.uk/21921)
- M. Brain, V. D'Silva, A. Griggio, L. Haller, D. Kroening. Deciding floating-point logic with abstract conflict driven clause learning. *Formal Methods in System Design* 45(2):213–245, 2014. DOI 10.1007/s10703-013-0203-7.
- A. Brillout, D. Kroening, T. Wahl. Mixed abstractions for floating-point arithmetic. *FMCAD 2009*, pp. 69–76.
- A. Zeljić, C. M. Wintersteiger, P. Rümmer. Approximations for model construction. *IJCAR 2014*, LNCS 8562, pp. 344–359.
- A. Zeljić, P. Backeman, C. M. Wintersteiger, P. Rümmer. Exploring approximations for floating-point arithmetic using UppSAT. *IJCAR 2018*. [arXiv 1711.08859](https://arxiv.org/abs/1711.08859) (author list †)
- D. Zhang, A. Aiken. Automatic verification of floating-point accumulation networks. 2025. [arXiv 2505.18791](https://arxiv.org/abs/2505.18791)
- T. J. Dekker. A floating-point technique for extending the available precision. *Numer. Math.* 18, 1971. †
- T. Ogita, S. M. Rump, S. Oishi. Accurate sum and dot product. *SIAM J. Sci. Comput.* 26(6), 2005. †
- N. J. Higham. *Accuracy and Stability of Numerical Algorithms*, 2nd ed. SIAM, 2002. †

**Group theory and cryptanalysis**

- D. C. Isaksen. A cohomological viewpoint on elementary school arithmetic. *Amer. Math. Monthly* 109(9):796–805, 2002. DOI 10.2307/3072368.
- J. Wallén. Linear approximations of addition modulo $2^n$. *FSE 2003*, LNCS 2887, pp. 261–273.
- H. Lipmaa, S. Moriai. Efficient algorithms for computing differential properties of addition. *FSE 2001*. †
- Closed formulas for linear correlations of modular addition (building on Schulte-Geers). [IACR ePrint 2015/026](https://eprint.iacr.org/2015/026)

**Equivalence checking, e-graphs, word-level abstraction**

- A. Kuehlmann, V. Paruthi, F. Krohm, M. K. Ganai. Robust Boolean reasoning for equivalence checking and functional property verification. *IEEE TCAD* 21(12), 2002. †
- A. Mishchenko, S. Chatterjee, R. Jiang, R. K. Brayton. FRAIGs: A unifying representation for logic synthesis and verification. ERL Tech. Report, UC Berkeley, 2005. †
- M. Willsey, C. Nandi, Y. R. Wang, O. Flatt, Z. Tatlock, P. Panchekha. egg: Fast and extensible equality saturation. *POPL 2021*. †
- A. Niemetz, M. Preiner, Y. Zohar. Scalable bit-blasting with abstractions. *CAV 2024* (Bitwuzla's abstraction module for wide `bvmul`/`bvudiv`/`bvurem`). †

**Local artifacts (unpublished; Section 12)**

- `~/cbmc_examples/test/cbmc/README.md`: the blinky, FOC and UAV equivalence suites.
- `~/cbmc_examples/test/cbmc/bench/README.md`, `bench/foc_results_minisat.md`: benchmark results and the FOC abstraction table.
- `~/cbmc_examples/test/cbmc/bench/experiments/results/{share-commutative, foc-bitwuzla, foc-real-sweep, foc-hard, smt-solvers, nan-tolerant}/README.md`: the experiments quoted in CS1–CS7.
- `~/cbmc/doc/ADR/dyadic_mra_refinement.md`: design record of `--refine-dyadic` (CS5).

**Transition systems, loops and invariants**

- A. Tiwari. Termination of linear programs. *CAV 2004*, LNCS 3114, pp. 70–82. DOI 10.1007/978-3-540-27813-9_6.
- M. Braverman. Termination of integer linear programs. *CAV 2006*. †
- S. de Oliveira, S. Bensalem, V. Prevosto. Polynomial invariants by linear algebra. *ATVA 2016*, LNCS 9938, pp. 479–494. [arXiv 1611.07726](https://arxiv.org/abs/1611.07726)
- S. de Oliveira, S. Bensalem, V. Prevosto. Synthesizing invariants by solving solvable loops. [arXiv 1611.07753](https://arxiv.org/abs/1611.07753)
- L. Kovács. Reasoning algebraically about P-solvable loops. *TACAS 2008*.
- A. Humenberger, M. Jaroschek, L. Kovács. Automated generation of non-linear loop invariants utilizing hypergeometric sequences. *ISSAC 2017*. [arXiv 1705.02863](https://arxiv.org/abs/1705.02863) (title †)
- E. Rodríguez-Carbonell, D. Kapur. Automatic generation of polynomial invariants of bounded degree using abstract interpretation. *Science of Computer Programming* 64(1):54–75, 2007.
- M. Bozga, R. Iosif, F. Konečný. Fast acceleration of ultimately periodic relations. *CAV 2010*. †


## Addendum (2026-12-21): loose ends before the paper freeze

Four short follow-ups, all logged in [cbmc-experiment-log.md](cbmc-experiment-log.md) with results under `test/cbmc/bench/experiments/results/`.

- **Subnormal division under `--refine-dyadic`.** The dyadic witness evaluation divided with `ieee_floatt::operator/=`, which mishandles subnormal dividends (it does not normalize them and drops the sticky bit). The dyadic path now uses its own exact division, checked against the host FPU on 20,000 random binary32 values and on every special class. The upstream bug in `operator/=` (constant folding and `--refine-arithmetic`) is drafted as issue 04 in `doc/upstream-drafts/`.
- **The commuted-product gap (Section 12; X1b) is not specific to dyadic intervals.** On the classic `--refine-arithmetic --refine-congruence` prototype, crosswise (commutative) congruence plus point lemmas for integer multiplication prove Park (3 s), inverse Park (2 s) and the voltage limiter (7 s) with real arithmetic. Without them all three time out, and Park also times out at 3600 s on the second machine. The mutants still fail. So the operative change of basis is "relate equal products whatever the operand order", not the interval representation. It has a price: with crosswise lemmas, classic refinement no longer proves the UAV EKF step. On the second machine the dyadic configurations with CaDiCaL prove all 6 hard FOC cones, the last three in 84–421 s ([refine-congruence-comm](../../test/cbmc/bench/experiments/results/refine-congruence-comm/README.md)).
- **The UAV gap between D and classic refinement is several small effects.** No single flag of three closes it: a higher per-node refinement limit, a bypass for trivial operations, or refining in topological order. Together, and with CaDiCaL, they prove the EKF (216 s) and GPS (104 s) steps. Two of the three together prove the longitudinal step (76 s). No configuration proves all three, and the EKF mutant still has no verdict ([refine-gap-ablation](../../test/cbmc/bench/experiments/results/refine-gap-ablation/README.md)).
- **Upstream superset.** Every planned upstream fix and feature is now one stack of 16 commits on develop: bug fixes, eager sharing, the classic refinement features above, and `--refine-dyadic`. The stack is validated as a whole: unit tests, the full CORE regression, a Float* differential in four modes, mutants and smoke benchmarks ([upstream-superset](../../test/cbmc/bench/experiments/results/upstream-superset/README.md)). The differential run found one more upstream bug, `--refine-arithmetic --no-simplify` failing an invariant (draft issue 06).

---

*End of document. Suggested next step: run E1 and E2 (Sections 3.6 and 11). They are cheap, they calibrate every later hypothesis, and they would make good figures for a book chapter.*
