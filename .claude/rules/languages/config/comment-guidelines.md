---
paths:
  - "**/*.{toml,yaml,yml}"
---

# TOML and YAML comments

On top of `.claude/rules/comment-guidelines.md`.

- No file header, unless the file's purpose isn't obvious.
- Comment on the line above a key or table when its purpose or value isn't obvious, such as why a version is pinned or where
  a value is copied from.
- Every task in `tool.poe.tasks` has a `help`, which documents it.
- Generated files, such as `uv.lock`, are exempt.
