/*
 * pidc.h
 *
 * Copyright (c) 2022-2026 Ogelop AB
 * SPDX-License-Identifier: MIT
 *
 * Created on: Jun 21, 2022
 *     Author: Niclas Wahllöf
 *
 * A small PID based tracking filter.
 *
 * There is no external setpoint. The previous output is compared with each
 * new input, and the PID terms decide how the output follows the input.
 */

#ifndef PIDC_H
#define PIDC_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
  // Settings, may be changed after pidc_init()
  double K;             // Gain
  double Ti;            // Integral time, 0 turns the integral part off
  double Td;            // Derivative time, 0 turns the derivative part off
  double Ts;            // Sample time, must be larger than 0
  double integral_max;  // The integral part is kept within +/- this value
  double out_min;       // Lowest output
  double out_max;       // Highest output

  // State, handled by pidc_update()
  double output;
  double integral;
  double prev_err;
  bool started;
} pidc_t;

// Set default settings and clear the state.
extern void pidc_init(pidc_t *pid);

// Clear the state but keep the settings.
extern void pidc_reset(pidc_t *pid);

// Feed one input value and get the adjusted value back.
// The first value after init or reset is returned as it is, within the limits.
extern int32_t pidc_update(pidc_t *pid, int32_t value);

// Same as pidc_update() with one shared controller and default settings.
// Not thread safe, use pidc_update() with separate controllers for that.
extern int32_t pidc_adjust(int32_t value);

#endif /* PIDC_H */
