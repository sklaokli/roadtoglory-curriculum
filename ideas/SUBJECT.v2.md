# 01 · Libunix

**Track:** Unix foundations  
**Environment:** Debian WSL or a Debian VM, as an ordinary user  
**Prerequisites:** Basic C, Bash, and Git. You should know how to compile and
run a small C program.

## 1. Mission

Build six small Unix commands from scratch. Use them to inspect files, feed a
pipeline, and copy a fixture. This project teaches how a command receives
arguments, opens files, reads and writes bytes, reports errors, and returns
control to the shell.

By the end, you should be able to:

- Explain why stdout and stderr can be redirected independently.
- Distinguish a pathname, an open file descriptor, and a directory entry.
- Explain why a single `read()` or `write()` call may transfer fewer bytes than
  requested.
- Predict what a command will output and what exit status it will return.

## 2. Rules and setup

Start in your curriculum folder:

```bash
mkdir -p ~/src/linux/01-libunix
cd ~/src/linux/01-libunix
command -v cc make
```

Use the C compiler and Make already installed on Debian. Work in your Linux
home directory. No elevated privileges or third-party dependencies are
required. Use temporary fixtures when testing copy and error cases.

### Allowed and forbidden interfaces

#### Language and build

C17 with POSIX.1-2008 interfaces. Build with
`-std=c17 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Werror`.

#### File contents and data output

Use `open()`, `read()`, `write()`, and `close()` as appropriate. Use `fstat()`
to check the source type for copying.

#### Working directory and directory entries

Use `getcwd()` for the current directory. Use `opendir()`, `readdir()`, and
`closedir()` for directory contents.

#### Support code

Standard C helpers for strings, allocation, and sorting are allowed. For
example, `strcmp()` and `qsort()` are fine. You may format strings in memory
and use standard diagnostics such as `perror()`. You may use `unlink()` to
clean up a destination created by your copy command after an I/O failure.

#### Forbidden in the implementation

Do not invoke existing commands through `system()`, `popen()`, `exec*()`, or
any equivalent mechanism. Do not use stdio streams for reading file contents or
writing command results. In particular, do not substitute `fopen()`, `fread()`,
`fwrite()`, `getline()`, or `printf()` to stdout for descriptor-based I/O.

#### Tests and investigation

Bash, stock Linux commands, and comparisons with your system utilities are
allowed. The implementation restrictions apply to the six programs, not to your
tests.

Use the local manuals as you reach each topic. Start with `man 2 read`,
`man 2 write`, and `man 2 open`. For the later tools, use `man 3 getcwd`,
`man 3 readdir`, and `man 2 fstat`. Look for return values, short transfers,
and how each call reports errors.

### Submission files and limits

#### Required

`SUBJECT.md`, `README.md`, `Makefile`, C source under `src/`, and a runnable
`tests/check.sh`.

#### Optional

`include/`, reusable C helpers, and small fixtures under `tests/fixtures/`.

#### Excluded from Git

Compiled programs, object files, temporary fixtures, and generated test output.

#### Layout and style

Make builds all six executables under `bin/`. Name and split source files as
you see fit. There is no file-count or line-count limit.

#### Runtime and input

Stream file contents using a bounded buffer. Tests use trusted local fixtures,
regular files up to 16 MiB, and directories with up to 1,000 entries. Recursive
traversal, special destination files, and concurrent filesystem changes are
outside the required scope.

## 3. Mandatory part

### Common rules

- Send command results to **stdout** and diagnostics to **stderr**. A
  successful copy produces no output.
- Exit with `0` for success, `1` for a detected operational error, or `2` for
  an invalid number of arguments.
- Give diagnostics enough context to identify the command and the failing path
  or operation. Exact diagnostic wording is your choice.
- Finish short writes before moving on. Treat a short read as data received and
  a zero-byte read as end of input. Handle read and write interruptions where
  appropriate.
- Implement the interfaces below. Full compatibility with the GNU utilities is
  outside the project scope.

### Command interfaces

#### M1 · `lu-echo [ARG ...]`

Print arguments separated by one space and finish with a newline. Preserve
literal argument content, including empty arguments. With no arguments, print
one newline. Every argument is literal, including `-n`.

#### M2 · `lu-cat [FILE ...]`

Copy bytes to stdout in operand order. Read stdin for `-` or when no operands
are supplied. If an input file fails, report the failure, process remaining
operands when stdout is usable, and return `1`. Preserve binary data exactly.

#### M3 · `lu-wc [FILE]`

Print **lines, words, bytes**, in that order, separated by one space and
followed by a newline. Read stdin when the operand is absent or is `-`. A line
is counted for each newline byte. A word is a maximal run of bytes between
ASCII whitespace characters. Carry word state across reads.

#### M4 · `lu-pwd`

Print the physical absolute working directory followed by a newline. Reject
extra arguments.

#### M5 · `lu-cp SOURCE DEST`

Copy a regular file into a new file. Reject an existing destination, including
a symlink. Preserve bytes. Create the destination with normal file permissions
subject to the umask. If copying fails after creating it, attempt to remove the
incomplete destination and report any cleanup failure. Metadata copying is
outside scope.

#### M6 · `lu-ls [DIR]`

List one directory, defaulting to `.`. Omit all names starting with `.`. Sort
the remaining names in bytewise order, and print one name per line. There is no
recursion, option parsing, extra metadata, or quoting.

For `lu-wc`, ASCII whitespace means space, tab, newline, carriage return,
vertical tab, and form feed. For `lu-cp` and `lu-ls`, operands are literal
paths. For `lu-ls`, tests use names without embedded newlines.

### Build interface

- `make` or `make all` builds `bin/lu-echo`, `bin/lu-cat`, `bin/lu-wc`,
  `bin/lu-pwd`, `bin/lu-cp`, and `bin/lu-ls`.
- A second `make` with unchanged inputs does not recompile or relink.
- `make clean` removes intermediate build files. `make fclean` also removes the
  six executables.
- `bash tests/check.sh` runs the repeatable checks after a build and exits
  nonzero on failure.

### First expected result

```bash
printf 'one two\nthree' | ./bin/lu-cat | ./bin/lu-wc
```

Expected stdout is `1 3 13` followed by a newline. The final word has no
trailing newline in the input. It still counts as a word.

## 4. Milestones

### 1. Observe

Run this in Bash.

```bash
printf 'one two\nthree' | wc
```

Try redirecting a command's stdout and stderr to different files.

**Check before moving on.** Explain what flows through the pipe and predict the
three counts.

### 2. Handle bytes

Build `lu-echo` and `lu-cat` with working stdout and error paths.

**Check before moving on.** Pass text through a pipeline, compare a binary
fixture with `cmp`, and test a missing file.

### 3. Keep state and resolve paths

Add `lu-wc` and `lu-pwd`.

**Check before moving on.** Count a word that spans multiple reads. Use a
symlink to enter a directory and check the physical path.

### 4. Work with files and directories

Add `lu-cp` and `lu-ls`.

**Check before moving on.** Verify that copying cannot overwrite an existing
file and listing skips hidden entries.

### 5. Evaluate

Add the repeatable checks and write the run instructions.

**Check before moving on.** Run the suite from a clean build and complete the
self-review.

If you're stuck on a milestone, reduce it to one fixture and one expected
result. For the word count, try an empty file, then bytes without a final
newline, then a long word. Investigate which assumption first fails.

## 5. Bonus part

After the mandatory checks pass, add an explicit option to one tool while
preserving its mandatory behavior. For example, add a separate long-format
listing mode under `lu-ls --long [DIR]`. Document the behavior for symlinks,
add a fixture that includes one, and test the result. Keep the original listing
format unchanged when the option is absent.

## 6. Submission

```text
01-libunix/
├── SUBJECT.md
├── README.md
├── Makefile
├── src/
├── tests/
│   └── check.sh
└── .gitignore        # Recommended for build products
```

In your README, write the build commands, one useful pipeline, your supported
command forms, and how to run the tests. Keep `bin/` and any build
intermediates out of Git.

## 7. Evaluation and defense

Run the checks from the repository root after `make`. The following examples
can be run as one Bash block. They use a scratch directory and return nonzero
at the first failed assertion.

```bash
(
    set -euo pipefail
    export LC_ALL=C
    workdir="$(mktemp -d /tmp/libunix.XXXXXXXX)"
    trap 'rm -rf -- "$workdir"' EXIT

    printf 'two words \n' > "$workdir/expected"
    ./bin/lu-echo 'two words' '' > "$workdir/actual"
    cmp "$workdir/expected" "$workdir/actual"

    printf 'A\000B\n' > "$workdir/input"
    ./bin/lu-cat "$workdir/input" > "$workdir/actual"
    cmp "$workdir/input" "$workdir/actual"

    printf '1 3 13\n' > "$workdir/expected"
    printf 'one two\nthree' | ./bin/lu-cat | ./bin/lu-wc > "$workdir/actual"
    cmp "$workdir/expected" "$workdir/actual"

    head -c 1048576 /dev/zero | tr '\000' 'x' > "$workdir/long"
    printf '0 1 1048576\n' > "$workdir/expected"
    ./bin/lu-wc "$workdir/long" > "$workdir/actual"
    cmp "$workdir/expected" "$workdir/actual"

    mkdir "$workdir/visible"
    ln -s visible "$workdir/alias"
    binary_dir="$PWD/bin"
    (
        cd -L "$workdir/alias"
        "$binary_dir/lu-pwd"
    ) > "$workdir/actual"
    printf '%s\n' "$workdir/visible" > "$workdir/expected"
    cmp "$workdir/expected" "$workdir/actual"

    ./bin/lu-cp "$workdir/input" "$workdir/copy"
    cmp "$workdir/input" "$workdir/copy"
    printf 'leave this alone\n' > "$workdir/expected"
    cat "$workdir/expected" > "$workdir/copy"
    status=0
    ./bin/lu-cp "$workdir/input" "$workdir/copy" 2>"$workdir/error" || status=$?
    test "$status" -eq 1
    test -s "$workdir/error"
    cmp "$workdir/expected" "$workdir/copy"

    touch "$workdir/visible/b" "$workdir/visible/a name" "$workdir/visible/.hidden"
    printf 'a name\nb\n' > "$workdir/expected"
    ./bin/lu-ls "$workdir/visible" > "$workdir/actual"
    cmp "$workdir/expected" "$workdir/actual"

    status=0
    ./bin/lu-cat "$workdir/missing" "$workdir/input" >"$workdir/actual" 2>"$workdir/error" || status=$?
    test "$status" -eq 1
    test -s "$workdir/error"
    cmp "$workdir/input" "$workdir/actual"

    status=0
    ./bin/lu-pwd extra >"$workdir/actual" 2>"$workdir/error" || status=$?
    test "$status" -eq 2
    test ! -s "$workdir/actual"
    test -s "$workdir/error"

    printf 'Libunix smoke checks passed.\n'
)
```

Expand your own suite with an empty input, an empty directory, several files
passed to `lu-cat`, and a copy destination that is a symlink. Check that
`make fclean` removes the compiled programs, then rebuild and run your tests.

### Self-defense

1. Explain how bytes travel from `lu-cat` to `lu-wc` through the shell
   pipeline.
2. Predict what happens if the first file passed to `lu-cat` is missing and the
   second is readable.
3. Run that case and record stdout, stderr, and the exit status. Explain how
   the evidence supports or corrects your prediction.
4. Explain why checking that a destination does not exist and then opening it
   are separate operations, and how your copy handles the existence check at
   creation.

You pass when all mandatory checks pass and you can explain one normal case and
one failure using evidence from your own run.
