#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# A native accent change emits global D-Bus notifications. Never run it
# against the user's actual session or their configuration directory.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
for tool in dbus-run-session plasma-apply-colorscheme; do
    command -v "$tool" >/dev/null || { echo "Missing $tool"; exit 2; }
done
: "${DBUS_SESSION_BUS_ADDRESS:?Run from a graphical desktop session}"
export AMBIANCE_ORIGINAL_DBUS_ADDRESS="$DBUS_SESSION_BUS_ADDRESS"
export AMBIANCE_PRIVATE_BUS=1
probe="$root/build-quick-lab/ambiance-quick-probe"
qml="$root/quick-lab/ambiance.qml"
# Exercise the KDE platform-theme notification path without starting
# portals, kded, KWin or other desktop services. Real Wayland rendering
# is covered independently by check-ambiance-quick.sh.
export QT_QPA_PLATFORM=offscreen
export QT_QPA_PLATFORMTHEME=kde
export QT_QUICK_BACKEND=software
failed=0
for scheme in light dark; do
    for mode in gui widgets; do
        args=()
        if [[ "$mode" == widgets ]]; then args+=(--widgets); fi
        printf '\n--- Live accent: %s / %s ---\n' "$scheme" "$mode"
        if dbus-run-session --config-file="$root/quick-lab/private-session.conf" -- \
            bash "$root/widget-lab/run-ambiance-app.sh" "$scheme" "$probe" --qml "$qml" "${args[@]}" --live-accent; then
            echo "PASS: private-session probe exited successfully"
        else
            status=$?
            printf 'FAIL: %s / %s exited with status %s\n' "$scheme" "$mode" "$status" >&2
            failed=1
        fi
    done
done
printf '\n--- Fusion control / light / widgets ---\n'
if AMBIANCE_TEST_CONTROL_STYLE=Fusion dbus-run-session --config-file="$root/quick-lab/private-session.conf" -- \
    bash "$root/widget-lab/run-ambiance-app.sh" light "$probe" --qml "$qml" --widgets --control-fusion --live-accent; then
    echo "PASS: Fusion control"
else
    status=$?
    printf 'FAIL: Fusion control exited with status %s\n' "$status" >&2
    failed=1
fi
exit "$failed"
