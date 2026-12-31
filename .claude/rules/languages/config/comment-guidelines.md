---
paths:
  - "**/*.{toml,yaml,yml}"
---

# TOML and YAML comments

On top of `.claude/rules/comment-guidelines.md`.

- The file header is a `#` block at the top (after `---` in YAML).
- Comment on the line above a key or table when its purpose isn't obvious.
- Generated files, such as `uv.lock`, are exempt.
