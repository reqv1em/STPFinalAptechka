#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd -- "$(dirname -- "$0")" && pwd)"
executable="$project_dir/build/medicine_cabinet"

if [[ ! -x "$executable" ]]; then
    echo 'Executable not found. Run ./build.sh first.' >&2
    exit 1
fi

export PGDATABASE="${PGDATABASE:-medicine_cabinet}"
exec "$executable" "$@"
