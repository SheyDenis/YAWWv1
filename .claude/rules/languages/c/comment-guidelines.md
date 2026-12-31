---
paths:
  - "**/*.{c,h}"
---

# C comments

On top of `.claude/rules/comment-guidelines.md`.

- Docstrings use Doxygen: `///` lines with `@` commands, never `/** */` or `\` commands.
- Start with `/// @brief`. Longer docstrings continue on `///` lines, with an empty `///` line after the brief.
- Enumerators and struct members are documented too, and may use a trailing `///< @brief ...`.
- Add `@param` and `@return` only when they say something the name and type don't.
- Use `@copydoc name` to reference another docstring. Document a function once, at its declaration in the header.
- Plain `//` is for comments inside function bodies and after `#endif`.

The file header comes first. `@author` is the address of `git config --global user.email`, and `@date` is the creation date with a
Holocene year (`12026` for 2026):

```c
/// @file
/// @author <email>
/// @brief The temperature and wind units, and their names.
/// @date 12026-12-26
```
