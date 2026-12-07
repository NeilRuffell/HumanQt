#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# Local regression check; no installation or repository updates.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
baseline="${1:-$root/../HumanQt-baseline/build/bin/humanqt6.so}"
candidate="$root/build/bin/humanqt6.so"
cd "$root"
log="$root/build/regression-build.log"
if ! { cmake --build build --target breeze6 -j"$(nproc)" &&
       cmake --build build-probe -j"$(nproc)"; } >"$log" 2>&1; then
    cat "$log"
    exit 1
fi
probe="$root/build-probe/humanqt-render-probe"
for binary in "$baseline" "$candidate"; do
    if [[ ! -f "$binary" ]]; then
        printf 'Missing style binary: %s\n' "$binary" >&2
        exit 1
    fi
done
export QT_QPA_PLATFORM=offscreen QT_STYLE_OVERRIDE=Fusion
"$probe" "$baseline" "$root/baseline.txt"
"$probe" "$candidate" "$root/refactored.txt"
test -s baseline.txt
test -s refactored.txt
diff -u baseline.txt refactored.txt
printf 'PASS: %s matching results (%s)\n' "$(wc -l < baseline.txt)" "$(git rev-parse --short HEAD)"

# Test both bundled schemes against one renderer, including a custom accent.
export AMBIANCE_TEST_SCHEME="$root/color-schemes/AmbianceLight.colors"
"$root/build-probe/humanqt-widget-lab" --style-library "$candidate" AmbianceQt --page "GTK2 Notebooks" --verify-style
AMBIANCE_TEST_SCHEME="$root/color-schemes/AmbianceDark.colors" "$root/build-probe/humanqt-widget-lab" --style-library "$candidate" AmbianceQt --verify-style
AMBIANCE_PREVIEW_ACCENT="#3584e4" "$root/build-probe/humanqt-widget-lab" --style-library "$candidate" AmbianceQt --verify-style
"$root/build-probe/ambiance-surface-lab" --self-test
stage="$(bash widget-lab/stage-ambiance.sh)"
# The desktop preview is now installed. Verify the candidate library is
# actually loaded, rather than silently testing the installed older copy.
export AMBIANCE_EXPECTED_LIBRARY="$candidate"
for scheme in AmbianceLight AmbianceDark; do
    AMBIANCE_TEST_SCHEME="$root/color-schemes/$scheme.colors" QT_PLUGIN_PATH="$stage${QT_PLUGIN_PATH:+:$QT_PLUGIN_PATH}" QT_STYLE_OVERRIDE=AmbianceQt \
        "$root/build-probe/ambiance-factory-probe" AmbianceQt
done
# Legacy experimental key is an alias, not an independent colour policy.
AMBIANCE_TEST_SCHEME="$root/color-schemes/AmbianceDark.colors" QT_PLUGIN_PATH="$stage${QT_PLUGIN_PATH:+:$QT_PLUGIN_PATH}" QT_STYLE_OVERRIDE=AmbianceQtDark \
    "$root/build-probe/ambiance-factory-probe" AmbianceQtDark
