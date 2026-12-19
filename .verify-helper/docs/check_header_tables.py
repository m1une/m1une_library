"""Check published links and include coverage in bundle documentation."""

from pathlib import Path
import re
import sys

from search.generate_search_index import ROOT, documented_headers

SITE = "https://m1une.github.io/m1une_library/"
INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"\n]+\.hpp)"', re.MULTILINE)
SECTION = re.compile(r"^## Included Headers[ \t]*$", re.MULTILINE)
LINK = re.compile(r"\[`([^`]+\.hpp)`\]\(([^)]+)\)")


def reachable(header, includes):
    # graph/all.hpp also lists algorithms included via its sub-bundles.
    seen = set()
    pending = list(includes[header])
    while pending:
        path = pending.pop()
        if path not in seen:
            seen.add(path)
            pending.extend(includes.get(path, ()))
    return seen


def check_table(header, body, includes):
    direct = includes[header]
    section = SECTION.search(body)
    if not section:
        # The Monge guide combines primitives and related applications in
        # one comparison table. Only the primitives are part of the bundle.
        comparison = re.search(r"^\|.*\| Header and API \|.*\n(?:\|.*\n?)+", body, re.MULTILINE)
        if comparison:
            for path in sorted(direct):
                if path not in includes or f"]({SITE}{path})" not in comparison[0]:
                    yield f"missing link for {path}"
        else:
            yield "missing Included Headers section"
        return

    listed = set()
    available = reachable(header, includes)
    for line in body[section.end():].splitlines():
        if line.startswith("## "):
            break
        if not line.startswith("|"):
            continue
        cell = line.split("|", 2)[1].strip()
        if cell == "Header" or re.fullmatch(r":?-+:?", cell):
            continue
        link = LINK.fullmatch(cell)
        if not link:
            yield f"expected a linked header in the first column: {cell}"
            continue
        path = Path(link[1])
        if path not in includes:
            yield f"no documentation_of target for {path}"
        if link[2] != SITE + path.as_posix():
            yield f"incorrect link for {path}: expected {SITE}{path}"
        if path in listed:
            yield f"duplicate entry for {path}"
        if path not in available:
            yield f"{path} is not included by {header}"
        listed.add(path)
    for path in sorted(direct - listed):
        yield f"missing entry for {path}"


def main():
    includes = {}
    bundles = {}
    for page, header, _, body in documented_headers():
        source = (ROOT / header).read_text(encoding="utf-8")
        includes[header] = {
            (ROOT / header.parent / name).resolve().relative_to(ROOT)
            for name in INCLUDE.findall(source)
        }
        # Recognize include-only headers even if their entire table was deleted.
        include_only = includes[header] and all(
            line.lstrip().startswith(("#", "//")) for line in source.splitlines() if line.strip()
        )
        if include_only or header.name == "all.hpp" or SECTION.search(body):
            bundles[header] = (page, body)

    errors = 0
    for header, (page, body) in bundles.items():
        for problem in check_table(header, body, includes):
            print(f"{page.relative_to(ROOT)}: {problem}", file=sys.stderr)
            errors += 1
    print(f"Checked {len(bundles)} bundles ({errors} errors)")
    return int(errors != 0)


if __name__ == "__main__":
    sys.exit(main())
