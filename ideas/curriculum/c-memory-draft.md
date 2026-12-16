# Road to Glory · Foundational C

This course is for beginners. You can start without knowing C. By the end,
you'll be able to write a small program, test its behavior, and explain how
it stores and uses data.

Use a terminal with a C compiler (`cc`), Bash, and Make. A Debian VM or Debian
on WSL works. You can start with a text editor and a compiler. Make enters the
course at the first Deep Boss.

## How the course works

Each arc has **3 Micro-Projects + 1 Deep Boss**. Aim for 3–5 days per Micro-Project,
including practice and testing. With each project, get one example working,
then try an **edge case** such as an empty list or a value right at a boundary.
Each Deep Boss combines skills you already practiced.

| Arc | What you learn | Micro-Projects | Deep Boss |
| --- | --- | --- | --- |
| 1 | Variables, conditions, loops, and functions | [Ticket Fare](01-control-flow/01-ticket-fare/), [Range Sum](01-control-flow/02-range-sum/), [Digit Count](01-control-flow/03-digit-count/) | [Budget Report](01-control-flow/04-budget-report/) |
| 2 | Arrays, strings, and structs | [Score Table](02-arrays-strings-structs/05-score-table/), [Normalize Label](02-arrays-strings-structs/06-normalize-label/), [Find Label](02-arrays-strings-structs/07-find-label/) | [Roster Report](02-arrays-strings-structs/08-roster-report/) |
| 3 | Pointers, heap memory, and growing arrays | [Min Max](03-pointers-and-memory/09-minmax/), [Heap Scores](03-pointers-and-memory/10-heap-scores/), [Grow List](03-pointers-and-memory/11-grow-list/) | [Inventory](03-pointers-and-memory/12-inventory/) |

The course materials use plain English. A module's `GUIDE.md` breaks the
work into small steps. Its `HINTS.md` gives a question to try first, then a
more specific hint. The project requirements are here in the subject.

## First five minutes

In an empty practice folder, save this as `hello.c`.

```c
#include <stdio.h>

int main(void)
{
    puts("Hello, C!");
    return 0;
}
```

```bash
cc -std=c17 -Wall -Wextra hello.c -o hello
./hello
```

You should see `Hello, C!` on its own line. Change the message, rebuild, and
run again. In the projects, your program will read from **standard input**
(stdin) and print its answer to **standard output** (stdout). You can type
input or supply it with a pipe. For example, after compiling Ticket Fare
as `ticket-fare`, run:

```bash
printf '12\n' | ./ticket-fare
```

You should see one line containing `CHILD 20`.

## Shared rules

- Use C17 and the C standard library. Build with `-std=c17 -Wall -Wextra`
  and fix compiler warnings before submitting. Use English for filenames,
  identifiers, comments, scripts, and output.
- Every output line ends with a newline. Separate fields with one space.
  Print only the requested results to stdout so a check can compare them.
  Text in angle brackets stands for a value. For example, `SUM <sum>`
  becomes `SUM 150` when the sum is 150.
- Unless a project says it reads a whole line, input values are whitespace-separated
  tokens. A space, tab, or newline can separate two values. The examples
  often put everything on one line so you can copy them easily.
- Assume test inputs follow the stated format and ranges. The projects
  explicitly call out the few failure cases you need to handle.
- Return `0` on success. When a required failure case occurs, write a short
  message to **standard error** (stderr) and return `1`. The message can be
  your own wording. For example, `Could not allocate scores` tells you what
  failed. In Bash, run `echo "$?"` immediately after the program to see
  its exit status.

## Arc 1 · Variables, conditions, loops, and functions

### 01 · Ticket Fare — Micro-Project

Read one age from `0` to `120`. Print its fare category and price.

| Age | Output |
| --- | --- |
| 0–5 | `FREE 0` |
| 6–12 | `CHILD 20` |
| 13–59 | `ADULT 40` |
| 60–120 | `SENIOR 20` |

**Start here.** Read an age and get one category working. Then add the
remaining branches. Compare the output for `5` and `6`, `12` and `13`, and
`59` and `60`. These are the points where the answer changes.

### 02 · Range Sum — Micro-Project

Read two integers `a` and `b`, with `-100000 <= a <= b <= 100000`. Use a
loop to add every integer from `a` through `b`, including both ends. Print
the sum.

| Input | Output |
| --- | --- |
| `2 4` | `9` |
| `-2 3` | `3` |
| `7 7` | `7` |
| `1 100000` | `5000050000` |

**Start here.** Trace `2 4` on paper. Write down the running total after
adding each number. Use a `long long` for the running total so it can hold
the large result.

### 03 · Digit Count — Micro-Project

Read one integer from `0` to `1000000000`. Print the number of decimal
digits. Put the counting logic in a function that returns the count, and
let `main()` read the number and print the result.

| Input | Output |
| --- | --- |
| `7` | `1` |
| `1000` | `4` |
| `0` | `1` |

**Start here.** See what happens when you divide `123` by `10` using
integer division. Check `9` and `10` to find where the number of digits changes.

### 04 · Budget Report — Deep Boss

Read a budget and an expense count, followed by that many expenses. The budget
and each expense are integers from `0` to `1000000000`. The expense count
is from `0` to `1000`. Add expenses as you read them.

Print three lines in this order:

1. `TOTAL <total>`, the sum of the expenses.
2. `BALANCE <balance>`, the budget minus the total.
3. `UNDER` for a positive balance, `EVEN` for zero, or `OVER` for a negative balance.

Use `long long` for the total and balance. Write a function that takes the
balance and returns the status label.

Input

```text
100 3
25 35 50
```

Output

```text
TOTAL 110
BALANCE -10
OVER
```

**Build it in steps.** Print the total first. Add the balance, then use
the function to choose the final line.

**Check.** Try zero expenses, one example for each status, and three
expenses of `1000000000` each. For `100 0`, the total is `0`, the balance
is `100`, and the status is `UNDER`.

**Self-defense.** Show how the total changes as the program reads each
expense. Explain why you chose `long long`.

**Optional practice.** Reuse your digit-counting function to compute the
number of digits in a total of `3000000000`. Try it separately from the
three-line report.

## Arc 2 · Arrays, strings, and structs

### 05 · Score Table — Micro-Project

Read a count `n` from `1` to `100`, followed by `n` scores from `0` to
`100`. Store them in an array. Print the scores in reverse order on one line.

For `4 80 0 100 60`, print `60 100 0 80`. Try one score and then a full
array of 100 scores.

**Start here.** Store three scores and print them in input order. An
array with three items has indexes `0`, `1`, and `2`. Which index
should you print first when going backwards?

### 06 · Normalize Label — Micro-Project

Read one line containing up to 60 ASCII letters and spaces, followed by a
newline. ASCII letters are `A`–`Z` and `a`–`z`. Convert uppercase letters
to lowercase and print the result, keeping spaces where they are.

For `Math Club`, print `math club`. An empty input line produces one
empty output line. Also try a line with spaces at both ends and a line
of exactly 60 characters.

**Start here.** Read and print the whole line before changing any letters.
Leave room for both the newline and the string terminator, `'\0'`.

### 07 · Find Label — Micro-Project

Read a count `n` from `0` to `100`, followed by `n` labels and one search
label. Each label is a token of 1–20 ASCII letters. Store the labels in an
array of strings.

Print the index of the first exact match, counting from `0`. Uppercase and
lowercase letters differ. Print `-1` if you find no match.

| Input | Output |
| --- | --- |
| `4 Math Art Math art Math` | `0` |
| `2 Math Art art` | `-1` |
| `0 Math` | `-1` |

**Start here.** Compare two labels using `strcmp()`. Once that works,
search from index `0` to the end. Try a label that matches only the last
entry and a label with 20 letters.

### 08 · Roster Report — Deep Boss

Read a count `n` from `0` to `100`, followed by `n` pairs of name and
score. Each name has 1–20 ASCII letters and is unique. Scores are integers
from `0` to `100`. Store each name and score together in a `struct`, and
keep the records in an array.

Print `COUNT <n>`. If the roster is empty, print `TOP NONE` next and
finish. Otherwise, print `TOP <name> <score>` for the highest score. When
scores tie, choose the first matching record in input order. Then print
one `<name> <score>` line per record in input order.

Input

```text
3
Pim 92
Mali 92
Ton 70
```

Output

```text
COUNT 3
TOP Pim 92
Pim 92
Mali 92
Ton 70
```

**Build it in steps.** Read and print one record. Expand to an array of
records. Then scan for the top score and test a tie.

**Check.** Try an empty roster, a one-person roster, a tie for first
place, and a top score in the last record. Test the 100-record limit with
at least one 20-letter name.

**Self-defense.** Show where one name and score are stored. Explain which
comparison keeps the first record when scores tie.

## Arc 3 · Pointers and dynamic memory

### 09 · Min Max — Micro-Project

Read a count `n` from `1` to `100`, followed by `n` integers from
`-1000` to `1000`. Store the integers in an array. Write a function
that receives the array and its length, then writes the minimum and
maximum through two pointers supplied by `main()`. Print `<min> <max>`
from `main()`.

For `4 -7 4 0 4`, print `-7 4`. For `1 -3`, print `-3 -3`.
Also try a list where every value is equal.

**Start here.** Pass the address of one variable to a function and change
its value through that pointer. Then use the first array value as the
starting minimum and maximum.

### 10 · Heap Scores — Micro-Project

Read a count `n` from `0` to `10000`, followed by `n` scores from `0`
to `100`. When `n` is positive, use `malloc()` to allocate space for
the scores, read them into that array, and print `SUM <sum>`. Call
`free()` when you finish. When `n` is zero, skip allocation and print
`SUM 0`.

For `3 50 0 100`, print `SUM 150`. If allocation fails, report an error
and return `1`. If input ends before you read all the scores, free the
array, report an error, and return `1`.

**Start here.** Allocate enough room for one score. Check whether
`malloc()` returned `NULL` before using the pointer. Then use `n` to
calculate how much space you need.

### 11 · Grow List — Micro-Project

Read a count `n` from `0` to `1000` and then read `n` integers from
`-1000000` to `1000000`. Start with an empty heap array. Give it room
for two values on the first insertion, then double its **capacity**
(the number of slots available) each time it fills up. Read and append one
value at a time.

Print `COUNT <n>` on the first line. Print the stored values in reverse
order on the second line. For zero values, print an empty second line.
Free the array before exiting. On allocation failure, free the old block
if there is one, report an error, and return `1`.

For `5 3 -2 8 0 4`, print:

```text
COUNT 5
4 0 8 -2 3
```

**Start here.** Use two variables to track the number of stored values and
the capacity. Try two values, then three. With `realloc()`, store the
returned pointer in a temporary variable so you can still free the old
block if the resize fails.

### 12 · Inventory — Deep Boss

Write a small program that tracks item quantities. Read a command count
`q` from `0` to `100`, followed by `q` commands. Each name is a token of
1–20 ASCII letters. Names are case-sensitive. Each quantity is an integer
from `0` to `1000`.

| Command | Behavior |
| --- | --- |
| `SET name quantity` | Append a new item, or update the quantity of an existing item in place. Print nothing. |
| `GET name` | Print `<name> <quantity>` if the item exists. Otherwise, print `NOT FOUND`. |
| `LIST` | Print `COUNT <count>`, then one `<name> <quantity>` line per item in insertion order. An empty inventory produces only `COUNT 0`. |

Store each name and quantity in a `struct`. Keep the structs in a heap
array that starts empty and grows as it fills, using the same approach
as Grow List. Find an item by scanning the stored names in order. Free
the array before exit. On allocation failure or if input ends mid-command
or before all `q` commands arrive, free the array, report an error, and
return `1`. Output from commands that already finished stays visible.

Input

```text
7
LIST
SET Pen 2
SET Paper 5
SET Pen 8
GET Pen
GET Tape
LIST
```

Output

```text
COUNT 0
Pen 8
NOT FOUND
COUNT 2
Pen 8
Paper 5
```

**Build it in steps.** First store and print one item. Then let `SET`
update that item and write `GET`. Add more items by reusing the growth
logic from Grow List. Finish with `LIST`.

**Check.** Try zero commands, an empty inventory, a missing name, a
quantity of zero, two names that differ only in capitalization, and an
update that keeps the original item order. Add enough distinct names to
grow the array twice. For a command count of `1` followed by `SET Pen`
and then end-of-input, expect exit status `1` and a diagnostic.

**Self-defense.** Show how the program finds an existing item. Pick one
insertion that makes the array grow and explain which pointer you free
when the program exits.

**Optional practice.** Add a `REMOVE name` command. Before coding, write
down what happens for a missing name and what order `LIST` should use
after a removal. Add a check for each decision.

## Build, check, and submit

For a Micro-Project, use its folder in the roadmap above. Put your source
under `src/` and compile it directly or use a Makefile. For example, from
the repository root:

```bash
cd c/01-control-flow/01-ticket-fare
cc -std=c17 -Wall -Wextra src/main.c -o ticket-fare
printf '12\n' | ./ticket-fare
```

Put a `Makefile` in each Deep Boss folder. `make` builds the executable
under `bin/`, using the project name without
the numeric prefix, such as `bin/budget-report`. `make check` builds the
executable and runs `bash tests/check.sh`. `make clean` removes build
products.

Submit source under `src/` and a short `README.md` with a build command,
a run command, and one example to try. Include the Makefile and
`tests/check.sh` for each Deep Boss. Keep generated files out of Git.

- For each Micro-Project, run the supplied automated checks when available
  and record one normal case and one edge case in your README.
- For each Deep Boss, include the cases in its **Check** section. Compare
  stdout exactly, including spaces and newlines. The check script returns
  a nonzero status when a case fails and prints the case name, expected
  result, and actual result in English.
- For the heap projects, trace who owns the allocated array and where it
  is freed. Once the regular checks pass, you can also build and link with
  `-g -fsanitize=address,undefined` on a compiler that supports those
  flags, then run the same cases to look for memory errors.

Finish each project with a short **Self-defense** in plain English.
Before running a case, say what you expect. Run it and point to the part
of your code that explains the result. A Micro-Project uses one normal
case and one edge case. A Deep Boss also uses its project-specific prompt.
The course is complete when all 12 projects pass their checks and you can
explain the results.

## Pilot rollout

Start with a small cohort and have learners try the first compiler command,
first example, and first failed check. Record where they get stuck, how
long each Micro-Project takes, and which hints help them continue. Revise
the subjects, guides, and checks using feedback from all three arcs before
offering a self-paced track with optional review or mentoring.
