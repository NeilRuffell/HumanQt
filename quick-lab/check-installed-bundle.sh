#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# Verify the installed 13-file bundle using the actual user's KDE config.
# Only the pure GUI trial gets a process-local private platform plugin.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
[[ $# == 1 ]] || { echo "Usage: $0 VALIDATED_BUNDLE_DIRECTORY"; exit 2; }
bundle="$(realpath -e "$1")"
[[ "$bundle" == "$root"/build/desktop-bundle.* && "$(dirname "$bundle")" == "$root/build" ]] || exit 2
dest="$bundle/root"
manifest="$bundle/payload.sha256"
test -f "$manifest"
(cd "$dest" && find . -type f -print0 | sort -z | xargs -0 sha256sum) | cmp -s - "$manifest"
while IFS= read -r -d '' file; do
    target="${file#"$dest"}"
    [[ -f "$target" && ! -L "$target" ]] || { echo "Missing installed file: $target"; exit 3; }
    cmp "$file" "$target" || exit 3
done < <(find "$dest" -type f -print0)
echo "PASS: installed bundle matches all validated payload files"
[[ "$(dpkg-query -W -f='${Version}' plasma-integration)" == 6.7.5-0ubuntu1 ]] || { echo "Plasma Integration version changed"; exit 4; }
platform="$bundle/platform-plugins/platformthemes/KDEPlasmaPlatformTheme6.so"
test -f "$platform"
grep -aFq 'Ambiance pure GUI selection:' "$platform"
style="$(kreadconfig6 --file kdeglobals --group KDE --key widgetStyle)"
[[ "${style,,}" == ambianceqt ]] || { echo "Select AmbianceQt in KDE System Settings before running this test (current: $style)."; exit 5; }
echo "Using actual KDE configuration: $style"
# Do not change the user's config or palette. Remove style/import overrides
# only in the probe subprocesses, to verify installed native selection.
unset QT_STYLE_OVERRIDE QT_QUICK_CONTROLS_STYLE QT_QUICK_CONTROLS_CONF QT_QUICK_CONTROLS_FALLBACK_STYLE
unset QT_PLUGIN_PATH QML_IMPORT_PATH QML2_IMPORT_PATH AMBIANCE_EXPECTED_PLATFORM_MODULE
unset AMBIANCE_TEST_SCHEME AMBIANCE_PREVIEW_ACCENT AMBIANCE_NATIVE_TEST_SCHEME AMBIANCE_NATIVE_TEST_ACCENT
export QT_QPA_PLATFORMTHEME=kde
export AMBIANCE_EXPECTED_WIDGET_MODULE=/usr/lib/x86_64-linux-gnu/qt6/plugins/styles/humanqt6.so
export AMBIANCE_EXPECTED_QUICK_MODULE=/usr/lib/x86_64-linux-gnu/qt6/qml/HumanQt/AmbianceSurfaces/libambiancequick.so
probe="$root/build-quick-lab/ambiance-quick-probe"
native="$root/build-quick-lab/ambiance-native-gui-probe"
echo "--- Stock platform / installed QApplication ---"
"$probe" --widgets --environment-style --verify --qml "$root/quick-lab/ambiance-controls.qml"
echo "--- Stock platform / pure GUI default (expected stock Breeze) ---"
AMBIANCE_EXPECT_NATIVE_QUICK=org.kde.breeze "$native"
echo "--- Private platform / installed pure GUI ---"
export QT_PLUGIN_PATH="$bundle/platform-plugins"
export AMBIANCE_EXPECTED_PLATFORM_MODULE="$platform"
AMBIANCE_EXPECT_NATIVE_QUICK=AmbianceQtQuick "$native"
"$probe" --environment-style --verify --qml "$root/quick-lab/ambiance-controls.qml"
echo "PASS: installed style and private platform desktop startup tests"
