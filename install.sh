#!/usr/bin/env bash
set -Eeuo pipefail
VERSION="${NSL_VERSION:-latest}"
PREFIX="${NSL_PREFIX:-$HOME/.local}"
BIN_DIR="${NSL_BIN_DIR:-$PREFIX/bin}"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
fail(){ echo "[NSL] erro: $*" >&2; exit 1; }
[[ "$(uname -s)" == Linux ]] || fail "esta distribuição suporta Linux."
case "$(uname -m)" in x86_64|amd64) ;; *) fail "arquitetura não suportada: $(uname -m)";; esac
command -v curl >/dev/null 2>&1 || fail "curl não encontrado."
if [[ "$VERSION" == latest ]]; then
  BASE="https://github.com/korczaktech/Nebula-Stylish-Language/releases/latest/download"
else
  BASE="https://github.com/korczaktech/Nebula-Stylish-Language/releases/download/v${VERSION}"
fi
curl -fsSL "$BASE/nsl-linux-x86_64" -o "$TMP/nsl" || fail "binário nativo não publicado para a versão $VERSION."
chmod 0755 "$TMP/nsl"
env -i "$TMP/nsl" --version | grep -Fq "NSL " || fail "o binário baixado não passou no teste de execução isolada."
mkdir -p "$BIN_DIR"
install -m 0755 "$TMP/nsl" "$BIN_DIR/nsl.new"
mv -f "$BIN_DIR/nsl.new" "$BIN_DIR/nsl"
cat > "$BIN_DIR/nsl-update" <<'UPDATER'
#!/usr/bin/env bash
set -Eeuo pipefail
VERSION="${1:-latest}"
PREFIX="${NSL_PREFIX:-$HOME/.local}"
BIN_DIR="${NSL_BIN_DIR:-$PREFIX/bin}"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
if [[ "$VERSION" == latest ]]; then BASE="https://github.com/korczaktech/Nebula-Stylish-Language/releases/latest/download"; else BASE="https://github.com/korczaktech/Nebula-Stylish-Language/releases/download/v$VERSION"; fi
curl -fsSL "$BASE/nsl-linux-x86_64" -o "$TMP/nsl"
chmod 0755 "$TMP/nsl"
env -i "$TMP/nsl" --version >/dev/null
install -m 0755 "$TMP/nsl" "$BIN_DIR/nsl.new"
mv -f "$BIN_DIR/nsl.new" "$BIN_DIR/nsl"
echo "[NSL] atualização concluída."
UPDATER
chmod 0755 "$BIN_DIR/nsl-update"
echo "[NSL] compilador nativo instalado em $BIN_DIR/nsl"
echo "[NSL] não é necessário instalar Nebula para executar a NSL."
case ":$PATH:" in *":$BIN_DIR:"*) ;; *) echo "Adicione ao PATH: export PATH=\"$BIN_DIR:\$PATH\"";; esac
