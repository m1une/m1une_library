#!/usr/bin/env bash
# Only the latest push may update the branch and publish its documentation.
set -euo pipefail

[[ $GITHUB_REF == refs/heads/* ]] || exit 0

is_current() {
    local tip
    tip=$(git ls-remote --refs origin "$GITHUB_REF") || exit 1
    [[ ${tip%%$'\t'*} == "$GITHUB_SHA" ]]
}

if ! is_current; then
    echo "Branch advanced. Leaving verification results for the next run."
    exit 0
fi

timestamps=.verify-helper/timestamps.remote.json
git add -- "$timestamps"
if ! git diff --cached --quiet -- "$timestamps"; then
    git -c user.name=GitHub -c user.email=noreply@github.com commit \
        -m "[auto-verifier] verify commit $GITHUB_SHA" -- "$timestamps"
    # A regular push also protects against the branch advancing during commit.
    if ! git push origin "HEAD:$GITHUB_REF"; then
        if is_current; then exit 1; fi
        echo "Branch advanced during publication. Skipping outdated docs."
        exit 0
    fi
fi

echo "publish=true" >> "$GITHUB_OUTPUT"
