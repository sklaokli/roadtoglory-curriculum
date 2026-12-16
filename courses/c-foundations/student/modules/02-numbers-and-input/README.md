# Module 2 · Numbers and Input

Start after [First Programs](../01-first-programs/README.md).

- **You’ll reuse** `printf()` and line breaks to format output.
- **You’ll learn** to read whole numbers, store them in `int` variables, and use addition, division, and remainder.

Edit one exercise, then run `make` from this folder to rebuild and see your score.

## Before you start

From First Programs, you should be able to compile a program and use
`printf()` with `%d`. As a warm-up, change one number in Seat Count,
predict the new output, run it, then restore the original value.

## Start here

| Assignment | File | Points |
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

## Worked example · Turn two counts into a team report

With input `2 7`, a call to `scanf("%d %d", &morning, &afternoon)`
stores both values and returns `2`. That return value counts the inputs
read. Activity Total adds the two stored values to get `9`. Head Count
uses `9` for the student count. Team Size uses `9 / 4` for two full teams
and `9 % 4` for one student left over.

## Club Check-In

**Milestone**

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

## Practice · Print a fractional average

Team Size uses whole-number division. For an average, you often need
the fractional part. Compare these two lines in a scratch program.

```c
int total = 1;
int count = 2;

printf("%d\n", total / count);
printf("%.2f\n", (double)total / count);
```

The first prints `0` because dividing two integers discards the fraction.
`(double)total` converts the total before division, so the second prints
`0.50`. The `.2` in `%.2f` prints two digits after the decimal point.
Change the values to `total = 7` and `count = 4` and check for `1.75`.
Only calculate an average when the count is greater than zero.

## Bonus 1 · Study Clock

In [05-study-clock.c](src/05-study-clock.c), write a program that reads
two study times on one line. Each is a whole number from `0` to `120`
minutes. Print their total, the number of full hours, and the leftover
minutes.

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

## You’re done when

Pass Head Count, Activity Total, Team Size, and Club Check-In. Explain
how the same total reaches both parts of the report.

<details>
<summary>Self-check · What changes between <code>7 0</code> and <code>7 morning</code>?</summary>

For `7 0`, the input call returns `2`. The report shows seven students,
one full team, and three left over. For `7 morning`, the call returns
`1`. Club Check-In reports an input error before calculating a total or
printing the report.

</details>

<details>
<summary>Predict what <code>printf("%d %d\n", 9 / 4, 9 % 4);</code> prints.</summary>

It prints `2 1` followed by a newline. Two full groups of four fit in
nine, with one left over.

</details>

<details>
<summary>Spot the bug when Club Check-In receives <code>5 morning</code>.</summary>

If the program uses both variables without checking `scanf`'s return
value, it may use an uninitialized afternoon count. The call returns
`1` for this input. Check that it returns `2` before calculating a total.

</details>

<details>
<summary>Fix an average that prints <code>1.00</code> for a total of 7 and a count of 4.</summary>

If the expression is `(double)(total / count)`, integer division already
discarded the fraction before the cast. Use `(double)total / count` and
`%.2f`. Run it with totals of `7` and `8` and a count of `4`. Check for
`1.75` and `2.00`, respectively.

</details>

Run `make` to see the [required checks](tests/tests-mandatory.c) and
[bonus checks](tests/tests-bonus.c). The Exercises and Milestone are worth
**100 points**. Study Clock earns **25** for normal output and another
**25** for protection after the first bonus passes. `make` skips both bonus
stages until all required checks pass.

Next module: [Decisions](../03-decisions/README.md).
