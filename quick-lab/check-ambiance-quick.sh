#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cmake -S "$root/quick-lab" -B "$root/build-quick-lab"
cmake --build "$root/build-quick-lab" --target ambiance-quick-probe -j"$(nproc)"
probe="$root/build-quick-lab/ambiance-quick-probe"
qml="$root/quick-lab/ambiance.qml"
for scheme in light dark; do
    bash "$root/widget-lab/run-ambiance-app.sh" "$scheme" "$probe" --qml "$qml" --verify
    bash "$root/widget-lab/run-ambiance-app.sh" "$scheme" "$probe" --qml "$qml" --widgets --verify
done
