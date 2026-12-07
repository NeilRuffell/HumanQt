#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# Test a real KDE application with an isolated config/data directory.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
case "${1:-}" in
  light) scheme=AmbianceLight ;;
  dark) scheme=AmbianceDark ;;
  *) echo "Usage: $0 light|dark [--accent \"#RRGGBB\"] application [args...]"; exit 2 ;;
esac
shift
accent=""
if [[ "${1:-}" == --accent ]]; then
    [[ "${2:-}" =~ ^#[[:xdigit:]]{6}$ ]] || { echo 'Expected --accent "#RRGGBB"'; exit 2; }
    accent="$2"
    shift 2
    for tool in dbus-run-session plasma-apply-colorscheme; do
        command -v "$tool" >/dev/null || { echo "Missing required native accent test tool: $tool"; exit 2; }
    done
fi
test "$#" -gt 0
stage="$(bash "$root/widget-lab/stage-ambiance.sh")"
style=AmbianceQt
if [[ "${AMBIANCE_PRIVATE_BUS:-}" == 1 && "${AMBIANCE_TEST_CONTROL_STYLE:-}" == Fusion ]]; then style=Fusion; fi
testroot="$root/build/ambiance-app-test/$scheme${accent:+-accent-${accent#\#}}"
if [[ "$style" == Fusion ]]; then testroot="$testroot-fusion-control"; fi
mkdir -p "$testroot/config" "$testroot/data/color-schemes" "$testroot/data/kstyle/themes"
cp "$root"/color-schemes/Ambiance{Light,Dark}.colors "$testroot/data/color-schemes/"
cp "$root/kstyle/"ambianceqt{,dark}.themerc "$testroot/data/kstyle/themes/"
cp "$root/color-schemes/$scheme.colors" "$testroot/config/kdeglobals"
# The .colors already contains [General] and [KDE]; append only the style key.
printf '\n[KDE]\nwidgetStyle=%s\n' "$style" >> "$testroot/config/kdeglobals"
export XDG_CONFIG_HOME="$testroot/config"
export XDG_DATA_HOME="$testroot/data"
export QT_PLUGIN_PATH="$stage${QT_PLUGIN_PATH:+:$QT_PLUGIN_PATH}"
export QT_STYLE_OVERRIDE="$style"
export AMBIANCE_PREVIEW_TRACE=1
unset AMBIANCE_TEST_SCHEME AMBIANCE_PREVIEW_ACCENT
export AMBIANCE_NATIVE_TEST_SCHEME="$scheme"
if [[ -n "$accent" ]]; then
    # KDE's native applicator broadcasts changes over D-Bus. Use a private
    # bus and isolated config/data locations, never the desktop session bus.
    QT_QPA_PLATFORM=offscreen QT_STYLE_OVERRIDE=Fusion \
        dbus-run-session -- plasma-apply-colorscheme --accent-color "$accent"
    export AMBIANCE_NATIVE_TEST_ACCENT="$accent"
else
    unset AMBIANCE_NATIVE_TEST_ACCENT
fi
exec "$@"
