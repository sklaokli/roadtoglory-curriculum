# Foundational C student export

Run `bash scripts/export-student.sh` with Python 3 installed. The archive is
`dist/rtg-foundational-c-student.tar.gz`. Pass a different output path for another
release. The script refuses to overwrite an existing file. It reads the
current working tree, including uncommitted curriculum edits.

The export includes the learner README and glossary, the five modules,
the build and check files, and the Course Project. The source uses trailing
`Instructor solution` block comments for private answer code. The script strips
those blocks and stops if it finds a solution label in an unexpected format.
Keep private notes, strategy, and drafts outside the exported paths.

Give learners the `.tar.gz` archive. Running
`tar -xzf rtg-foundational-c-student.tar.gz` extracts it into a clean
`rtg-foundational-c/` folder.
For a Git-based handout, initialize a fresh repository in that extracted
folder and commit the student files there.

## Pilot walkthrough

Start with a small cohort of aspiring CS or engineering students who
are new to C. The goal is for each learner to build, test, and explain a
complete terminal program. Watch how learners compile their first file,
read their first input, and diagnose their first failed check. Use those
observations to revise the workbooks before offering a self-paced version
with optional review or mentoring.
