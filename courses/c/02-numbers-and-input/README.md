# Arc 2 · Numbers and Input

Start after [First Programs](../01-first-programs/README.md).

- **You’ll reuse** `printf()` and line breaks to format output.
- **You’ll learn** to read whole numbers, store them in `int` variables, and use addition, division, and remainder.

Edit one exercise, then run `make` from this folder to rebuild and see your score.

## Start here

| Exercise | File | Points |
| --- | --- | ---: |
| 01 · [Head Count](#head-count) | [01-head-count.c](src/01-head-count.c) | 15 |
| 02 · [Activity Total](#activity-total) | [02-activity-total.c](src/02-activity-total.c) | 15 |
| 03 · [Team Size](#team-size) | [03-team-size.c](src/03-team-size.c) | 20 |
| 04 · [Club Check-In](#club-check-in) | [04-club-check-in.c](src/04-club-check-in.c) | 50 |
| 05 · [Bonus 1: Study Clock](#bonus-1--study-clock) | [05-study-clock.c](src/05-study-clock.c) | +25 |
| [Bonus 2 · Protect Study Clock](#bonus-2--protect-study-clock) | Same file as Bonus 1 | +25 |

The [function signatures](include/club-check-in.h) are provided. Focus on
the arithmetic inside each function. `make` tests each one directly.
[Club Check-In](src/04-club-check-in.c) has its own `main()`
that reads input and calls those functions. [Study Clock](src/05-study-clock.c)
is a separate program with its own `main()`.

## Head Count

**Build.** Print a student count from `0` to `50` as `STUDENTS <count>`.
The function receives the count as a parameter.

**Try it.**

```bash
make
```

The checks call `print_head_count(7)` and expect `STUDENTS 7`. They also
try `0` and `50`.

<details>
<summary>Hint</summary>

The `%d` in `printf()` prints the whole number stored in `students`.

</details>

## Activity Total

**Build.** Add the morning and afternoon counts and return their sum.
Each count is from `0` to `25`. The supplied runner prints the result.

**Try it.**

```bash
make
```

The checks expect `activity_total(5, 6)` to return `11`.

<details>
<summary>Hint</summary>

Think of `morning + afternoon` as one number you can save in `total`.

</details>

## Team Size

**Build.** Split `0` to `50` students into groups of four. Print the number
of full teams on a `TEAMS` line, then the number of students left on a `LEFT`
line.

**Try it.**

```bash
make
```

For `print_team_size(9)`, the checks expect:

```text
TEAMS 2
LEFT 1
```

<details>
<summary>Hint</summary>

With whole numbers, `9 / 4` gives `2` and `9 % 4` gives the remainder `1`.

</details>

## Club Check-In

**Deep Boss**

**Build.** Read the morning and afternoon counts. Use Activity Total to add
them, Head Count to print the number of students, and Team Size to print the
teams and remaining students. Use the same bounds as the earlier exercises.

**Try it.**

```bash
make
printf '5 6\n' | ./bin/club-check-in
```

```text
STUDENTS 11
TEAMS 2
LEFT 3
```

<details>
<summary>Hint</summary>

Save the result of Activity Total once. Pass that same value to Head Count
and Team Size. In `main()`, `scanf("%d %d", &morning, &afternoon)` reads
the two inputs. Check that it returns `2` before using those values.

</details>

## Bonus 1 · Study Clock

Write a fresh program that reads two study times on one line. Each is a
whole number from `0` to `120` minutes. Print their total, the number of
full hours, and the leftover minutes. Try it yourself before opening the
[completed example](src/05-study-clock.c).

For input `45 50`, print:

```text
TOTAL 95
HOURS 1
MINUTES 35
```

Run `make`, then try `printf '45 50\n' | ./bin/study-clock`.

## Bonus 2 · Protect Study Clock

After Bonus 1 passes, add one check before calculating the total. If the
program reads fewer than two numbers, print an error to stderr and exit
with status `1`. Try `45` and `45 morning`. For both inputs, the program
should print no report.

<details>
<summary>Hint</summary>

Start with the same input-reading call used in Club Check-In:

```c
int first;
int second;
int numbers_read = scanf("%d %d", &first, &second);
```

`numbers_read` tells you how many values were stored successfully. Use that
result to decide whether the program can calculate the report.

</details>

## Finish the arc

Run `make` to see the [required checks](tests/tests-mandatory.c) and
[bonus checks](tests/tests-bonus.c). The required exercises are worth
**100 points**. Study Clock earns **25** for normal output and another
**25** for protection after the first bonus passes. `make` skips both bonus
stages until all required checks pass.

Next arc: [Decisions](../03-decisions/README.md).
