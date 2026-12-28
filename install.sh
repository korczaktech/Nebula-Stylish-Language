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
  TAG="$VERSION"; [[ "$TAG" == v* ]] || TAG="v$TAG"
  BASE="https://github.com/korczaktech/Nebula-Stylish-Language/releases/download/$TAG"
fi
curl -fsSL "$BASE/nsl-linux-x86_64" -o "$TMP/nsl" || fail "binário nativo não publicado para a versão $VERSION."
curl -fsSL "$BASE/SHA256SUMS" -o "$TMP/SHA256SUMS" || fail "checksum da release não encontrado."
EXPECTED="$(awk '$2 == "nsl-linux-x86_64" { print $1 }' "$TMP/SHA256SUMS")"
[[ -n "$EXPECTED" ]] || fail "checksum do binário NSL ausente."
printf '%s  %s\n' "$EXPECTED" "$TMP/nsl" | sha256sum -c - >/dev/null || fail "checksum do binário NSL inválido."
chmod 0755 "$TMP/nsl"
env -i "$TMP/nsl" --version | grep -Fq "NSL " || fail "o binário baixado não passou no teste de execução isolada."
SHARE_DIR="${NSL_SHARE_DIR:-$PREFIX/share}"
INSTALL_DIR="$SHARE_DIR/nsl"
mkdir -p "$BIN_DIR" "$SHARE_DIR"
rm -rf "$INSTALL_DIR.new"
mkdir -p "$INSTALL_DIR.new"
install -m 0755 "$TMP/nsl" "$INSTALL_DIR.new/nsl"
rm -rf "$INSTALL_DIR"
mv "$INSTALL_DIR.new" "$INSTALL_DIR"
cat > "$BIN_DIR/nsl" <<'LAUNCHER'
#!/usr/bin/env bash
set -Eeuo pipefail
NSL_HOME="${NSL_HOME:-@INSTALL_DIR@}"
case "${1:-}" in
  uninstall)
    rm -rf "$NSL_HOME"
    rm -f -- "$0"
    echo "[NSL] desinstalação concluída."
    exit 0
    ;;
  update)
    shift
    VERSION="${1:-latest}"
    TMP_UPDATE="$(mktemp -d)"
    trap 'rm -rf "$TMP_UPDATE"' EXIT
    if [[ "$VERSION" == latest ]]; then
      BASE="https://github.com/korczaktech/Nebula-Stylish-Language/releases/latest/download"
    else
      TAG="$VERSION"; [[ "$TAG" == v* ]] || TAG="v$TAG"
      BASE="https://github.com/korczaktech/Nebula-Stylish-Language/releases/download/$TAG"
    fi
    curl -fsSL "$BASE/nsl-linux-x86_64" -o "$TMP_UPDATE/nsl"
    curl -fsSL "$BASE/SHA256SUMS" -o "$TMP_UPDATE/SHA256SUMS"
    EXPECTED="$(awk '$2 == "nsl-linux-x86_64" { print $1 }' "$TMP_UPDATE/SHA256SUMS")"
    [[ -n "$EXPECTED" ]]
    printf '%s  %s\n' "$EXPECTED" "$TMP_UPDATE/nsl" | sha256sum -c - >/dev/null
    chmod 0755 "$TMP_UPDATE/nsl"
    env -i "$TMP_UPDATE/nsl" --version >/dev/null
    install -m 0755 "$TMP_UPDATE/nsl" "$NSL_HOME/nsl.new"
    mv -f "$NSL_HOME/nsl.new" "$NSL_HOME/nsl"
    echo "[NSL] atualização concluída."
    exit 0
    ;;
esac
exec "$NSL_HOME/nsl" "$@"
LAUNCHER
sed -i "s|@INSTALL_DIR@|$INSTALL_DIR|g" "$BIN_DIR/nsl"
chmod 0755 "$BIN_DIR/nsl"
echo "[NSL] compilador nativo instalado em $BIN_DIR/nsl"
echo "[NSL] não é necessário instalar Nebula para executar a NSL."
case ":$PATH:" in *":$BIN_DIR:"*) ;; *) echo "Adicione ao PATH: export PATH=\"$BIN_DIR:\$PATH\"";; esac
