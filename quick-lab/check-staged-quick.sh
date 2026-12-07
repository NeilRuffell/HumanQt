#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# Refresh the existing configured build before requesting the new target.
# Keep the original widget Quick flag and KF compatibility settings intact.
test -f "$root/build/CMakeCache.txt" || { echo "Existing configured main build required"; exit 2; }
cmake -S "$root" -B "$root/build" -DBUILD_AMBIANCE_QUICK_STYLE=ON
cmake --build "$root/build" --target ambiancequick breeze6 -j"$(nproc)"
cmake -S "$root/quick-lab" -B "$root/build-quick-lab"
cmake --build "$root/build-quick-lab" --target ambiance-quick-probe -j"$(nproc)"
stage="$(mktemp -d "$root/build/quick-install.XXXXXX")"
DESTDIR="$stage/root" cmake --install "$root/build" --component AmbianceQuickStyle
mapfile -t plugins < <(find "$stage/root" -type f -name libambiancequick.so)
[[ ${#plugins[@]} == 1 ]] || { echo "Expected one QML plugin"; exit 2; }
plugin="${plugins[0]}"
imports="$(dirname "$(dirname "$(dirname "$plugin")")")"
for rel in HumanQt/AmbianceSurfaces/qmldir AmbianceQtQuick/qmldir \
    AmbianceQtQuick/RangeSlider.qml AmbianceQtQuick/Switch.qml AmbianceQtQuick/TextField.qml; do
    test -f "$imports/$rel"
done
[[ "$(find "$stage/root" -type f | wc -l)" == 6 ]] || { echo "Unexpected Quick component manifest"; exit 3; }
echo "PASS: exact six-file Quick component"
export QML_IMPORT_PATH="$imports"
export QT_QUICK_CONTROLS_STYLE=AmbianceQtQuick
export AMBIANCE_EXPECTED_QUICK_MODULE="$plugin"
unset QT_QUICK_CONTROLS_FALLBACK_STYLE QT_QUICK_CONTROLS_CONF
for scheme in light dark; do
    for mode in gui widgets; do
        args=()
        if [[ "$mode" == widgets ]]; then args+=(--widgets); fi
        for fixture in ambiance-controls ambiance; do
            bash "$root/widget-lab/run-ambiance-app.sh" "$scheme" \
                "$root/build-quick-lab/ambiance-quick-probe" --environment-style \
                --qml "$root/quick-lab/$fixture.qml" --verify "${args[@]}"
        done
    done
done
printf 'PASS: staged Quick module validated at %s\n' "$stage"
