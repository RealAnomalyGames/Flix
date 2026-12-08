
# Lesson 1: Your First Flix Program

Welcome to your first Flix programming lesson!

In this lesson, you will learn how to create a Flix program, understand its basic structure, and execute it.

## 1. What Is a Flix Program?

A Flix program is a collection of instructions written in the `.flix` file format.

Every Flix program must have an entry point called `_start:`.

The program begins executing instructions from this section.

## 2. Creating Your First Program

Create a new file named:

`hello.flix`

Enter the following code:

```flix
_start:
	outln "Hello, World!"
	exit 0
```

Save the file.

Congratulations! You've written your first Flix program.

## 3. Understanding the Code

Let's examine each line.

### `_start:`

This defines the program's entry point.

Flix begins executing the instructions beneath this section.

### `outln "Hello, World!"`

This prints the text `Hello, World!` followed by a newline.

### `exit 0`

This terminates the program successfully.

## 4. Running Your Program

Open a terminal in the directory containing your Flix executable and source file.

On Windows:

```powershell
.\build\Release\flix.exe hello.flix
```

On Linux:

```bash
./build/flix hello.flix
```

Expected output:

```text
Hello, World!
```

## 5. Exercise: Change the Greeting

Change your program so that it prints:

`Welcome to Neptune Corporation!`

Your program should still terminate successfully.

## 6. Challenge: Introduce Yourself

Write a program that prints three lines:

1. Your name or nickname.
2. Your favorite hobby.
3. A message welcoming the reader to Flix.

Use `outln` for each line.

## Knowledge Check

1. What is the purpose of `_start:`?
2. Which instruction prints text followed by a newline?
3. What does `exit 0` do?
4. What file extension do Flix programs use?

## Lesson Complete!

You have learned how to create, execute, and understand a basic Flix program.

**Next Lesson:** Output Instructions
