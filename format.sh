#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"

echo "Formatting C/C++ source files under: $SCRIPT_DIR"
echo ""

find "$SCRIPT_DIR" \
    -type f \
    \( -name "*.h" -o -name "*.cpp" -o -name "*.hpp" -o -name "*.cc" \) \
    -not -path "*/build/*" \
    -print0 | while IFS= read -r -d '' file; do
    echo "  formatting: ${file#$SCRIPT_DIR/}"
    clang-format -i "$file"
done

echo ""
echo "Done."