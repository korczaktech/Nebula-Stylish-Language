#!/usr/bin/env bash
set -Eeuo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TMP="$(mktemp -d "${TMPDIR:-/tmp}/nsl-installer-test.XXXXXX")"
trap 'rm -rf "$TMP"' EXIT

REPO="$TMP/repo"
HOME_DIR="$TMP/home"
BIN="$HOME_DIR/.local/bin"
mkdir -p "$REPO/source" "$HOME_DIR" "$TMP/mock-bin"
printf 'publico funcao principal() -> i32: { retornar 0; };\\n' > "$REPO/source/nsl_main.nbx"
git -C "$REPO" init -q -b main
git -C "$REPO" -c user.name='NSL test' -c user.email='nsl-test@example.invalid' add .
git -C "$REPO" -c user.name='NSL test' -c user.email='nsl-test@example.invalid' commit -qm 'fixture'
git -C "$REPO" tag v9.9.9

cat > "$TMP/mock-bin/nebula" <<'NEBULA'
#!/usr/bin/env bash
set -e
[[ "$1" == "run" ]]
[[ "$2" == */source/nsl_main.nbx ]]
shift 2
if [[ "${1:-}" == "--version" ]]; then
  echo 'NSL installer test runtime'
fi
NEBULA
chmod +x "$TMP/mock-bin/nebula"

HOME="$HOME_DIR" PATH="$TMP/mock-bin:$PATH" NSL_PREFIX="$HOME_DIR/.local" NSL_REPOSITORY="$REPO" bash "$ROOT/install.sh"
test -x "$BIN/nsl"
output="$(HOME="$HOME_DIR" PATH="$TMP/mock-bin:$BIN:$PATH" "$BIN/nsl" --version)"
grep -q 'NSL installer test runtime' <<< "$output"

HOME="$HOME_DIR" PATH="$TMP/mock-bin:$BIN:$PATH" "$BIN/nsl" update

HOME="$HOME_DIR" PATH="$TMP/mock-bin:$BIN:$PATH" "$BIN/nsl" uninstall
test ! -e "$BIN/nsl"
test ! -e "$HOME_DIR/.local/share/nsl"

echo 'NSL installer tests: 5 verificações aprovadas'
