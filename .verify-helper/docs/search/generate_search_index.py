"""Build the static search index before running oj-verify docs."""

import json
import re
from pathlib import Path

import yaml

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
OUTPUT = HERE.parent / "static/assets/search-index.json"
CATEGORIES = {
    "ds": "Data Structures",
    "algo": "Algorithms",
    "math": "Mathematics",
    "convex": "Convex Optimization",
    "graph": "Graphs and Trees",
}
TYPE = re.compile(r"^(?:class|struct|concept|using) +(\w+)\b", re.M)
CALL = re.compile(r"\b([a-zA-Z_]\w*)\s*(?:<[^()]*>)?\s*\(")


def public_methods(header, types):
    # Some pages refer to the base structure for shared operations. Supplement
    # those tables with one-line public declarations in documented top-level
    # types, following the library's four-space indentation convention.
    public = active = False
    for line in header.splitlines():
        declaration = re.match(r"^(class|struct) (\w+).*\{", line)
        if declaration:
            active = declaration[2] in types
            public = declaration[1] == "struct"
        elif line.startswith("};"):
            active = False
        elif active and re.match(r"^ {0,4}(public|private|protected):", line):
            public = line.lstrip().startswith("public:")
        elif active and public and re.match(r"^    [a-zA-Z_]", line):
            match = re.match(r"^    [\w:<>,*& ]+ (\w+)\(", line)
            if match:
                yield match[1]


def api_names(body, header):
    # Only index types declared here and mentioned in the documentation.
    # Limit callable names to API columns, never descriptions or sample code.
    reference = re.split(r"^## Examples?\b", body, 1, flags=re.M)[0]
    types = set(TYPE.findall(header)) & set(re.findall(r"\w+", reference))
    functions, methods = set(), set(public_methods(header, types))
    columns = None
    for line in reference.splitlines():
        if not line.startswith("|"):
            columns = None
            continue
        cells = line.strip("|").split("|")
        if columns is None:
            target = methods if re.search(r"method|member|operation|constructor", line, re.I) else functions
            columns = [i for i, cell in enumerate(cells) if re.search(
                r"method|member|operation|constructor|function|signature|interface", cell, re.I
            )]
            continue
        for i in columns:
            if i >= len(cells):
                continue
            for code in re.findall(r"`([^`]+)`", cells[i]):
                match = CALL.search(code)
                if match:
                    target.add(match[1])
    return {
        "symbols": sorted(types | functions),
        "methods": sorted(methods - types - functions),
    }


def documented_headers():
    """Resolve documentation_of to the path used on the published site."""
    for page in sorted((ROOT / "docs").rglob("*.md")):
        source = page.read_text(encoding="utf-8")
        if not source.startswith("---\n"):
            continue
        front, body = source[4:].split("\n---\n", 1)
        meta = yaml.safe_load(front) or {}
        target = meta.get("documentation_of")
        if not target:
            continue
        header = ROOT / target[2:] if target.startswith("//") else page.parent / target
        path = header.resolve(strict=True).relative_to(ROOT)
        if path.suffix != ".hpp" or {"detail", "internal", "verify"}.intersection(path.parts):
            continue
        yield page, path, meta, body


def build_index():
    aliases = json.loads((HERE / "aliases.json").read_text(encoding="utf-8"))
    entries = {}
    for page, path, meta, body in documented_headers():
        key = path.as_posix()
        if key in entries or not meta.get("title"):
            raise ValueError(f"{page}: duplicate header or missing title for {key}")
        category = path.parts[0]
        entry = {
            "title": meta["title"],
            "path": key,
            "category": CATEGORIES.get(category, category.replace("_", " ").title()),
            **api_names(body, (ROOT / path).read_text(encoding="utf-8")),
        }
        if key in aliases:
            entry["aliases"] = aliases.pop(key)
        # Guide aliases opt in specific sections. Resolve their titles from
        # Markdown so a renamed or deleted heading leaves an unknown target.
        for title in re.findall(r"^## (Choosing an? [A-Za-z0-9 ]+)$", body, re.M):
            fragment = title.lower().replace(" ", "-")
            target = f"{key}#{fragment}"
            if target in aliases:
                entry.setdefault("guides", []).append({
                    "title": title, "path": target, "aliases": aliases.pop(target),
                })
        entries[key] = entry
    # Standalone guide sections have no header from which to copy an include.
    guide = (ROOT / "docs/guide.md").read_text(encoding="utf-8")
    for title in re.findall(r"^### ([A-Za-z0-9 ]+)$", guide, re.M):
        key = "guide.html#" + title.lower().replace(" ", "-")
        if key in aliases:
            entries[key] = {"title": title, "path": key, "aliases": aliases.pop(key)}
    if aliases:
        raise ValueError(f"Unknown search alias targets: {sorted(aliases)}")
    return list(entries.values())


if __name__ == "__main__":
    index = build_index()
    OUTPUT.write_text(json.dumps(index, ensure_ascii=False, separators=(",", ":")) + "\n", encoding="utf-8")
    pages = [page for page in index if page["path"].endswith(".hpp")]
    guides = len(index) - len(pages) + sum(len(page.get("guides", [])) for page in pages)
    print(f"Indexed {len(pages)} library pages and {guides} guides ({OUTPUT.stat().st_size} bytes)")
