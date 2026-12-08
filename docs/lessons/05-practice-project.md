
# Lesson 5: Practice Project

Congratulations on reaching your first Flix practice project!

In this lesson, you will combine everything you have learned to create a small application information program.

You will use:

- `_data:` and `_start:`.
- Global and local variables.
- Integer, float, string, and Boolean types.
- Variable assignment.
- `out` and `outln`.
- Comments.

## 1. Project: Application Information

Your task is to create a program that displays information about an application.

The program must contain global and local variables.

## 2. Requirements

### Global variables

Create these global variables:

| Variable | Type | Initial value |
|---|---|---|
| `app_name` | str | `"Flix Studio"` |
| `app_version` | str | `"1.0"` |
| `app_running` | bool | `true` |

### Local variables

Create these local variables:

| Variable | Type | Initial value |
|---|---|---|
| `user_name` | str | `"Alex"` |
| `user_level` | int | `1` |
| `user_progress` | float | `25.5` |

## 3. Reassignment Requirements

Before displaying the information, update:

- `user_level` to `5`.
- `user_progress` to `75.0`.

## 4. Output Requirements

Your program should display the following information:

```text
========================
     APPLICATION INFO
========================
Application: Flix Studio
Version: 1.0
Running: true

User: Alex
Level: 5
Progress: 75.0
========================
```

Use `out` and `outln` to format the output.

## 5. Your Workspace

Create a file called:

`application_info.flix`

Write your solution below the requirements.

Remember to:

- Put global variables inside `_data:`.
- Put executable instructions and local variables inside `_start:`.
- Indent using tabs.
- Include `exit 0` at the end.

## 6. Hints

Need some help?

**Hint 1:** Start with `_data:` and declare the three global variables.

**Hint 2:** Add `_start:` and declare the three local variables.

**Hint 3:** Reassign `user_level` and `user_progress` before printing.

**Hint 4:** Use multiple output instructions to build the information screen.

## 7. Final Challenge

After completing the application information program, make your own version.

You can change:

- The application name.
- The version.
- The user information.
- The layout and messages.

Try to make the program look like a real application information screen.

## Project Completion Checklist

- [ ] Created the `.flix` source file.
- [ ] Declared all global variables.
- [ ] Declared all local variables.
- [ ] Reassigned the required variables.
- [ ] Printed all application information.
- [ ] Included an exit instruction.
- [ ] Successfully ran the program using the Flix interpreter.
- [ ] Successfully compiled the program using `flixc`.

## Congratulations!

You have completed the introductory Flix learning curriculum for v0.2.0.

You now know how to:

- Create Flix programs.
- Use the program entry point.
- Print text and variables.
- Work with strings and escape sequences.
- Declare and reassign variables.
- Use global and local variables.
- Compile programs into native executables.

You are ready to explore more of Flix as the language develops.

**Flix — Developed by Neptune Corporation™.**
