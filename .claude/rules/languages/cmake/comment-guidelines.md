---
paths:
  - "**/{CMakeLists.txt,*.cmake}"
---

# CMake comments

On top of `.claude/rules/comment-guidelines.md`.

- `#` comments only, no Doxygen. The file header is a `#` block at the top.
- A `#` block directly above each `FUNCTION`/`MACRO`: its purpose, then a `Parameters:` list if it takes any, as in
  `cmake/compiler-utils.cmake`.
