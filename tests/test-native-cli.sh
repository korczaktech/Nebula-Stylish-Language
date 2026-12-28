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
env -i "$TMP/isolated-bin/nsl" --version | grep -Fq "NSL 1.0.0"
"$BIN" --version | grep -Fq "NSL 1.0.0"
"$BIN" check "$FIXTURE" | grep -Fq "NSL: projeto validado sem erros"
"$BIN" dependencies "$FIXTURE" | grep -Fq "base.nsl"
"$BIN" project-info "$ROOT/tests/fixtures/manifest.nsl" | grep -Fq "NSL-APPLICATION|"
"$BIN" project-info "$ROOT/tests/fixtures/manifest.nsl" | grep -Fq "NSL-VISUAL|"
"$BIN" project-info "$ROOT/tests/fixtures/manifest.nsl" | grep -Fq "alt.nsl"
"$BIN" compile "$FIXTURE" cartao 42 botao - - 800 600 paisagem 1000 > "$TMP/style-v2.nslir"
grep -Fq "NSL-STYLE-IR|2|" "$TMP/style-v2.nslir"
"$BIN" emit-ir "$FIXTURE" cartao 42 botao - - 800 600 paisagem 1000 > "$TMP/style-v1.nslir"
"$BIN" inspect-ir "$TMP/style-v1.nslir" | grep -Fq "Style-IR"
echo "NSL native CLI: testes aprovados."
