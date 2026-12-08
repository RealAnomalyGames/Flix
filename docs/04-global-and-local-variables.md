
# Lesson 4: Global and Local Variables

Flix supports two kinds of variables:

- Global variables.
- Local variables.

The difference is where they are declared and where they can be accessed.

## 1. Global Variables

Global variables are declared inside the `_data:` section.

This section must appear before `_start:`.

Example:

```flix
_data:
	int global_score, 100
	str game_name, "Flix"

_start:
	outln global_score
	outln game_name

	exit 0
```

Expected output:

```text
100
Flix
```

Global variables are available throughout program execution.

## 2. Local Variables

Local variables are declared inside `_start:`.

Example:

```flix
_start:
	int player_score, 50
	str player_name, "Alex"

	outln player_score
	outln player_name

	exit 0
```

Local variables belong to the execution scope.

## 3. Using Both Types Together

A program can use global and local variables together.

Example:

```flix
_data:
	int global_score, 100
	str game_name, "Flix"

_start:
	int player_score, 50

	outln game_name
	outln global_score
	outln player_score

	exit 0
```

Expected output:

```text
Flix
100
50
```

## 4. Reassigning Global Variables

Global variables can be reassigned inside `_start:`.

Example:

```flix
_data:
	int global_score, 100

_start:
	int global_score, 250

	outln global_score

	exit 0
```

Expected output:

```text
250
```

The reassignment changes the global variable rather than creating a separate local variable with the same name.

## 5. Organizing Your Programs

A recommended Flix program structure is:

```flix
_data:
	int global_score, 100
	str application_name, "My Application"
	bool application_running, true

_start:
	int local_score, 50
	str player_name, "Alex"

	outln application_name
	outln player_name
	outln global_score
	outln local_score

	exit 0
```

Use tabs to indent declarations and instructions beneath section headers.

This makes programs easier to read and maintain.

## 6. Exercise: Application Information

Create a program containing:

### Global variables

- `application_name` — `"My Application"`
- `application_version` — `"1.0"`
- `application_running` — `true`

### Local variables

- `user_name` — `"Alex"`
- `user_level` — `5`

Print all five variables.

## 7. Challenge: Game Profile

Create a small game profile program.

Use global variables for:

- Game title.
- Developer name.
- Current game version.

Use local variables for:

- Player name.
- Player score.
- Player status.

Print all the information in an organized format.

## Knowledge Check

1. Which section declares global variables?
2. Where must `_data:` appear?
3. Where are local variables declared?
4. Can global variables be reassigned inside `_start:`?
5. What happens when you reassign an existing global variable?

## Lesson Complete!

You now understand the difference between global and local variables and how to organize your Flix programs.

**Next Lesson:** Practice Project
