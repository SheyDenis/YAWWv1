---
paths:
  - "**/*.js"
---

# JavaScript comments

On top of `.claude/rules/comment-guidelines.md`.

- JSDoc `/** */` for the file header and every declaration; `//` only for comments inside function bodies.
- Leave a blank line after the file header, so it isn't read as the first declaration's docstring. `require()` lines need none.
- Types go in the JSDoc tags, which `tsc` checks. Add a description to a tag only when the name and type don't say enough.
- Use `{@link name}` to reference another docstring.
