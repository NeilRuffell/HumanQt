#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# Build the distribution's matching source in a private directory.
# An optional existing test directory resumes an earlier local trial.
# No sudo, apt install, repository changes, or system plugin replacement.
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
[[ $# == 1 || $# == 2 ]] || { echo "Usage: $0 STAGED_QUICK_ROOT [EXISTING_TEST_DIRECTORY]"; exit 2; }
stage="$(realpath -e "$1")"
[[ "$stage" == "$root"/build/quick-install.*/root ]] || exit 2
mapfile -t plugins < <(find "$stage" -type f -name libambiancequick.so)
[[ ${#plugins[@]} == 1 ]] || exit 2
plugin="${plugins[0]}"
imports="$(dirname "$(dirname "$(dirname "$plugin")")")"
version="$(dpkg-query -W -f='${Version}' plasma-integration)"
[[ "$version" == 6.7.5-0ubuntu1 ]] || { echo "Unsupported installed version for this trial: $version"; exit 3; }
if [[ $# == 2 ]]; then
    work="$(realpath -e "$2")"
    [[ -d "$work" && "$work" == "$root"/build/plasma-integration-test.* && "$(dirname "$work")" == "$root/build" ]] || {
        echo "Expected an existing isolated test directory directly under build/"
        exit 2
    }
    resume=1
else
    work="$(mktemp -d "$root/build/plasma-integration-test.XXXXXX")"
    resume=0
fi
printf 'Isolated work directory: %s\n' "$work"
cd "$work"
if [[ "$resume" == 0 ]] && ! apt-get source --only-source "plasma-integration=$version"; then
    echo "APT source lookup failed; retrieving the same Ubuntu source from its archive mirror."
    # Exact version and archive checksums verified against the published
    # 6.7.5-0ubuntu1 .dsc. No upstream-only substitution or APT config change.
    base=https://mirrors.edge.kernel.org/ubuntu/pool/universe/p/plasma-integration
    dsc=plasma-integration_6.7.5-0ubuntu1.dsc
    orig=plasma-integration_6.7.5.orig.tar.xz
    debian=plasma-integration_6.7.5-0ubuntu1.debian.tar.xz
    mkdir "$work/source-download"
    cd "$work/source-download"
    for file in "$dsc" "$orig" "$debian"; do
        if command -v curl >/dev/null; then
            curl --fail --show-error --silent --location --proto '=https' --output "$file" "$base/$file"
        elif command -v wget >/dev/null; then
            wget --https-only -O "$file" "$base/$file"
        else
            echo "curl or wget required to retrieve source archives."
            exit 4
        fi
    done
    printf '%s  %s\n' \
        0786c49f2f357744e0f4cfda49f55284faa1a97da85a667ca6cf1d8ab07aff89 "$orig" \
        cecb0fabb156a39d11c8b03ed200f8ef581b4ec3c38a9611f32bcd94dbd46057 "$debian" | sha256sum -c -
    grep -Fx 'Source: plasma-integration' "$dsc"
    grep -Fx 'Version: 6.7.5-0ubuntu1' "$dsc"
    dpkg-source -x "$dsc" "$work/plasma-integration-6.7.5"
    cd "$work"
    echo "PASS: pinned Ubuntu source archives verified and extracted"
fi
mapfile -t sources < <(find "$work" -mindepth 1 -maxdepth 1 -type d -name 'plasma-integration-*')
[[ ${#sources[@]} == 1 ]] || { echo "Expected exactly one extracted source"; exit 5; }
source="${sources[0]}"
patch="$root/compatibility/plasma-integration/ambiance-pure-gui.patch"
revision="$root/compatibility/plasma-integration/ambiance-pure-gui-selection.patch"
# Extracted source is nested in HumanQt's worktree, but is not itself a
# Git checkout. Without a discovery ceiling git apply silently skips
# paths outside its current repository prefix, even on --reverse --check.
apply_source_patch() {
    env -u GIT_DIR -u GIT_WORK_TREE -u GIT_INDEX_FILE \
        GIT_CEILING_DIRECTORIES="$work" git -C "$source" apply --verbose "$@"
}
cpp="$source/qt6/src/platformtheme/kdeplatformtheme.cpp"
marker="Ambiance pure GUI selection:"
test -f "$cpp"
if grep -Fq "$marker" "$cpp"; then
    apply_source_patch --reverse --check "$revision"
    echo "PASS: existing source contains revised selection patch"
else
    if grep -Fq 'Local AmbianceQt integration:' "$cpp"; then
        apply_source_patch --reverse --check "$patch"
        echo "PASS: existing source contains base compatibility patch"
    else
        apply_source_patch --check "$patch"
        apply_source_patch "$patch"
        grep -Fq 'Local AmbianceQt integration:' "$cpp"
    fi
    apply_source_patch --check "$revision"
    apply_source_patch "$revision"
fi
# Validate the actual file, not merely the exit status from git apply.
grep -Fq "$marker" "$cpp"
grep -Fq 'Ambiance pure GUI selected:' "$cpp"
grep -Fq 'KSharedConfig::openConfig(QStringLiteral("kdeglobals"), KConfig::NoGlobals)' "$cpp"
echo "PASS: revised selection code verified in source"
cmake -S "$source" -B "$work/build" -DBUILD_QT5=OFF -DBUILD_QT6=ON -DBUILD_TESTING=OFF
cmake --build "$work/build" --target KDEPlasmaPlatformTheme6 -j"$(nproc)"
mapfile -t platforms < <(find "$work/build/bin/platformthemes" -maxdepth 1 -type f -name '*.so')
[[ ${#platforms[@]} == 1 ]] || { echo "Expected exactly one platform plugin"; exit 6; }
platform="${platforms[0]}"
if ! grep -aFq "$marker" "$platform"; then
    echo "ERROR: compiled platform plugin does not contain revised selection code"
    exit 7
fi
echo "PASS: revised selection marker verified in compiled platform plugin"
cmake -S "$root/quick-lab" -B "$root/build-quick-lab"
cmake --build "$root/build-quick-lab" --target ambiance-native-gui-probe -j"$(nproc)"
probe="$root/build-quick-lab/ambiance-native-gui-probe"
export QT_PLUGIN_PATH="$work/build/bin${QT_PLUGIN_PATH:+:$QT_PLUGIN_PATH}"
export QT_QPA_PLATFORMTHEME=kde
export AMBIANCE_EXPECTED_PLATFORM_MODULE="$platform"
export QML_IMPORT_PATH="$imports"
export AMBIANCE_EXPECTED_QUICK_MODULE="$plugin"
unset QT_QUICK_CONTROLS_STYLE QT_QUICK_CONTROLS_CONF QT_QUICK_CONTROLS_FALLBACK_STYLE QML2_IMPORT_PATH
for scheme in light dark; do
    printf '\n--- Patched automatic pure GUI: %s ---\n' "$scheme"
    bash "$root/widget-lab/run-ambiance-app.sh" "$scheme" \
        env -u QT_STYLE_OVERRIDE AMBIANCE_EXPECT_NATIVE_QUICK=AmbianceQtQuick "$probe"
    printf '\n--- Explicit KDE desktop override: %s ---\n' "$scheme"
    bash "$root/widget-lab/run-ambiance-app.sh" "$scheme" \
        env -u QT_STYLE_OVERRIDE QT_QUICK_CONTROLS_STYLE=org.kde.desktop \
        AMBIANCE_EXPECT_NATIVE_QUICK=org.kde.desktop "$probe"
    printf '\n--- Missing Quick module fallback: %s ---\n' "$scheme"
    # This trial assumes the Quick module is not installed system-wide.
    bash "$root/widget-lab/run-ambiance-app.sh" "$scheme" \
        env -u QT_STYLE_OVERRIDE -u QML_IMPORT_PATH \
        AMBIANCE_EXPECT_NATIVE_QUICK=org.kde.breeze "$probe"
done
# Private configuration, non-Ambiance widget style.
mkdir -p "$work/control-config" "$work/control-data"
printf '[KDE]\nwidgetStyle=Breeze\n' > "$work/control-config/kdeglobals"
env -u QT_STYLE_OVERRIDE XDG_CONFIG_HOME="$work/control-config" \
    XDG_DATA_HOME="$work/control-data" AMBIANCE_EXPECT_NATIVE_QUICK=org.kde.breeze "$probe"
printf 'PASS: isolated platform integration tests at %s\n' "$work"
