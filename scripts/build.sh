#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."

if [[ -f lang/c/Top.h ]]; then
    generated_dir="lang/c"
elif [[ -f lang/Top.h ]]; then
    generated_dir="lang"
else
    cat >&2 <<'EOF'
Error: generated C sources were not found.

Generate the implementation with Atelier B (or another B-code generator), so that
lang/c/ contains Top.h and the generated *.c files, then run:
  make build
EOF
    exit 2
fi

if [[ ! -f ui/ui_views.c ]]; then
    cat >&2 <<'EOF'
Error: ui/ui_views.c was not found.

The tracked repository is missing the UI view implementation referenced by
ui/main.c and ui/ui_views.h.
EOF
    exit 2
fi

make build
