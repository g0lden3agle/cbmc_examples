# CBMC tests on the superset build

- tree: `/home/scott/cbmc-bench/superset` at `cec8aa5998ecf973690017320cb069a0dba19cdb`
- cbmc: 6.11.0 (cbmc-6.11.0-394-gcec8aa5998)
- host: 4 CPUs, JOBS=2, 2026-12-21T02:08:27-05:00
- stages: unit core targeted differential; EXHAUSTIVE=0

| stage | result | tests | failed | time |
|---|---|---|---|---|
| unit (default suite) | pass | All tests passed (15115720 assertions in 673 test cases)  | - | 61 s |
| unit [dyadic] | pass | All tests passed (15040459 assertions in 17 test cases)  | - | 44 s |
| unit [dyadic_lazy_comm] | pass | All tests passed (418 assertions in 2 test cases), run separately after the script (the tag was added to it afterwards) | - | 1 s |
| unit [fmul_symmetry] | pass | All tests passed (2045 assertions in 1 test case)  | - | 7 s |
| regression/cbmc CORE | pass | 1379 found | 0 | 255 s |
| targeted feature directories (31) | pass | 79 found | 0 | 68 s |
| differential S-eager (--share-float-ops --share-commutative) | pass | 57 directories, 75 tests | 0 | 35 s |
| differential S-refine (--refine-arithmetic --refine-congruence --refine-int-point --max-node-refinement 24 --refine-trivial-bypass --refine-topo-taint) | pass | 57 directories, 75 tests | 0 | 27 s |
| differential S-dyadic (--refine-dyadic) | pass | 57 directories, 75 tests | 0 | 31 s |
| differential S-dyadic-share (--refine-dyadic --share-float-ops --share-commutative) | pass | 57 directories, 75 tests | 0 | 32 s |

### targeted directories

```
dyadic_refinement Float-div-subnormal Float-div-subnormal-const Float-no-simp9 Float-overflow-round-to-away refine-arith-symbolic-rounding refine-congruence-float-crosswise refine-congruence-float-crosswise-mutant refine-congruence-int-crosswise refine-congruence-int-crosswise-mutant refine-congruence-invalid-rounding-mode refine-congruence-shared-invalid-rounding-mode refine-congruence-sharing refine-congruence-sharing-mutant refine-congruence-valid-rounding-mode refine-int-point refine-int-point-mutant refine-topo-taint refine-topo-taint-mutant refine-trivial-bypass refine-trivial-bypass-mutant share-commutative-float share-commutative-integer share-commutative-off share-float-ops-different-ops share-float-ops-division share-float-ops-float-arith share-float-ops-integer share-float-ops-rounding-mode share-float-ops-typecast smt2-fpa-struct-float-member
```

Logs: `/home/scott/cbmc_examples/test/cbmc/bench/experiments/results/upstream-superset/superset-cbmc-tests-logs`. Overall: PASS.
