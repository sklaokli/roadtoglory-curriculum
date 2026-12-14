# Arc 1 · Ticket Booth

Start after the [Hello, C! exercise](../SUBJECT.md#first-five-minutes). Build
three small functions, then use them together in Group Booking. Run all
commands from this folder.

[Ticket Fare](#ticket-fare) · [Number the Tickets](#number-the-tickets) · [Receipt](#receipt) · [Group Booking](#group-booking)

Work through the numbered files under `src/` in order and implement each
`TODO`. The exercises supply input-reading code in `tests/run-*.c` and share declarations in
`includes/ticket-booth.h`. The starters build, and the checks show what
still needs to work. A line like `(void)age;` keeps the compiler quiet until
you use the parameter. Remove it when you implement the function.
Follow the [C standard and naming convention](../STANDARD.md#naming-convention) and use the
[C test cases](tests/cases.c) for more examples. All input values are
integers within the stated bounds. End every output line with a newline.

## Ticket Fare

**Build.** Complete `int fare_for_age(int age)` using conditions.
For an age from `0` to `120`, return the ticket price from this table.
The supplied runner reads the age and prints the returned price.

| Age | Price |
| --- | --- |
| 0–5 | 0 |
| 6–12 | 20 |
| 13–59 | 40 |
| 60–120 | 20 |

**Example.** Input `12` prints `20`.

**Try it.** Open [01-ticket-fare.c](src/01-ticket-fare.c).

```bash
make bin/ticket-fare
printf '12\n' | ./bin/ticket-fare
make check-ticket-fare
```

<details>
<summary>Hints</summary>

Start with the free fare. Test both sides of a cutoff, such as
`12` and `13`. The child and senior prices happen to match.

</details>

## Number the Tickets

**Build.** Complete `void print_tickets(int quantity)` using a loop.
For a quantity from `0` to `10`, print `TICKET <number>` once per ticket.
Start numbering at `1`. With a quantity of zero, print no lines.

**Example.** Input `3` prints:

```text
TICKET 1
TICKET 2
TICKET 3
```

**Try it.** Open [02-number-tickets.c](src/02-number-tickets.c).

```bash
make bin/number-tickets
printf '3\n' | ./bin/number-tickets
make check-number-tickets
```

<details>
<summary>Hints</summary>

Use the loop counter as the ticket number. Try `1` to check that the loop
prints the final ticket and `0` to check that it prints nothing.

</details>

## Receipt

**Build.** Write `void print_receipt(int unit_price, int quantity)`.
The price is from `0` to `40` and the quantity is from `0` to `10`.
Print `TICKETS <quantity>` and then `TOTAL <unit_price times quantity>`.
Put both output lines in the function so any caller can print a receipt.

**Example.** Input `20 3` prints:

```text
TICKETS 3
TOTAL 60
```

**Try it.** Open [03-receipt.c](src/03-receipt.c).

```bash
make bin/receipt
printf '20 3\n' | ./bin/receipt
make check-receipt
```

<details>
<summary>Hints</summary>

Use both parameters. The first line uses the quantity directly.
The second line prints the result of multiplying the price and quantity.

</details>

## Group Booking

**Deep Boss**

**Build.** Read `age quantity`. Every ticket in the group uses the same
age and fare. Get the unit price from `fare_for_age()`, issue the numbered
tickets with `print_tickets()`, then call `print_receipt()` with the price
and quantity. Use the same bounds as the exercises. A quantity of zero
produces just the receipt.

**Example.** Input `12 3` prints:

```text
TICKET 1
TICKET 2
TICKET 3
TICKETS 3
TOTAL 60
```

**Try it.** Complete `main()` in [04-group-booking.c](src/04-group-booking.c).
The input code is provided, and the build links the functions you checked
individually.

```bash
make bin/group-booking
printf '12 3\n' | ./bin/group-booking
make check-group-booking
```

<details>
<summary>Hints</summary>

Keep the result of the fare function so you can pass it to the receipt
function. Print the tickets before the receipt.

</details>

## Finish the arc

Run `make check` to check all four projects. Record a normal case and an
edge case for each project. See the [course submission instructions](../SUBJECT.md#build-check-and-submit).
Use `make clean` to remove generated executables.

Next arc: [Arrays, Strings, and Structs](../SUBJECT.md#arc-2--arrays-strings-and-structs).
