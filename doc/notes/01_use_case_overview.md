# Use Case Overview

What is CBMC capable of doing? What are it's main use cases?

The quick start guide splits it into 3 main camps:
- Unit Testing
- Debugging
- Proof

The funny thing is the first way I was exposed to solvers like Z3 was reverse engineering of binaries. I'll have to check that book out of the library and revisit those chapter to add to this after I'm done with the official documentation

## CBMC as a Unit Testing Framework

If you can dodge a wrench, you can dodge a ball -- and if you can write a unit test, you can write a proof! The getting started guide says

> One of the things we can do with unit testing is to run a function on a set of inputs, and to compare the result with the expected result. Think of CBMC as a unit tester that runs the function on all possible inputs.

To that an astute student thinking in the Arrange-Act-Assert paradigm would ask "how can we know all possible correct outputs to do the assertion for all possible test cases?"

### A simple example where you know the expected outputs for given ranges of inputs

The book provides a toy example that is simple enough I'll just repeat it here. Let's consider this C function they give first, which returns the quartile of an integer between 0 and 99 inclusive (1, 2, 3, 4) and 0 otherwise if the int is outside that range.

```C
int quartile(int x) {
  int y;

  if (x < 0 || x > 99) return 0;

  if (x < 50)
    if (x < 25)
      y = 1;
    else
      y = 2;
  else
    if (x < 75)
      y = 3;
    else
      y = 4;

  return y;
}
```

In a traditional unit testing framework what you'd do is come up with a case or two for each quartile and make sure to handle the boundary behavior and edge cases, but importantly what you would **not** do is write a test for every possible input, simply because it would take too long to run and too long to write and feel like a waste of time.

C Bounded Model Checking lets you cover every case! That's pretty dope, you have to admit.

[this example test file](../examples/quartile/test_quartile.c) kind of shows a variety of ways to test using cbmc, and the makefile in that same folder will run the tests in various ways. Just type `make help` in the examples folder to get the lay of the land.
- one test is a traditional unit test -- one input, one output
- one test intentionally fails as an incremental change over the traditional unit test 
- one of the tests `test_no_gaps_in_test_cases` verifies that the ranges have no gaps **and** that the ranges are mutually exclusive
    - something also cool about this test is it automatically adds tests for integer overflow on each addition
- the rest of the tests mostly prove correct input for every possible input to the quartile function

I think it is so cool! Testing all possible inputs from `INT_MIN` to `INT_MAX` and that all map on to one and only one quartile range!

## CBMC as a Debugging Framework

this part demonstrates how you can use it for memory safety and loop unwinding to spot inputs that cause infinite loops. I'll come back to this later because it doesn't entirely apply to what I'm doing.

## CBMC as a tool for Mathematical Proofs

So this extends the memory safety discussion to talk about proofs of memory safety... I can see how this would be the most common use case.

but what if I want to prove a refactor to be functionally equivalent for every possible input??? This I don't get

### THE ANSWER WAS HIDING IN PLAIN SIGHT: Equivalence Checking a Refactor

It turns out this is one of CBMC's best use cases (at least for me lol) and you don't even have to write a specification of what the "right" output is. **The original code *is* the specification.** 

It sounds painfully obvious ***after*** you see it working, but you just give both versions the exact same uninitialized input `x` and assert that they return the same result!!!

```c
// ../examples/quartile/equiv_quartile.c
#include <assert.h>

int quartile_orig(int x);
int quartile_new(int x);

int main(void)
{
    int x;
    assert(quartile_orig(x) == quartile_new(x));
    return 0;
}
```

#### ... But I wanted to name them the same thing -- it is just a refactor an existing function to be prettier ...

Because both [quartile.c](../examples/quartile/quartile.c) and [quartile_refactor.c](../examples/quartile/quartile_refactor.c) define `int quartile(int x)`, we can't link them together as-is without a duplicate symbol error (duh). Instead, we'll just make a compile-time macro to rename them -- `goto-cc` (CBMC's `gcc`-like compiler) lets us compile each file separately into a `.goto` object while renaming `quartile` via `-D`, and then `cbmc` links and verifies them together (`make equiv` in [Makefile](../examples/quartile/Makefile)):

```text
$ make equiv
goto-cc -c -Dquartile=quartile_orig quartile.c -o quartile_orig.goto
goto-cc -c -Dquartile=quartile_new quartile_refactor.c -o quartile_new.goto
cbmc equiv_quartile.c quartile_orig.goto quartile_new.goto
CBMC version 6.6.0 (cbmc-6.6.0) 64-bit x86_64 linux
Type-checking equiv_quartile
Reading GOTO program from file quartile_orig.goto
Reading GOTO program from file quartile_new.goto
Generating GOTO Program
Adding CPROVER library (x86_64)
Removal of function pointers and virtual functions
Generic Property Instrumentation
Starting Bounded Model Checking
Passing problem to propositional reduction
converting SSA
Running propositional reduction
SAT checker: instance is UNSATISFIABLE

** Results:
equiv_quartile.c function main
[main.assertion.1] line 9 assertion quartile_orig(x) == quartile_new(x): SUCCESS

** 0 of 1 failed (1 iterations)
VERIFICATION SUCCESSFUL
```

#### Well, wait -- what does all that mean? Was it successful or not? Why did it say `UNSATISFIABLE`???

1. **Compiling & Linking**
   - `goto-cc -c -Dquartile=quartile_orig quartile.c -o quartile_orig.goto` — Compiles `quartile.c` into CBMC's intermediate control-flow format (a GOTO program), renaming `quartile` to `quartile_orig` with the preprocessor.
   - `goto-cc -c -Dquartile=quartile_new quartile_refactor.c -o quartile_new.goto` — Same thing for `quartile_refactor.c`, renaming `quartile` to `quartile_new`.
   - `cbmc equiv_quartile.c quartile_orig.goto quartile_new.goto` — Runs CBMC on the harness linked with both `.goto` object files.
2. **Front-End (C → GOTO Program)**
   - `CBMC version 6.6.0 (cbmc-6.6.0) 64-bit x86_64 linux` — Target ABI (e.g., 32-bit two's-complement `int`, 64-bit pointers).
   - `Type-checking equiv_quartile` — Parses and type-checks the harness.
   - `Reading GOTO program from file ...` — Loads the two precompiled `.goto` files.
   - `Generating GOTO Program` — Lowers `equiv_quartile.c` into a GOTO program and links everything together.
   - `Adding CPROVER library (x86_64)` — Adds CBMC's built-in models for standard C library functions/intrinsics.
   - `Removal of function pointers and virtual functions` — Standard pass that turns indirect calls into direct branches (a no-op here).
   - `Generic Property Instrumentation` — Instruments the program with explicit checks for every `assert(...)` (and implicit safety checks like signed overflow or div-by-zero where applicable).
3. **Back-End (GOTO → SAT Solver)**
   - `Starting Bounded Model Checking` — Symbolically executes the program starting at `main` (unrolling loops up to their bounds if any exist).
   - `Passing problem to propositional reduction` / `converting SSA` — Converts the program into **SSA** (Static Single Assignment—every assignment gets a unique version) and "bit-blasts" all 32-bit integer arithmetic and `if/else` branches into a boolean logic formula.
   - `Running propositional reduction` — Hands that boolean formula to the SAT solver.
   - `SAT checker: instance is UNSATISFIABLE` — **Proof by contradiction!** CBMC encodes the *negation* of your assertion into the SAT formula and asks: *"Can you find ANY 32-bit `x` that makes `quartile_orig(x) != quartile_new(x)`?"*
     - `SATISFIABLE` = *"Yes, I found a counterexample `x`!"* → Test **FAILS** (and `--trace` prints that `x`).
     - `UNSATISFIABLE` = *"No assignment of bits exists that can violate the assertion."* → Test **PASSES** (`SUCCESS`).
4. **Summary**
   - `[main.assertion.1] line 9 assertion quartile_orig(x) == quartile_new(x): SUCCESS` — Proved for all $2^{32}$ possible `int` values.
   - `** 0 of 1 failed (1 iterations)` / `VERIFICATION SUCCESSFUL` — Zero properties failed.

Yooooooo this is so cool! Haha!!!
