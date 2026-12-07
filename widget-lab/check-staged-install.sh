#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# Verify actual component installation without writing to the system.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$root"
cmake --build build --target breeze6 -j"$(nproc)"
cmake --build build-probe --target ambiance-factory-probe -j"$(nproc)"
stage="$(mktemp -d "$root/build/style-install.XXXXXX")"
dest="$stage/root"
mkdir -p "$dest"
DESTDIR="$dest" cmake --install "$root/build" --component SharedApplicationStyle
mapfile -t plugins < <(find "$dest" -type f -path '*/styles/humanqt6.so')
mapfile -t schemes < <(find "$dest" -type f -path '*/color-schemes/AmbianceLight.colors')
if (( ${#plugins[@]} != 1 || ${#schemes[@]} != 1 )); then
    echo "Expected exactly one installed style binary and light scheme"
    exit 2
fi
plugin="${plugins[0]}"
pluginroot="$(dirname "$(dirname "$plugin")")"
dataroot="$(dirname "$(dirname "${schemes[0]}")")"
for rel in color-schemes/AmbianceDark.colors kstyle/themes/ambianceqt.themerc \
    kstyle/themes/ambianceqtdark.themerc kstyle/themes/humanqt.themerc; do
    test -f "$dataroot/$rel" || { echo "Missing $rel"; exit 3; }
done
# Fail if inherited install rules accidentally entered the component.
mapfile -t files < <(find "$dest" -type f -printf '%f\n' | sort)
expected="$(printf '%s\n' humanqt6.so humanqt.kcfg humanqt.themerc ambianceqt.themerc ambianceqtdark.themerc AmbianceLight.colors AmbianceDark.colors | sort)"
if [[ "$(printf '%s\n' "${files[@]}")" != "$expected" ]]; then
    printf 'Unexpected component contents:\n%s\n' "${files[@]}"
    exit 4
fi
echo "PASS: exact application-style component manifest (7 files)"
export QT_PLUGIN_PATH="$pluginroot"
export QT_QPA_PLATFORM=offscreen QT_QPA_PLATFORMTHEME=kde QT_QUICK_BACKEND=software
export XDG_DATA_HOME="$dataroot"
export AMBIANCE_EXPECTED_LIBRARY="$plugin"
unset AMBIANCE_TEST_SCHEME AMBIANCE_PREVIEW_ACCENT AMBIANCE_NATIVE_TEST_ACCENT QT_STYLE_OVERRIDE
for scheme in AmbianceLight AmbianceDark; do
    export XDG_CONFIG_HOME="$stage/config-$scheme"
    mkdir -p "$XDG_CONFIG_HOME"
    cp "$dataroot/color-schemes/$scheme.colors" "$XDG_CONFIG_HOME/kdeglobals"
    printf '\n[KDE]\nwidgetStyle=AmbianceQt\n' >> "$XDG_CONFIG_HOME/kdeglobals"
    export AMBIANCE_NATIVE_TEST_SCHEME="$scheme"
    echo "--- Installed plugin / $scheme ---"
    "$root/build-probe/ambiance-factory-probe" AmbianceQt
    for mode in gui widgets; do
        args=()
        if [[ "$mode" == widgets ]]; then args+=(--widgets); fi
        "$root/build-quick-lab/ambiance-quick-probe" --qml "$root/quick-lab/ambiance.qml" "${args[@]}" --verify
    done
done
printf 'PASS: staged installation validated at %s\n' "$stage"
