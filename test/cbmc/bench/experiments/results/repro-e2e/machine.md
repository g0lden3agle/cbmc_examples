# Benchmark machine, 2026-12-19 11:59:24 EST

## Hardware and OS

| Item | Value |
|---|---|
| OS | Ubuntu 26.04.1 LTS |
| Kernel | Linux 7.0.0-48-generic x86_64 |
| CPU | Intel(R) Core(TM) i5-5250U CPU @ 1.60GHz |
| Physical cores / logical CPUs | 2 / 4 (1 socket(s), 2 thread(s) per core) |
| CPU max MHz | 2700.0000 |
| L2 / L3 cache | 512 KiB (2 instances) / 3 MiB (1 instance) |
| Hypervisor | none reported |
| Frequency governor | schedutil |
| Memory | 7.7 GiB (3.3 GiB available when collected) |
| Swap | 0.5 GiB |
| /tmp | tmpfs 3.8G |

## Tools

| Tool | Path | Version |
|---|---|---|
| gcc | /usr/bin/gcc | gcc (Ubuntu 15.2.0-16ubuntu1) 15.2.0 |
| g++ | /usr/bin/g++ | g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0 |
| cmake | /usr/bin/cmake | cmake version 4.2.3 |
| ninja | /usr/bin/ninja | 1.13.2 |
| make | /usr/bin/make | GNU Make 4.4.1 |
| bison | /usr/bin/bison | bison (GNU Bison) 3.8.2 |
| flex | /usr/bin/flex | flex 2.6.4 |
| ccache | /usr/bin/ccache | ccache version 4.12.3 |
| git | /usr/bin/git | git version 2.53.0 |
| python3 | /usr/bin/python3 | Python 3.14.4 |
| time | /usr/bin/time | time (GNU Time) UNKNOWN |
| curl | /usr/bin/curl | curl 8.18.0 (x86_64-pc-linux-gnu) libcurl/8.18.0 OpenSSL/3.5.5 zlib/1.3.1 brotli/1.2.0 ... |
| m4 | /usr/bin/m4 | m4 (GNU M4) 1.4.21 |
| pkg-config | /usr/bin/pkg-config | 2.5.1 |
| goto-cc | /usr/bin/goto-cc | gcc (goto-cc 6.6.0 (cbmc-6.6.0)) 15.2.0 |
| cbmc | /usr/bin/cbmc | 6.6.0 (cbmc-6.6.0) |
| litani | /usr/bin/litani | 1.29.0 |
| cbmc-viewer | ~/.local/bin/cbmc-viewer | CBMC viewer 3.12 |
| z3 | /usr/bin/z3 | Z3 version 4.13.3 - 64 bit |
| cvc5 | /usr/bin/cvc5 | This is cvc5 version 1.3.2 |
| mathsat | /usr/local/bin/mathsat | MathSAT5 version 5.6.20 (56d63fcddd13) (Nov 12 2026 14:55:43, gmp 6.2.0, gcc 9.4.0, 64-... |
| bitwuzla | not found |  |

Distribution packages: cbmc 6.6.0-4ubuntu2, cvc5 1.3.2-1build1, z3 4.13.3-1build1.

## cbmc binaries used by run_bench.py

| Binary | Version | Source commit | Local changes (diff sha1) | CMake options | Configurations |
|---|---|---|---|---|---|
| /usr/bin/cbmc | 6.6.0 (cbmc-6.6.0) | not in a git tree |  | n/a | A0 |
| ~/cbmc-bench/repro-e2e/root/cbmc/build/bin/cbmc | 6.11.0 (9cfe6859de) | 9cfe6859de | none | CMAKE_BUILD_TYPE=Release WITH_JBMC=OFF sat_impl=minisat2 | A R B C1 C2 C E0 |
| ~/cbmc-bench/repro-e2e/root/cbmc-lazy-congruence/build/bin/cbmc | 6.11.0 (b9dcf50190) | b9dcf50190 | none | CMAKE_BUILD_TYPE=Release WITH_JBMC=OFF sat_impl=minisat2 | D D0 E P Du Pu |
| ~/cbmc-bench/repro-e2e/root/cbmc-refine-congruence/bench-cadical/build/bin/cbmc | missing | | | | Ru Ruc Ruc-cad Rucn Rucs Ap As Ax Ap-cad Ax-cad Bzb Bzbn Cvb Msb Z3b |
| ~/cbmc-bench/repro-e2e/root/cbmc-smt2-fpa-struct/build/bin/cbmc | missing | | | | Bz Cv Ms Msa Z3 |
| ~/cbmc-bench/repro-e2e/root/cbmc-upstream/bench-cadical/build/bin/cbmc | missing | | | | Au A-cad |
| ~/cbmc-bench/repro-e2e/root/cbmc/bench-cadical/build/bin/cbmc | missing | | | | Af-cad R-cad B-cad C1-cad C2-cad C-cad |
| ~/cbmc-bench/repro-e2e/root/cbmc-lazy-congruence/bench-cadical/build/bin/cbmc | missing | | | | D-cad |
