#!/usr/bin/env bash
set -euo pipefail

python3 - "${BASH_SOURCE[0]}" "$@" <<'PY'
import argparse
from io import BytesIO
from pathlib import Path
import re
import sys
from tarfile import TarInfo, open as open_tar
from tempfile import TemporaryDirectory


root = Path(sys.argv[1]).resolve().parent.parent
parser = argparse.ArgumentParser(description="Export the Foundational C student tarball.")
parser.add_argument("output", nargs="?", type=Path,
                    default=root / "dist/rtg-foundational-c-student.tar.gz")
output = parser.parse_args(sys.argv[2:]).output.absolute()

course = root / "courses/c"
modules = (
    "01-first-programs",
    "02-numbers-and-input",
    "03-decisions",
    "04-loops",
    "05-functions",
)
files = [root / name for name in ("README.md", "GLOSSARY.md", "Makefile")]
files += [course / name for name in (".gitignore", "SUBJECT.md", "STANDARD.md", "PROJECT.md")]
files += [course / "support" / name for name in ("arc.mk", "test-runner.c", "test-runner.h")]
for module in modules:
    folder = course / module
    files += [folder / name for name in (".gitignore", "README.md", "Makefile")]
    for directory, pattern in (("src", "[0-9][0-9]-*.c"), ("include", "*.h"), ("tests", "tests-*.c")):
        matches = sorted((folder / directory).glob(pattern))
        if not matches:
            parser.exit(1, f"Missing learner files in {folder.relative_to(root) / directory}\n")
        files.extend(matches)

marker = re.compile(r"instructor\s+solution", re.IGNORECASE)
solution = re.compile(r"(?m)^\n/\*\nInstructor solution[^\n]*\n(?:(?!\*/)[\s\S])*\*/\s*\Z")
entries = {}
removed = 0
try:
    for path in files:
        name = path.relative_to(root)
        if path.resolve() != path:
            raise ValueError(f"Unexpected symlink in course path {name}")
        content = path.read_text(encoding="utf-8")
        if path.suffix == ".c" and path.parent.name == "src":
            content, count = solution.subn("", content)
            removed += count
        if marker.search(content):
            raise ValueError(f"Unrecognized instructor solution in {name}")
        entries[name.as_posix()] = content

    output.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(prefix=".rtg-export-", dir=output.parent) as temporary:
        package = Path(temporary) / "student.tar.gz"
        with open_tar(package, "w:gz") as archive:
            for name, content in entries.items():
                data = content.encode("utf-8")
                entry = TarInfo(f"rtg-foundational-c/{name}")
                entry.size = len(data)
                archive.addfile(entry, BytesIO(data))
        output.hardlink_to(package)
except (OSError, ValueError) as error:
    parser.exit(1, f"Export failed: {error}\n")

print(f"Created {output} with {len(entries)} learner files ({removed} solution comments removed).")
PY
