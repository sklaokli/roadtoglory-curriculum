# Road to Glory

Road to Glory is a project-based programming curriculum. You build small
programs, check how they behave, and explain your own code.

## Start here

Begin with the [Foundational C course](courses/c/SUBJECT.md#first-five-minutes).
You can start without knowing C. Use a text editor and a terminal with a C
compiler (`cc`). Debian on WSL or in a virtual machine works. Start with
`cc`, then use Make to build the arc projects and run their C checks.

Build and run `hello.c`, then open [Arc 1 · First Programs](courses/c/01-first-programs/)
and try **Club Title**, your first project.
The [course subject](courses/c/SUBJECT.md) has the full roadmap,
assignment requirements, and worked examples.

After an edit, run `make` from the repository root or inside First Programs.
It rebuilds changed files, runs the tests, and shows the required and bonus
scores. Use `NO_COLOR=1 make` for plain text or `CLICOLOR_FORCE=1 make`
to keep color in a pipe.

## How the course works

The Foundational C roadmap has five arcs and 20 required projects. Each arc has **three
Micro-Projects and one Deep Boss**. A Micro-Project practices one main skill.
The Deep Boss brings those skills together in a larger program.

Start with one example, then use the checks to try boundary cases. When you
get stuck, work through the guide or try a hint. Finish with a short
**Explain Your Code (Self-defense)** walkthrough. Predict the result, run the
program, and point to the code that explains what happened.

See the [glossary](GLOSSARY.md) for terms used across the curriculum.
Use the [C standard](courses/c/STANDARD.md) when writing or reviewing code.

## Repository layout

| Folder | Contents |
| --- | --- |
| [`courses/c/`](courses/c/) | The Foundational C subject and one folder per arc. |
| [`courses/linux/`](courses/linux/) | Linux project folders. |

First Programs is the active pilot. It has a `README.md` workbook, numbered
C files under `src/`, headers under `include/`, and C checks under `tests/`.
Each exercise has a `main()` so a learner can compile one file directly.
Arcs 2–5 are placeholder folders with `.gitkeep`.

`make test` runs the same build and checks as `make`. Use `make clean`
to clear build files and `make fclean` to remove the binaries too.
