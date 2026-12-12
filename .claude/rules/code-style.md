---
paths:
  - "src/**/*.{cpp,h}"
  - "lib/**/*.{cpp,h}"
  - "include/**/*.h"
  - "test/**/*.cpp"
---
# Code style
- C++11 only.
- Types in `PascalCase`, functions and variables in `camelCase`, constants `kName`,
  private members end with `_`.
- `#pragma once` in headers. 2-space indent, lines up to 90 characters.
- No magic pin numbers or thresholds: put them in `include/Settings.h`.
- `lib/core/` must not include Arduino or any hardware library.
- Keep `App::loop()` responsive so that `q` and the BACK button keep working.
- One module per `.h`/`.cpp` pair.
- Comments in English only, including new and edited code.
- Embedded C style on top of C++11 (Arduino framework):
  - use fixed-width types (`uint8_t`, `uint32_t`);
  - no dynamic allocation, exceptions, RTTI or STL containers;
  - no `String` in new code, use `char` buffers;
  - use `const`/`constexpr` instead of `#define` for constants;
  - every wait on hardware must have a timeout.