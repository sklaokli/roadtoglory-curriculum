#!/usr/bin/env python3
"""Export a self-contained student tarball from a course's allowlist manifest."""

from __future__ import annotations

import argparse
from io import BytesIO
from pathlib import Path
import re
import subprocess
import sys
from tarfile import TarInfo, open as open_tar
from tempfile import TemporaryDirectory
import tomllib

FORBIDDEN_MARKERS = (
    re.compile(r"instructor\s+solution", re.IGNORECASE),
)


def repo_root() -> Path:
    return Path(__file__).resolve().parent.parent


def git_info(root: Path) -> tuple[str, bool]:
    try:
        sha = subprocess.run(
            ["git", "rev-parse", "--short", "HEAD"],
            cwd=root,
            check=True,
            capture_output=True,
            text=True,
        ).stdout.strip()
        dirty = bool(
            subprocess.run(
                ["git", "status", "--porcelain"],
                cwd=root,
                check=True,
                capture_output=True,
                text=True,
            ).stdout.strip()
        )
        return sha, dirty
    except (OSError, subprocess.CalledProcessError):
        return "unknown", True


def load_manifest(root: Path, course: str) -> tuple[Path, dict]:
    course_dir = root / "courses" / course
    manifest_path = course_dir / "course.toml"
    if not manifest_path.is_file():
        raise ValueError(f"Course manifest not found: {manifest_path.relative_to(root)}")
    with manifest_path.open("rb") as handle:
        return course_dir, tomllib.load(handle)


def collect_entries(root: Path, course_dir: Path, manifest: dict) -> dict[str, tuple[bytes, int]]:
    student_dir = course_dir / "student"
    sources: list[tuple[Path, str]] = []

    for rel in manifest.get("student_files", []):
        sources.append((student_dir / rel, rel))

    for src_rel, dest_rel in manifest.get("vendor_files", {}).items():
        sources.append((root / src_rel, dest_rel))

    for module in manifest.get("modules", []):
        mod_dir = student_dir / "modules" / module
        for rel in manifest.get("module_files", []):
            sources.append((mod_dir / rel, f"modules/{module}/{rel}"))
        for pattern in manifest.get("module_globs", []):
            matches = sorted(mod_dir.glob(pattern))
            if not matches:
                raise ValueError(
                    f"No files matched '{pattern}' in {mod_dir.relative_to(root)}"
                )
            for match in matches:
                rel_in_mod = match.relative_to(mod_dir).as_posix()
                sources.append((match, f"modules/{module}/{rel_in_mod}"))

    entries: dict[str, tuple[bytes, int]] = {}
    for src, dest in sources:
        if src.is_symlink() or src.resolve() != src.absolute():
            raise ValueError(f"Refusing symlink in export path: {src.relative_to(root)}")
        if not src.is_file():
            raise ValueError(f"Missing export file: {src.relative_to(root)}")
        if dest in entries:
            raise ValueError(f"Duplicate export destination: {dest}")

        data = src.read_bytes()
        try:
            text = data.decode("utf-8")
        except UnicodeDecodeError:
            text = ""
        for marker in FORBIDDEN_MARKERS:
            if marker.search(text):
                raise ValueError(f"Forbidden marker found in {src.relative_to(root)}")

        mode = 0o755 if (src.stat().st_mode & 0o111) else 0o644
        entries[dest] = (data, mode)

    return entries


def export_course(
    root: Path,
    course: str,
    output: Path | None = None,
    allow_dirty: bool = False,
) -> tuple[Path, int]:
    course_dir, manifest = load_manifest(root, course)
    sha, dirty = git_info(root)
    if dirty and not allow_dirty:
        raise ValueError(
            "Working tree has uncommitted changes. Commit first or pass --allow-dirty."
        )

    target = (output if output is not None else root / manifest["default_output"]).resolve()
    if target.exists():
        raise ValueError(f"Refusing to overwrite existing file: {target}")

    entries = collect_entries(root, course_dir, manifest)
    version_text = (
        f"course={manifest['id']}\n"
        f"version={manifest['version']}\n"
        f"commit={sha}{'-dirty' if dirty else ''}\n"
    )
    entries["VERSION"] = (version_text.encode("utf-8"), 0o644)

    prefix = manifest["archive_prefix"]
    target.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(prefix=".rtg-export-", dir=target.parent) as tmp:
        staging = Path(tmp) / "student.tar.gz"
        with open_tar(staging, "w:gz") as archive:
            for dest in sorted(entries):
                data, mode = entries[dest]
                info = TarInfo(f"{prefix}/{dest}")
                info.size = len(data)
                info.mode = mode
                info.mtime = 0
                info.uid = 0
                info.gid = 0
                info.uname = ""
                info.gname = ""
                archive.addfile(info, BytesIO(data))
        target.hardlink_to(staging)

    return target, len(entries)


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(
        description="Export a student tarball from courses/<course>/course.toml."
    )
    parser.add_argument("course", help="Course folder name under courses/ (e.g. c-foundations)")
    parser.add_argument("-o", "--output", type=Path, default=None, help="Output .tar.gz path")
    parser.add_argument(
        "--allow-dirty",
        action="store_true",
        help="Allow exporting from a dirty Git working tree",
    )
    args = parser.parse_args(argv)

    root = repo_root()
    try:
        archive_path, count = export_course(
            root, args.course, output=args.output, allow_dirty=args.allow_dirty
        )
    except (OSError, ValueError, KeyError) as error:
        print(f"Export failed: {error}", file=sys.stderr)
        return 1

    print(f"Created {archive_path} with {count} files.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
