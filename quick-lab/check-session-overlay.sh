#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# Simulate Plasma login hook in a private directory; do not install the hook.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
[[ $# == 1 ]] || { echo "Usage: $0 VALIDATED_BUNDLE_DIRECTORY"; exit 2; }
bundle="$(realpath -e "$1")"
[[ "$bundle" == "$root"/build/desktop-bundle.* && "$(dirname "$bundle")" == "$root/build" ]] || exit 2
[[ "$(dpkg-query -W -f='${Version}' plasma-integration)" == 6.7.5-0ubuntu1 ]] || exit 2
platform="$bundle/platform-plugins/platformthemes/KDEPlasmaPlatformTheme6.so"
test -f "$platform"
grep -aFq 'Ambiance pure GUI selection:' "$platform"
work="$(mktemp -d "$root/build/session-overlay-test.XXXXXX")"
data="$work/data"
overlay="$data/humanqt/platform-overlay"
plugins="$overlay/qt6/plugins"
mkdir -p "$plugins/platformthemes"
cp -p "$platform" "$plugins/platformthemes/"
(cd "$overlay" && sha256sum qt6/plugins/platformthemes/KDEPlasmaPlatformTheme6.so > platform.sha256)
dpkg-query -W -f='${db:Status-Status}\t${binary:Package}\t${Version}\n' \
    'libqt6*' 'libkf6*' plasma-integration |
    awk '$1 == "installed" {print $2 "\t" $3}' | LC_ALL=C sort > "$overlay/runtime-packages"
grep -q '^plasma-integration[[:space:]]' "$overlay/runtime-packages"
hook="$root/compatibility/plasma-integration/session-overlay.sh"
sh -n "$hook"
probe_path() {
    env -u QT_PLUGIN_PATH -u QT_QPA_PLATFORMTHEME XDG_DATA_HOME="$data" \
        sh -c '. "$1"; printf "%s\n" "${QT_PLUGIN_PATH:-}"' sh "$hook"
}
[[ "$(probe_path)" == "$plugins" ]] || { echo "Hook failed to select private plugin directory"; exit 3; }
echo "PASS: POSIX login hook selects private platform path"
actual="$(env XDG_DATA_HOME="$data" QT_QPA_PLATFORMTHEME=kde QT_PLUGIN_PATH=/existing-path \
    sh -c '. "$1"; . "$1"; printf "%s\n" "$QT_PLUGIN_PATH"' sh "$hook")"
[[ "$actual" == "$plugins:/existing-path" ]]
echo "PASS: existing plugin path preserved and repeated sourcing is idempotent"
actual="$(env XDG_DATA_HOME="$data" QT_QPA_PLATFORMTHEME=gtk3 QT_PLUGIN_PATH=/existing-path \
    sh -c '. "$1"; printf "%s\n" "$QT_PLUGIN_PATH"' sh "$hook")"
[[ "$actual" == /existing-path ]]
echo "PASS: explicit other platform theme preserved"
cp "$overlay/runtime-packages" "$work/runtime-packages.good"
printf 'simulated-package-change\t0\n' >> "$overlay/runtime-packages"
[[ -z "$(probe_path)" ]]
cp "$work/runtime-packages.good" "$overlay/runtime-packages"
echo "PASS: changed package snapshot disables overlay"
cp "$overlay/platform.sha256" "$work/platform.sha256.good"
sed -i 's/^[0-9a-f]\{64\}/0000000000000000000000000000000000000000000000000000000000000000/' "$overlay/platform.sha256"
[[ -z "$(probe_path)" ]]
cp "$work/platform.sha256.good" "$overlay/platform.sha256"
echo "PASS: incorrect platform checksum disables overlay"
# Only import the selected path from the simulated login. Retain actual
# desktop configuration and data paths for the real application probes.
selected="$(probe_path)"
[[ "$selected" == "$plugins" ]]
unset QT_STYLE_OVERRIDE QT_QUICK_CONTROLS_STYLE QT_QUICK_CONTROLS_CONF QT_QUICK_CONTROLS_FALLBACK_STYLE
unset QML_IMPORT_PATH QML2_IMPORT_PATH AMBIANCE_TEST_SCHEME AMBIANCE_PREVIEW_ACCENT AMBIANCE_NATIVE_TEST_SCHEME AMBIANCE_NATIVE_TEST_ACCENT
export QT_PLUGIN_PATH="$selected"
export QT_QPA_PLATFORMTHEME=kde
export AMBIANCE_EXPECTED_PLATFORM_MODULE="$plugins/platformthemes/KDEPlasmaPlatformTheme6.so"
export AMBIANCE_EXPECTED_WIDGET_MODULE=/usr/lib/x86_64-linux-gnu/qt6/plugins/styles/humanqt6.so
export AMBIANCE_EXPECTED_QUICK_MODULE=/usr/lib/x86_64-linux-gnu/qt6/qml/HumanQt/AmbianceSurfaces/libambiancequick.so
[[ "$(kreadconfig6 --file kdeglobals --group KDE --key widgetStyle | tr '[:upper:]' '[:lower:]')" == ambianceqt ]] ||
    { echo "Select AmbianceQt before running the real desktop probes"; exit 4; }
native="$root/build-quick-lab/ambiance-native-gui-probe"
probe="$root/build-quick-lab/ambiance-quick-probe"
AMBIANCE_EXPECT_NATIVE_QUICK=AmbianceQtQuick "$native"
for mode in gui widgets; do
    args=()
    [[ "$mode" != widgets ]] || args+=(--widgets)
    "$probe" --environment-style --verify --qml "$root/quick-lab/ambiance-controls.qml" "${args[@]}"
done
printf 'PASS: isolated session overlay validated at %s\n' "$work"
echo "No login hook, session environment or system plugin was modified."
