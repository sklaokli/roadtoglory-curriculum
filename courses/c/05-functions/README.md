# Module 5 · Designing Functions

Start after [Loops](../04-loops/README.md).

- **You’ll reuse** integer input, fare decisions, counted loops, and formatted output.
- **You’ll learn** to choose what a function takes, what it returns, and which work belongs in the caller.

Sketch the function's inputs, return value, and job before opening the
[public declarations](include/ticket-booth.h). Use those names to run the
checks. You choose any helpers you need inside the exercise.

## Start here

| Exercise | File | Points |
| --- | --- | ---: |
| 01 · [Fare Function](#fare-function) | [01-fare-function.c](src/01-fare-function.c) | 15 |
| 02 · [Ticket Printer](#ticket-printer) | [02-ticket-printer.c](src/02-ticket-printer.c) | 15 |
| 03 · [Receipt Function](#receipt-function) | [03-receipt-function.c](src/03-receipt-function.c) | 20 |
| 04 · [Ticket Booth](#ticket-booth) | [04-ticket-booth.c](src/04-ticket-booth.c) | 50 |
| 05 · [Bonus 1: Workshop Packs](#bonus-1--workshop-packs) | [05-workshop-packs.c](src/05-workshop-packs.c) | +25 |
| [Bonus 2 · Protect the pack calculation](#bonus-2--protect-the-pack-calculation) | Same program | +25 |

Run `make` after each edit. Before filling in a `TODO`, identify what
the caller already knows and what it needs back.

## Fare Function

Design a function that receives a ticket type and returns the fare as
an `int`. Type `1` costs `20` and type `2` costs `40`. The caller needs
the price for the ticket and the receipt, so the function returns it.

## Ticket Printer

Design a function that receives a ticket number and a unit price. It
prints one line, such as `TICKET 3: 40`, and returns no value. The caller
decides which ticket number to pass and how often to call it.

## Receipt Function

Print a receipt from the quantity and unit price. Think of the calculation
and printing as two jobs: a helper can return `quantity * unit_price`,
then the receipt function prints the count and total.

For two tickets at `20` each, print:

```text
COUNT 2
TOTAL 40
```

## Ticket Booth

**Milestone**

Imagine these steps were all written inside `main()`: read the input,
choose a fare, print a ticket for each person, and print a receipt. Trace
that version on paper, then mark the pieces that belong in a function.

Read a ticket type (`1` or `2`) and a quantity (`0..10`). Look up the fare
once, call the ticket printer for each ticket, then print the receipt.
For zero tickets, print the receipt with a count and total of zero.

```bash
make
printf '1 2\n' | ./bin/ticket-booth
```

```text
TICKET 1: 20
TICKET 2: 20
COUNT 2
TOTAL 40
```

## Bonus 1 · Workshop Packs

Write a fresh program. Read an attendee count (`0..20`) and a pack size
(`1..5`). Print a label for each full pack, the number of full packs, and
the number of attendees left over. Before coding, choose which functions
will handle the calculation and printing.

For input `9 4`, print:

```text
PACK 1
PACK 2
PACKS 2
LEFT 1
```

## Bonus 2 · Protect the pack calculation

After normal output passes, reject missing values, words in place of
numbers, and integer values outside the allowed ranges. Check the pack
size before dividing so `0` can never be used as the divisor. On error,
print a message to stderr, print no report, and return `1`.

## Course Project

Run `make` from the repository root to see the scores for all five modules.
Then build the [Score Summary CLI](../PROJECT.md) to apply the skills from
all five modules in one program.
