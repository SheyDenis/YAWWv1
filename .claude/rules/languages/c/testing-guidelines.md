---
paths:
  - "unittests/**"
---

# SDK mocks

`unittests/fakes/pebble.h` includes the SDK's real `pebble.h`, and `unittests/fakes/pebble.c` mocks its functions.

- Don't redeclare the SDK's types, constants or prototypes. Define only the structs it leaves opaque, such as `Layer`.
- Mock only the functions the SDK declares, and behave as its `pebble.h` documents them, including return values that no
  caller reads yet.
