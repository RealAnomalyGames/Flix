
# Flix Programming Language

<p align="center">
  <img src="assets/flix_logo.png" alt="Flix Programming Language Logo" width="220">
</p>

<p align="center">
  A low-level, general-purpose programming language developed by Neptune Corporation.
</p>

Flix is inspired by assembly language, providing a simplified approach to low-level programming without requiring programmers to directly manage CPU registers or architecture-specific instructions.

Flix is designed to make low-level programming more accessible while retaining control over program execution.

## Features

- Assembly-inspired syntax
- Hardware-independent language design
- General-purpose programming
- Built-in interpreter
- Native compilation
- Windows x64 PE executable generation
- Linux x64 ELF executable generation
- Global and local variables
- Integer, floating-point, string, and Boolean data types
- Variable initialization and reassignment
- Variable output
- Empty values using `nil`

## Applications

Flix includes two primary tools:

- `flix` — Flix Interpreter
- `flixc` — Flix Compiler

### Flix Interpreter

The Flix interpreter executes `.flix` source files directly.

### Flix Compiler

The Flix compiler translates Flix programs into native executables.

Supported compilation targets:

- Windows x64
- Linux x64

Native compilation does not require an external C++ compiler.

## Language Overview

### Program Entry Point

Every Flix program begins execution at `_start:`.

```flix
_start:
    outln "Hello, World!"
    exit 0
```

### Output

Flix provides two output instructions:

- `out` — Prints text without a newline.
- `outln` — Prints text with a newline.

```flix
_start:
    out "Hello "
    outln "World!"
    exit 0
```

### Variables

Flix supports four variable types:

| Type | Description |
|---|---|
| `int` | Integer values |
| `float` | Floating-point values |
| `str` | String values |
| `bool` | Boolean values |

Variables are initialized using their type, name, and value.

```flix
_start:
    int score, 100
    float speed, 4.5
    str player_name, "Player"
    bool is_ready, true

    outln score
    outln player_name

    exit 0
```

### Global Variables

Global variables are declared inside the optional `_data:` section, which must appear before `_start:`.

```flix
_data:
    int global_score, 100
    str game_name, "Flix"

_start:
    outln game_name
    outln global_score

    exit 0
```

Global variables can be accessed and reassigned throughout the program.

### Local Variables

Variables declared inside `_start:` are local variables.

```flix
_start:
    int local_score, 50

    outln local_score

    exit 0
```

### Variable Assignment

Variables can be reassigned by declaring their type and name again with a new value.

```flix
_start:
    int score, 100
    int score, 250

    outln score

    exit 0
```

The variable retains its original type when reassigned.

### Empty Values

The `nil` keyword represents an empty value.

```flix
_start:
    str player_name, nil

    outln player_name

    exit 0
```

## Exit Statuses

Flix supports two exit statuses:

- `exit 0` — Successful program termination.
- `exit 1` — Program termination with an error status.

## Comments

Comments begin with a semicolon (`;`).

```flix
; This is a comment

_start:
    outln "Hello!"
    exit 0
```

## Requirements

To build Flix from source:

- CMake 3.16 or newer
- C++17-compatible compiler

An external C++ compiler is required to build Flix itself, but not to compile Flix programs using the native compiler.

## Building

Configure the project:

```bash
cmake -S . -B build
```

Build the project:

```bash
cmake --build build --config Release
```

## Examples

Example Flix programs can be found in the `examples/` directory.

## Learning Resources

Flix learning materials are available in the `docs/` directory.

Start with:

- Getting Started
- Language Reference
- Interactive Lessons

These resources introduce Flix syntax, program structure, output, variables, and other language features.

## Version

**Current Version:** 0.2.0

## Developer

**Neptune Corporation™**

