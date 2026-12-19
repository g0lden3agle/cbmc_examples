# FOC `make` race: foc_uf_gen.sh made safe to run concurrently (Q1, 2026-12-19; done, uncommitted)

**Problem.** In E2 ([../foc-bitwuzla](../foc-bitwuzla/README.md)), `run_bench.py` crashed with `CalledProcessError` from `make print-cbmc-args` on foc_10b, and one cell was lost. Every `make` in a FOC proof directory runs `bench/foc_uf_gen.sh` while the Makefile is read. That script copied each source straight to `uf_gen/` and then edited the copy in place with `sed -i`, once per pattern, checking each pattern's match count. When two `make`s ran in one proof directory, which happens when `run_bench.py -j2` runs two configs of one proof, one run could overwrite a file the other was halfway through. The other run's next pattern then found no match, the script failed, and `make` stopped with `$(error ...)`.

**Decision.** Scott, 2026-12-19 (Q1): fix it in the script.

**Fix** (`~/cbmc_examples/test/cbmc/bench/foc_uf_gen.sh`, uncommitted, +17/−1, sha1 of the changed file `a458ce34e5e4`):
- Each run builds its copies in a private staging directory, `mktemp -d uf_gen/.foc_uf_gen.XXXXXX`, which is removed on exit.
- Each finished file is then moved into `uf_gen/` with `mv -f`. Within one file system that is a `rename(2)`, which is atomic. Another run or the compiler sees the old copy or the new one, never a partial one, and the two are identical.
- Every file is still replaced on every run, so time stamps change exactly as before and `make` rebuild behaviour is unchanged.
- The proofs name the generated files one by one (`Makefile-project-defines`, `FOC_UF_GEN`) and never glob `uf_gen/`, so the hidden staging directory is never picked up.

**Checks.**
1. **Same output** as the committed script ([foc_uf_gen.f0b557d.sh](foc_uf_gen.f0b557d.sh)) for `FOC_FLOAT_UF=0` and `=1`: `diff -r` empty. It is also the same when rerun over existing output.
2. **Failure path.** With a hand-code copy in which `wide * wide` no longer matches, the script still exits 1 with the same message. The committed script left a half-edited `q31.c` behind. The changed one installs nothing, so an existing good `uf_gen/` stays untouched (`diff -r` against the reference is empty).
3. **Stress test** ([stress.sh](stress.sh), [stress.out](stress.out); 2026-12-19 08:55:56–08:56:59): 10 rounds of 16 concurrent runs into one existing output directory, while a reader compares `q31.c` with a reference copy in a loop.

| script | runs | failed | reader saw a q31.c ≠ reference | rounds ending with uf_gen ≠ reference | staging dirs left |
|---|---|---|---|---|---|
| committed (f0b557d) | 160 | **149** | 1,362 times | 8 of 10 | – |
| changed | 160 | **0** | 0 | 0 of 10 | 0 |

End to end, with the changed script: 10 rounds of 16 concurrent `make -s -C foc_10b_step_idq print-cbmc-args` (the call that crashed in E2). 160 runs, 0 failed; `uf_gen/` afterwards identical to a fresh generation; no staging directory left.

**Caveats.** 16 concurrent runs is a much harsher load than `run_bench.py -j2`, which has at most 2, so the committed script's failure rate here says nothing about its rate in practice (once in E2's night). The table also shows that the committed script can leave `uf_gen/` wrong, with a half-substituted file, after concurrent runs. The next `make` regenerates it before building anything, and `run_bench.py` builds the gotos sequentially (`make goto`) before starting parallel jobs. So no proof result is known to have been built from a broken copy. This is reasoning from the code, not something tested.

**Not done.** The lost E2 cell (Bzbn, foc_10b, UF) has not been rerun.
