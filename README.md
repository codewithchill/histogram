# **C17 Implementation**

**Author**: **`Swarnadeep Paul`**

**Version**: **`0.1.0`**

## Build Status
<!-- CI-STATUS:START -->
| OS | Compile | Smoke Test | Overall |
|---|---|---|---|
| **Linux** | ![Pass](https://img.shields.io/badge/pass-2ea44f?style=flat-square) | ![Pass](https://img.shields.io/badge/pass-2ea44f?style=flat-square) | [![Pass](https://img.shields.io/badge/pass-2ea44f?style=flat-square)](https://github.com/codewithchill/histogram/actions/runs/47630779994) |
| **macOS** | ![Fail](https://img.shields.io/badge/fail-cb2431?style=flat-square) | ![Skipped](https://img.shields.io/badge/skipped-lightgrey?style=flat-square) | [![Fail](https://img.shields.io/badge/fail-cb2431?style=flat-square)](https://github.com/codewithchill/histogram/actions/runs/47630779994) |
| **Windows** | ![Fail](https://img.shields.io/badge/fail-cb2431?style=flat-square) | ![Skipped](https://img.shields.io/badge/skipped-lightgrey?style=flat-square) | [![Fail](https://img.shields.io/badge/fail-cb2431?style=flat-square)](https://github.com/codewithchill/histogram/actions/runs/47630779994) |
| **FreeBSD** | ![Fail](https://img.shields.io/badge/fail-cb2431?style=flat-square) | ![Skipped](https://img.shields.io/badge/skipped-lightgrey?style=flat-square) | [![Fail](https://img.shields.io/badge/fail-cb2431?style=flat-square)](https://github.com/codewithchill/histogram/actions/runs/47630779994) |
| **OpenBSD** | ![Fail](https://img.shields.io/badge/fail-cb2431?style=flat-square) | ![Skipped](https://img.shields.io/badge/skipped-lightgrey?style=flat-square) | [![Fail](https://img.shields.io/badge/fail-cb2431?style=flat-square)](https://github.com/codewithchill/histogram/actions/runs/47630779994) |

*Last updated: 2026-12-06 09:01 UTC ([view run](https://github.com/codewithchill/histogram/actions/runs/47630779994))*
<!-- CI-STATUS:END -->

## Current Compilation in Ubuntu: 

```bash
cmake -S . -B build/
cmake --build build/
./build/app
```

```bash
# While development
find ./src/ ./include/ -type f \( -name '*.c' -o -name '*.h' \) | entr -cc bash -c "cmake -S . -B build && cmake --build build/ && ./build/app"
```
