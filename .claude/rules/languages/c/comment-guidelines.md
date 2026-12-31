---
paths:
  - "**/*.{c,h}"
---

# C comments

On top of `.claude/rules/comment-guidelines.md`.

- Docstrings use Doxygen with `@` commands, not `\` ones. Prefer `///` for a single line and a `/** */` block for several.
  The tooling accepts both.
- Start with `@brief`, with an empty comment line between it and any further text.
- A macro's docstring goes directly above its `#define`, inside any `#ifndef` guard.
- Enumerators and struct members are documented too, and may use a trailing `///< @brief ...`.
- Add `@param` and `@return` only when they say something the name and type don't.
- Use `@copydoc name` to reference another docstring. Document a function once, at its declaration in the header.
- Plain `//` is for comments inside function bodies and after `#endif`.

The file header comes first and is always a `/** */` block. `@author` is the address of `git config --global user.email`, and
`@date` is the creation date with a Holocene year (`12026` for 2026):

```c
/**
 * @file units.h
 * @author <email>
 * @brief The temperature and wind units, and their names.
 * @date 12026-12-26
 *
 */
```
