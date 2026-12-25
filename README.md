# pidc

A small PID based tracking filter in C. Feed it one integer at a time and get
back an adjusted value that follows the input.

There is no external setpoint. The previous output is compared with each new
input, and the PID terms decide how the output follows it.

## Build and test

    make
    make test

Try it from the command line:

    printf '1000\n2000\n2000\n2000\n' | ./bin/pidctest

## Use it in your own code

Add `inc/pidc.h` and `src/pidc.c` to your project and link with `-lm`.

```c
#include "pidc.h"

pidc_t pid;
pidc_init(&pid);      // default settings
pid.Td = 0.5;         // change a setting if you want to
int32_t out = pidc_update(&pid, 1000);
```

`pidc_adjust(value)` does the same with one shared controller and default
settings.

| Setting | Default | Meaning |
|---|---|---|
| `K` | 0.2 | Gain |
| `Ti` | 320 | Integral time, 0 turns the integral part off |
| `Td` | 1.0 | Derivative time, 0 turns the derivative part off |
| `Ts` | 1.0 | Sample time, must be larger than 0 |
| `integral_max` | `INT32_MAX` | Limit for the integral part |
| `out_min`, `out_max` | `int32_t` range | Limits for the output |

## License

MIT, see [LICENSE](LICENSE).
