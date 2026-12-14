# Road to Glory · Foundational C

Start here if you have never written C. The course starts with editing
one line of text. Later, you'll read input, make decisions, organize data,
and manage memory.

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

Each arc has three Micro-Projects and one Deep Boss. The boss combines
the pieces practiced in the three exercises.

The four required exercises are worth 15, 15, 20, and 50 points in order.
[First Programs](01-first-programs/README.md#scoring) pilots two bonuses:
25 points for a new program built from scratch, then 25 points for making
that same program handle a failure. Bonus checks run only after all
required checks pass. The maximum is 150.

| Arc | Focus | Micro-Projects | Deep Boss |
| --- | --- | --- | --- |
| [1 · First Programs](01-first-programs/) | Compile, run, and format output with `printf()` | 01 Club Title, 02 Room Sign, 03 Seat Count | 04 Club Poster |
| [2 · Numbers and Input](02-numbers-and-input/) | Read integers, store values, and do arithmetic | 05 Head Count, 06 Activity Total, 07 Team Size | 08 Club Check-In |
| [3 · Ticket Booth](03-control-flow/) | Make decisions, repeat steps, and call functions | 09 Ticket Fare, 10 Number the Tickets, 11 Receipt | 12 Group Booking |
| [4 · Arrays, Strings, and Structs](04-arrays-strings-structs/) | Store and search related values | 13 Score Table, 14 Normalize Label, 15 Find Label | 16 Roster Report |
| [5 · Pointers and Dynamic Memory](05-pointers-and-memory/) | Pass addresses and manage heap storage | 17 Min Max, 18 Heap Scores, 19 Grow List | 20 Inventory |

The first two arcs have workbooks, completed programs, and C checks.
Arcs 3–5 are placeholders.

## Build, check, and submit

Follow the [C standard](STANDARD.md). Read each project’s input and output
requirements before coding. Use the examples to check spaces and line
breaks as well as values. Input values stay within the stated ranges.

Each runnable arc keeps project sources under `src/`, headers under
`include/`, and C cases under `tests/`. First Programs has one `main()` per
exercise. In Numbers and Input, the first three exercises define reusable
functions. The Deep Boss reads input in its own `main()` and calls them.
The bonus has its own `main()` too.

| Command | What it does |
| --- | --- |
| `make` | Rebuilds changed files, runs the required and bonus checks, and prints the scores. |
| `make clean` | Removes intermediate build files and test executables. |
| `make fclean` | Also removes the exercise executables. |

Run these commands from the repository root or from either runnable arc folder.
Use the printed result to tell whether the build and checks passed. The
practice command returns to the prompt after reporting a failure. The
tests award up to 100 required points and 50 bonus points.

When submitting, include your source and the build and check commands
you used. Keep generated files out of Git.

## Pilot rollout

Start with a small cohort. Watch how learners compile their first file,
read their first input, and diagnose their first failed check. Use those
observations to revise the workbooks before offering a self-paced version
with optional review or mentoring.
