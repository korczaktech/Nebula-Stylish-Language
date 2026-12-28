#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

timeout 1200s cargo build --release --manifest-path native/taffy/Cargo.toml

g++ -std=c++20 -O2 \
  -I native/include -I /usr/include/skia \
  $(pkg-config --cflags harfbuzz fontconfig) \
  native/graphics_bridge.cpp native/tests/test_native.cpp \
  -L native/taffy/target/release -lnsl_native_taffy \
  $(pkg-config --libs harfbuzz fontconfig) \
  -lskia -lEGL -lGL -ldl -lpthread \
  -Wl,-rpath,"$ROOT/native/taffy/target/release" \
  -o timeout 300s "$ROOT/native/tests/nsl-native-tests"

export LD_LIBRARY_PATH="$ROOT/native/taffy/target/release:${LD_LIBRARY_PATH:-}"
export LIBGL_ALWAYS_SOFTWARE=1
export EGL_PLATFORM=surfaceless
"$ROOT/native/tests/nsl-native-tests"

g++ -std=c++20 -O2 \
  -I native/include -I /usr/include/skia \
  $(pkg-config --cflags harfbuzz fontconfig) \
  native/graphics_bridge.cpp native/tests/test_nsl_pipeline.cpp \
  -L native/taffy/target/release -lnsl_native_taffy \
  $(pkg-config --libs harfbuzz fontconfig) \
  -lskia -lEGL -lGL -ldl -lpthread \
  -Wl,-rpath,"$ROOT/native/taffy/target/release" \
  -o "$ROOT/native/tests/nsl-native-pipeline-tests"
timeout 300s "$ROOT/native/tests/nsl-native-pipeline-tests" "${NSL_STYLE_IR_V2_PATH:-$ROOT/tests/fixtures/app.nslir.v2}"

nebula check tests/native-engines.nbx
nebula emit-c tests/native-engines.nbx -o "$ROOT/native/tests/native-engines.c"
cc -std=c11 -O2 -c "$ROOT/native/tests/native-engines.c" -o "$ROOT/native/tests/native-engines.o"
g++ -std=c++20 -O2 \
  -I native/include -I /usr/include/skia \
  $(pkg-config --cflags harfbuzz fontconfig) \
  native/graphics_bridge.cpp "$ROOT/native/tests/native-engines.o" \
  -L native/taffy/target/release -lnsl_native_taffy \
  $(pkg-config --libs harfbuzz fontconfig) \
  -lskia -lEGL -lGL -ldl -lpthread -lm \
  -Wl,-rpath,"$ROOT/native/taffy/target/release" \
  -o timeout 300s "$ROOT/native/tests/nsl-native-ffi-tests"
"$ROOT/native/tests/nsl-native-ffi-tests"
