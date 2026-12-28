#!/usr/bin/env bash
set -Eeuo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd -P)"
NEBULA_BIN="${NEBULA_BIN:-nebula}"
command -v "$NEBULA_BIN" >/dev/null 2>&1 || {
  echo "Nebula não encontrado; instale-o ou defina NEBULA_BIN." >&2
  exit 127
}
exec "$NEBULA_BIN" run "$root/source/nsl_main.nbx" "$@"
