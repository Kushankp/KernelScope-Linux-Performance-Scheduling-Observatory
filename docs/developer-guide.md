# Developer Guide

## Prerequisites

- CMake 3.24 or newer
- C++20 compiler
- Git
- Python 3.12 for future dashboard and reporting work

Dependencies are resolved by CMake using `FetchContent`:

- CLI11
- spdlog
- GoogleTest

## Local Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Python Dashboard Tests

```bash
cd python/dashboard
python3 -m pip install -e '.[dev]'
python3 -m pytest
```

## Formatting

```bash
find include src tests -name '*.h' -o -name '*.cpp' | xargs clang-format -i
```

## Static Analysis

```bash
cmake -S . -B build-tidy -DCMAKE_CXX_CLANG_TIDY=clang-tidy
cmake --build build-tidy --parallel
```

## Design Notes

- Prefer narrow interfaces over large manager objects.
- Keep parsing logic local to collectors and publish normalized core structs.
- Return `Result<T>` for expected runtime environment failures.
- Use exceptions only for programmer errors or standard library failures that cannot be recovered locally.
- Keep command handlers thin; domain behavior belongs in libraries.
- Prefer deterministic fixtures over live-kernel dependencies in tests.
