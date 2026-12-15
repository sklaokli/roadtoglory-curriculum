# Module 3 · Decisions

Start after [Numbers and Input](../02-numbers-and-input/). Use the
[provided function signatures](include/booking-decision.h).

- **You’ll reuse** integer input, variables, and formatted output.
- **You’ll learn** to compare values, combine conditions, and choose what happens with `if` and `else`.

## Start here

| Exercise | File | Points |
| --- | --- | ---: |
| 01 · [Fare Band](#fare-band) | [01-fare-band.c](src/01-fare-band.c) | 15 |
| 02 · [Seat Check](#seat-check) | [02-seat-check.c](src/02-seat-check.c) | 15 |
| 03 · [Opening Hours](#opening-hours) | [03-opening-hours.c](src/03-opening-hours.c) | 20 |
| 04 · [Booking Decision](#booking-decision) | [04-booking-decision.c](src/04-booking-decision.c) | 50 |
| 05 · [Bonus 1: Library Visit](#bonus-1--library-visit) | [05-library-visit.c](src/05-library-visit.c) | +25 |
| [Bonus 2 · Check the input](#bonus-2--check-the-input) | Same program | +25 |

Run `make` after each edit. The checks call the first three functions
directly. Booking Decision and Library Visit each have their own `main()`.

## Fare Band

Return a ticket fare for an age from `0` to `120`.

| Age | Fare |
| --- | ---: |
| 0–5 | 0 |
| 6–12 | 20 |
| 13–59 | 40 |
| 60–120 | 20 |

Test ages `5` and `6` to see the first change. Try `59` and `60` to see the
last one. Checking the age bands in order lets you stop at the first match.

## Seat Check

Return `1` if the requested number of seats fits and `0` otherwise.
The request is from `1` to `10`, and available seats range from `0` to `10`.
Try a request for three seats with three available, then with two.

## Opening Hours

Return `1` if the venue is open and `0` otherwise. The input hour is a
whole number from `0` to `23`. The venue opens at `9` and closes at `17`.
Use `&&` to require both conditions: at or after opening, and before closing.

## Booking Decision

**Milestone**

Read four integers in order: `age requested available hour`. Use the
same bounds as the Exercises.

1. Print `CLOSED` if the venue is closed.
2. Otherwise, print `SOLD OUT` if the request exceeds the available seats.
3. Otherwise, print `FARE <price>` using the fare for **one** seat.

Call the three exercise functions. With input `25 2 0 17`, the result is
`CLOSED` because opening hours are checked first.

```bash
make
printf '12 2 3 10\n' | ./bin/booking-decision
```

Expected output: `FARE 20`.

## Bonus 1 · Library Visit

Write a fresh program that reads `age hour seats`. Ages are `0..120`,
hours are `0..23`, and free seats are `0..10`. Print the first applicable
result:

1. `CLOSED` if it is before `10` or at or after `16`.
2. `FULL` if no seats are available.
3. `JUNIOR PASS` for someone under `18`.
4. `ADULT PASS` otherwise.

For input `17 10 2`, print `JUNIOR PASS`.

## Bonus 2 · Check the input

After the normal Library Visit check passes, handle missing values, words
in place of numbers, and integers outside the stated ranges. For example,
`18 24 2` has an invalid hour. Print an error to stderr, return `1`, and
print no pass or status line. The numeric values in these tests fit in an
`int`.

Next module: [Loops](../04-loops/README.md).
