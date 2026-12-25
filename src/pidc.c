/*
 * pidc.c
 *
 * Copyright (c) 2022-2026 Ogelop AB
 * SPDX-License-Identifier: MIT
 *
 * Created on: Jun 21, 2022
 *     Author: Niclas Wahllöf
 *
 */

#include <math.h>
#include "pidc.h"

static double clamp(double value, double min, double max) {
  if (value < min) return min;
  if (value > max) return max;
  return value;
}

void pidc_reset(pidc_t *pid) {
  pid->output = 0.0;
  pid->integral = 0.0;
  pid->prev_err = 0.0;
  pid->started = false;
}

void pidc_init(pidc_t *pid) {
  pid->K = 0.2;
  pid->Ti = 320.0;
  pid->Td = 1.0;
  pid->Ts = 1.0;
  pid->integral_max = INT32_MAX;
  pid->out_min = INT32_MIN;
  pid->out_max = INT32_MAX;
  pidc_reset(pid);
}

int32_t pidc_update(pidc_t *pid, int32_t value) {
  // Start from the first value instead of from 0
  if (!pid->started) {
    pid->output = value;
    pid->started = true;
  }

  // The error is the previous output compared with the new input
  double err = pid->output - value;

  if (pid->Ti > 0.0) {
    pid->integral += pid->Ts / pid->Ti * err;
    pid->integral = clamp(pid->integral, -pid->integral_max, pid->integral_max);
  }
  double derivative = pid->Td / pid->Ts * (err - pid->prev_err);
  pid->prev_err = err;

  pid->output = clamp(value + pid->K * (err + pid->integral + derivative),
                      pid->out_min, pid->out_max);
  return (int32_t)llround(pid->output);
}

int32_t pidc_adjust(int32_t value) {
  static pidc_t pid;
  static bool initialized = false;

  if (!initialized) {
    pidc_init(&pid);
    initialized = true;
  }
  return pidc_update(&pid, value);
}
