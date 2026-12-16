#!/usr/bin/env python3
"""Verify a course's student export, starters, instructor solutions, and links."""

from __future__ import annotations

import argparse
import importlib.util
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tarfile
from tempfile import TemporaryDirectory

LINK_RE = re.compile(r"\[[^\]]+\]\(([^)]+)\)")


def load_export_module(path: Path):
    spec = importlib.util.spec_from_file_location("rtg_export_course", path)
    if spec is None or spec.loader is None:
        raise RuntimeError(f"Could not load exporter module from {path}")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def repo_root() -> Path:
    return Path(__file__).resolve().parent.parent


def check_markdown_links(tree_root: Path) -> list[str]:
    errors: list[str] = []
    for md in sorted(tree_root.rglob("*.md")):
        text = md.read_text(encoding="utf-8")
        for raw_target in LINK_RE.findall(text):
            target = raw_target.strip()
            if (
                not target
                or target.startswith("#")
                or target.startswith("http://")
                or target.startswith("https://")
                or target.startswith("mailto:")
            ):
                continue
            path_part = target.split("#", 1)[0]
            if not path_part:
                continue
            resolved = (md.parent / path_part).resolve()
            if not resolved.exists():
                rel = md.relative_to(tree_root)
                errors.append(f"Broken link in {rel}: {target}")
    return errors


def run_make(cwd: Path, target: str, env_overrides: dict[str, str] | None = None) -> None:
    env = os.environ.copy()
    env["NO_COLOR"] = "1"
    if env_overrides:
        env.update(env_overrides)
    result = subprocess.run(
        ["make", "--no-print-directory", target],
        cwd=cwd,
        env=env,
        capture_output=True,
        text=True,
    )
    if result.returncode != 0:
        sys.stdout.write(result.stdout)
        sys.stderr.write(result.stderr)
        raise RuntimeError(f"`make {target}` failed in {cwd} (exit {result.returncode})")


def verify_course(root: Path, course: str) -> None:
    exporter = load_export_module(root / "tools" / "export-course.py")
    course_dir, manifest = exporter.load_manifest(root, course)
    prefix = manifest["archive_prefix"]

    with TemporaryDirectory(prefix="rtg-verify-") as tmp:
        tmp_path = Path(tmp)
        tarball = tmp_path / f"{prefix}.tar.gz"
        _, file_count = exporter.export_course(root, course, output=tarball, allow_dirty=True)
        print(f"[PASS] Export built ({file_count} files, zero forbidden markers)")

        extract_root = tmp_path / "extracted"
        extract_root.mkdir()
        with tarfile.open(tarball, "r:gz") as archive:
            archive.extractall(extract_root, filter="data")

        student_tree = extract_root / prefix
        if not student_tree.is_dir():
            raise RuntimeError(f"Expected extracted root {prefix}/")

        link_errors = check_markdown_links(student_tree)
        if link_errors:
            raise RuntimeError("Student archive link errors:\n  " + "\n  ".join(link_errors))
        print("[PASS] All internal Markdown links in student archive resolve")

        run_make(student_tree, "compile")
        print("[PASS] All student starter files compile cleanly (-std=c17 -Wall -Wextra -Werror)")

        solutions_dir = course_dir / "instructor" / "solutions"
        if not solutions_dir.is_dir():
            raise RuntimeError(f"Missing instructor solutions directory: {solutions_dir}")

        run_make(student_tree, "fclean")

        copied = 0
        for sol in sorted(solutions_dir.rglob("*")):
            if sol.is_file():
                dest = student_tree / sol.relative_to(solutions_dir)
                dest.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(sol, dest)
                copied += 1
        if copied == 0:
            raise RuntimeError(f"No solution files found under {solutions_dir}")

        run_make(
            student_tree,
            "all",
            env_overrides={"RTG_STRICT": "1", "RTG_REQUIRE_BONUS": "1"},
        )
        print(f"[PASS] Instructor solutions ({copied} files) pass 100% required + 50/50 bonus checks")


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description="Verify one or all RTG courses.")
    parser.add_argument(
        "courses",
        nargs="*",
        help="Course folder names under courses/ (defaults to all courses with course.toml)",
    )
    args = parser.parse_args(argv)

    root = repo_root()
    courses = args.courses or sorted(
        p.parent.name for p in (root / "courses").glob("*/course.toml")
    )
    if not courses:
        print("No courses with course.toml found.", file=sys.stderr)
        return 1

    try:
        for course in courses:
            print(f"=== Verifying {course} ===")
            verify_course(root, course)
    except (OSError, ValueError, RuntimeError) as error:
        print(f"[FAIL] {error}", file=sys.stderr)
        return 1

    print("All course checks passed.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
