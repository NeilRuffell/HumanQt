#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# Private plugin staging; no sudo, install, or desktop setting changes.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
candidate="$root/build/bin/humanqt6.so"
stage="$root/build/ambiance-test-plugins"
test -f "$candidate"
mkdir -p "$stage/styles"
ln -sfn "$candidate" "$stage/styles/humanqt6.so"
printf '%s\n' "$stage"
