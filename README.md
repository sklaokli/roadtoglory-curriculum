# Road to Glory (HQ)

All-in-one headquarters repository for Road to Glory: curriculum, shared
harnesses, docs, ideas, pilot/business operations, and agent workflows.

> **Export boundary:** This repository root is private HQ. Learners receive
> packaged archives generated strictly from each course's `course.toml`
> allowlist (`courses/<course>/student/` + declared shared files).

## Layout

| Path | Purpose |
| --- | --- |
| [`courses/`](courses/) | Self-contained courses (`course.toml`, `student/`, `instructor/`) |
| [`harness/`](harness/) | Shared build rules and test runners vendored into student exports |
| [`docs/`](docs/) | Canonical references: [Glossary](docs/GLOSSARY.md), [C Standard](docs/standards/c-standard.md), [Export Rules](docs/export-rules.md) |
| [`tools/`](tools/) | HQ automation: [`export-course.py`](tools/export-course.py), [`verify-course.py`](tools/verify-course.py) |
| [`business/`](business/) | Pilot plans, operations, and strategy (never commit raw learner PII or credentials) |
| [`ideas/`](ideas/) | Drafts, early subjects, and future track roadmaps |
| [`AGENTS.md`](AGENTS.md) | Always-on rules and layout guide for AI agents |

## Common commands

```bash
make verify                                          # Verify all courses (export, links, starters, solutions)
make export COURSE=c-foundations                     # Export clean release tarball (requires clean Git tree)
python3 tools/export-course.py c-foundations --allow-dirty
make -C courses/c-foundations/student                # Run learner checks directly in HQ
make clean                                           # Clean build artifacts in the active course
```

## Active courses

- **Foundational C** — [`courses/c-foundations/`](courses/c-foundations/)
  - Learner entrypoint: [`student/README.md`](courses/c-foundations/student/README.md)
  - Roadmap: [`student/SUBJECT.md`](courses/c-foundations/student/SUBJECT.md)
  - Course Project: [`student/PROJECT.md`](courses/c-foundations/student/PROJECT.md)
  - Pilot plan: [`business/pilots/foundational-c-learner-pilot.md`](business/pilots/foundational-c-learner-pilot.md)
