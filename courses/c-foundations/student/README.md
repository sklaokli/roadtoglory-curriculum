# Road to Glory

Road to Glory is a programming curriculum. You build small programs,
check how they behave, and explain your own code.

## Start here

[Run your first C program](modules/01-first-programs/README.md#club-title).
Start with Club Title in Module 1. You'll need a text editor, a Linux
terminal, and a C17 compiler available as `cc`. Debian on WSL or in a
virtual machine works. You'll use GNU Make when you're ready to check
your first edit.

If you received the student archive, run `tar -xzf rtg-foundational-c-student.tar.gz`
from the directory containing it, then open a terminal in the extracted
`rtg-foundational-c` folder.

## Course references

- [Foundational C roadmap and course instructions](SUBJECT.md)
- [Foundational C Course Project](PROJECT.md)
- [Glossary](GLOSSARY.md)
- [C standard](STANDARD.md)

## Course layout

[`modules/`](modules/) contains the five workbooks, alongside `SUBJECT.md`,
`STANDARD.md`, `GLOSSARY.md`, and the Course Project in `PROJECT.md`. Each
module has a `README.md` workbook, numbered C files under `src/`, headers
under `include/`, and C checks under `tests/`. First Programs uses one
`main()` per exercise. In the later modules, the Milestone and bonus
programs have their own `main()`. The first three exercises are functions
that the Milestone and tests call directly.

Use `make clean` to clear build files and `make fclean` to remove the
binaries too. Use `NO_COLOR=1 make` for plain output or
`CLICOLOR_FORCE=1 make` to keep color in a pipe.
