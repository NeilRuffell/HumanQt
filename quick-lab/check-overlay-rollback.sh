#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# Exercise the actual overlay installer/remover in private XDG locations.
# Never change the user's installed login hook, payload or system files.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
[[ $# == 1 ]] || { echo "Usage: $0 VALIDATED_SESSION_TEST_DIRECTORY"; exit 2; }
source="$(realpath -e "$1")"
[[ "$source" == "$root"/build/session-overlay-test.* && "$(dirname "$source")" == "$root/build" ]] || exit 2
work="$(mktemp -d "$root/build/overlay-rollback-test.XXXXXX")"
export XDG_CONFIG_HOME="$work/config" XDG_DATA_HOME="$work/data"
mkdir -p "$XDG_CONFIG_HOME" "$XDG_DATA_HOME"
cp "$root/color-schemes/AmbianceLight.colors" "$XDG_CONFIG_HOME/kdeglobals"
printf '\n[KDE]\nwidgetStyle=AmbianceQt\n' >> "$XDG_CONFIG_HOME/kdeglobals"
installer="$root/quick-lab/desktop-session-overlay.sh"
template="$root/compatibility/plasma-integration/session-overlay.sh"
hook="$XDG_CONFIG_HOME/plasma-workspace/env/90-humanqt-platform-overlay.sh"
payload="$XDG_DATA_HOME/humanqt/platform-overlay"
plugins="$payload/qt6/plugins"
rel=qt6/plugins/platformthemes/KDEPlasmaPlatformTheme6.so
private="$payload/$rel"
unset QT_PLUGIN_PATH QT_STYLE_OVERRIDE QT_QUICK_CONTROLS_STYLE QT_QUICK_CONTROLS_CONF QT_QUICK_CONTROLS_FALLBACK_STYLE
unset QML_IMPORT_PATH QML2_IMPORT_PATH AMBIANCE_TEST_SCHEME AMBIANCE_PREVIEW_ACCENT AMBIANCE_NATIVE_TEST_SCHEME AMBIANCE_NATIVE_TEST_ACCENT
unset AMBIANCE_EXPECTED_PLATFORM_MODULE AMBIANCE_EXPECTED_QUICK_MODULE AMBIANCE_EXPECTED_WIDGET_MODULE
export QT_QPA_PLATFORMTHEME=kde
probe="$root/build-quick-lab/ambiance-native-gui-probe"
cmake --build "$root/build-quick-lab" --target ambiance-native-gui-probe -j"$(nproc)"
bash "$installer" --enable "$source"
cmp "$private" "$source/data/humanqt/platform-overlay/$rel"
cmp "$hook" "$template"
# A second enable must refuse to overwrite the existing overlay.
if bash "$installer" --enable "$source"; then
    echo "ERROR: duplicate enable unexpectedly succeeded"; exit 3
fi
cmp "$private" "$source/data/humanqt/platform-overlay/$rel"
echo "PASS: duplicate enable preserves private payload"
selected="$(sh -c '. "$1"; printf "%s\n" "${QT_PLUGIN_PATH:-}"' sh "$hook")"
[[ "$selected" == "$plugins" ]]
QT_PLUGIN_PATH="$selected" AMBIANCE_EXPECTED_PLATFORM_MODULE="$private" \
    AMBIANCE_EXPECT_NATIVE_QUICK=AmbianceQtQuick "$probe"
echo "PASS: isolated enabled runtime"

# Optional Qt5 comparison. Do not install build dependencies for this test.
# Use an ordinary Qt5 GUI process and the same plugin-path overlay.
if command -v pkg-config >/dev/null && command -v c++ >/dev/null && pkg-config --exists Qt5Gui Qt5Core; then
    cat > "$work/qt5-probe.cpp" <<'CPP'
#include <QGuiApplication>
#include <QFile>
#include <QDebug>
#include <QTimer>
#include <QWindow>
int main(int argc, char **argv) {
    QGuiApplication app(argc, argv);
    QWindow window;
    window.resize(240, 160);
    window.show();
    QTimer::singleShot(500, &app, [&] {
        QFile maps(QStringLiteral("/proc/self/maps"));
        if (!maps.open(QIODevice::ReadOnly)) { app.exit(2); return; }
        const auto bytes=maps.readAll();
        const auto forbidden=qgetenv("HUMANQT_QT6_PLATFORM");
        if (forbidden.isEmpty() || bytes.contains(forbidden)) { app.exit(3); return; }
        qInfo() << "PASS: Qt5 GUI startup" << qVersion() << app.platformName()
                << "| private Qt6 platform not mapped";
        app.exit(0);
    });
    return app.exec();
}
CPP
    c++ -std=c++17 -fPIC "$work/qt5-probe.cpp" -o "$work/qt5-probe" $(pkg-config --cflags --libs Qt5Gui Qt5Core)
    env -u QT_PLUGIN_PATH HUMANQT_QT6_PLATFORM="$private" "$work/qt5-probe"
    QT_PLUGIN_PATH="$selected" HUMANQT_QT6_PLATFORM="$private" "$work/qt5-probe"
    echo "PASS: Qt5 baseline and private overlay startup"
else
    echo "SKIP: Qt5 development files unavailable; Qt5 coexistence not qualified"
fi

bash "$installer" --disable
[[ ! -e "$hook" && ! -e "$payload" ]]
mapfile -t backups < <(find "$XDG_DATA_HOME/humanqt" -type f -path "*/platform-overlay-disabled.*/payload/$rel")
[[ ${#backups[@]} == 1 ]]
cmp "${backups[0]}" "$source/data/humanqt/platform-overlay/$rel"
mapfile -t hooks < <(find "$XDG_CONFIG_HOME/plasma-workspace/env" -type f -name '90-humanqt-platform-overlay.sh.disabled')
[[ ${#hooks[@]} == 1 ]]
cmp "${hooks[0]}" "$template"
echo "PASS: disabled hook and library preserved in backup directories"
# A stale inherited path must no longer map the private library. Identify
# the stock plugin through the installed package's actual file manifest.
mapfile -t stock < <(dpkg-query -L plasma-integration | grep '/qt6/plugins/platformthemes/.*\.so$')
[[ ${#stock[@]} == 1 && -f "${stock[0]}" ]] || { echo "Cannot identify stock platform plugin"; exit 4; }
QT_PLUGIN_PATH="$plugins" AMBIANCE_EXPECTED_PLATFORM_MODULE="${stock[0]}" \
    AMBIANCE_EXPECT_NATIVE_QUICK=org.kde.breeze "$probe"
echo "PASS: stale overlay path falls back to stock KDE platform"
bash "$installer" --disable
bash "$installer" --enable "$source"
cmp "$private" "$source/data/humanqt/platform-overlay/$rel"
QT_PLUGIN_PATH="$plugins" AMBIANCE_EXPECTED_PLATFORM_MODULE="$private" \
    AMBIANCE_EXPECT_NATIVE_QUICK=AmbianceQtQuick "$probe"
bash "$installer" --disable
[[ ! -e "$hook" && ! -e "$payload" ]]
printf 'PASS: isolated overlay enable, disable and re-enable at %s\n' "$work"
echo "Actual desktop overlay and system files unchanged."
