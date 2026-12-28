#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd -P)"
OUTPUT="${1:-$ROOT/build/nsl}"
NEBULA="${NEBULA:-nebula}"
CC="${CC:-cc}"
CFLAGS="${CFLAGS:--std=c11 -O2 -DNDEBUG}"
NEBULA_TIMEOUT="${NEBULA_TIMEOUT:-1800}"
read -r -a CFLAGS_ARRAY <<< "$CFLAGS"
command -v "$NEBULA" >/dev/null 2>&1 || { echo "Nebula é necessário somente durante a compilação do binário NSL." >&2; exit 1; }
command -v "$CC" >/dev/null 2>&1 || { echo "Compilador C (cc) não encontrado." >&2; exit 1; }
mkdir -p "$(dirname "$OUTPUT")"
C_FILE="$(mktemp "${TMPDIR:-/tmp}/nsl-native-XXXXXX.c")"
trap 'rm -f "$C_FILE"' EXIT
cd "$ROOT"
timeout "$NEBULA_TIMEOUT" "$NEBULA" check source/nsl_main.nbx
timeout "$NEBULA_TIMEOUT" "$NEBULA" emit-c source/nsl_main.nbx -o "$C_FILE"
cat "$ROOT/native/cli_engine_stubs.inc" >> "$C_FILE"
"$CC" "${CFLAGS_ARRAY[@]}" "$C_FILE" -o "$OUTPUT" -lm
chmod 0755 "$OUTPUT"
"$OUTPUT" --version | grep -Fq "NSL 1.0.0"
"$OUTPUT" help >/dev/null
printf 'NSL nativa compilada: %s\n' "$OUTPUT"
printf 'Runtime de execução: independente do comando nebula.\n'
