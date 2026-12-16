# Course Project · Score Summary CLI

Build a C17 terminal program that reads scores, applies rules, and reports
summary statistics. Start after [Designing Functions](modules/05-functions/README.md). Use
focused functions for jobs such as checking the score range, calculating
the average, or printing the report. Choose their parameters and return
values yourself.

## Input and behavior

- Read whole numbers from stdin, one per line. The required numeric inputs fit
  in an `int`. Read without printing prompts so you can check the output with a pipe.
- Accept scores from `0` through `100`. A score outside that range, except
  `-1`, prints `Score out of range` to stderr and leaves the count and
  statistics unchanged. Continue reading.
- Stop at `-1` or after accepting the tenth score, whichever comes first.
  Print the summary immediately on either stop condition and return `0`.
- If reading fails before either stop condition, print
  `Expected a score or -1` to stderr, print no summary, and return `1`.
  This includes input ending early and a word appearing where a number is
  expected. Check whether the input conversion read one value before using it.
- With no accepted scores, print `No scores entered` on its own line.
  Otherwise, print the count, minimum, maximum, and average as shown below.
  Print the average with two digits after the decimal point. End each
  report and diagnostic line with a newline.

## Run and check

Save your program as `score-summary.c` in the course root folder. From that
folder, run these commands to build it and pipe in a sample.

```bash
cc -std=c17 -Wall -Wextra -Werror score-summary.c -o score-summary
printf '0\n1\n-1\n' | ./score-summary
```

```text
COUNT 2
MIN 0
MAX 1
AVERAGE 0.50
```

Try these cases with one number per line.

| Input | Expected behavior |
| --- | --- |
| `70, 80, 90, -1` | Count 3, min 70, max 90, average 80.00 |
| `0, -1` | Count 1, min 0, max 0, average 0.00 |
| `101, 75, -1` | One range diagnostic on stderr, then count 1, min 75, max 75, average 75.00 on stdout |
| `-1` | `No scores entered` on stdout |
| `0, 1, 2, 3, 4, 5, 6, 7, 8, 100` | Stop at ten scores. Count 10, min 0, max 100, average 13.60 |
| `75` followed by end of input | One input diagnostic on stderr, no summary, status 1 |
| `hello` | One input diagnostic on stderr, no summary, status 1 |

## Submit and explain

Submit your source and a short README with the build command, what the
program does, and the cases you ran. Explain what happens when the only
accepted score is `0`, how you avoid dividing by zero, and why you chose
the parameters and return value of one helper. Use these prompts to check
your work on your own or to prepare for cohort Self-defense.

**Bonus.** Recover from a word where a score is expected. Report the failed
input, discard the rest of that line, and continue with the next line.
Input ending before either stop condition still ends the program with
status `1`.
