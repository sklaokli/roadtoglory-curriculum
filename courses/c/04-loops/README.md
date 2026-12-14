# Arc 4 · Loops

Start after [Decisions](../03-decisions/README.md). Use the
[provided function signatures](include/ticket-session.h).

- **You’ll reuse** integer input, addition, and conditions.
- **You’ll learn** to repeat a step, keep a running total, and stop when a condition or an input value tells you to.

## Start here

| Exercise | File | Points |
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

## Ticket Session

Read an advance ticket count, the prices for those tickets, and then the
walk-up ticket codes ending in `0`. Reuse Add Sales for the prices, Stop at
Closing for the walk-up count, and Number the Tickets for all admissions.
Print the advance sales total and the walk-up count after the tickets.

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

Next arc: [Designing Functions](../05-functions/README.md).
