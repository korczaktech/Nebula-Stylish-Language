#!/bin/bash
set -Eeuo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd -P)"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
HOME_DIR="$TMP/home"
mkdir -p "$HOME_DIR" "$TMP/mock-bin"
cat > "$TMP/mock-bin/nsl-native" <<'BIN'
#!/bin/bash
if [[ "${1:-}" == "--version" ]]; then echo "NSL 1.0.0"; exit 0; fi
echo "NSL native test: ${*:-help}"
BIN
chmod 0755 "$TMP/mock-bin/nsl-native"
cat > "$TMP/mock-bin/curl" <<'CURL'
#!/bin/bash
set -euo pipefail
out=""
url=""
while (($#)); do
  if [[ "$1" == "-o" ]]; then out="$2"; shift 2;
  elif [[ "$1" == http* ]]; then url="$1"; shift;
  else shift; fi
done
[[ -n "$out" ]]
if [[ "$url" == */SHA256SUMS ]]; then
  printf '%s  nsl-linux-x86_64\\n' "$(sha256sum "$MOCK_NSL_BINARY" | awk '{print $1}')" > "$out"
else
  cp "$MOCK_NSL_BINARY" "$out"
fi
CURL
chmod 0755 "$TMP/mock-bin/curl"
HOME="$HOME_DIR" PATH="$TMP/mock-bin:/usr/bin:/bin" MOCK_NSL_BINARY="$TMP/mock-bin/nsl-native" NSL_PREFIX="$HOME_DIR/.local" bash "$ROOT/install.sh"
BIN="$HOME_DIR/.local/bin/nsl"
test -x "$BIN"
env -i "$BIN" --version | grep -Fq "NSL 1.0.0"
HOME="$HOME_DIR" PATH="$TMP/mock-bin:/usr/bin:/bin" MOCK_NSL_BINARY="$TMP/mock-bin/nsl-native" "$BIN" update
"$BIN" --version | grep -Fq "NSL 1.0.0"
"$BIN" uninstall
test ! -e "$BIN"
test ! -e "$HOME_DIR/.local/share/nsl"
echo "NSL installer tests: 5 verificações aprovadas"
