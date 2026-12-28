#!/usr/bin/env bash
set -Eeuo pipefail

REPOSITORY="${NSL_REPOSITORY:-https://github.com/korczaktech/Nebula-Stylish-Language.git}"
VERSION="${NSL_VERSION:-latest}"
PREFIX="${NSL_PREFIX:-$HOME/.local}"
BIN_DIR="${NSL_BIN_DIR:-$PREFIX/bin}"
SHARE_DIR="${NSL_SHARE_DIR:-$PREFIX/share}"
INSTALL_DIR="$SHARE_DIR/nsl"
TMP_DIR=""

log() { printf '[NSL] %s\n' "$*"; }
fail() { printf '[NSL] erro: %s\n' "$*" >&2; exit 1; }
cleanup() { if [[ -n "$TMP_DIR" && -d "$TMP_DIR" ]]; then rm -rf "$TMP_DIR"; fi; }
trap cleanup EXIT

[[ "$(uname -s)" == "Linux" ]] || fail "esta versão do instalador suporta Linux. Outros sistemas ainda não possuem adaptador nativo validado."
case "$(uname -m)" in
  x86_64|amd64) ;;
  *) fail "arquitetura não suportada: $(uname -m)" ;;
esac
command -v git >/dev/null 2>&1 || fail "Git é obrigatório. Instale Git e execute novamente."
command -v nebula >/dev/null 2>&1 || fail "Nebula não encontrado. Instale o compilador Nebula antes de instalar a NSL."

mkdir -p "$BIN_DIR" "$SHARE_DIR"
TMP_DIR="$(mktemp -d "${TMPDIR:-/tmp}/nsl-install.XXXXXX")"
CLONE_DIR="$TMP_DIR/nsl"

log "Baixando NSL de $REPOSITORY"
git clone --quiet --depth 1 --recurse-submodules "$REPOSITORY" "$CLONE_DIR" || fail "não foi possível clonar o repositório."
if [[ "$VERSION" != "latest" ]]; then
  git -C "$CLONE_DIR" fetch --quiet --tags --force
  git -C "$CLONE_DIR" checkout --quiet "v$VERSION" 2>/dev/null || git -C "$CLONE_DIR" checkout --quiet "$VERSION" || fail "versão não encontrada: $VERSION"
  git -C "$CLONE_DIR" submodule update --init --recursive
fi
[[ -f "$CLONE_DIR/source/nsl_main.nbx" ]] || fail "o pacote baixado não contém o ponto de entrada do compilador."
nebula run "$CLONE_DIR/source/nsl_main.nbx" --version >/dev/null || fail "o Nebula não conseguiu executar o compilador NSL baixado."

NEXT_DIR="$SHARE_DIR/.nsl-install-new"
rm -rf "$NEXT_DIR"
mv "$CLONE_DIR" "$NEXT_DIR"
rm -rf "$INSTALL_DIR"
mv "$NEXT_DIR" "$INSTALL_DIR"

cat > "$BIN_DIR/nsl" <<LAUNCHER
#!/usr/bin/env bash
set -Eeuo pipefail
NSL_HOME="${NSL_HOME:-$INSTALL_DIR}"
if [[ ! -f "\$NSL_HOME/source/nsl_main.nbx" ]]; then
  printf '[NSL] instalação não encontrada em %s\n' "\$NSL_HOME" >&2
  exit 1
fi
if [[ "\${1:-}" == "update" ]]; then
  command -v git >/dev/null 2>&1 || { echo '[NSL] Git é obrigatório para atualizar.' >&2; exit 1; }
  git -C "\$NSL_HOME" fetch --quiet --tags
  git -C "\$NSL_HOME" pull --ff-only
  git -C "\$NSL_HOME" submodule update --init --recursive
  echo '[NSL] atualização concluída.'
  exit 0
fi
if [[ "\${1:-}" == "uninstall" ]]; then
  rm -rf "\$NSL_HOME"
  rm -f -- "\$0"
  echo '[NSL] desinstalação concluída.'
  exit 0
fi
command -v nebula >/dev/null 2>&1 || { echo '[NSL] Nebula não encontrado no PATH.' >&2; exit 127; }
exec nebula run "\$NSL_HOME/source/nsl_main.nbx" "\$@"
LAUNCHER
chmod 0755 "$BIN_DIR/nsl"

log "NSL instalada em $INSTALL_DIR"
log "Executável: $BIN_DIR/nsl"
case ":$PATH:" in
  *":$BIN_DIR:"*) log "PATH já configurado." ;;
  *) log "Adicione ao PATH: export PATH=\"$BIN_DIR:\$PATH\"" ;;
esac
log "Verificação: nsl --version"
