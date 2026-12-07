#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# Test a real KDE application with an isolated config/data directory.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
case "${1:-}" in
  light) scheme=AmbianceLight ;;
  dark) scheme=AmbianceDark ;;
  *) echo "Usage: $0 light|dark application [args...]"; exit 2 ;;
esac
shift
test "$#" -gt 0
stage="$(bash "$root/widget-lab/stage-ambiance.sh")"
testroot="$root/build/ambiance-app-test/$scheme"
mkdir -p "$testroot/config" "$testroot/data/color-schemes"
cp "$root/color-schemes/$scheme.colors" "$testroot/data/color-schemes/$scheme.colors"
cp "$root/color-schemes/$scheme.colors" "$testroot/config/kdeglobals"
# The .colors already contains [General] and [KDE]; append only the style key.
printf '\n[KDE]\nwidgetStyle=AmbianceQt\n' >> "$testroot/config/kdeglobals"
export XDG_CONFIG_HOME="$testroot/config"
export XDG_DATA_HOME="$testroot/data"
export QT_PLUGIN_PATH="$stage${QT_PLUGIN_PATH:+:$QT_PLUGIN_PATH}"
export QT_STYLE_OVERRIDE=AmbianceQt
export AMBIANCE_PREVIEW_TRACE=1
exec "$@"
