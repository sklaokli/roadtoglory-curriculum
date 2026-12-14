# Arc 2 · Numbers and Input

Start after [First Programs](../01-first-programs/README.md). In this arc,
you'll read numbers, store them in `int` variables, and use them to make a
club check-in report. Edit one exercise, then run `make` from this folder
to rebuild and see your full score.

## Start here

| Exercise | File | Points |
| --- | --- | ---: |
| 05 · [Head Count](#head-count) | [05-head-count.c](src/05-head-count.c) | 15 |
| 06 · [Activity Total](#activity-total) | [06-activity-total.c](src/06-activity-total.c) | 15 |
| 07 · [Team Size](#team-size) | [07-team-size.c](src/07-team-size.c) | 20 |
| 08 · [Club Check-In](#club-check-in) | [08-club-check-in.c](src/08-club-check-in.c) | 50 |
| [Bonus 1 · Study Clock](#bonus-1--study-clock) | [09-bonus-study-clock.c](src/09-bonus-study-clock.c) | +25 |
| [Bonus 2 · Protect Study Clock](#bonus-2--protect-study-clock) | Same file as Bonus 1 | +25 |

The first three exercise files define reusable functions. `make` tests each
one directly. [Club Check-In](src/08-club-check-in.c) has its own `main()`
that reads input and calls those functions. [Study Clock](src/09-bonus-study-clock.c)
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
[completed example](src/09-bonus-study-clock.c).

For input `45 50`, print:

```text
TOTAL 95
HOURS 1
MINUTES 35
```

Run `make`, then try `printf '45 50\n' | ./bin/bonus-study-clock`.

## Bonus 2 · Protect Study Clock

After Bonus 1 passes, reject missing, extra, malformed, and out-of-range
values. On bad input, print an error to stderr, print no report, and exit
with status `1`. Normal input still works the same way.

<details>
<summary>Hint</summary>

Read one line with `fgets()`, then use `strtol()` to read each number.
The pointer it leaves behind shows where the number ended. Check the
separator, the two values, and the rest of the line before printing.

</details>

## Finish the arc

Run `make` to see the [required checks](tests/tests-mandatory.c) and
[bonus checks](tests/tests-bonus.c). The required exercises are worth
**100 points**. Study Clock earns **25** for normal output and another
**25** for protection after the first bonus passes. `make` skips both bonus
stages until all required checks pass.

Next on the roadmap: [Ticket Booth](../SUBJECT.md#course-roadmap).
