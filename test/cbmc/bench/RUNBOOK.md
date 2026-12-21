# Runbook: benchmarking a new machine

Step-by-step instructions for running the benchmarks on a new machine and bringing the results back. Every command
is meant to be copied as it is. [REPRODUCING.md](REPRODUCING.md) explains what the commands do and why.

You need a Linux x86-64 machine with sudo, network access, about 5 GB of free disk, and time: about an hour to set
up and calibrate, then hours to days of unattended runs, depending on the number of cores.

## 1. Install the tools (once)

Ubuntu 26.04 gives the closest match to the reference runs (same compiler and system headers, which goto-cc uses
when it builds the proofs). 24.04 and 22.04 work too; the differences are listed under step 1d.

**a. Packages**

```bash
sudo apt update
sudo apt install -y git make gcc g++ time python3 cmake ninja-build bison flex ccache curl m4 pkg-config \
                    xz-utils tmux z3 cvc5
```

If your release has no `cvc5` package, leave it out of the command. Its two configurations (Cv, Cvb) are then
skipped, and the run reports them as skipped.

**b. cbmc 6.6.0 (goto-cc)**

Every configuration analyses the goto programs that goto-cc 6.6.0 builds, so this version matters.

```bash
# Ubuntu 26.04: the distribution's package is 6.6.0
sudo apt install -y cbmc
# Ubuntu 24.04 (for 22.04 replace 24.04 by 22.04 twice):
curl -LO https://github.com/diffblue/cbmc/releases/download/cbmc-6.6.0/ubuntu-24.04-cbmc-6.6.0-Linux.deb
sudo apt install -y ./ubuntu-24.04-cbmc-6.6.0-Linux.deb

goto-cc --version     # must say 6.6.0
```

**c. litani 1.29.0** (the proof Makefiles build through it)

```bash
curl -LO https://github.com/awslabs/aws-build-accumulator/releases/download/1.29.0/litani-1.29.0.deb
sudo apt install -y ./litani-1.29.0.deb
litani --version      # 1.29.0
```

**d. Optional: MathSAT 5.6.20.** It is needed only for configurations Ms and Msa, and is free for research and
evaluation. Download the Linux x86-64 archive from https://mathsat.fbk.eu/download.html, unpack it, then:

```bash
sudo cp mathsat-5.6.20-linux-x86_64/bin/mathsat /usr/local/bin/   # adjust the folder name to the archive's
```

Without it, Ms and Msa are skipped. Bitwuzla is built automatically (step 3).

On 24.04 or 22.04, gcc, the system headers, z3 and cvc5 differ from the reference. The proofs then compile to
slightly different formulas and the SMT solvers are other versions. Verdicts should still agree, but treat timing
differences with more caution.

## 2. Get the repository and check

```bash
git clone https://github.com/meowFlute/cbmc_examples.git
cd cbmc_examples
test/cbmc/bench/reproduce.py check --suite all
test/cbmc/bench/reproduce.py check --suite open
```

Every line must be `ok`, `warn` or `skip`. A `MISSING` line names the tool and how to install it; install it and run
the check again. `warn` means a version differs from the reference machine. `skip` means an optional SMT solver is
missing and its configurations will be skipped.

Then look at what the machine will do:

```bash
test/cbmc/bench/reproduce.py plan                  # parallel runs and memory per run, chosen from cores and RAM
test/cbmc/bench/reproduce.py suites                # every suite, with run counts and estimated hours
```

## 3. Run, in order

Run everything inside tmux, so that it survives a closed terminal or a dropped SSH connection:

```bash
tmux new -s bench          # detach with Ctrl-b d; come back with: tmux attach -t bench
cd cbmc_examples
```

Choose a short name for the machine, such as `bigbox`. It goes into every tag below. A tag is the name of a run's
folder, and the same tag resumes the run.

**Pass 1: calibration (about 20 minutes of runs, plus the first builds).**

```bash
test/cbmc/bench/reproduce.py --suite quick --tag bigbox-quick
```

The first time, this builds five cbmc variants under `~/cbmc-repro`. That took 20 minutes per variant on the
2-core reference machine; with more cores it is faster. At the end it prints a comparison with the reference:

- `proved by both 22, only by the base 0, only here 0` is what to expect. A different count is worth a look in the
  table below it.
- A line starting with `!!` means a proof was proved on one machine and refuted on the other. That would be a
  serious finding; keep the logs (step 5).
- The time ratios show how fast this machine is compared with the reference, at the same settings.

**Pass 2: everything (about 36 hours on the reference machine; on N physical cores roughly 72/N hours).**

```bash
test/cbmc/bench/reproduce.py --suite all --tag bigbox-all
```

This first builds the remaining variants and Bitwuzla. It keeps the reference's limits of 900 s and 2000 MB per run,
so the results stay comparable.

**Pass 3: the open cells, with more memory and time (39 runs of up to 1 hour).**

```bash
test/cbmc/bench/reproduce.py --suite open --tag bigbox-open
```

This gives each run up to 8000 MB, when the RAM allows, and 3600 s. These are the runs that hit the memory limit or
timed out under every configuration in the reference experiments, so any `SUCCESS` here is new information. To go
further, add for example `--mem-limit-mb 16000 --timeout 7200` and use a new tag.

**Pass 4 (the Ryzen 7 5800X run for the paper): everything in one command.**

```bash
SUPERSET_TESTS=1 test/cbmc/bench/build_variants.sh superset       # also unit, goto-cc, goto-instrument
test/cbmc/bench/reproduce.py plan --suite paper-ryzen-final        # parts, jobs and memory per part
test/cbmc/bench/reproduce.py --suite paper-ryzen-final --tag Ryzen-7-5800X-paper-v1
test/cbmc/bench/run_superset_cbmc_tests.sh                         # unit + CORE + differential, a few minutes
```

`paper-ryzen-final` is the `superset` suite plus the ablation parts and the 3600 s / 8000 MB cells (those parts run
with fewer parallel jobs, planned from the RAM). It needs all variants built from the `paper-v1/*` tags on the fork
(`exp`, `exp-cad`, `proto-cad`, `superset`, `superset-cad`, and Bitwuzla); at most about 34 hours on 8 cores. Use the
same `--tag` to resume. Copy `runs/<tag>/results.json`, `machine.md` and `superset-cbmc-tests.md` back (step 4).

**Optional: interference between parallel runs (about 40 minutes).**

```bash
test/cbmc/bench/reproduce.py --suite quick --jobs 1 --tag bigbox-quick-j1
```

Compared with pass 1, this shows how much parallel runs slow each other down on this machine.

**Stopping and resuming.** Press Ctrl-C once and wait a moment. The cbmc runs in progress are stopped and not
recorded, and the finished ones are saved. To resume, after a stop, a reboot or a crash, run the same command with
the same `--tag`. Finished runs are kept, and the rest run from the start.

## 4. Bring the results back

Each run folder `test/cbmc/bench/runs/<tag>/` holds:
- `results.json`: everything, with the machine description;
- `machine.md`: the machine description, readable;
- `logs/`: the cbmc logs, large and git-ignored.

Commit the first two on a branch:

```bash
git checkout -b results/bigbox
git add test/cbmc/bench/runs/*/results.json test/cbmc/bench/runs/*/machine.md
git commit -m "bench: results from bigbox"
git push -u origin results/bigbox
```

`machine.md` records the CPU, memory, OS and tool versions, but not the host name.

## 5. Compare

On any machine with the repository (no builds needed):

```bash
test/cbmc/bench/reproduce.py compare --suite quick test/cbmc/bench/runs/bigbox-quick/results.json   # with the reference
test/cbmc/bench/reproduce.py compare --suite open  test/cbmc/bench/runs/bigbox-open/results.json    # what more memory and time bought
test/cbmc/bench/reproduce.py compare runs/a/results.json runs/b/results.json                       # two machines
test/cbmc/bench/reproduce.py compare --csv all-machines.csv test/cbmc/bench/runs/*/results.json    # one table, for plots
```

How to read differences:
- **Same verdict, different time:** the machine. Most cells are single runs, so differences under about 2x are
  noise.
- **`TIMEOUT` or `OOM` against `SUCCESS`:** speed or memory, not correctness.
- **`SUCCESS` against `FAILED`, marked `!!`:** one answer is wrong. Keep `runs/<tag>/logs/` for that cell; the
  path is in the run's record in `results.json`.

## Troubleshooting

| Symptom | What to do |
|---|---|
| `MISSING` in the check | Install that tool (step 1). |
| A cbmc build fails | Read `~/cbmc-repro/<tree>/build/build.log` (or `bench-cadical/build/build.log`) and `configure.log` next to it. The first configure downloads MiniSat and CaDiCaL, so it needs network access. |
| `... is not at <commit>` or `... has changes to tracked files` | A tree under `~/cbmc-repro` was changed. Remove it with `rm -rf ~/cbmc-repro/<tree>` and `git -C ~/cbmc-repro/cbmc worktree prune`, then rerun. |
| Many `OOM` results | Check `plan`. `OOM (system, ...)` means the machine itself ran out of memory: use fewer `--jobs` or a larger `--reserve-mb`. |
| `ERROR` from Msa | Expected: MathSAT's interval mode reports "unimplemented" on most of these proofs, as on the reference machine. |
| Disk full | SMT runs write problem files to `~/cbmc-repro/tmp`; empty it between suites. |
| Starting over | Remove `~/cbmc-repro` (the builds) and `test/cbmc/bench/runs/<tag>`. |
