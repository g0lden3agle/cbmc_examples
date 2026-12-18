/*
 * Tuning constants of the PMSM field-oriented controller, Ts = 50 us (20 kHz).
 *
 * Motor: 24 V bus, 4 pole pairs, Rs = 0.3 ohm, Ld = Lq = 0.5 mH, flux 7 mWb, J = 2e-5 kg m^2.
 * All signals are Q31 per unit with the bases below; angle 1.0 = pi. Each integer is the value the
 * controller is defined by (quoted next to the real-valued design it was rounded from); gains whose
 * magnitude is not below 1.0 carry their binary point in a shift.
 */
#ifndef FOC_TUNING_H
#define FOC_TUNING_H

/* Per-unit bases */
#define FOC_CURRENT_BASE_A (20.0f)       /* I_B [A] */
#define FOC_VOLTAGE_BASE_V (32.0f)       /* V_B = Vdc_B [V] */
#define FOC_SPEED_BASE_RADS (600.0f)     /* W_B, mechanical [rad/s] */
#define FOC_FULL_SCALE_F (2147483648.0f) /* 2^31 */

/* float <-> Q31 conversion factors (x [unit] * scale = Q31), float32 as in the interface */
#define FOC_CURRENT_TO_Q31 (FOC_FULL_SCALE_F / FOC_CURRENT_BASE_A)
#define FOC_VOLTAGE_TO_Q31 (FOC_FULL_SCALE_F / FOC_VOLTAGE_BASE_V)
#define FOC_SPEED_TO_Q31 (FOC_FULL_SCALE_F / FOC_SPEED_BASE_RADS)
#define FOC_Q31_TO_DUTY (1.0f / FOC_FULL_SCALE_F)
#define FOC_Q31_TO_CURRENT (FOC_CURRENT_BASE_A / FOC_FULL_SCALE_F)
#define FOC_Q31_TO_SPEED (FOC_SPEED_BASE_RADS / FOC_FULL_SCALE_F)

/* Input clamps */
#define FOC_CURRENT_CLAMP (2040109466) /* |ia|, |ib| <= 0.95 pu = 19 A */
/* vdc >= 0.1 pu = 3.2 V; keeps the divisions sane */
#define FOC_VDC_MIN (214748365)
#define FOC_VDC_MAX (2145336164)         /* vdc <= 0.999 pu */
#define FOC_SPEED_REF_CLAMP (1932735283) /* |w_ref| <= 0.9 pu = 540 rad/s */

/* Clarke transform: i_beta = (ia + 2 ib) / sqrt(3) */
#define FOC_K_CLARKE_A (1239849684) /* 1/sqrt(3) = 0.57735, Q31 */
#define FOC_K_CLARKE_B (1239849684) /* 2/sqrt(3) = 1.1547, stored as the same mantissa in Q30 */
#define FOC_K_CLARKE_B_SHIFT (30U)

/* Start-up ramp and open-loop angle */
/* Speed reference slew per sample: full scale in 0.2 s = 3000 rad/s^2 */
#define FOC_RAMP_STEP (536871)
/* Electrical angle gain Ki = p W_B / pi = 763.944 /s, times Ts, Q31 */
#define FOC_OPEN_LOOP_KI_TS (82027862)

/* Speed estimate */
/* Angle step per sample to mechanical speed: pi / (Ts p W_B) = 26.1799, Q26 */
#define FOC_K_SPEED (1756903349)
#define FOC_K_SPEED_SHIFT (26U)
/* 80 Hz first-order low-pass, zero-order hold: y = b0 u(k-1) - a0 y(k-1) */
#define FOC_SPEED_LPF_B0 (53299563)    /* b0 = 1 + a0 = 0.024821, Q31 */
#define FOC_SPEED_LPF_A0 (-2094184085) /* a0 = -exp(-2 pi 80 Ts) = -0.97521, Q31 */

/* PI controllers */
/* Speed loop on w' = 70 iq (J = 2e-5): 25 Hz, zeta 0.9 */
#define FOC_SPEED_KP (1084261810) /* 4.039 pu/pu, Q28 */
#define FOC_SPEED_KP_SHIFT (28U)
#define FOC_SPEED_KI_TS (37847896)   /* 352.5 /s times Ts, Q31 */
#define FOC_IQ_REF_LIMIT (858993459) /* 0.4 pu = 8 A */

/* d/q current loops, technical optimum with Ta = 1.5 Ts: Kp = L / (2 Ta) I_B / V_B, Ki = Kp R / L */
#define FOC_CURRENT_KP (1118479277) /* 2.0833 pu/pu, Q29 */
#define FOC_CURRENT_KP_SHIFT (29U)
#define FOC_CURRENT_KI_TS (134217728) /* 1250 /s times Ts = 0.0625, Q31 */

/* Decoupling and voltage limit */
/* Cross-coupling: vd -= k w iq, vq += k w id */
#define FOC_K_DECOUPLE_L (1610612736)   /* p W_B L I_B / V_B = 0.75, Q31 */
#define FOC_K_DECOUPLE_PSI (1127428915) /* p W_B psi / V_B = 0.525, Q31; back-EMF: vq += k w */
/* vmax = k vdc, and duty = 1/2 + k m */
#define FOC_K_VOLTAGE_CIRCLE (1177858274) /* 0.95 / sqrt(3) = 0.54848, Q31 */

/* Modulation */
#define FOC_K_SQRT3_HALF (1859774526) /* sqrt(3) / 2 = 0.86603, Q31 */
#define FOC_DUTY_HALF (1073741824)    /* 0.5, Q31 */
#define FOC_DUTY_MAX (2147481501)     /* 0.999999, strictly below 1.0f after conversion to float */

/* Protection */
#define FOC_I_TRIP (1288490189) /* 0.6 pu = 12 A on |(id, iq)| */

#endif /* FOC_TUNING_H */
