#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Extract the original header painter and its dispatcher, not a later version.
set -euo pipefail
src="${1:-$HOME/Downloads/ambiance-reference}"
(cd "$src" && sha256sum -c <<'CHECKSUMS'
f6bee59f6e1aff152de669a6cd3a3aacef23e8a8bee9dddd1a218d4896d0dfa4  light-themes_0.1.8.2.tar.gz
8285dff015411234b5d1ba42ea88d455a09d45d22a02b266c9a71bde2ef66353  gtk2-engines-murrine_0.98.1.1.orig.tar.gz
CHECKSUMS
)
python3 - "$src" <<'PY'
import pathlib, re, sys, tarfile
root = pathlib.Path(sys.argv[1])
def read(archive, suffix):
    with tarfile.open(root / archive, 'r:gz') as tar:
        entries = [m for m in tar.getmembers() if m.isfile() and m.name.endswith('/' + suffix)]
        if len(entries) != 1:
            raise SystemExit(f'Expected one {suffix}, found {len(entries)}')
        return tar.extractfile(entries[0]).read().decode()
theme = read('light-themes_0.1.8.2.tar.gz', 'Ambiance/gtk-2.0/gtkrc')
print('=== Original Ambiance gtkrc ===\n' + theme)
archive = 'gtk2-engines-murrine_0.98.1.1.orig.tar.gz'
source = read(archive, 'src/murrine_draw.c')
found = 0
for match in re.finditer(r'(?m)^([a-zA-Z_]\w*)\s*\([^;]*?\)\s*\{', source):
    name = match.group(1)
    if 'header' not in name:
        continue
    end = re.search(r'(?m)^\}', source[match.end():])
    if not end:
        raise SystemExit('Missing function end: ' + name)
    print('\n=== ' + name + ' ===\n' + source[match.start():match.end()+end.end()])
    found += 1
if not found:
    raise SystemExit('No header painter found')
source = read(archive, 'src/murrine_style.c').splitlines()
indices = set()
for i, line in enumerate(source):
    if re.search(r'list_view_header|listviewheaderstyle|header\.|headerstyle', line, re.I):
        indices.update(range(max(0, i-15), min(len(source), i+26)))
print('\n=== Header dispatch and parameters ===')
prev = -2
for i in sorted(indices):
    if i != prev + 1:
        print('...')
    print(f'{i+1}: {source[i]}')
    prev = i
PY
