#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cmake -S "$root/quick-lab" -B "$root/build-quick-lab"
cmake --build "$root/build-quick-lab" --target ambiance-quick-probe -j"$(nproc)"
for scheme in light dark; do
    for mode in gui widgets; do
        printf '\n--- Quick controls: %s / %s ---\n' "$scheme" "$mode"
        args=()
        if [[ "$mode" == widgets ]]; then args+=(--widgets); fi
        bash "$root/widget-lab/run-ambiance-app.sh" "$scheme" \
            "$root/build-quick-lab/ambiance-quick-probe" \
            --qml "$root/quick-lab/ambiance-controls.qml" --extension --verify "${args[@]}"
        # Also check unchanged controls through the same style.
        bash "$root/widget-lab/run-ambiance-app.sh" "$scheme" \
            "$root/build-quick-lab/ambiance-quick-probe" \
            --qml "$root/quick-lab/ambiance.qml" --extension --verify "${args[@]}"
    done
done
