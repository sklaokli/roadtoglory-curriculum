# Student course export

Student handouts are built strictly from each course's allowlist manifest
(`courses/<course>/course.toml`). Run `make export` (or
`python3 tools/export-course.py c-foundations`) with Python 3.11+ installed.
The default archive for Foundational C is
`dist/rtg-foundational-c-student.tar.gz`. Pass `--output <path>` for another
release name. The exporter refuses to overwrite an existing file.

By default, the exporter refuses to package a dirty Git working tree so every
release maps cleanly to a committed revision. Pass `--allow-dirty` during
local iteration. Each exported archive includes a `VERSION` file recording the
course id, version, and source Git revision.

## Public vs. private boundary

- `courses/<course>/student/` contains only learner-facing files (workbooks,
  starters, headers, public checks, and course Makefile).
- `courses/<course>/instructor/` holds private reference solutions, grading
  suites, and rubrics. It is never exported.
- Shared files declared in `course.toml` (such as `docs/GLOSSARY.md`,
  `docs/standards/c-standard.md`, and `harness/c/`) are vendored into the
  student archive at export time.
- Everything else at the HQ root (`ideas/`, `business/`, `agents/`, `tools/`,
  `docs/`) stays private and outside the export surface.

Run `make verify` (`python3 tools/verify-course.py c-foundations`) before
cutting a release. Verification builds a fresh export in a temporary folder,
checks for forbidden paths or solution markers, compiles every starter cleanly,
overlays `instructor/solutions/`, and confirms all required and bonus checks
pass.

## Distributing a handout

Give learners the `.tar.gz` archive. Running
`tar -xzf rtg-foundational-c-student.tar.gz` extracts it into a clean
`rtg-foundational-c/` folder. For a Git-based handout, initialize a fresh
repository in that extracted folder and commit the student files there.
