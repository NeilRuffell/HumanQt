#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# Stage both install components together; keep the platform plugin separate.
# No system installation or desktop configuration changes.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
[[ $# == 1 ]] || { echo "Usage: $0 VALIDATED_PLATFORM_TEST_DIRECTORY"; exit 2; }
work="$(realpath -e "$1")"
[[ "$work" == "$root"/build/plasma-integration-test.* && "$(dirname "$work")" == "$root/build" ]] || exit 2
[[ "$(dpkg-query -W -f='${Version}' plasma-integration)" == 6.7.5-0ubuntu1 ]] || exit 2
platform="$work/build/bin/platformthemes/KDEPlasmaPlatformTheme6.so"
test -f "$platform"
grep -aFq 'Ambiance pure GUI selection:' "$platform"
cmake -S "$root" -B "$root/build" -DBUILD_AMBIANCE_QUICK_STYLE=ON
cmake --build "$root/build" --target breeze6 ambiancequick -j"$(nproc)"
cmake -S "$root/quick-lab" -B "$root/build-quick-lab"
cmake --build "$root/build-quick-lab" --target ambiance-quick-probe ambiance-native-gui-probe -j"$(nproc)"
bundle="$(mktemp -d "$root/build/desktop-bundle.XXXXXX")"
dest="$bundle/root"
mkdir -p "$dest" "$bundle/platform-plugins/platformthemes"
DESTDIR="$dest" cmake --install "$root/build" --component SharedApplicationStyle
DESTDIR="$dest" cmake --install "$root/build" --component AmbianceQuickStyle
qt="$dest/usr/lib/x86_64-linux-gnu/qt6"
widget="$qt/plugins/styles/humanqt6.so"
quick="$qt/qml/HumanQt/AmbianceSurfaces/libambiancequick.so"
cp -p "$platform" "$bundle/platform-plugins/platformthemes/"
privatePlatform="$bundle/platform-plugins/platformthemes/KDEPlasmaPlatformTheme6.so"
cmp "$platform" "$privatePlatform"
# Preflight the exact system-bound manifest (13 files); platform binary is
# deliberately outside root and will never be installed by desktop-preview.
bash "$root/widget-lab/desktop-preview.sh" --check-bundle "$dest"
export QT_PLUGIN_PATH="$qt/plugins:$bundle/platform-plugins"
export QML_IMPORT_PATH="$qt/qml"
export QT_QPA_PLATFORMTHEME=kde
export AMBIANCE_EXPECTED_WIDGET_MODULE="$widget"
export AMBIANCE_EXPECTED_QUICK_MODULE="$quick"
export AMBIANCE_EXPECTED_PLATFORM_MODULE="$privatePlatform"
export XDG_DATA_HOME="$dest/usr/share"
export AMBIANCE_PREVIEW_TRACE=1
unset QT_STYLE_OVERRIDE QT_QUICK_CONTROLS_STYLE QT_QUICK_CONTROLS_CONF QT_QUICK_CONTROLS_FALLBACK_STYLE QML2_IMPORT_PATH
unset AMBIANCE_TEST_SCHEME AMBIANCE_PREVIEW_ACCENT AMBIANCE_NATIVE_TEST_ACCENT
for scheme in AmbianceLight AmbianceDark; do
    export XDG_CONFIG_HOME="$bundle/config-$scheme"
    mkdir -p "$XDG_CONFIG_HOME"
    cp "$XDG_DATA_HOME/color-schemes/$scheme.colors" "$XDG_CONFIG_HOME/kdeglobals"
    printf '\n[KDE]\nwidgetStyle=AmbianceQt\n' >> "$XDG_CONFIG_HOME/kdeglobals"
    export AMBIANCE_NATIVE_TEST_SCHEME="$scheme"
    for mode in gui widgets; do
        args=()
        [[ "$mode" != widgets ]] || args+=(--widgets)
        for fixture in ambiance-controls ambiance; do
            printf '\n--- Combined staged bundle: %s / %s / %s ---\n' "$scheme" "$mode" "$fixture"
            "$root/build-quick-lab/ambiance-quick-probe" --environment-style --verify \
                --qml "$root/quick-lab/$fixture.qml" "${args[@]}"
        done
    done
    AMBIANCE_EXPECT_NATIVE_QUICK=AmbianceQtQuick "$root/build-quick-lab/ambiance-native-gui-probe"
done
(cd "$dest" && find . -type f -print0 | sort -z | xargs -0 sha256sum) > "$bundle/payload.sha256"
(cd "$dest" && sha256sum -c "$bundle/payload.sha256")
printf 'PASS: combined desktop bundle validated at %s\n' "$bundle"
printf 'Private platform plugin (not part of install): %s\n' "$privatePlatform"
