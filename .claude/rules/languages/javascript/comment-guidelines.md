---
paths:
  - "**/*.js"
---

# JavaScript comments

On top of `.claude/rules/comment-guidelines.md`.

- JSDoc `/** */` for the file header and every declaration; `//` only for comments inside function bodies.
- Prefer splitting a long docstring into a multiline block over one long line. The tooling accepts both.
- Leave a blank line after the file header, so it isn't read as the first declaration's docstring. `require()` lines need none.
- Annotate function parameters and return types wherever possible, in JSDoc tags, which `tsc` checks. Add a description to a
  tag only when the name and type don't say enough.
- Use `{@link name}` to reference another docstring.
