#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# Observe real KDE palette and output changes. No settings writes or overrides.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
[[ $# == 1 && ( "$1" == gui || "$1" == widgets ) ]] || { echo "Usage: $0 gui|widgets"; exit 2; }
[[ "$(kreadconfig6 --file kdeglobals --group KDE --key widgetStyle | tr '[:upper:]' '[:lower:]')" == ambianceqt ]] ||
    { echo "Select AmbianceQt in System Settings first"; exit 3; }
cmake --build "$root/build-quick-lab" --target ambiance-quick-probe -j"$(nproc)"
export AMBIANCE_EXPECTED_WIDGET_MODULE=/usr/lib/x86_64-linux-gnu/qt6/plugins/styles/humanqt6.so
export AMBIANCE_EXPECTED_QUICK_MODULE=/usr/lib/x86_64-linux-gnu/qt6/qml/HumanQt/AmbianceSurfaces/libambiancequick.so
export AMBIANCE_EXPECTED_PLATFORM_MODULE="${XDG_DATA_HOME:-$HOME/.local/share}/humanqt/platform-overlay/qt6/plugins/platformthemes/KDEPlasmaPlatformTheme6.so"
args=()
[[ "$1" != widgets ]] || args+=(--widgets)
# Inherit the actual login configuration; do not select a style or scale.
exec "$root/build-quick-lab/ambiance-quick-probe" --environment-style --observe-desktop \
    --qml "$root/quick-lab/ambiance-controls.qml" "${args[@]}"
