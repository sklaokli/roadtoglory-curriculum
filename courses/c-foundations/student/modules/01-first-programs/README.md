# Module 1 · First Programs

Compile and run your first C program, then print text and numbers with
`printf()`. You can start here without knowing C.

## Start here

### Club Title

Open [01-club-title.c](src/01-club-title.c) in your editor. In a terminal
at the course folder root, run these commands.

```bash
cd modules/01-first-programs
cc src/01-club-title.c -o club-title
./club-title
```

`cd` moves into the module folder. `cc` compiles the C file into
`club-title`, and `./club-title` runs it. You should see `Code Club`
followed immediately by your terminal prompt. For a line-by-line
explanation of a first C program, see the
[Hello, C! walkthrough](../../SUBJECT.md#first-five-minutes).

Change `"Code Club"` to `"Hello, C!\n"` and save the file. Run the last
two commands again. Check that the text changed and that your prompt
starts on a new line. Then restore `"Code Club"` and save the file.

### Check your first edit

Stay in the module folder and run `make`. Look for
`[PASS] club-title / title without a trailing newline`. You’ll also see
failures for Room Sign, Seat Count, and Club Poster because you’ll fill
in their `TODO`s next. After each edit, look for the line with the name
of the assignment you just worked on.

## Room Sign

In [02-room-sign.c](src/02-room-sign.c), the first line already uses `%c`
to print the single character `'A'`. Replace the `TODO` with a second
`printf()` that uses `%s` for `"10:00"` and `\n` to end the line.

```text
Room A
Time: 10:00
```

```bash
make
./bin/room-sign
```

## Seat Count

Open [03-seat-count.c](src/03-seat-count.c). Use `%d` to print the seat
count and `%%` to print one percent sign. After the check passes, change
`24` to another number and run it again. Restore `24` for the checks.

```text
Seats: 24
Full: 100%
```

```bash
make
./bin/seat-count
```

## Worked example · Format a line and end it

Read `printf("Full: %d%%\n", 75);` from left to right. The `%d` prints
`75`, `%%` prints one percent sign, and `\n` moves the next output to a
new line. The result is `Full: 75%` followed by a newline. Use the same
approach to trace each line of the poster.

## Club Poster

**Milestone**

[04-club-poster.c](src/04-club-poster.c) combines the title, room sign,
seat count, and room code. Use `%d` to print the room code as a decimal number.

```text
Code Club
Room A
Time: 10:00
Seats: 24
Full: 100%
Room code: 26
```

```bash
make
./bin/club-poster
```

## You’re done when

Run `make`. When you see **Module complete. Bonuses are optional.**,
the three Exercises and Club Poster have passed. Then predict how one
small formatting change would affect the output.

<details>
<summary>Self-check · What changes when you remove the newline from the Seats line?</summary>

The next line starts immediately after the seat count, so both appear as
`Seats: 24Full: 100%` on one line. The
[required checks](tests/tests-mandatory.c) compare line breaks as well as
text and numbers.

</details>

<details>
<summary>Predict the output of <code>printf("Ready: %d%%\n", 75);</code>.</summary>

It prints `Ready: 75%` followed by a newline. The `%d` takes the argument
`75`, and `%%` prints one literal percent sign without taking an argument.

</details>

<details>
<summary>Spot the bug in <code>printf("Room %s\n", 'A');</code>.</summary>

`'A'` is a single character and needs `%c`. Use
`printf("Room %c\n", 'A');`. The `%s` format expects a string such as `"A"`.

</details>

<details>
<summary>Fix a title that runs into the next line of output.</summary>

Suppose a title is printed with `printf("Code Club");` and the next call
prints `Room A\n`. Add `\n` either at the end of the title or at the start
of the room call. Run your version and check that the two lines are
separate with no blank line between them.

</details>

Next module: [Numbers and Input](../02-numbers-and-input/README.md).

## Optional Bonuses

Try these after Club Poster passes. `make` runs Bonus 2 after Bonus 1 passes.

### 05 · Bonus 1: Game Result Card

Open [05-game-result.c](src/05-game-result.c) and write the code in
`main()`. Build on the required exercises and Milestone to make a game
result card. Print the title as plain text, then use `%s` for the player
name, `%c` for the grade, `%d` for the score, `%%` for the percent sign, and
`%x` to print the match number in hexadecimal. In
`printf("Match ID: %x\n", 42u);`, the `u` makes `42u` an unsigned integer
and `%x` prints it as `2a`. Try `16u` to see how hexadecimal represents
sixteen, then restore `42u` before running the checks.

```text
Game Result
Player: Ada
Grade: B
Score: 24
Accuracy: 100%
Match ID: 2a
```

```bash
make
```

The [normal-output check](tests/tests-bonus.c) awards 25 points for the complete
card. Start with a title that compiles and runs, then add one line at a time.

### Bonus 2 · Protect the Game Result Card

Once Bonus 1 passes, handle a write failure in the card program. Keep the
same output and exit status `0` when printing works. If writing stdout
fails, print an error message to stderr and exit with status `1`.

After the last `printf()`, use `fflush(stdout)` to send buffered text.
`EOF` from `fflush()` or a set error indicator from `ferror(stdout)` means
a write failed.

```bash
make
```

The [protection check](tests/tests-bonus.c) sends the card to Linux's
`/dev/full`, which rejects writes. The command checks normal output first.
