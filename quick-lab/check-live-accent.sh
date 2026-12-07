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
for scheme in light dark; do
    dbus-run-session -- bash "$root/widget-lab/run-ambiance-app.sh" "$scheme" "$probe" --qml "$qml" --live-accent
    dbus-run-session -- bash "$root/widget-lab/run-ambiance-app.sh" "$scheme" "$probe" --qml "$qml" --widgets --live-accent
done
