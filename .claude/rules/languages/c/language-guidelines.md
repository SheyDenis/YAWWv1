---
paths:
  - "**/*.{c,h}"
---

# Increment and decrement

When the value of an increment or decrement isn't used, prefer the prefix form: `++i`/`--i`, not `i++`/`i--`.

For example, write `for (size_t i = 0; i < VALUE_COUNT; ++i)`, not `for (size_t i = 0; i < VALUE_COUNT; i++)`.

# Switches over enums

We build with `-Werror=switch`. A `default` label is fine when it makes sense, such as when one branch covers all the remaining
values, and then not every enumerator needs its own `case`. Without a `default`, handle every enumerator.

When every case returns, still handle a value outside the enum after the `switch`, and always log it with `LOG_ERROR()`:

- In an `x_to_string()` used only for logging, return `"UNKNOWN"`.
- Elsewhere, return a default value when there is an obvious one.
- When the value affects functionality and there is no obvious default, shut the watchface down gracefully with
  `window_stack_pop_all(false)`, and return without doing anything else. Don't use `abort()`: it doesn't link on the watch.

Don't use `__builtin_unreachable()`. Validate values from outside (persisted storage, phone messages) before they become an
enum.

# Includes

Include the project's own headers by their full path from `src/c/`, never by a relative one, even for a header in the same
directory. For example, `src/c/ui/date-layer.c` writes `#include "ui/date-layer.h"`, not `#include "date-layer.h"`, and
`#include "settings.h"`, not `#include "../settings.h"`.

# Struct initializers

Initialize structs with designated initializers: `{.key = key, .length = 1}`, not `{key, 1}`. This includes compound literals and the elements of arrays of structs. The SDK's own constructor macros, such as `GRect(x, y, w, h)`, are fine.

# File names

Name files in kebab-case: `calendar-layer.c`, `test-main-window.c`. The `file-name-c` pre-commit hook checks this.

# Logging

Log with the `LOG_*()` macros from `logging.h`, never with `APP_LOG()`, `app_log()` or `printf()` directly.

# Unused variables

To silence a warning or error about an unused variable or parameter, use `MAYBE_UNUSED()` from `utils/attributes.h`, never a
bare `(void)x;`. This applies to the unit tests and their fakes too.
