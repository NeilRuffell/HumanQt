#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Build the exact reference engine into a private directory, never install system-wide.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
src="${1:-$HOME/Downloads/ambiance-reference}"
work="$root/build-gtk2-reference"
mkdir -p "$work"
pkg-config --exists gtk+-2.0 pixman-1 || { echo 'Missing GTK2/pixman development dependencies (libgtk2.0-dev libpixman-1-dev).'; exit 2; }
for tool in cc make intltool-update; do command -v "$tool" >/dev/null || { echo "Missing build tool: $tool"; exit 2; }; done
(cd "$src" && sha256sum -c <<'CHECKSUMS'
f6bee59f6e1aff152de669a6cd3a3aacef23e8a8bee9dddd1a218d4896d0dfa4  light-themes_0.1.8.2.tar.gz
8285dff015411234b5d1ba42ea88d455a09d45d22a02b266c9a71bde2ef66353  gtk2-engines-murrine_0.98.1.1.orig.tar.gz
CHECKSUMS
)
tar -xzf "$src/light-themes_0.1.8.2.tar.gz" -C "$work"
tar -xzf "$src/gtk2-engines-murrine_0.98.1.1.orig.tar.gz" -C "$work"
engine="$work/murrine-0.98.1.1"
prefix="$work/private"
log="$work/build.log"
if ! (cd "$engine" && ./configure --prefix="$prefix" --libdir="$prefix/lib" --enable-animation && make -j"$(nproc)" libmurrine.la && make install-engineLTLIBRARIES) >"$log" 2>&1; then
    tail -80 "$log"; exit 1
fi
version="$(pkg-config --variable=gtk_binary_version gtk+-2.0)"
export GTK_PATH="$prefix/lib/gtk-2.0"
export AMBIANCE_REFERENCE_ENGINE="$GTK_PATH/$version/engines/libmurrine.so"
test -f "$AMBIANCE_REFERENCE_ENGINE"
cc -o "$work/gtk2-reference" "$root/widget-lab/gtk2-reference.c" $(pkg-config --cflags --libs gtk+-2.0)
rc="$work/light-themes-0.1.8.2/Ambiance/gtk-2.0/gtkrc"
exec "$work/gtk2-reference" "$rc"
