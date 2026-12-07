#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Build the exact reference engine into a private directory, never install system-wide.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
src="${1:-$HOME/Downloads/ambiance-reference}"
work="$root/build-gtk2-reference"
mkdir -p "$work"
pkg-config --exists gtk+-2.0 pixman-1 || { echo 'Missing GTK2/pixman development dependencies (libgtk2.0-dev libpixman-1-dev).'; exit 2; }
for tool in cc make intltool-update python3; do command -v "$tool" >/dev/null || { echo "Missing build tool: $tool"; exit 2; }; done
(cd "$src" && sha256sum -c <<'CHECKSUMS'
f6bee59f6e1aff152de669a6cd3a3aacef23e8a8bee9dddd1a218d4896d0dfa4  light-themes_0.1.8.2.tar.gz
8285dff015411234b5d1ba42ea88d455a09d45d22a02b266c9a71bde2ef66353  gtk2-engines-murrine_0.98.1.1.orig.tar.gz
CHECKSUMS
)
tar -xzf "$src/light-themes_0.1.8.2.tar.gz" -C "$work"
tar -xzf "$src/gtk2-engines-murrine_0.98.1.1.orig.tar.gz" -C "$work"
engine="$work/murrine-0.98.1.1"
# Modern C compilers require declarations before use. Match the actual
# definitions in the verified archive; do not change any drawing code.
python3 - "$engine" <<'PY'
from pathlib import Path
import sys

root = Path(sys.argv[1]) / "src"
fixes = [
    ("support.h", "#endif /* SUPPORT_H */",
     "gboolean murrine_object_is_a (const GObject *object, const gchar *type_name);\ngboolean murrine_widget_is_ltr (GtkWidget *widget);"),
    ("murrine_rc_style.h", "#endif /* MURRINE_RC_STYLE_H */",
     "void murrine_rc_style_register_types (GTypeModule *module);"),
    ("murrine_style.h", "#endif /* MURRINE_STYLE_H */",
     "void murrine_style_register_types (GTypeModule *module);"),
]
for filename, anchor, declarations in fixes:
    path = root / filename
    content = path.read_text()
    if declarations in content:
        continue
    if content.count(anchor) != 1:
        raise SystemExit(f"Unexpected source header: {path}")
    path.write_text(content.replace(anchor, declarations + "\n\n" + anchor))
PY
prefix="$work/private"
log="$work/build.log"
if ! (cd "$engine" && ./configure --prefix="$prefix" --libdir="$prefix/lib" --enable-animation && make -j"$(nproc)" libmurrine.la && make install-engineLTLIBRARIES) >"$log" 2>&1; then
    grep -nE "error:|undefined reference|Error [0-9]|No rule to make target" "$log" || true
    tail -35 "$log"
    printf 'Full build log: %s\\n' "$log"
    exit 1
fi
version="$(pkg-config --variable=gtk_binary_version gtk+-2.0)"
export GTK_PATH="$prefix/lib/gtk-2.0"
export AMBIANCE_REFERENCE_ENGINE="$GTK_PATH/$version/engines/libmurrine.so"
test -f "$AMBIANCE_REFERENCE_ENGINE"
cc -o "$work/gtk2-reference" "$root/widget-lab/gtk2-reference.c" $(pkg-config --cflags --libs gtk+-2.0)
rc="$work/light-themes-0.1.8.2/Ambiance/gtk-2.0/gtkrc"
exec "$work/gtk2-reference" "$rc"
