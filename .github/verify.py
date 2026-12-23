"""Run incremental checks for the checked-out push, without publishing from oj-verify."""
from datetime import datetime
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile


# A shared header can invalidate every test. Leave time after a full run
# for saving partial results and publishing the documentation.
VERIFY_TIMEOUT = 4 * 60 * 60
TIMESTAMPS = Path(".verify-helper/timestamps.remote.json")
CONFIG = ".verify-helper/config.toml"
WORKFLOW = (".github/workflows/verify.yml", ".github/verify.py")
CONVOLUTION = ".github/check_convolution.cpp"
STRESS = "verify/utilities/stress_test.py"
SUBMISSION = "verify/utilities/submission_tools_test.sh"
# Only skip the dependency scan for known documentation and tooling changes.
# Unknown inputs still go through oj-verify, including new header extensions.
NON_CPP = ("*.md", ".verify-helper/docs", TIMESTAMPS, STRESS, SUBMISSION, CONVOLUTION, "benchmarks",
           "stress.py", "expander.py", "compressor.py")


def git(*args):
    return subprocess.check_output(["git", *args], text=True).strip()


def changed(base, *paths):
    # Inspect the entire interval. A newer push may have replaced a pending run,
    # and even a reverted header edit changes verification-helper's git timestamp.
    return not base or bool(git("rev-list", "-1", f"{base}..HEAD", "--", *paths))


def is_ancestor(commit):
    if not isinstance(commit, str) or not re.fullmatch(r"[0-9a-f]{40}", commit):
        return False
    return subprocess.run(
        ["git", "merge-base", "--is-ancestor", commit, "HEAD"], stderr=subprocess.DEVNULL
    ).returncode == 0


def changed_pages(base):
    if not base:
        # A cold cache should still check just this push. Prefer the last
        # published revision to cover pushes skipped while CI was busy.
        published = git("for-each-ref", "--format=%(subject)", "refs/remotes/origin/gh-pages")
        match = re.fullmatch(r"\[auto-verifier\] docs commit ([0-9a-f]{40})", published)
        event = json.loads(Path(os.environ["GITHUB_EVENT_PATH"]).read_text())
        candidates = (match and match[1], event.get("before"))
        base = next((commit for commit in candidates if is_ancestor(commit)), None)
    if not base:
        base = git("rev-list", "--max-count=1", "--skip=1", "HEAD")
    args = (["diff", "--no-renames", "--name-only", "--diff-filter=AMT", base, "HEAD"]
            if base else ["ls-files"])
    names = subprocess.check_output(["git", *args, "-z", "--", "docs/*.md", "*.hpp"], text=True)
    files = set(names.split("\0"))
    pages = {name for name in files if name.endswith(".md")}
    if any(name.endswith(".hpp") for name in files):
        # Resolve documentation_of just as the published search index does.
        sys.path.insert(0, ".verify-helper/docs")
        from search.generate_search_index import ROOT, documented_headers

        pages.update(str(page.relative_to(ROOT)) for page, header, _, _ in documented_headers()
                     if str(header) in files)
    return sorted(pages)


def restore(cache):
    if not cache.is_file():
        return None
    try:
        data = json.loads(cache.read_text())
        base = data["commit"]
        results = data["timestamps"]
        if not is_ancestor(base) or not isinstance(results, dict):
            return None
        if changed(base, CONFIG):
            return None
        # A subsequent auto-verifier commit may already contain these results.
        # Never replace a different, newer set of committed timestamps.
        if changed(base, TIMESTAMPS) and (
            not TIMESTAMPS.exists() or json.loads(TIMESTAMPS.read_text()) != results
        ):
            return None
        for path, timestamp in results.items():
            if not re.fullmatch(r"verify/.+\.test\.cpp", path) or ".." in Path(path).parts:
                return None
            datetime.strptime(timestamp, "%Y-%m-%d %H:%M:%S %z")
        TIMESTAMPS.write_text(json.dumps(results, sort_keys=True, indent=0))
        return base if data.get("complete") is True else None
    except (KeyError, TypeError, ValueError):
        print("Ignoring malformed verification cache", flush=True)
        return None


def check_bundles():
    from onlinejudge_verify.languages.cplusplus_bundle import Bundler

    compiler = os.environ.get("CXX", "g++")
    for name in ("pch.hpp", "main.cpp", "examples/stress/main.cpp", "examples/stress/brute.cpp"):
        bundler = Bundler(iquotes=[Path.cwd()], compiler=compiler)
        bundler.update(Path(name).resolve())
        source = bundler.get()
        if not source.strip():
            sys.exit(f"Empty bundle for {name}")
        subprocess.run([compiler, "-std=gnu++20", "-fsyntax-only", "-x", "c++", "-"],
                       input=source, check=True)


def check_convolution():
    with tempfile.TemporaryDirectory() as work:
        exe = Path(work) / "check"
        for flags in ([], ["-DM1UNE_FPS_DISABLE_X86_SIMD"]):
            subprocess.run([os.environ.get("CXX", "g++"), "-std=gnu++20", "-O2", "-Wall", "-Wextra",
                            *flags, CONVOLUTION, "-o", exe], check=True)
            subprocess.run([exe], check=True, timeout=20)


def main():
    if not os.environ.get("GITHUB_ACTION"):
        sys.exit("Use oj-verify run locally. This script requires CI git timestamps.")
    token = os.environ.pop("YUKICODER_TOKEN", None)
    cache = Path(os.environ["RUNNER_TEMP"]) / "verify-state.json"
    base = restore(cache)
    expected = set(git("ls-files", "verify/*.test.cpp").splitlines())
    if not expected:
        sys.exit("No verification targets found")

    if not base or changed(base, *WORKFLOW, ".github/check_headers.sh"):
        subprocess.run(["bash", ".github/check_headers.sh"], check=True)
    else:
        headers = git("diff", "--name-only", "--diff-filter=AMRT", base, "HEAD", "--", "*.hpp")
        if headers:
            subprocess.run(["bash", ".github/check_headers.sh", *headers.splitlines()], check=True)

    pages = changed_pages(base)
    if pages:
        check = subprocess.run([sys.executable, ".verify-helper/docs/check_examples.py", *pages])
        if check.returncode:
            sys.exit("Documentation example check failed")

    stress = changed(base, *WORKFLOW, STRESS, "stress.py", "examples/stress", "*.hpp")
    submission = changed(
        base, *WORKFLOW, SUBMISSION, "main.cpp", "examples/stress", "expander.py", "compressor.py", "pch.hpp",
        "template.hpp", "math/integer_division.hpp", "utilities/dynamic_bitset.hpp",
        "utilities/bitstring.hpp", "utilities/fast_io.hpp",
        "geometry/lattice_point_count.hpp", "graph/all.hpp", "geometry/all.hpp", "algo/*all.hpp",
    )
    convolution = changed(base, *WORKFLOW, CONVOLUTION, "math/fps/convolution.hpp",
                          "math/fps/internal/ntt998_faster.hpp", "math/modint.hpp")
    if convolution:
        check_convolution()
    if stress:
        subprocess.run([sys.executable, STRESS], check=True)
    if submission:
        check_bundles()
        subprocess.run(["bash", SUBMISSION], check=True)

    results = json.loads(TIMESTAMPS.read_text()) if TIMESTAMPS.exists() else {}
    if results.keys() == expected and not changed(base, ".", *(f":!{p}" for p in NON_CPP)):
        print(f"Reusing all {len(expected)} checks from {base}")
        if not stress and not submission and not convolution and not pages:
            return
        complete = True
    else:
        # GITHUB_ACTION selects git timestamps. Withhold GITHUB_TOKEN to stop
        # verification-helper pushing to a branch that may have advanced.
        env = os.environ.copy()
        env.pop("GITHUB_TOKEN", None)
        if token:
            env["YUKICODER_TOKEN"] = token
        status = subprocess.run(
            ["oj-verify", "run", "-j", "2", "--timeout", str(VERIFY_TIMEOUT)], env=env
        )
        results = json.loads(TIMESTAMPS.read_text())
        complete = status.returncode == 0 and results.keys() == expected
        # oj-verify can report success after reaching its time budget.
        if status.returncode == 0 and expected - results.keys():
            print(f"oj-verify stopped with {len(expected - results.keys())} targets remaining "
                  f"(time budget {VERIFY_TIMEOUT}s). Completed checks will be cached.")

    # oj-verify also records individual successes on failure or timeout.
    state = dict(commit=git("rev-parse", "HEAD"), timestamps=results, complete=complete)
    cache.write_text(json.dumps(state))
    with open(os.environ["GITHUB_OUTPUT"], "a") as output:
        print("save=true", file=output)
    if results.keys() != expected:
        print("Missing verification results:", sorted(expected - results.keys()))
        print("Unexpected verification results:", sorted(results.keys() - expected))
    if not complete:
        sys.exit("Verification failed or did not finish")
    print(f"All {len(expected)} targets verified")


if __name__ == "__main__":
    main()
