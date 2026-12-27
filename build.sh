#!/bin/bash
# Builds the whole site into site/. Needs Emscripten 6.0.2 (emcc), cmake, ninja, python3 and Rust with the target wasm32-unknown-emscripten.
# Emscripten fetches SDL2 and other libraries itself, Cargo the Rust packages named in Cargo.lock.
set -euo pipefail
H="$(cd "$(dirname "$0")" && pwd)"; J="${JOBS:-4}"
# (no folder names of the building computer in the result; RUSTFLAGS replaces the flags in .cargo/config.toml, so its link-arg is repeated)
(cd "$H/webwars/hedgewars/rust/lib-hwengine-future" && RUSTFLAGS="-C link-arg=-s --remap-path-prefix=$HOME=home --remap-path-prefix=$H=." \
  cargo build --release --locked -j "$J" --target wasm32-unknown-emscripten --target-dir "$H/build-rust")
[ -f "$H/build/build.ninja" ] || emcmake cmake -S "$H" -B "$H/build" -G Ninja -DCMAKE_BUILD_TYPE=Release
ninja -j "$J" -C "$H/build"
python3 -I "$H/make-data.py"
cp "$H/build/hwengine.js" "$H/build/hwengine.wasm" "$H"/page/* "$H/site/"
cp "$H/COPYING" "$H/site/COPYING.txt"; cp "$H/CREDITS.txt" "$H/MUSIC.txt" "$H/FONTS.txt" "$H/site/"
echo "Built: $H/site"
