| config | proof | reference | rep 2 | rep 3 | rep 2 / rep 3 | max / min (all three) | verdicts |
|---|---|---|---|---|---|---|---|
| D | uav_03_pi_block | 0.7 | 0.4 | 0.4 | – | – | all ✓ |
| D | uav_04_washout_block | 0.1 | 0.1 | 0.1 | – | – | all ✓ |
| D | uav_10_step_modes | 89 | 65 | 63 | 1.03 | 1.41 | all ✓ |
| D | uav_11_step_filters | 115 | 67 | 69 | 0.97 | 1.73 | all ✓ |
| D | uav_12_step_rudder | 76 | 67 | 64 | 1.04 | 1.19 | all ✓ |
| D | uav_13_step_ekf | 216 | 134 | 132 | 1.02 | 1.65 | all ✓ |
| D | uav_14_step_gps | 143 | 82 | 83 | 0.99 | 1.75 | all ✓ |
| D | uav_15_step_lateral | 178 | 103 | 101 | 1.02 | 1.75 | all ✓ |
| D | uav_16_step_longitudinal | 144 | 84 | 84 | 1.00 | 1.72 | all ✓ |
| D-cad | uav_02_math_blocks | 1.6 | 1.3 | 1.3 | – | – | all ✓ |
| D-cad | uav_03_pi_block | 0.9 | 0.5 | 0.5 | – | – | all ✓ |
| D-cad | uav_04_washout_block | 0.1 | 0.1 | 0.1 | – | – | all ✓ |
| D-cad | uav_10_step_modes | 123 | 64 | 65 | 1.00 | 1.91 | all ✓ |
| D-cad | uav_11_step_filters | 67 | 66 | 66 | 1.00 | 1.01 | all ✓ |
| D-cad | uav_12_step_rudder | 122 | 65 | 64 | 1.01 | 1.89 | all ✓ |
| D-cad | uav_14_step_gps | 140 | 87 | 87 | 0.99 | 1.62 | all ✓ |
| D-cad | uav_15_step_lateral | 281 | 161 | 160 | 1.01 | 1.76 | all ✓ |
| D-cad | uav_16_step_longitudinal | 152 | 145 | 145 | 1.00 | 1.05 | all ✓ |
| Ruc | uav_02_math_blocks | 102 | 104 | 104 | 1.00 | 1.02 | all ✓ |
| Ruc | uav_03_pi_block | 0.7 | 0.7 | 0.7 | – | – | all ✓ |
| Ruc | uav_04_washout_block | 0.1 | 0.1 | 0.1 | – | – | all ✓ |
| Ruc | uav_10_step_modes | 66 | 65 | 64 | 1.01 | 1.02 | all ✓ |
| Ruc | uav_11_step_filters | 64 | 64 | 64 | 1.01 | 1.01 | all ✓ |
| Ruc | uav_12_step_rudder | 64 | 63 | 64 | 1.00 | 1.01 | all ✓ |
| Ruc | uav_15_step_lateral | 115 | 105 | 105 | 1.00 | 1.10 | all ✓ |
| Ruc-cad | uav_02_math_blocks | 1.2 | 1.1 | 1.2 | – | – | all ✓ |
| Ruc-cad | uav_03_pi_block | 1.0 | 1.0 | 1.0 | – | – | all ✓ |
| Ruc-cad | uav_04_washout_block | 0.1 | 0.1 | 0.1 | – | – | all ✓ |
| Ruc-cad | uav_10_step_modes | 64 | 63 | 63 | 1.00 | 1.03 | all ✓ |
| Ruc-cad | uav_11_step_filters | 66 | 64 | 65 | 0.99 | 1.03 | all ✓ |
| Ruc-cad | uav_12_step_rudder | 64 | 63 | 64 | 1.00 | 1.02 | all ✓ |
| Ruc-cad | uav_15_step_lateral | 186 | 168 | 167 | 1.00 | 1.11 | all ✓ |
| Bzb | uav_02_math_blocks | 0.2 | 0.2 | 0.2 | – | – | all ✓ |
| Bzb | uav_03_pi_block | 348 | 340 | 341 | 1.00 | 1.02 | all ✓ |
| Bzb | uav_04_washout_block | 0.1 | 0.1 | 0.1 | – | – | all ✓ |
| Bzb | uav_10_step_modes | 70 | 66 | 66 | 1.00 | 1.05 | all ✓ |
| Bzb | uav_11_step_filters | 74 | 74 | 74 | 0.99 | 1.01 | all ✓ |
| Bzb | uav_12_step_rudder | 158 | 158 | 158 | 1.00 | 1.00 | all ✓ |

References: D: cbmc_examples bench/results.json, 2026-12-17, -j3, -m 2200; D-cad: cbmc_examples bench/results.json, 2026-12-17, -j3, -m 2200; Ruc: ../refine-congruence, 2026-12-17, -j2, pre-v2 prototype; Ruc-cad: ../ruc-cadical (E1), 2026-12-18, -j2, v5; Bzb: ../smt-solvers, 2026-12-18, -j2.
