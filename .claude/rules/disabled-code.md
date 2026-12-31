# Disabled code

Don't comment out code that shouldn't run yet. Disable it with the language's construct, with a comment explaining why it
isn't used yet:

- C: `if (false) {...}`, or `#if 0` where a statement can't go, such as around a whole function or declaration. Prefer
  `if (false)`, as the compiler still checks its contents.
- JavaScript: `if (false) {...}`
- Python: `if False:`
- Shell: `if false; then ... fi`
- CMake: `if(FALSE) ... endif()`

Commenting out is fine only for code that won't compile (or parse), with a comment explaining what fails and what needs to
be fixed.
