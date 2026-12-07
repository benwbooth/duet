#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
acorn=${ACORN_DIR:-$(cd "$root/../../../acorn" && pwd)}
exec "$acorn/scripts/build-standalone-rust.sh" "$root" duet-ios DuetClient DuetClientFFI
