# model/uav

A Python model of the book's Aerosonde UAV (Beard & McLain, *Small Unmanned Aircraft: Theory and
Practice*), with a closed-loop harness that flies a controller written in C. The controller is either the
X2C-generated one (`IMPL=mbd`, from [`../../mbd/uav`](../../mbd/uav)) or a hand-coded refactor
(`IMPL=hand`, from `../../hand-code/uav`). Both sit behind the interface in
[`doc/uav/controller_interface.md`](../../doc/uav/controller_interface.md).

| file | book | content |
|---|---|---|
| `frames.py` | Ch 2 | rotations, Euler angles, wind triangle |
| `dynamics.py` | Ch 3 | 6-DOF rigid-body equations (3.14)–(3.17), RK4 |
| `aero.py`, `params.py` | Ch 4, App. E | forces and moments, Aerosonde coefficients (Tables E.1/E.2) |
| `wind.py` | 4.4 | steady wind plus Dryden gusts |
| `trim.py`, `linearize.py` | Ch 5, App. F | trim, transfer functions, state-space models, modes |
| `sensors.py` | Ch 7, App. H | gyro, accelerometer, pressure, GPS (Gauss–Markov, Table 7.2) |
| `path_manager.py` | Ch 11 | Algorithm 8 (half-plane waypoint switching), Algorithm 9 (fillets) |
| `sim.py`, `scenarios.py` | Ch 6, 8, 10, 11 | harness and book scenarios with PASS/FAIL checks |
| `mav_viewer.py` | App. D | aircraft drawing used by `--animate` |
| `test_ch2..5.py` | | checks of the model against the book's formulas and numbers |

## Running

```sh
python3 sim.py --list                 # scenarios
python3 sim.py all                    # Python float32 reference of the X2C diagram, headless
make lib && python3 sim.py all --ctrl mbd             # generated C
python3 sim.py all --compare py,mbd --tol 0           # bit-for-bit lockstep check
python3 sim.py ch11_fillet --plot --animate           # visual
python3 sim.py ch10_orbit --save-plots out/orbit      # PNGs without a display
make sim IMPL=hand                                     # once hand-code/uav exists
```

Exit code 0 means every check passed. `make help` lists the build options; `X2C_ROOT` defaults to
`~/Documents/X2C`.

The controller runs every 10 ms. Between samples its commands are held (zero-order hold) while the plant
integrates the quaternion 6-DOF model with smaller RK4 sub-steps. `--no-noise`, `--seed`, `--wind` and `--gust` change
the environment, and `--log` saves every signal.

## Not modelled

These chapters are not in the model yet:

- Ch 9 (reduced guidance models)
- Ch 12 (path planning: RRT, Voronoi)
- Ch 11's Dubins paths (Algorithm 11)
- Ch 13 (vision)
- Ch 14 (multirotors)

The waypoint lists are fixed in `scenarios.py`.
