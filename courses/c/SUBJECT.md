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
the message, compile again, and run it. Then open [First Programs](01-first-programs/).

## Course roadmap

Each arc has three Micro-Projects and one Deep Boss. Introduce each new
construct in a Micro-Project first. The Deep Boss combines familiar pieces.
Each workbook names the skills you'll reuse from earlier arcs and the new
skill you'll practice in this one.

The four required exercises are worth 15, 15, 20, and 50 points in order.
Each arc has two optional bonuses: 25 points for building a new program
from a minimal starter, then 25 points for making it handle a failure.
Bonus checks run only after all required checks pass. The maximum is 150.

| Arc | Focus | Micro-Projects | Deep Boss |
| --- | --- | --- | --- |
| [1 · First Programs](01-first-programs/) | Compile, run, and format output with `printf()` | Club Title, Room Sign, Seat Count | Club Poster |
| [2 · Numbers and Input](02-numbers-and-input/) | Read integers, store values, and do arithmetic | Head Count, Activity Total, Team Size | Club Check-In |
| [3 · Decisions](03-decisions/) | Make choices with `if` and `else` | Fare Band, Seat Check, Opening Hours | Booking Decision |
| [4 · Loops](04-loops/) | Repeat steps and decide when to stop | Number the Tickets, Add Sales, Stop at Closing | Ticket Session |
| [5 · Designing Functions](05-functions/) | Choose parameters, return values, and responsibilities | Fare Function, Ticket Printer, Receipt Function | Ticket Booth |

Exercise numbers restart in each arc. Files `01`–`03` are the
Micro-Projects, `04` is the Deep Boss, and `05` is the bonus program for
both bonus stages.

Arcs 2–4 provide the function signatures so learners can focus on
arithmetic, decisions, and loops. Arc 5 asks learners to design the
functions that organize work they already know. Arrays, strings as data,
structs, pointers, and heap memory are topics for a follow-on course.

## Build, check, and submit

Follow the [C standard](STANDARD.md). Read each project’s input and output
requirements before coding. Use the examples to check spaces and line
breaks as well as values. Input values stay within the stated ranges.

Edit the active code around the `TODO` comments. A line like
`(void)count;` lets a starter compile while its parameter is unused.
Remove that line when your code starts using the parameter. Some starters
also have a temporary return value to replace.

Each runnable arc keeps project sources under `src/`, headers under
`include/`, and C cases under `tests/`. First Programs has one `main()` per
exercise. Numbers and Input provides the function signatures and input
setup so learners can focus on variables and arithmetic. The Deep Boss
reads input in its own `main()` and calls the three exercise functions.
The bonus has its own `main()` too.

| Command | What it does |
| --- | --- |
| `make` | Rebuilds changed files, runs the required and bonus checks, and prints the scores. |
| `make clean` | Removes intermediate build files and test executables. |
| `make fclean` | Also removes the exercise executables. |

Run these commands from the repository root or from any arc folder.
Use the printed result to tell whether the build and checks passed. The
practice command returns to the prompt after reporting a failure. The
tests award up to 100 required points and 50 bonus points.

When submitting, include your source and the build and check commands
you used. Keep generated files out of Git.

### Instructor copies

The private source files keep the missing implementation in an
`Instructor solution` comment at the end of each exercise. The active
starter compiles and is what `make` checks. When preparing learner copies,
omit the instructor comments and use a fresh Git history.

## Pilot rollout

Start with a small cohort. Watch how learners compile their first file,
read their first input, and diagnose their first failed check. Use those
observations to revise the workbooks before offering a self-paced version
with optional review or mentoring.
