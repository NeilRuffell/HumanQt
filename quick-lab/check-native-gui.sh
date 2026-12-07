#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
[[ $# == 1 ]] || { echo "Usage: $0 STAGED_QUICK_ROOT"; exit 2; }
stage="$(realpath -e "$1")"
[[ "$stage" == "$root"/build/quick-install.*/root ]] || { echo "Use a validated staged Quick root"; exit 2; }
mapfile -t plugins < <(find "$stage" -type f -name libambiancequick.so)
[[ ${#plugins[@]} == 1 ]] || exit 2
plugin="${plugins[0]}"
imports="$(dirname "$(dirname "$(dirname "$plugin")")")"
cmake -S "$root/quick-lab" -B "$root/build-quick-lab"
cmake --build "$root/build-quick-lab" --target ambiance-native-gui-probe -j"$(nproc)"
probe="$root/build-quick-lab/ambiance-native-gui-probe"
if command -v dpkg-query >/dev/null; then
    dpkg-query -W -f='${Package} ${Version}\n' plasma-integration 'plasma-integration*' 2>/dev/null || true
fi
export QML_IMPORT_PATH="$imports"
export AMBIANCE_EXPECTED_QUICK_MODULE="$plugin"
unset QT_QUICK_CONTROLS_STYLE QT_QUICK_CONTROLS_CONF QT_QUICK_CONTROLS_FALLBACK_STYLE
for scheme in light dark; do
    printf '\n--- Native pure GUI default: %s ---\n' "$scheme"
    bash "$root/widget-lab/run-ambiance-app.sh" "$scheme" \
        env -u QT_STYLE_OVERRIDE "$probe"
    printf '\n--- Explicit Ambiance Quick control: %s ---\n' "$scheme"
    bash "$root/widget-lab/run-ambiance-app.sh" "$scheme" \
        env -u QT_STYLE_OVERRIDE QT_QUICK_CONTROLS_STYLE=AmbianceQtQuick \
        AMBIANCE_EXPECT_NATIVE_QUICK=AmbianceQtQuick "$probe"
    printf '\n--- Explicit KDE desktop control: %s ---\n' "$scheme"
    bash "$root/widget-lab/run-ambiance-app.sh" "$scheme" \
        env -u QT_STYLE_OVERRIDE QT_QUICK_CONTROLS_STYLE=org.kde.desktop \
        AMBIANCE_EXPECT_NATIVE_QUICK=org.kde.desktop "$probe"
done
echo "PASS: pure GUI diagnostic completed (native default is reported, not required to be Ambiance)"
