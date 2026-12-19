# Ablations E and P: what carries the step proofs? (done)

**Question.** D (fork + lazy-congruence patch) proves the X2C step proofs; B (fork alone) does not. Is that the congruence lemmas alone, or do they need the interval lemmas too?

**Configuration E** = D with `--max-dyadic-splits 0`: when a float or integer operation is spurious, it goes straight to its exact circuit (no interval lemmas). Lazy congruence lemmas are still added first in each round. Checked on `uav_03_pi_block`: E logs "fallback to circuit after 0 splits" for every spurious operation and adds no boxes; D uses 17 boxes and no fallbacks.

**Caveat when reading the result.** The first SAT model leaves every result free, so in E nearly every operation goes exact in the first round. If E fails, that shows the operations must stay abstract for a while, not necessarily that the interval bounds carry information. A follow-up (boxes kept, bounds made uninformative, or point-sized boxes only) would separate the two.

**Command** (from `~/cbmc_examples/test/cbmc/bench`):

```bash
D=~/cbmc-dyadic-upstream/results/x2c-ablation
./run_bench.py -c E -p 'uav_1[1-6]_*,uav_0[2-4]_*,uav_10_*' -t 900 -j 2 -m 2000 \
  -o $D/results.json --markdown $D/results.md --logdir $D/logs --no-goto
```

Binary: `~/cbmc-lazy-congruence/build/bin/cbmc` (fork `9cfe6859de` + `dyadic-lazy-congruence.patch`), MiniSat. Flags: the proof's own `make print-cbmc-args` + `--refine-dyadic --max-dyadic-splits 0`. Started 2026-12-17.

`results.json` was seeded with the A0, B and D records for the same proofs from `~/cbmc_examples/test/cbmc/bench/results.json` (marked `copied_from`; run with `-j3`, 2.2 GB), so `results.md` shows them side by side.

**Result for E** (2026-12-17):

| proof | A0 (eager) | B (boxes + structural) | D (boxes + lazy) | E (lazy, exact at once) | E: ops sent exact | E: lazy lemmas |
|---|---|---|---|---|---|---|
| math blocks | TO | 13 s | TO | TO | 11 | – |
| PI block | TO | TO | 1 s | 485 s | 7 | 3 |
| washout | TO | 0 s | 0 s | 0 s | 0 | 0 (5 structural hits) |
| modes (step) | 114 s | 74 s | 89 s | 66 s | 0 | 0 |
| filters (step) | TO | TO | 115 s | TO | 36 | – |
| rudder (step) | TO | TO | 76 s | 69 s | 40 | 37 |
| EKF (step) | TO | TO | 216 s | TO | 288 | – |
| GPS (step, cut) | TO | TO | 143 s | TO | 77 | – |
| lateral (step, cut) | TO | TO | 178 s | TO | 94 | – |
| longitudinal (step, cut) | TO | TO | 144 s | TO | 105 | – |

("–": run timed out before the final statistics line.)

Reading:
- **Congruence alone is enough for some obligations.** E proves the rudder step as fast as D (69 s vs 76 s; 40 operations exact, 37 lazy lemmas), and the PI block where eager and B time out (485 s, against 1 s for D).
- **It is not enough for the rest.** E times out on 5 of the 6 non-trivial step proofs that D proves in 2–4 min. So D's result depends on both mechanisms together: neither boxes with structural sharing (B) nor lazy congruence with exact circuits (E) gets there alone.
- Per the caveat above, E does not yet show whether the *interval bounds* matter or only that operations stay abstract long enough. Ablation P tests that.

**Ablation P** = D with `--dyadic-initial-bits 23`: float32 boxes start at full depth (single points; special values are singleton classes anyway) and the coarse-to-fine ladder is off. Operations stay abstract for a few rounds (point lemmas, then the exact circuit after the existing caps, e.g. 4 full-depth splits), but no lemma carries interval information. Integer boxes start at 23 of 32 bits (few integer operations in these proofs). Smoke test on the PI block: 7 point boxes, proved in under a second.

Command: as above with `-c P -p 'uav_1[1-6]_*,uav_0[23]_*'`, output `run-P.out`.

**Check that P carries no interval information.** With `--dyadic-initial-bits` set, the float path starts every operand box at full width (`d_init = exp_end + 23 = 32`), stops there, and only coarsens boxes deeper than `d_init` (never). The logs show only "depth 32" boxes and "depth 0" reports. Depth 0 means no operand was a non-constant finite non-zero value, so every operand was a constant or a special value (±0, ±Inf, NaN), whose box is a singleton. So every P lemma is a point lemma.

**Result for P** (2026-12-17, MiniSat, 900 s, `-j2`):

| proof | B | D | E | P | P: point lemmas | P: ops sent exact | P: lazy lemmas |
|---|---|---|---|---|---|---|---|
| math blocks | 13 s | TO | TO | 645 s | 9 | 0 | 4 |
| PI block | TO | 1 s | 485 s | 0 s | 8 | 0 | 5 |
| filters (step) | TO | 115 s | TO | 67 s | 50 | 0 | 27 |
| rudder (step) | TO | 76 s | 69 s | 66 s | 99 | 6 | 42 |
| EKF (step) | TO | 216 s | TO | TO | 548 at timeout | 105 at timeout | – |
| GPS (step, cut) | TO | 143 s | TO | 82 s | 250 | 46 | 65 |
| lateral (step, cut) | TO | 178 s | TO | 97 s | 432 | 77 | 104 |
| longitudinal (step, cut) | TO | 144 s | TO | 143 s | 499 | 103 | 136 |

## Conclusion

- **The interval bounds are not what proves the step proofs; keeping operations abstract is.** With point lemmas only, P proves 5 of the 6 non-trivial step proofs, as fast as or faster than D (67–143 s against 76–178 s), and the PI block in under a second. E, which makes operations exact at the first spurious model, fails 5 of them. Same congruence lemmas in both; the difference is that P lets the solver work with abstract operations for a few rounds (anchored by point lemmas) before the exact circuits come in.
- **Congruence is necessary.** B (boxes with interval bounds, structural sharing, no lazy lemmas) proves none of these step proofs.
- **What it means for upstream:** for equivalence checking, the effective mechanism is "point-lemma refinement, then exact circuit" (which is what `--refine-arithmetic` already does for floats, with up to 5 point lemmas) **plus structural sharing and lazy Ackermannization**. That is a much smaller change than the dyadic interval machinery. The interval boxes still have their own value elsewhere: B's 13 s on math blocks (P: 645 s), transcendental functions, and the fork's double-precision regressions.
- **Open:** the EKF step proof is proved only by D with MiniSat (216 s); P, E and D with CaDiCaL time out. All numbers are single runs, and refinement follows the SAT solver's trajectory, so differences under ~2× should not be over-read.

## Next experiment (proposed)

The real PR candidate is congruence on top of the *existing* `--refine-arithmetic`, which P only approximates (P still runs the fork's loop: topological order, no under-approximation, activation literals, its own caps). To measure it:

1. In an experiment clone (not `~/cbmc`), make structural sharing and lazy Ackermannization also run when `refine_dyadic` is off (today both are gated on it).
2. Run R (`--refine-arithmetic`, existing config) and R+congruence on the same 8 proofs.
3. If R+congruence matches P, PR2 can target `--refine-arithmetic` directly and stand alone.
