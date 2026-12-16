# Road to Glory · Foundational C

Start here if you have never written C. Begin by editing one line of text.
You'll then read numbers, make decisions, repeat steps, and write functions.

Use a text editor, a terminal, and a C compiler (`cc`). Debian on WSL or
in a virtual machine works. Start with the compiler command below.
You'll use Make once you're comfortable building and running a program.

## First five minutes

In an empty practice folder, save this as `hello.c`.

```c
#include <stdio.h>

int main(void)
{
    printf("Hello, C!\n");
    return 0;
}
```

```bash
cc hello.c -o hello
./hello
```

The first command compiles the file into a program called `hello`.
The second runs it and prints `Hello, C!`. The `\n` ends the line. Change
the message, compile again, and run it. Then open [First Programs](modules/01-first-programs/README.md).

## Course roadmap

Each module has three Exercises that build individual skills and one
Milestone that combines them. Start by checking the prerequisite skills
in the workbook. Work through the example before attempting the Milestone,
then use the Self-check to verify that you can explain your result.

The three Exercises are worth 15, 15, and 20 points. The Milestone is
worth 50 points. When all required checks pass, `make` marks the module
complete. Each module has two optional Bonuses worth up to 50 points in
total. Bonus checks run after the required checks pass, and their score
is shown separately.

| Module | Focus | Exercises | Milestone |
| --- | --- | --- | --- |
| [1 · First Programs](modules/01-first-programs/README.md) | Compile, run, and format output with `printf()` | Club Title, Room Sign, Seat Count | Club Poster |
| [2 · Numbers and Input](modules/02-numbers-and-input/README.md) | Read integers, store values, and do arithmetic | Head Count, Activity Total, Team Size | Club Check-In |
| [3 · Decisions](modules/03-decisions/README.md) | Make choices with `if` and `else` | Fare Band, Seat Check, Opening Hours | Booking Decision |
| [4 · Loops](modules/04-loops/README.md) | Repeat steps and decide when to stop | Number the Tickets, Add Sales, Stop at Closing | Ticket Session |
| [5 · Designing Functions](modules/05-functions/README.md) | Choose parameters, return values, and responsibilities | Fare Function, Ticket Printer, Receipt Function | Ticket Booth |

Assignment numbers restart in each module. Files `01`–`03` are the
Exercises, `04` is the Milestone, and `05` is the bonus program for
both bonus stages.

After Module 5, build the [Score Summary CLI Course Project](PROJECT.md).
You'll put input, decisions, loops, output formatting, and function design
together in one stand-alone program.

Modules 2–4 provide function signatures so you can focus on arithmetic,
decisions, and loops. In Module 5, sketch the job, parameters, and return
value first, then use the provided names for the checks. Choose the
signatures for any helpers you add. Arrays, strings as data, structs,
pointers, and heap memory are topics for a follow-on course.

## Build, check, and submit

Follow the [C standard](STANDARD.md). Read each assignment’s input and output
requirements before coding. Use the examples to check spaces and line
breaks as well as values. Each assignment specifies the inputs it expects
and any errors it asks you to handle.

Edit the active code around the `TODO` comments. A line like
`(void)count;` lets a starter compile while its parameter is unused.
Remove that line when your code starts using the parameter. Some starters
also have a temporary return value to replace.

Each runnable module keeps assignment sources under `src/`, headers under
`include/`, and C cases under `tests/`. First Programs has one `main()` per
exercise. Numbers and Input provides the function signatures and input
setup so learners can focus on variables and arithmetic. The Milestone
reads input in its own `main()` and calls the three exercise functions.
The bonus has its own `main()` too.

| Command | What it does |
| --- | --- |
| `make` | Rebuilds changed files, runs the required and bonus checks, and prints the scores. |
| `make clean` | Removes intermediate build files and test executables. |
| `make fclean` | Also removes the exercise executables. |

Run these commands from the repository root or from any module folder.
Use the printed result to tell whether the build and checks passed. The
practice command returns to the prompt after reporting a failure. The
tests award up to 100 required points and 50 bonus points.

When submitting, include your source and the build and check commands
you used. Keep generated files out of Git.
