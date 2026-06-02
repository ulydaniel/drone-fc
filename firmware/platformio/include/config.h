#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

/*
 * Flight controller tunables.
 * Optional: create include/config.local.h (gitignored) with #define overrides.
 */

#if __has_include("config.local.h")
#include "config.local.h"
#endif

#ifndef ESC_MIN
#define ESC_MIN 1000
#endif

#ifndef ESC_MAX
#define ESC_MAX 2000
#endif

#ifndef COMP_ALPHA
#define COMP_ALPHA 0.98f
#endif

#ifndef FAILSAFE_TIMEOUT_MS
#define FAILSAFE_TIMEOUT_MS 200u
#endif

#endif
