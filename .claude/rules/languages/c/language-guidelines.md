---
paths:
  - "**/*.{c,h}"
---

# Increment and decrement

When the value of an increment or decrement isn't used, prefer the prefix form: `++i`/`--i`, not `i++`/`i--`.

For example, write `for (size_t i = 0; i < VALUE_COUNT; ++i)`, not `for (size_t i = 0; i < VALUE_COUNT; i++)`.
