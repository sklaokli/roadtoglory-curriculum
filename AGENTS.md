# Road to Glory · Agent Guide

This repository is the private HQ monorepo for Road to Glory. Follow these
rules whenever authoring, reviewing, or refactoring here.

## Repository boundaries

- `courses/<course>/student/` — **Learner-facing only.** Everything here ships
  in student handouts. Never place instructor answers, private rubrics, cohort
  notes, or internal strategy here.
- `courses/<course>/instructor/` — **Private.** Holds compilable reference
  solutions (`solutions/`), private grading checks, and rubrics. Never export.
- `harness/` — Shared build/test infrastructure vendored into student exports
  via `course.toml`. Keep student `make` friendly (`exit 0` by default) and
  preserve `RTG_STRICT=1` / `RTG_REQUIRE_BONUS=1` for automated verification.
- `docs/` — Canonical references (`GLOSSARY.md`, `standards/`, `export-rules.md`).
  Use terminology from `docs/GLOSSARY.md` (`Track → Course → Module`,
  `Exercise`, `Milestone`, `Bonus`, `Project`, `Self-check`, `Self-defense`).
- `business/` — Plans, strategy, and anonymized pilot evidence logs. **Never**
  commit raw learner PII (emails, names, payments) or credentials.
- `ideas/` — Unfiltered drafts and early roadmaps; not canonical.

## Required verification

After changing any course, harness, doc, or tool, run:

```bash
make verify
```

`tools/verify-course.py` builds a fresh student export in a temp directory,
checks for forbidden markers and broken Markdown links, compiles all starters
with `-std=c17 -Wall -Wextra -Werror`, overlays `instructor/solutions/`, and
verifies 100% required + 50/50 bonus checks pass.
