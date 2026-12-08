
# Lesson 2: Output Instructions

In this lesson, you will learn how to display text using Flix.

Flix currently provides two output instructions:

- `out`
- `outln`

## 1. The `out` Instruction

The `out` instruction prints text without automatically adding a newline.

Example:

```flix
_start:
	out "Hello "
	out "World!"

	exit 0
```

Expected output:

```text
Hello World!
```

Notice that both messages appear on the same line.

## 2. The `outln` Instruction

The `outln` instruction prints text and then adds a newline.

Example:

```flix
_start:
	outln "Hello"
	outln "World!"

	exit 0
```

Expected output:

```text
Hello
World!
```

Each instruction produces a separate line.

## 3. Combining Output Instructions

You can combine `out` and `outln` in the same program.

Example:

```flix
_start:
	out "Flix "
	out "Programming "
	outln "Language"

	outln "Developed by Neptune Corporation"

	exit 0
```

Expected output:

```text
Flix Programming Language
Developed by Neptune Corporation
```

## 4. String Escape Sequences

Flix supports special characters inside strings.

| Escape sequence | Result |
|---|---|
| `\n` | Newline |
| `\t` | Tab |
| `\r` | Carriage return |
| `\"` | Double quotation mark |
| `\\` | Backslash |

Example:

```flix
_start:
	outln "First line\nSecond line"
	outln "Name:\tFlix"

	exit 0
```

Expected output:

```text
First line
Second line
Name:	Flix
```

## 5. Exercise: Format a Message

Write a program that displays:

```text
Flix
Programming Language
Version 0.2.0
Neptune Corporation
```

Use both `out` and `outln`.

## 6. Challenge: Create a Welcome Screen

Create a program that displays a simple welcome screen.

Your output should resemble:

```text
========================
       WELCOME
         FLIX
========================

A programming language by
Neptune Corporation
```

Use output instructions and escape sequences where appropriate.

## Knowledge Check

1. What is the difference between `out` and `outln`?
2. Which escape sequence creates a newline?
3. Which escape sequence creates a tab?
4. Can you use multiple output instructions in one program?

## Lesson Complete!

You now know how to control text output in Flix.

**Next Lesson:** Variables
