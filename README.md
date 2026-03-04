# cpp-systems-playground

A hands-on playground for exploring **C++ systems programming topics** such as:

- concurrency and synchronization
- performance experiments
- debugging and sanitizers
- low-level behavior of C++ code

This repository is used to experiment with ideas and small building blocks that are commonly used in real-world systems programming.

Status: **work in progress**

---

# Requirements

Recommended environment:

- Linux (tested on **Ubuntu**)
- **CMake >= 3.16**
- **Ninja build system**
- **Git**

Compiler:

- **GCC (g++) >= 15.2.0**
- C++ standard: **C++23**

Tested with:

- GCC 15.2.0
- Ubuntu

---

# Installing dependencies (Ubuntu)

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build git gdb clang
```

## Quick cheat sheet

First time (or after changing CMake options):
```bash
cmake -S . -B build -G Ninja
```

Rebuild:
```bash
cmake --build build
```

Build with AddressSanitizer:
```bash
cmake -S . -B build -G Ninja -DSANITIZE=address
```

Build with ThreadSanitizer:
```bash
cmake -S . -B build -G Ninja -DSANITIZE=thread
```
