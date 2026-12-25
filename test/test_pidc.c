/*
 * test_pidc.c
 *
 * Copyright (c) 2026 Ogelop AB
 * SPDX-License-Identifier: MIT
 */

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include "pidc.h"

static int failed = 0;

static void check(int ok, const char *name) {
  printf("%s %s\n", ok ? "ok  " : "FAIL", name);
  if (!ok) failed++;
}

int main(void) {
  pidc_t a, b;
  int32_t v = 0, max = 0;

  pidc_init(&a);
  check(pidc_update(&a, 1000) == 1000, "starts from the first value");
  for (int i = 0; i < 50; i++) v = pidc_update(&a, 1000);
  check(v == 1000, "constant input gives constant output");

  for (int i = 0; i < 100; i++) {
    v = pidc_update(&a, 2000);
    if (v > max) max = v;
  }
  check(abs(v - 2000) <= 5, "settles after a step");
  check(max <= 2120, "small overshoot after a step");
  check(a.integral != 0.0, "integral part is kept between calls");

  pidc_init(&b);
  check(pidc_update(&b, -7) == -7, "controllers are independent");
  pidc_reset(&a);
  check(pidc_update(&a, 5) == 5, "reset clears the state");

  pidc_init(&a);
  a.Td = 0.0;
  a.Ti = 0.0;
  pidc_update(&a, 0);
  check(pidc_update(&a, 2) == 2, "rounds to nearest (1.6 to 2)");

  pidc_init(&a);
  a.integral_max = 1.0;
  pidc_update(&a, 0);
  for (int i = 0; i < 1000; i++) pidc_update(&a, i * 1000);
  check(a.integral >= -1.0 && a.integral <= 1.0, "integral part is limited");

  pidc_init(&a);
  a.out_max = 100;
  check(pidc_update(&a, 500) == 100, "output is limited");

  pidc_init(&a);
  for (int i = 0; i < 1000; i++) v = pidc_update(&a, i % 2 ? INT32_MAX : INT32_MIN);
  check(v <= INT32_MAX, "survives extreme input");

  return failed ? 1 : 0;
}
