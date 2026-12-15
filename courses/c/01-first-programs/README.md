# Module 1 · First Programs

- **You’ll reuse** basic text editing. You can start here without knowing C.
- **You’ll learn** to compile and run a C file and print text and numbers with `printf()`.

## Start here

Open a terminal in this folder and start with Club Title. Use the table to
find what to do and which file to edit. If you need help with your first
compile, see the [Hello, C! walkthrough](../SUBJECT.md#first-five-minutes).

| Exercise | File to edit | Points |
| --- | --- | ---: |
| 01 · [Club Title](#club-title) | [01-club-title.c](src/01-club-title.c) | 15 |
| 02 · [Room Sign](#room-sign) | [02-room-sign.c](src/02-room-sign.c) | 15 |
| 03 · [Seat Count](#seat-count) | [03-seat-count.c](src/03-seat-count.c) | 20 |
| 04 · [Club Poster](#club-poster) | [04-club-poster.c](src/04-club-poster.c) | 50 |
| **Required total** | | **100** |
| 05 · [Bonus 1: Game Result Card](#05--bonus-1-game-result-card) | [05-game-result.c](src/05-game-result.c) | +25 |
| [Bonus 2: Protect the same program](#bonus-2--protect-the-game-result-card) | Same file as Bonus 1 | +25 |

## Scoring

Run `make` after an edit to rebuild, test, and see your score out of **150**.
An exercise earns its points when all its cases pass. Both bonuses are
optional. `make` skips both bonus stages until all required checks pass,
then skips Bonus 2 until Bonus 1 passes.

## Club Title

Print `Code Club` with no newline after it. Open [01-club-title.c](src/01-club-title.c).

```bash
cc src/01-club-title.c -o club-title
./club-title
```

The first command compiles the C file. The second runs it. Your terminal
prompt may appear immediately after `Code Club`. Add `\n` inside the
quotes, compile again, and compare the two runs. Restore the original
line before running the checks.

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

## Club Poster

**Milestone**

[04-club-poster.c](src/04-club-poster.c) combines the title, room sign,
and seat count. Use `%d` for the room code, just as you did for the seat count.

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

## 05 · Bonus 1: Game Result Card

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

## Bonus 2 · Protect the Game Result Card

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

## Self-check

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

## Finish the module

After an edit, run `make` to rebuild the changed program and see the full score. The
[C test cases](tests/tests-mandatory.c) show the exact required output.
Use `make clean` to remove build files or `make fclean` to remove the
executables too.

Next module: [Numbers and Input](../02-numbers-and-input/README.md).
