
# Getting Started with Flix

Welcome to **Flix**, a low-level, general-purpose programming language developed by Neptune Corporation.

Flix is inspired by assembly language while simplifying low-level programming. It provides its own interpreter and native compiler, allowing you to execute Flix programs or compile them into native executables.

This guide will help you get started with Flix v0.2.0.

## 1. Requirements

To build Flix from source, you need:

- CMake 3.16 or newer
- A C++17-compatible compiler
- Git (if cloning the repository)

You do not need an external C++ compiler to compile programs using the Flix native compiler.

## 2. Getting Flix

Clone the repository:

```bash
git clone https://github.com/RealAnomalyGames/Flix.git
cd Flix
```

Alternatively, download the source code from the repository.

## 3. Building Flix

Open a terminal in the Flix repository directory.

Configure the project:

```bash
cmake -S . -B build
```

Build Flix:

```bash
cmake --build build --config Release
```

The build produces the Flix interpreter and compiler.

On Windows, the executables are typically located in:

```text
build/Release/
```

On Linux, they are typically located in:

```text
build/
```

## 4. Your First Flix Program

Create a file named `hello.flix`.

Flix source files use the `.flix` extension.

Write the following program:

```flix
_start:
	outln "Hello, World!"
	exit 0
```

Let's understand the program.

| Instruction | Description |
|---|---|
| `_start:` | Defines the program entry point. |
| `outln` | Prints text followed by a newline. |
| `exit 0` | Ends the program successfully. |

The tab indentation keeps instructions organized beneath the program entry point.

## 5. Running a Flix Program

You can execute a `.flix` file using the Flix interpreter.

On Windows, from the repository directory:

```powershell
.\build\Release\flix.exe hello.flix
```

On Linux, the equivalent command is typically:

```bash
./build/flix hello.flix
```

The expected output is:

```text
Hello, World!
```

## 6. Compiling a Flix Program

Flix also supports native compilation.

Use `flixc` to compile a source file into a native executable.

Windows example:

```powershell
.\build\Release\flixc.exe hello.flix -o build/Hello.exe
```

Linux example:

```bash
./build/flixc hello.flix -o build/Hello
```

The generated executable can run independently of the Flix interpreter.

Flix currently supports:

- Windows x64 PE executables.
- Linux x64 ELF executables.

## 7. Understanding Flix Program Structure

A Flix program uses `_start:` as its entry point.

An optional `_data:` section can be placed before `_start:` to declare global variables.

A typical organized program looks like this:

```flix
_data:
	int global_score, 100
	str game_name, "Flix"

_start:
	int local_score, 50

	outln game_name
	outln global_score
	outln local_score

	exit 0
```

Notice the tab indentation after both section headers.

- `_data:` contains global variable declarations.
- `_start:` contains executable instructions and local variable declarations.

Global variables can be accessed and reassigned throughout the program.

## 8. Your First Variables

Flix supports four variable types:

| Type | Description |
|---|---|
| `int` | Integer values |
| `float` | Floating-point values |
| `str` | String values |
| `bool` | Boolean values |

Example:

```flix
_start:
	int score, 100
	float speed, 4.5
	str player_name, "Player"
	bool is_ready, true

	outln score
	outln speed
	outln player_name
	outln is_ready

	exit 0
```

Variables can also be reassigned:

```flix
_start:
	int score, 100
	int score, 250

	outln score

	exit 0
```

The output will be:

```text
250
```

## 9. Comments

Comments begin with a semicolon (`;`).

```flix
; This is a comment

_start:
	; Print a greeting
	outln "Welcome to Flix!"

	exit 0
```

Comments are ignored during program execution.

## 10. Where to Go Next

After completing this guide, continue with the following resources:

- [Language Reference](language-reference.md)
- [Lesson 1: Your First Program](lessons/01-your-first-program.md)
- [Lesson 2: Output](lessons/02-output.md)
- [Lesson 3: Variables](lessons/03-variables.md)

## About Flix

Flix is developed by **Neptune Corporation™**.

For source code, releases, and updates, visit the Flix GitHub repository:

https://github.com/RealAnomalyGames/Flix
