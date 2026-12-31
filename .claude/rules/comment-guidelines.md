# Comments

These apply to every file that can hold comments. Language specifics are in `.claude/rules/languages/`.

- Be concise, but descriptive enough to be understood on its own.
- No usage examples unless there is a good reason, such as a non-obvious call order or format.
- When a docstring would describe something documented elsewhere, reference that docstring instead of repeating it.

A docstring is required for:

- Every file: a header that states its intention.
- Every class, struct, enum, union, typedef and similar type.
- Every function and method, including private, static and nested ones.
- Every constant: constant variables, macros and other definitions.
