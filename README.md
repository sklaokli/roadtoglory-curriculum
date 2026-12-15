# Road to Glory

Road to Glory is a project-based programming curriculum. You build small
programs, check how they behave, and explain your own code.

## Start here

If you received the student archive, extract it and open a terminal in the
`rtg-foundational-c` folder. From the directory containing the archive, run
`tar -xzf rtg-foundational-c-student.tar.gz` to extract it.

Open the [Module 1 workbook](courses/c/01-first-programs/README.md#start-here)
and start with **Club Title**. You can begin without knowing C. You'll need
a text editor, a Linux terminal, a C17 compiler available as `cc`, and
GNU Make. Debian on WSL or in a virtual machine works.

Club Title is ready to run. In the exercises that follow, edit the starter
code at the `TODO` comments. Expect some checks to fail until you fill in
the missing behavior.

After an edit, run `make` from the repository root or inside the current module.
It rebuilds changed files, runs the tests, and shows the required and bonus
scores. Read the printed results to see which checks pass. Use
`NO_COLOR=1 make` for plain text or `CLICOLOR_FORCE=1 make`
to keep color in a pipe.

## Course references

- [Foundational C roadmap and course instructions](courses/c/SUBJECT.md)
- [Foundational C Course Project](courses/c/PROJECT.md)
- [Glossary](GLOSSARY.md)
- [C standard](courses/c/STANDARD.md)

## Repository layout

[`courses/c/`](courses/c/) contains the subject, five workbooks, and the
Course Project. Each module has a `README.md` workbook, numbered C files under
`src/`, headers under `include/`, and C checks under `tests/`. First Programs
uses one `main()` per exercise. In the later modules, the Milestone and bonus
programs have their own `main()`. The first three exercises are functions
that the Milestone and tests call directly.

Use `make clean` to clear build files and `make fclean` to remove the
binaries too.
