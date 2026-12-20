"""Compile standalone Markdown examples and run explicitly marked ones."""

import argparse
import os
from pathlib import Path
import re
import shlex
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
FENCE = re.compile(r"^ {0,3}(`{3,}|~{3,})[ \t]*(\S*)")
MAIN = re.compile(r"^\s*(?:int|signed|(?:std::)?int32_t|auto)\s+main\s*\(", re.MULTILINE)


def examples(text):
    lines = iter(enumerate(text.splitlines(keepends=True), start=1))
    for number, line in lines:
        match = FENCE.match(line)
        if not match:
            continue
        fence, language = match.groups()
        block = []
        for _, line in lines:
            marker = line.strip()
            if marker.startswith(fence) and not marker.strip(fence[0]):
                break
            block.append(line)
        source = "".join(block)
        if language.lower() in {"cpp", "c++", "cc", "cxx"} and MAIN.search(source):
            yield number + 1, source


def check(path, compiler):
    count = failures = 0
    text = path.read_text(encoding="utf-8")
    lines = text.splitlines()
    for line, source in examples(text):
        run = line >= 3 and lines[line - 3].strip() == "<!-- verify-run -->"
        count += 1
        # Keep diagnostics aligned with the original Markdown, even for
        # multiple independent examples on the same page.
        name = path.as_posix().replace('\\', '\\\\').replace('"', '\\"')
        with tempfile.TemporaryDirectory() as directory:
            exe = Path(directory) / "example"
            flags = ["-o", str(exe)] if run else ["-fsyntax-only"]
            result = subprocess.run(
                [*compiler, "-std=gnu++20", "-I", str(ROOT), *flags, "-x", "c++", "-"],
                input=f'#line {line} "{name}"\n{source}', text=True, cwd=ROOT,
            )
            if result.returncode:
                print(f"{path}:{line}: example failed to compile", file=sys.stderr)
                failures += 1
            elif run:
                try:
                    subprocess.run([str(exe)], cwd=directory, stdin=subprocess.DEVNULL,
                                   stdout=subprocess.DEVNULL, timeout=5, check=True)
                except (subprocess.CalledProcessError, subprocess.TimeoutExpired) as error:
                    print(f"{path}:{line}: example failed: {error}", file=sys.stderr)
                    failures += 1
    return count, failures


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("pages", nargs="*", type=Path)
    parser.add_argument("--all", action="store_true", help="check every page in docs/")
    args = parser.parse_args()
    if not args.all and not args.pages:
        parser.error("specify Markdown files or --all")
    pages = sorted((ROOT / "docs").rglob("*.md")) if args.all else args.pages
    compiler = shlex.split(os.environ.get("CXX", "g++"))
    total = failed = 0
    for path in pages:
        count, failures = check(path, compiler)
        total += count
        failed += failures
    print(f"Checked {total} C++ examples in {len(pages)} pages ({failed} failed)")
    return int(failed != 0)


if __name__ == "__main__":
    sys.exit(main())
