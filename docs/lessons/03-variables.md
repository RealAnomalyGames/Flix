
# Lesson 3: Variables

Variables allow programs to store information.

In Flix, variables have a declared type, a name, and an initial value.

This lesson introduces all four supported variable types.

## 1. Variable Syntax

The general syntax is:

```text
type variable_name, initial_value
```

For example:

```flix
_start:
	int score, 100

	outln score

	exit 0
```

Here:

- `int` is the variable type.
- `score` is the variable name.
- `100` is its initial value.

## 2. Integer Variables

The `int` type stores integer values.

Examples:

```flix
_start:
	int age, 20
	int score, 500
	int lives, 3

	outln age
	outln score
	outln lives

	exit 0
```

Expected output:

```text
20
500
3
```

## 3. Floating-Point Variables

The `float` type stores floating-point numbers.

Examples:

```flix
_start:
	float speed, 4.5
	float temperature, 23.75

	outln speed
	outln temperature

	exit 0
```

Expected output:

```text
4.5
23.75
```

## 4. String Variables

The `str` type stores text.

Examples:

```flix
_start:
	str player_name, "Alex"
	str game_name, "Flix"

	outln player_name
	outln game_name

	exit 0
```

Expected output:

```text
Alex
Flix
```

## 5. Boolean Variables

The `bool` type stores either `true` or `false`.

Examples:

```flix
_start:
	bool is_ready, true
	bool game_over, false

	outln is_ready
	outln game_over

	exit 0
```

Expected output:

```text
true
false
```

## 6. Empty Values

Flix uses `nil` to represent an empty value.

Example:

```flix
_start:
	str player_name, nil

	outln player_name

	exit 0
```

Printing a variable containing `nil` produces an empty value.

A variable initialized with `nil` can later receive a value matching its declared type.

```flix
_start:
	str player_name, nil
	str player_name, "Alex"

	outln player_name

	exit 0
```

Expected output:

```text
Alex
```

## 7. Variable Assignment

Flix uses the same declaration syntax to change an existing variable's value.

Example:

```flix
_start:
	int score, 100
	int score, 250

	outln score

	exit 0
```

Expected output:

```text
250
```

The second declaration changes the existing variable's value.

The variable must retain its original type.

For example, changing an integer variable into a string variable is invalid.

## 8. Exercise: Create a Player Profile

Create a program with these variables:

| Variable | Type | Value |
|---|---|---|
| `player_name` | str | `"Alex"` |
| `player_level` | int | `10` |
| `player_speed` | float | `3.5` |
| `is_alive` | bool | `true` |

Print all four variables.

## 9. Challenge: Update the Player Profile

Start with the same player profile.

Then reassign:

- `player_level` to `15`.
- `player_speed` to `4.5`.
- `player_name` to `"Jordan"`.

Print the updated values.

## Knowledge Check

1. Which type stores integer values?
2. Which type stores text?
3. What are the two possible Boolean values?
4. What does `nil` represent?
5. How do you reassign a variable?
6. Can a variable change its declared type?

## Lesson Complete!

You now understand how to declare, initialize, output, and reassign variables.

**Next Lesson:** Global and Local Variables
