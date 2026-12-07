#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# Final candidate regression and staging; never install system-wide.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
[[ $# == 2 ]] || { echo "Usage: $0 VALIDATED_PLATFORM_TEST_DIRECTORY VALIDATED_SESSION_TEST_DIRECTORY"; exit 2; }
platformWork="$(realpath -e "$1")"
sessionWork="$(realpath -e "$2")"
[[ "$platformWork" == "$root"/build/plasma-integration-test.* && "$(dirname "$platformWork")" == "$root/build" ]] || exit 2
[[ "$sessionWork" == "$root"/build/session-overlay-test.* && "$(dirname "$sessionWork")" == "$root/build" ]] || exit 2
payload="$sessionWork/data/humanqt/platform-overlay"
rel=qt6/plugins/platformthemes/KDEPlasmaPlatformTheme6.so
platform="$platformWork/build/bin/platformthemes/KDEPlasmaPlatformTheme6.so"
test -f "$payload/$rel"
test -f "$payload/runtime-packages"
(cd "$payload" && sha256sum --status -c platform.sha256)
cmp "$platform" "$payload/$rel"
snapshot="$(dpkg-query -W -f='${db:Status-Status}\t${binary:Package}\t${Version}\n' \
    'libqt6*' 'libkf6*' plasma-integration 2>/dev/null |
    awk '$1 == "installed" {print $2 "\t" $3}' | LC_ALL=C sort)"
[[ -n "$snapshot" && "$snapshot" == "$(cat "$payload/runtime-packages")" ]] ||
    { echo "ERROR: Runtime package set differs from the validated platform snapshot"; exit 3; }
echo "PASS: validated platform bytes and runtime package snapshot"
cd "$root"
git diff --quiet && git diff --cached --quiet ||
    { echo "ERROR: Tracked source changes present; preserve them before qualifying a commit"; exit 4; }
revision="$(git rev-parse HEAD)"
echo "Qualifying candidate commit: $revision"
# Do not let the installed login overlay or a shell style override influence
# the offscreen baseline. The bundle checker supplies its own plugin paths.
unset QT_PLUGIN_PATH QML_IMPORT_PATH QML2_IMPORT_PATH QT_STYLE_OVERRIDE
unset QT_QUICK_CONTROLS_STYLE QT_QUICK_CONTROLS_CONF QT_QUICK_CONTROLS_FALLBACK_STYLE
unset AMBIANCE_TEST_SCHEME AMBIANCE_PREVIEW_ACCENT AMBIANCE_NATIVE_TEST_SCHEME AMBIANCE_NATIVE_TEST_ACCENT
unset AMBIANCE_EXPECTED_LIBRARY AMBIANCE_EXPECTED_WIDGET_MODULE AMBIANCE_EXPECTED_QUICK_MODULE AMBIANCE_EXPECTED_PLATFORM_MODULE
bash widget-lab/check-regression.sh
bash quick-lab/check-desktop-bundle.sh "$platformWork"
[[ "$(git rev-parse HEAD)" == "$revision" ]] || { echo "ERROR: Candidate revision changed during qualification"; exit 5; }
printf 'PASS: final candidate regression and staged bundle qualification (%s)\n' "$revision"
echo "No system installation or login overlay changes performed."
