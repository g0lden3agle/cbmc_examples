# mbd/blinky

X2C's shipped Blinky demo (an oscillator driving an LED outport), regenerated with
X2C Free 6.6 (build 4297) on Scilab 6.1.1. It mostly exists to test/learn the Xcos -> X2C -> C flow
before doing the throttle controller.

- `model/DemoApplication.zcos`: the Xcos model (source of truth).
- `model/DemoApplication.xml`: X2C's model description exported by the generator.
- `generated/`: `X2C.c/.h`, `RamTable.c/.h`, `FlashTable.c/.h` as emitted by "Create Code".
  Line endings normalised to LF; otherwise untouched.

Not included (mostly because of the license -- X2C Free forbids publishing the software or parts of it, other than
the BSD-licensed standard libraries): the X2C runtime and block library or anything related. Build scripts expect
`X2C_ROOT` to point at your own X2C install.

Regenerating: in Scilab, `cd` into a scratch copy of the project folder first. The generator
writes into Scilab's working directory, not necessarily `X2CCode/`.

Differs a bit from the example shipped with the install

Notes vs. the 6.5 output shipped with the demo: struct renamed `x2cModel` -> `X2cModel`,
tables are now `static const` with explicit sizes, `RULECHECKER_comment` MISRA deviation
annotations added (DEV0014 function-pointer casts, DEV0015 local object scope).
