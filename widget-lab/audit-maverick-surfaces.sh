#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Print only the relevant original Maverick source, not newer theme versions.
set -euo pipefail
mode=surfaces
if [[ "${1:-}" == --frames ]]; then
    mode=frames
    shift
fi
src="${1:-$HOME/Downloads/ambiance-reference}"
(cd "$src" && sha256sum -c <<'CHECKSUMS'
f6bee59f6e1aff152de669a6cd3a3aacef23e8a8bee9dddd1a218d4896d0dfa4  light-themes_0.1.8.2.tar.gz
8285dff015411234b5d1ba42ea88d455a09d45d22a02b266c9a71bde2ef66353  gtk2-engines-murrine_0.98.1.1.orig.tar.gz
CHECKSUMS
)
python3 - "$src" "$mode" <<'PY'
import pathlib, re, sys, tarfile
root = pathlib.Path(sys.argv[1])
def read(archive, suffix):
    with tarfile.open(root / archive, 'r:gz') as tar:
        matches = [m for m in tar.getmembers() if m.isfile() and m.name.endswith('/' + suffix)]
        if len(matches) != 1:
            raise SystemExit(f"Expected one {suffix}, found {len(matches)}")
        return tar.extractfile(matches[0]).read().decode()
theme = read('light-themes_0.1.8.2.tar.gz', 'Ambiance/gtk-2.0/gtkrc')
print('\n=== Original Ambiance gtkrc ===\n' + theme)
archive = 'gtk2-engines-murrine_0.98.1.1.orig.tar.gz'
sections = [
    ('murrine_draw.c', ['selected_cell', 'iconview', 'toolbar', 'focus', 'handle', 'separator', 'statusbar']),
    ('murrine_style.c', ['flat_box', 'focus']),
    ('murrine_rc_style.c', ['init'])
]
if sys.argv[2] == 'frames':
    sections = [
        ('murrine_draw.c', ['frame', 'handle', 'statusbar']),
        ('murrine_style.c', ['shadow', 'shadow_gap', 'box_gap', 'handle', 'realize'])
    ]
for file, names in sections:
    source = read(archive, 'src/' + file)
    print('\n=== ' + file + ' ===')
    for match in re.finditer(r'(?m)^([a-zA-Z_]\w*)\s*\([^;]*?\)\s*\{', source):
        name = match.group(1)
        if not any(name.endswith('_'+n) for n in names):
            continue
        end = re.search(r'(?m)^\}', source[match.end():])
        if end:
            print(source[match.start():match.end()+end.end()])
            print()
    if file == 'murrine_style.c' and sys.argv[2] == 'surfaces':
        lines=source.splitlines()
        for i,line in enumerate(lines):
            if 'DETAIL ("toolbar")' in line or 'DETAIL ("statusbar")' in line or 'DETAIL ("paned")' in line:
                print('\n'.join(lines[max(0,i-3):i+35]))
PY
