#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# Optional, user-owned Plasma login overlay. No sudo or systemd mutation.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
die() { printf 'ERROR: %s\n' "$*" >&2; exit 1; }
[[ $EUID != 0 ]] || die "Run as the desktop user"
config="${XDG_CONFIG_HOME:-$HOME/.config}"
data="${XDG_DATA_HOME:-$HOME/.local/share}"
[[ "$config" == /* && "$data" == /* ]] || die "Absolute XDG paths required"
hook="$config/plasma-workspace/env/90-humanqt-platform-overlay.sh"
overlay="$data/humanqt/platform-overlay"
plugin="$overlay/qt6/plugins/platformthemes/KDEPlasmaPlatformTheme6.so"
template="$root/compatibility/plasma-integration/session-overlay.sh"
snapshot() {
    dpkg-query -W -f='${db:Status-Status}\t${binary:Package}\t${Version}\n' \
        'libqt6*' 'libkf6*' plasma-integration 2>/dev/null |
        awk '$1 == "installed" {print $2 "\t" $3}' | LC_ALL=C sort
}
mode="${1:-}"
case "$mode" in
--check|--enable)
    [[ $# == 2 ]] || die "Usage: $0 --check|--enable VALIDATED_SESSION_TEST_DIRECTORY"
    work="$(realpath -e "$2")"
    [[ "$work" == "$root"/build/session-overlay-test.* && "$(dirname "$work")" == "$root/build" ]] || die "Expected validated test directory"
    source="$work/data/humanqt/platform-overlay"
    rel=qt6/plugins/platformthemes/KDEPlasmaPlatformTheme6.so
    [[ -f "$source/$rel" && -f "$source/runtime-packages" && -f "$source/platform.sha256" ]] || die "Incomplete test payload"
    [[ "$(snapshot)" == "$(cat "$source/runtime-packages")" ]] || die "Installed Qt/KF package set changed; rebuild and retest"
    (cd "$source" && sha256sum --status -c platform.sha256) || die "Platform hash mismatch"
    grep -aFq 'Ambiance pure GUI selection:' "$source/$rel" || die "Not the patched platform"
    [[ "$(find "$source" -type f | wc -l)" == 3 && -z "$(find "$source" -type l -print -quit)" ]] || die "Unexpected test payload"
    [[ ! -e "$hook" && ! -L "$hook" && ! -e "$overlay" && ! -L "$overlay" ]] || die "Existing overlay or hook; disable or inspect first"
    sh -n "$template"
    # Source the revised hook privately, including stale inherited path tests.
    tempdata="$work/data"
    private="$source/qt6/plugins"
    actual="$(env XDG_DATA_HOME="$tempdata" QT_QPA_PLATFORMTHEME=kde QT_PLUGIN_PATH="/first:$private:/last" \
        sh -c '. "$1"; printf "%s\n" "$QT_PLUGIN_PATH"' sh "$template")"
    [[ "$actual" == "$private:/first:/last" ]] || die "Hook path normalization failed"
    actual="$(env XDG_DATA_HOME="$tempdata" QT_QPA_PLATFORMTHEME=gtk3 QT_PLUGIN_PATH="/first:$private:/last" \
        sh -c '. "$1"; printf "%s\n" "$QT_PLUGIN_PATH"' sh "$template")"
    [[ "$actual" == /first:/last ]] || die "Stale overlay path not removed"
    echo "PASS: payload, package snapshot, hook and inherited path checks"
    [[ "$mode" == --enable ]] || exit 0
    umask 077
    mkdir -p "$(dirname "$overlay")" "$(dirname "$hook")"
    temp="$(mktemp -d "$(dirname "$overlay")/.platform-overlay.XXXXXX")"
    mkdir -p "$temp/qt6/plugins/platformthemes"
    cp -p "$source/$rel" "$temp/$rel"
    cp -p "$source/runtime-packages" "$source/platform.sha256" "$temp/"
    (cd "$temp" && sha256sum --status -c platform.sha256)
    # Publish the verified library first and the login hook last.
    mv -T --no-clobber "$temp" "$overlay"
    [[ ! -e "$temp" ]] || die "Overlay destination appeared during installation"
    hooktemp="$(mktemp "$(dirname "$hook")/.humanqt-hook.XXXXXX")"
    cp "$template" "$hooktemp"
    chmod 600 "$hooktemp"
    mv -T --no-clobber "$hooktemp" "$hook"
    [[ ! -e "$hooktemp" ]] || die "Hook destination appeared; overlay is not enabled by this script"
    echo "PASS: optional login overlay installed"
    echo "Log out and log in to test. No current session variables were changed."
    printf 'Emergency disable (TTY): bash %q --disable\n' "$root/quick-lab/desktop-session-overlay.sh"
    ;;
--disable)
    [[ $# == 1 ]] || die "Usage: $0 --disable"
    # Retain rather than delete both files. Moving the library out of the
    # active directory also prevents a stale inherited path loading it.
    if [[ -e "$hook" || -L "$hook" ]]; then
        [[ -f "$hook" && ! -L "$hook" ]] || die "Unexpected hook type"
        grep -Fq 'humanqt_platform_overlay_activate' "$hook" || die "Hook does not appear to belong to HumanQt"
        saved="$(mktemp -d "$(dirname "$hook")/.humanqt-disabled.XXXXXX")"
        mv -T "$hook" "$saved/90-humanqt-platform-overlay.sh.disabled"
        printf 'Saved disabled hook: %s\n' "$saved"
    fi
    if [[ -e "$overlay" || -L "$overlay" ]]; then
        [[ -d "$overlay" && ! -L "$overlay" && -f "$overlay/platform.sha256" && -f "$overlay/runtime-packages" ]] || die "Unexpected overlay type"
        saved="$(mktemp -d "$(dirname "$overlay")/platform-overlay-disabled.XXXXXX")"
        mv -T "$overlay" "$saved/payload"
        printf 'Saved disabled payload: %s\n' "$saved"
    fi
    echo "PASS: login overlay disabled. Existing processes retain loaded code until restarted."
    echo "Log out and back in; reboot if the user session environment persists."
    ;;
--verify)
    [[ $# == 1 ]] || die "Usage: $0 --verify"
    [[ -f "$hook" && -f "$plugin" ]] || die "Overlay is not installed"
    [[ "$(snapshot)" == "$(cat "$overlay/runtime-packages")" ]] || die "Package set changed"
    (cd "$overlay" && sha256sum --status -c platform.sha256) || die "Platform checksum mismatch"
    case ":${QT_PLUGIN_PATH:-}:" in
        *":$overlay/qt6/plugins:"*) ;;
        *) die "This process did not inherit the overlay path; log out and back in before verifying" ;;
    esac
    echo "PASS: current process inherited the login overlay"
    [[ "$(kreadconfig6 --file kdeglobals --group KDE --key widgetStyle | tr '[:upper:]' '[:lower:]')" == ambianceqt ]] || die "Select AmbianceQt"
    # Do not set QT_PLUGIN_PATH, QPA theme or Quick style; verify the real
    # inherited environment rather than simulating the login again.
    export AMBIANCE_EXPECTED_PLATFORM_MODULE="$plugin"
    export AMBIANCE_EXPECTED_WIDGET_MODULE=/usr/lib/x86_64-linux-gnu/qt6/plugins/styles/humanqt6.so
    export AMBIANCE_EXPECTED_QUICK_MODULE=/usr/lib/x86_64-linux-gnu/qt6/qml/HumanQt/AmbianceSurfaces/libambiancequick.so
    AMBIANCE_EXPECT_NATIVE_QUICK=AmbianceQtQuick "$root/build-quick-lab/ambiance-native-gui-probe"
    for mode in gui widgets; do
        args=()
        [[ "$mode" != widgets ]] || args+=(--widgets)
        "$root/build-quick-lab/ambiance-quick-probe" --environment-style --verify --qml "$root/quick-lab/ambiance-controls.qml" "${args[@]}"
    done
    echo "PASS: inherited login overlay runtime validation"
    ;;
*) die "Usage: $0 --check|--enable TEST_DIRECTORY, --verify, or --disable" ;;
esac
