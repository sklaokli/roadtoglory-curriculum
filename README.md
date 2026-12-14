# Road to Glory

Road to Glory is a project-based programming curriculum. You build small
programs, check how they behave, and explain your own code.

## Start here

Open the [Arc 1 workbook](courses/c/01-first-programs/README.md#start-here)
and start with **Club Title**. You can begin without knowing C. You'll need
a text editor, a terminal, `cc`, and Make. Debian on WSL or in a virtual
machine works.

Club Title is ready to run. In the exercises that follow, edit the starter
code at the `TODO` comments. Expect some checks to fail until you fill in
the missing behavior.

After an edit, run `make` from the repository root or inside the current arc.
It rebuilds changed files, runs the tests, and shows the required and bonus
scores. Use `NO_COLOR=1 make` for plain text or `CLICOLOR_FORCE=1 make`
to keep color in a pipe.

## Course references

- [Foundational C roadmap and course instructions](courses/c/SUBJECT.md)
- [Glossary](GLOSSARY.md)
- [C standard](courses/c/STANDARD.md)

## Repository layout

| Folder | Contents |
| --- | --- |
| [`courses/c/`](courses/c/) | The Foundational C subject and one folder per arc. |
| [`courses/linux/`](courses/linux/) | Linux project folders. |

Each of the five arcs has a `README.md` workbook, numbered C files under
`src/`, headers under `include/`, and C checks under `tests/`. First Programs
uses one `main()` per exercise. In the later arcs, the Deep Boss and bonus
programs have their own `main()`. The first three exercises are functions
that the Deep Boss and tests call directly.

Use `make clean` to clear build files and `make fclean` to remove the
binaries too.
