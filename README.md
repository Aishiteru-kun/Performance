# Performance — low-level performance microbenchmarks

A collection of classic "trivial fix — multiple-times speedup" examples. The common
pattern: the bottleneck is almost never the number of lines of code, but how the CPU
serves memory access (cache, lines, locality) and how many cycles specific
instructions cost (`div`/`sqrt`/`pow` vs `add`/`mul`/`shift`).

## Timer library

[`include/Timer.h`](include/Timer.h) — a tiny header-only library:

- **`perf::ScopedTimer`** — an RAII timer: it records the start in its **constructor**
  and computes and prints the elapsed time in its **destructor**. Just create an
  object at the top of a block — the measurement prints itself when the block closes.

  ```cpp
  {
      perf::ScopedTimer t("my block");
      ... code ...
  } // prints "[my block] 12.345 ms" here
  ```

- **`perf::DoNotOptimize(x)` / `perf::ClobberMemory()`** — barriers against the
  optimizer. Without them `-O2` simply discards "useless" loops whose results are
  never consumed, and every measurement reads ~0 ns (the same mechanism Google
  Benchmark uses).

## Layout

```
include/Timer.h            timer library
examples/NN_*.cpp          one technique per file, each built as its own .exe
main.cpp                   index (prints the list of examples)
Automation/automation.py   build engine (clean / generate / build / clang_format / test / run)
Automation/build.bat       thin wrapper that drives automation.py through Python
*.bat                      root shortcuts (build_release, build_debug, ...)
```

Each example measures a **slow vs fast** version with the same timer and prints the
speedup.

## Build and run

The automation needs **Python** and **Clang** on `PATH`; Ninja is located
automatically (`PATH`, then the copy bundled with Visual Studio). Run the root
shortcuts:

```bat
build_release.bat            :: configure + build (Release) -> build\bin\Release
build_debug.bat              :: configure + build (Debug)
generate_project_files.bat   :: configure only (Release)
run.bat [Release|Debug]      :: run every benchmark
clean.bat                    :: remove the build directory
format_all_files.bat         :: run clang-format over include/ and examples/
```

Each shortcut calls `Automation\build.bat <action> [config]`, which runs
`Automation\automation.py`. You can call it directly too, e.g.
`Automation\build.bat test Release` to run the benchmarks through `ctest`.

Or invoke CMake directly:

```powershell
$ninja = "C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\ninja.exe"
cmake -S . -B build -G "Ninja Multi-Config" -DCMAKE_MAKE_PROGRAM="$ninja" -DCMAKE_CXX_COMPILER=clang++
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

> The measurements only make sense on optimized code (`Release` / `-O2`). Do **not**
> enable `-ffast-math` — otherwise the effects of #6 and #15 disappear, because the
> compiler applies them itself.

## Results (clang 19, -O2, single run; numbers depend on the hardware)

| #  | Technique                           | Speedup   |
|----|-------------------------------------|-----------|
| 1  | Branch prediction (sorted)          | ~6.9x     |
| 2  | Cache locality (loop order)         | ~49x      |
| 3  | Matrix multiply ikj                 | ~8x       |
| 4  | False sharing                       | ~4.3x     |
| 5  | Denormals (FTZ/DAZ)                 | ~62x      |
| 6  | Division → reciprocal multiply      | ~2.5x     |
| 7  | Distance → DistSquared              | ~2.1x     |
| 8  | Schlemiel (strlen in a loop)        | ~10000x+  |
| 9  | Int div/mod → shift/mask            | ~12x      |
| 10 | SoA instead of AoS                  | ~3.1x     |
| 11 | Allocation in a hot loop            | ~5.3x     |
| 12 | vector reserve                      | ~3x       |
| 13 | Branchless (cmov)                   | ~17x      |
| 14 | `std::endl` → `'\n'`                | ~11x      |
| 15 | `pow(x,2)` → `x*x`                  | ~19x      |

## Important caveats

Modern compilers apply several of these techniques **themselves** at `-O2`, so a
"naive" benchmark would show ×1.0. In the affected files the effect has to be exposed
honestly:

- **#1, #13** — the `if` becomes a branchless `cmov` on its own; to see the cost of a
  real branch the hot function is marked `[[clang::optnone]]`.
- **#6, #7** — on large arrays everything becomes memory-bound and `div`/`sqrt` are
  "hidden"; the arrays are shrunk to be cache-resident so the instruction itself is
  measured. For #7 vectorization is also disabled (`vsqrtps` hides the scalar cost).
- **#8** — LICM hoists `strlen` (or a custom function) out of the loop even when it is
  `noinline`; a volatile side effect is added so the call cannot be hoisted.
- **#9, #15** — for a constant divisor/exponent the compiler does the shift/multiply
  itself; so the divisor and exponent are made `volatile` (unknown at compile time).

Takeaway: build intuition around "where the data lives and how many cycles an
operation costs", not around asymptotic complexity.
