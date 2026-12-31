# Comments

These apply to every file that can hold comments. Language specifics are in `.claude/rules/languages/`.

- Be concise, but descriptive enough to be understood on its own.
- No usage examples unless there is a good reason, such as a non-obvious call order or format.
- When a docstring would describe something documented elsewhere, reference that docstring instead of repeating it.

A docstring is required for:

- Every source file and script: a header that states its intention. Files whose purpose is obvious, such as tool configs
  (`pyproject.toml`, `conanfile.txt`, `.clang-tidy`), need none.
- Every class, struct, enum, union, typedef and similar type.
- Every function and method, including private, static and nested ones.
- Every constant: constant variables, macros and other definitions.
