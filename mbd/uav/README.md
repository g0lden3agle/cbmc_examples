# mbd/uav

The UAV controller (Beard & McLain, *Small Unmanned Aircraft*, Ch 6 autopilot, Ch 8 estimator,
Ch 10 path following) as an X2C Free 6.6 Float32 model, together with the C code X2C generates from it.
The interface is specified in [`doc/uav/controller_interface.md`](../../doc/uav/controller_interface.md),
and the harness that flies it lives in [`model/uav`](../../model/uav).

- `design/`: Python that *writes* the diagram. A block diagram with roughly 500 blocks is not maintainable
  by hand, so the diagram is a script.
  - `x2cgraph.py`: a small DSL over the X2C Float32 blocks the free tier ships (Add … PILimit, TF1,
    AutoSwitch, LoopBreaker). It includes a float32 interpreter whose block updates copy
    `$X2C_ROOT/Library/*/Controller/src/*_Float32.c`.
  - `uav_ctrl.py`: the controller, built from those blocks, plus the I/O list and gain design (Ch 6 rules on
    the Ch 5 models). `python3 uav_ctrl.py` prints the block count and gains.
  - `xcos_emit.py`: turns the graph into a Scilab script that builds the Xcos diagram, with one superblock
    per scope (`est`, `est/ekf`, `guide/orbit`, …).
  - `gen_x2c.py`: the pipeline. It runs that script headless, then has Xcos/X2C transform the model and
    write the C code.
  - `x2c_order.py`: reads the block execution order and the parameter literals back out of `X2C.c`, so the
    Python interpreter (`sim.py --ctrl py`) runs bit-identically to the C.
  - `gen_io.py`: writes `model/uav/uav_ctrl_io.h` and `model/uav/controller_port_mbd.c`.
- `model/uav_ctrl.zcos`: the generated Xcos model. Open it in Xcos to review, or for X2C's GUI flow
  (Transform model, then Communicator → Create Code). Rebuild it from `design/` rather than editing it.
- `generated/`: `X2C.c/.h`, `RamTable.c/.h`, `FlashTable.c/.h` as X2C emitted them, with line endings
  normalised to LF.

## Regenerating

```sh
cd mbd/uav/design
python3 gen_x2c.py     # .zcos + C code (an Xcos window opens for a few seconds during the transform)
python3 gen_io.py      # only needed if INPUTS / OUTPUTS changed
cd ../../../model/uav && make lib && python3 sim.py all --compare py,mbd --tol 0
```

This needs Scilab 6.1.1 with X2C 6.6 loaded by its `scilab.ini`, and a display, because X2C's
transformation reads the diagram from an open Xcos editor. Set `SCILAB` if
`~/Documents/scilab-6.1.1/bin/scilab-adv-cli` isn't the right path. Do not use `scilab-cli`: it has no JVM,
and X2C needs one.

`model/*.sce` (with absolute paths) and X2C's 4 MB model description `model/uav_ctrl.xml` are written
next to the `.zcos` and git-ignored.

## Things learned getting X2C to run from a script

- The block interface functions are `x2c_<Name>`. The implementation (`Float32`; `float32` for In/Outports)
  goes in `graphics.exprs(7)`, and mask parameters follow the `"parameter"` entry in name/value groups. Call
  `"set"` with `%scicos_prob` defined, then put the block name in `exprs(4)`, `exprs(5)` and
  `graphics.id`.
- Links: build them with `scicos_link(from=[blk,port,0], to=[blk,port,1])` and leave `pin`/`pout` alone,
  or they are dropped on save. A block's clock input takes a `CLKFROM` from a `CLKGOTO` driven by a
  `CLOCK_c`. Its period lives in the `EVTDLY_c` inside the `CLOCK_c`.
- Superblocks take the clock through an event input (`CLKINV_f`), as in X2C's demo models. X2C does not
  match a `CLKFROM` inside a superblock to a global `CLKGOTO` at the root.
- `xcosDiagramToScilab` writes no `#identifier` cells, so Xcos shows no names and X2C names some
  superblocks `SuperBlock`, `SuperBlock1`, … `gen_x2c.py` adds the cells.
- X2C executes `LoopBreaker`s first. A `Constant`'s output is set in `X2C_Init`, so a `LoopBreaker`
  reading a `Constant` or `Inport` directly is not a delay. `x2cgraph` puts a unit `Gain` in between.
- Parameters land in `X2C.c` with 6 significant digits (e.g. `0.0803791f`). They are exact for the C
  code, but they are not the design values.

Not included (license): the X2C runtime and block library. `model/uav/Makefile` compiles them from
`X2C_ROOT`.
