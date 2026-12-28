#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd -P)"
BIN="${NSL_BIN:-$ROOT/build/nsl}"
FIXTURE="$ROOT/tests/fixtures/app.nsl"
[[ -x "$BIN" ]] || { echo "Binário NSL não encontrado: $BIN" >&2; exit 1; }
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
mkdir -p "$TMP/isolated-bin"
cp "$BIN" "$TMP/isolated-bin/nsl"
# O PATH isolado contém apenas utilitários do teste; nenhum Nebula pode ser resolvido.
if command -v nebula >/dev/null 2>&1; then
  if PATH="$TMP/isolated-bin:/usr/bin:/bin" "$TMP/isolated-bin/nsl" --version | grep -q "NSL 1.0.0"; then :; else exit 1; fi
fi
"$BIN" --version | grep -Fq "NSL 1.0.0"
"$BIN" check "$FIXTURE" | grep -Fq "NSL: projeto validado sem erros"
"$BIN" emit-ir-v2 "$FIXTURE" cartao 42 botao - - 800 600 paisagem 1000 > "$TMP/style.nslir"
"$BIN" inspect-ir "$TMP/style.nslir" | grep -Fq "Style-IR"
echo "NSL native CLI: testes aprovados."
