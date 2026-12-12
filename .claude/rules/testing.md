---
paths:
  - "lib/core/**"
  - "test/**"
---
# Testing
- Unity tests live in `test/test_analyzer/`. They must run both on PC and on ESP32.
- Every change in `lib/core/` needs a test, including a failure case.
- Register each new test with `RUN_TEST` inside `runAll()`.
- Run `pio test -e native` before reporting a task as done. If it cannot run, say so.
- Unit tests do not verify wiring. Hardware changes need a manual check: probe mode `d`
  with a jumper, then `h a5` with a multimeter.
