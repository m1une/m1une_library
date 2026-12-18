"""Create Jekyll pages for on-demand bundles before running oj-verify docs."""

from pathlib import Path

import yaml
from onlinejudge_verify.languages import list as languages

DOCS = Path(__file__).resolve().parent
ROOT = DOCS.parents[1]
OUTPUT = DOCS / "static/assets/bundles"


def sources(directory):
    # Match verification-helper's traversal, including tests and new local files.
    for path in directory.iterdir():
        if path.name.startswith("."):
            continue
        if path.is_dir():
            yield from sources(path)
        elif languages.get(path) is not None:
            yield path.relative_to(ROOT).as_posix()


def generate():
    paths = set(sources(ROOT))
    for path in paths:
        # The source page is relocated by verification-helper to <path>.md.
        # Jekyll reads its already-expanded code, so we never run a second bundler.
        front = yaml.safe_dump({"layout": "bundle", "source_path": path + ".md"})
        target = OUTPUT / (path + ".html")
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text("---\n" + front + "---\n", encoding="utf-8")
    print(f"Prepared {len(paths)} bundle pages")


if __name__ == "__main__":
    generate()
