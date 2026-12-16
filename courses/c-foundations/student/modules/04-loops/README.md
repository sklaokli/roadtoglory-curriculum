# Module 4 · Loops

Start after [Decisions](../03-decisions/README.md). Use the
[provided function signatures](include/ticket-session.h).

- **You’ll reuse** integer input, addition, and conditions.
- **You’ll learn** to repeat a step, keep a running total, and stop when a condition or an input value tells you to.

## Before you start

You should be able to read an integer, check whether the input succeeded,
and use a condition to decide what happens next. In a scratch program,
try `scanf("%d", &number)` with an `int number`. Run it with `7` and
with `word`. Check whether the return value is `1` before using `number`.

## Start here

| Assignment | File | Points |
| --- | --- | ---: |
| 01 · [Number the Tickets](#number-the-tickets) | [01-number-the-tickets.c](src/01-number-the-tickets.c) | 15 |
| 02 · [Add Sales](#add-sales) | [02-add-sales.c](src/02-add-sales.c) | 15 |
| 03 · [Stop at Closing](#stop-at-closing) | [03-stop-at-closing.c](src/03-stop-at-closing.c) | 20 |
| 04 · [Ticket Session](#ticket-session) | [04-ticket-session.c](src/04-ticket-session.c) | 50 |
| 05 · [Bonus 1: Practice Tracker](#bonus-1--practice-tracker) | [05-practice-tracker.c](src/05-practice-tracker.c) | +25 |
| [Bonus 2 · Check the practice log](#bonus-2--check-the-practice-log) | Same program | +25 |

Run `make` after each edit. Start with zero, one, and two repetitions
before trying a longer list.

## Number the Tickets

Given a count from `0` to `20`, print one `TICKET <number>` line per ticket,
starting at `1`. A count of zero prints nothing. The main job here is
choosing the start, end, and update for the loop counter.

The starter prints three tickets. Change its loop limit to use the
supplied count, then run the checks for zero, one, and three tickets.

## Add Sales

Given a count from `0` to `10`, read that many advance ticket prices
from stdin and return their sum. Prices range from `0` to `100`. Start the
total at zero and add one price on every pass. Return `-1` if a price is
missing. A count of zero returns `0`.

In the tests, `3 15 0 40` means the runner supplies the count `3` and the
function reads `15 0 40`. The expected sum is `55`.

## Stop at Closing

Read walk-up ticket codes, each from `1` to `999`. When you read `0`,
return how many codes came before it. There are at most ten codes, and
`0` is the closing signal. Return `-1` if input ends before you see it.

For input `11 12 0`, return `2`. If `0` comes first, return `0`.

## Worked example · Trace a full ticket session

Read `2 20 40 71 0` from left to right.

1. `2` tells Add Sales to read exactly two prices. The running total
   goes from `0` to `20` to `60`.
2. Stop at Closing reads `71` and counts one walk-up. It then reads `0`
   and stops before increasing the count again.
3. Number the Tickets prints three tickets for the two advance admissions
   and one walk-up. The report shows advance sales of `60` and one walk-up.

## Ticket Session

**Milestone**

Read an advance ticket count from `0` to `10`, the prices for those
tickets, and then up to ten walk-up codes ending in `0`. Reuse the three
Exercises. Print the advance sales total and the walk-up count after the
tickets. If Add Sales or Stop at Closing returns `-1`, report the error
to stderr and exit with status `1` before printing any tickets or summary.

```bash
make
printf '2 20 40 71 0\n' | ./bin/ticket-session
```

```text
TICKET 1
TICKET 2
TICKET 3
ADVANCE SALES 60
WALK-UPS 1
```

## Bonus 1 · Practice Tracker

Write a fresh program that reads a list of practice times ending in `0`.
Each time is `1..120` minutes. Print the number of sessions and the total
minutes. For `15 25 0`, print:

```text
SESSIONS 2
MINUTES 40
```

## Bonus 2 · Check the practice log

After the normal Practice Tracker check passes, reject a missing stop
value, words in place of a time, times outside `1..120`, and an eleventh
session. The numeric values in these tests fit in an `int`. On error, write
a message to stderr, print no summary, and return `1`.

## Practice · Track the smallest and largest score

In a scratch program, read three scores and print the running minimum and
maximum each time you accept a score. Try `12, 0, 73`. Start with a count
of zero. When you accept the first score, use it to initialize both the
minimum and the maximum.
For each later score, compare it with both values and update whichever
bound it changes. Increment the count for each accepted score.

<details>
<summary>Check your trace.</summary>

The minimum and maximum are `12` and `12` after the first score, `0`
and `12` after the second, and `0` and `73` after the third.

Change the loop limit to one and try just `0`. The count is `1` and both
values are `0`. With a limit of zero, the count is `0` and there is no
minimum or maximum to report.

</details>

## You’re done when

Pass Number the Tickets, Add Sales, Stop at Closing, and Ticket Session.
Trace a run and explain what controls each loop.

<details>
<summary>Self-check · Why does <code>2 20 40 71 0</code> print three tickets? What happens if input ends after <code>71</code>?</summary>

The first number accounts for two advance admissions. The walk-up loop
counts `71` as one admission and uses `0` only as the closing signal. If
input ends after `71`, Stop at Closing returns `-1`. Ticket Session reports
the missing closing code to stderr and exits with status `1`, with no
tickets or summary on stdout.

</details>

Next module: [Designing Functions](../05-functions/README.md).
