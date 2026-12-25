/*
 * main.c
 *
 * Copyright (c) 2022-2026 Ogelop AB
 * SPDX-License-Identifier: MIT
 *
 * Created on: Jun 21, 2022
 *     Author: Niclas Wahllöf
 *
 * Reads one integer at a time from stdin and prints the adjusted value.
 */

#include <inttypes.h>
#include <stdio.h>
#include "pidc.h"

int main(void) {
  int32_t value;
  int result;

  while ((result = scanf("%" SCNd32, &value)) == 1) {
    printf("%" PRId32 "\n", pidc_adjust(value));
  }

  if (result == 0) {
    fprintf(stderr, "pidctest: the input is not an integer\n");
    return 1;
  }
  return 0;
}
