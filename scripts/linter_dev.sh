#!/bin/bash
set -e

CLANG_TIDY="$1"
BUILD_DIR="$2"

if [ -z "$CLANG_TIDY" ] || [ -z "$BUILD_DIR" ]; then
    echo "Usage: linter_dev.sh <clang-tidy-path> <build-dir>"
    exit 1
fi

FILES=$((git diff --name-only --diff-filter=ACM && git ls-files --others --exclude-standard) | grep -E '\.(cpp|hpp|tpp)$' || true)

if [ -z "$FILES" ]; then
    echo "No modified files to lint."
    exit 0
fi

echo "Modified files:"
echo "$FILES"

"$CLANG_TIDY" -p "$BUILD_DIR" --warnings-as-errors='*' $FILES
