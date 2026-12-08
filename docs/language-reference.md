
# Flix Language Reference

**Language Version:** 0.2.0  
**Developer:** Neptune Corporation™

This document describes the syntax and language features currently available in Flix.

Flix is a low-level, general-purpose programming language inspired by assembly language.

## 1. Program Structure

Every Flix program must contain an `_start:` entry point.

The `_data:` section is optional and must appear before `_start:`.

### Basic structure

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

### Section descriptions

| Section | Description |
|---|---|
| `_data:` | Declares global variables. |
| `_start:` | Defines the program entry point and executable instructions. |

Instructions and declarations inside these sections are indented using tabs in the recommended code style.

## 2. Comments

Comments begin with a semicolon (`;`).

Everything following the semicolon on that line is treated as a comment.

Example:

```flix
; This is a program comment

_start:
	outln "Hello!"
	exit 0
```

Comments can also be placed between instructions.

## 3. Output Instructions

Flix currently provides two output instructions.

### `out`

Prints a string or variable without adding a newline.

Syntax:

```flix
out "text"
out variable_name
```

Example:

```flix
_start:
	out "Hello "
	out "World!"

	exit 0
```

Output:

```text
Hello World!
```

### `outln`

Prints a string or variable followed by a newline.

Syntax:

```flix
outln "text"
outln variable_name
```

Example:

```flix
_start:
	outln "Hello"
	outln "World"

	exit 0
```

Output:

```text
Hello
World
```

Both instructions support string literals and declared variable identifiers.

## 4. String Values

Strings are enclosed in double quotation marks.

Example:

```flix
_start:
	str message, "Hello, Flix!"
	outln message

	exit 0
```

### String escape sequences

Flix supports the following escape sequences:

| Escape | Description |
|---|---|
| `\n` | Newline |
| `\t` | Tab |
| `\r` | Carriage return |
| `\"` | Double quotation mark |
| `\\` | Backslash |

Example:

```flix
_start:
	outln "Hello\nWorld"

	exit 0
```

Output:

```text
Hello
World
```

## 5. Variables

Variables store values that can be accessed and reassigned during program execution.

Flix supports four variable types:

| Type | Description | Example |
|---|---|---|
| `int` | Integer | `int score, 100` |
| `float` | Floating-point number | `float speed, 4.5` |
| `str` | String | `str name, "Player"` |
| `bool` | Boolean | `bool active, true` |

### Declaration syntax

```flix
type variable_name, initial_value
```

Every variable must have an initial value.

Multiple variables cannot be declared on a single line.

### Integer variables

Use `int` for integer values.

```flix
_start:
	int score, 100
	outln score

	exit 0
```

### Floating-point variables

Use `float` for floating-point values.

```flix
_start:
	float speed, 4.5
	outln speed

	exit 0
```

### String variables

Use `str` for text values.

```flix
_start:
	str player_name, "Player"
	outln player_name

	exit 0
```

### Boolean variables

Use `bool` for Boolean values.

Boolean values are:

- `true`
- `false`

```flix
_start:
	bool is_ready, true
	outln is_ready

	exit 0
```

## 6. Empty Values

The `nil` keyword represents an empty value.

A variable can be initialized with `nil` while retaining its declared type.

Example:

```flix
_start:
	str player_name, nil
	outln player_name

	exit 0
```

Printing a `nil` variable produces an empty value.

A `nil` variable can later receive a value of its declared type.

```flix
_start:
	str player_name, nil
	str player_name, "Alex"

	outln player_name

	exit 0
```

Output:

```text
Alex
```

## 7. Global Variables

Global variables are declared inside `_data:`.

The `_data:` section must appear before `_start:`.

Example:

```flix
_data:
	int global_score, 100
	str game_name, "Flix"
	bool game_running, true

_start:
	outln global_score
	outln game_name
	outln game_running

	exit 0
```

Global variables are accessible throughout program execution.

### Global variable reassignment

Global variables can be reassigned inside `_start:`.

The variable's declared type must remain unchanged.

```flix
_data:
	int global_score, 100

_start:
	int global_score, 250

	outln global_score

	exit 0
```

Output:

```text
250
```

## 8. Local Variables

Variables declared inside `_start:` are local variables.

They are stored within the program's execution scope.

Example:

```flix
_start:
	int player_score, 50
	str player_name, "Alex"

	outln player_name
	outln player_score

	exit 0
```

Local variables can be reassigned using their original type.

```flix
_start:
	int player_score, 50
	int player_score, 100

	outln player_score

	exit 0
```

## 9. Variable Assignment

Flix uses the same typed declaration syntax for both initialization and reassignment.

Syntax:

```flix
type variable_name, value
```

Example:

```flix
_start:
	int score, 100
	int score, 200
	int score, 300

	outln score

	exit 0
```

Output:

```text
300
```

### Type consistency

A variable must retain its original type.

For example, this is valid:

```flix
_start:
	int score, 100
	int score, 200

	exit 0
```

This is invalid:

```flix
_start:
	int score, 100
	str score, "One hundred"

	exit 0
```

A variable cannot be reassigned using a different type.

## 10. Exit Instructions

Flix supports two exit statuses.

### `exit 0`

Ends the program successfully.

```flix
_start:
	outln "Program completed."
	exit 0
```

### `exit 1`

Ends the program with an error status.

```flix
_start:
	outln "Program encountered an error."
	exit 1
```

An exit instruction is required to terminate a valid Flix program.

## 11. Variable Naming

Flix uses snake_case naming conventions for variables.

Recommended examples:

```text
player_name
global_score
is_ready
current_speed
```

Variable names should:

- Begin with a lowercase letter.
- Use lowercase letters and numbers.
- Separate words using underscores.
- Avoid consecutive underscores.
- Avoid ending with an underscore.
- Avoid reserved language keywords.

## 12. Native Compilation

Flix programs can be compiled into native executables using `flixc`.

Supported targets:

| Platform | Executable format |
|---|---|
| Windows x64 | PE |
| Linux x64 | ELF |

Example:

```powershell
.\build\Release\flixc.exe examples/variables.flix -o build/Variables.exe
```

Native compilation does not require an external C++ compiler.

## 13. Interpreter

Flix programs can also be executed directly using the `flix` interpreter.

Example on Windows:

```powershell
.\build\Release\flix.exe examples/variables.flix
```

The interpreter executes the Flix source program without producing a separate native executable.

## 14. Current Language Limitations

The following features are not part of Flix v0.2.0:

- Arithmetic operators.
- Increment and decrement instructions.
- Bitwise operators.
- Comparison expressions.
- Conditional statements.
- Loops.
- User-defined functions.

These features may be introduced in future versions.

## 15. Version Information

**Current Language Version:** 0.2.0

**Developer:** Neptune Corporation™

**Repository:** https://github.com/RealAnomalyGames/Flix
