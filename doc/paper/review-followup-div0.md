# Follow-up to `rough-draft-review.md` §2.2: integer division by zero

**Question (from the review).** Section 3 now requires $b \neq 0$ in the
congruence and point lemmas for integer `/` and `%`, because CBMC's exact
divider leaves the quotient and remainder unconstrained when the divisor is
zero. Do the classic-refinement options (C1 `--refine-congruence`, C2
`--refine-int-point`) and the dyadic engine (D3 lazy congruence) respect that
restriction, or could they wrongly assume that two divisions by zero give the
same result?

**Answer: they respect it; no soundness bug was found.**

## Test

Two divisions of the same dividend by two different divisors, both
constrained to be zero in a way that constant propagation cannot fold
(`(unsigned)b < 1u`), with standard checks off as in the equivalence
harnesses:

```c
int nondet_int(void);
int main(void){
  int a=nondet_int(), b=nondet_int(), c=nondet_int();
  __CPROVER_assume((unsigned)b < 1u && (unsigned)c < 1u);
  int x=a/b; int y=a/c;
  __CPROVER_assert(x==y,"div0 congruence");
  return 0;
}
```

Under the exact semantics the assertion can fail: each division by zero is
unconstrained, so `x` and `y` may differ. A configuration that wrongly
applied congruence (or a fixed point-lemma value) at a zero divisor would
instead report success.

Results with the frozen superset (`cec8aa5998`), `--no-standard-checks`:

| Options | Verdict |
|---|---|
| (default bit-blasting) | VERIFICATION FAILED |
| `--no-simplify --no-propagation` | VERIFICATION FAILED |
| `--refine-arithmetic --refine-congruence --refine-int-point` | VERIFICATION FAILED |
| `--refine-dyadic` | VERIFICATION FAILED |

All four agree with the exact semantics.

A first version of the test used `__CPROVER_assume(b==0 && c==0)`. There,
every configuration (default included) reported success, because constant
propagation rewrites both divisions to the same expression `a/0`, and one
expression has one value. That is correct behavior, not evidence about the
lemmas, which is why the final test hides the zero from the simplifier.

## Limits

- One small test, not a proof. It exercises congruence between two
  divisions with equal dividends and zero divisors, under classic and dyadic
  refinement. It does not separately exercise the commutative lemma
  (irrelevant: `/` and `%` are not commutative) or eager sharing of
  identical divisor literals (B1, which the review notes already requires a
  provably nonzero divisor bit).
- I did not read the C1/C2/D3 source for the zero-divisor guard; the result
  is behavioral. A unit test with this shape in the superset's test suite
  would make the guarantee permanent.
