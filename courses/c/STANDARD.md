# Road to Glory C Standard

A short standard for writing and reviewing course code, inspired by [42’s Norm](https://github.com/42School/norminette/blob/master/pdf/en.norm.tex).

## Code

1. Use C17. Build without warnings and pass the module’s C checks.
2. Use four spaces for indentation and braces around control blocks.
3. Keep each function focused. Use a helper when it makes the steps easier to read or test.
4. Use `int` for ordinary whole numbers when the inputs and every intermediate result fit. Use `size_t` for sizes and counts returned by library functions. Choose a wider integer type when the stated range requires it.
5. Check input conversions before using the values. Send results to stdout and diagnostics to stderr. Return `0` on success and a nonzero status on failure.
6. Comment on reasoning a reader needs, such as a bound or who frees allocated memory. Let clear code explain what it does.

## Naming convention

Use descriptive English names. Keep the same assignment name in the workbook,
source file, executable, and check target.

| What | Convention | Example |
| --- | --- | --- |
| Module folder | Two-digit module number and a lowercase, hyphenated name | `02-numbers-and-input/` |
| Module source | Two-digit assignment number within the module, followed by its name | `src/01-head-count.c` |
| Module header | Use the Milestone name in lowercase with hyphens | `include/club-check-in.h` |
| Test files | Use `tests.h` for declarations and group cases by whether they are required | `include/tests.h`, `tests/tests-mandatory.c`, `tests/tests-bonus.c` |
| Executable | Use the assignment name without its number | `bin/club-check-in` |
| C functions, variables, and struct tags | Use `snake_case`. Name functions for what they do and variables for what they hold. | `fare_for_age`, `unit_price`, `struct test_case` |
| Macros and header guards | Use `UPPER_SNAKE_CASE`. | `TICKET_BOOTH_H` |

## Assignments and checks

- State the goal, input, output, and bounds. Show one example learners can run.
- Keep input ranges small enough to teach the intended skill. Introduce wider types when numeric range is part of the lesson.
- Write C checks for a normal case and the boundaries that change the result. Compare the full output, including spaces and any required line breaks.

During Self-defense, point to the code that handles one boundary and explain why your chosen type can hold the result.
