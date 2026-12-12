# Test results for the separate simple C++ folder

Tested on 12 December 2026.

Result: **PASS**.

- Created this folder separately from `Algorithms_CPP`.
- Verified that all 25 copied C++ sources match the originals by SHA-256.
- Built all 25 executables from the copied sources into this folder's initially empty `bin` directory.
- Compiler options: `-std=c++11 -O2 -Wall -Wextra -pedantic -static`.
- Build failures: **0**. Compiler warnings: **0**.
- Ran every program with its supplied sample input: **25/25 passed**.
- Ran deterministic algorithm and input-validation checks against the executables in this folder: **681 assertions passed**.

The optimization checks compare small knapsack, TSP, clique, and vertex-cover instances with exhaustive answers. Graph checks cover shortest paths, disconnected vertices, negative cycles, SCCs, topological cycles, and biconnected components. The detailed coverage is in [VALIDATION.md](VALIDATION.md).

## Files

- `src`: 25 standalone C++ files using `stdio.h`.
- `bin`: 25 freshly built Windows executables.
- `samples`: matching sample input files.
- [BUILD_LOG.txt](BUILD_LOG.txt): compilation results.
- [TEST_LOG.txt](TEST_LOG.txt): automated assertion result.
- [SAMPLE_OUTPUTS.txt](SAMPLE_OUTPUTS.txt): output from all 25 sample runs.
- [README.md](README.md): algorithm index, limits, and instructions.

To run all sample cases again, open PowerShell in this folder and run:

```powershell
powershell -ExecutionPolicy Bypass -File .\run_all.ps1
```

These checks cover small test instances and documented models. Fixed-array limits and exponential search costs still apply.
