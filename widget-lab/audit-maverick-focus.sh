#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Extract the actual focus helper from the already verified archive.
set -euo pipefail
src="${1:-$HOME/Downloads/ambiance-reference}"
(cd "$src" && printf '%s\n' '8285dff015411234b5d1ba42ea88d455a09d45d22a02b266c9a71bde2ef66353  gtk2-engines-murrine_0.98.1.1.orig.tar.gz' | sha256sum -c)
python3 - "$src/gtk2-engines-murrine_0.98.1.1.orig.tar.gz" <<'PY'
import re, sys, tarfile
with tarfile.open(sys.argv[1], 'r:gz') as tar:
    files = [m for m in tar.getmembers() if m.isfile() and m.name.endswith('/src/murrine_draw.c')]
    if len(files) != 1:
        raise SystemExit('Unexpected archive layout')
    source = tar.extractfile(files[0]).read().decode()
for name in ('murrine_draw_focus_classic', 'murrine_draw_focus_border', 'murrine_draw_focus_inner'):
    match = re.search(r'(?m)^' + name + r'\s*\([^;]*?\)\s*\{', source)
    if not match:
        raise SystemExit('Missing ' + name)
    end = re.search(r'(?m)^\}', source[match.end():])
    if not end:
        raise SystemExit('Missing function end: ' + name)
    print('\n' + source[match.start():match.end()+end.end()])
PY
