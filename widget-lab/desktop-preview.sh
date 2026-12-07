#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# Reversible local developer deployment of the tested Ubuntu amd64 component.
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
die() { printf 'ERROR: %s\n' "$*" >&2; exit 1; }
[[ $EUID != 0 ]] || die "Run as your ordinary desktop user"
command -v dpkg-query >/dev/null || die "Requires a Debian-family host"
[[ "$(dpkg --print-architecture)" == amd64 ]] || die "Only the tested amd64 layout is supported"
files=(
    /usr/lib/x86_64-linux-gnu/qt6/plugins/styles/humanqt6.so
    /usr/share/kstyle/themes/humanqt.themerc
    /usr/share/kstyle/themes/ambianceqt.themerc
    /usr/share/kstyle/themes/ambianceqtdark.themerc
    /usr/share/config.kcfg/humanqt.kcfg
    /usr/share/color-schemes/AmbianceLight.colors
    /usr/share/color-schemes/AmbianceDark.colors
)
[[ $# == 2 ]] || die "Usage: $0 --check|--install STAGE/root, --rollback BACKUP, or --check-bundle|--install-bundle BUNDLE/root, --rollback-bundle BACKUP"
mode="$1"
stage_pattern="$root/build/style-install."
backup_pattern="$root/build/desktop-preview-backup."
rollback_mode=--rollback
case "$mode" in
    --check-bundle|--install-bundle|--rollback-bundle)
        qml=/usr/lib/x86_64-linux-gnu/qt6/qml
        files+=(
            "$qml/AmbianceQtQuick/qmldir"
            "$qml/AmbianceQtQuick/RangeSlider.qml"
            "$qml/AmbianceQtQuick/Switch.qml"
            "$qml/AmbianceQtQuick/TextField.qml"
            "$qml/HumanQt/AmbianceSurfaces/qmldir"
            "$qml/HumanQt/AmbianceSurfaces/libambiancequick.so"
        )
        stage_pattern="$root/build/desktop-bundle."
        backup_pattern="$root/build/desktop-bundle-backup."
        rollback_mode=--rollback-bundle
        mode="${mode%-bundle}"
        ;;
esac
input="$(realpath -e -- "$2")" || die "Directory not found"
[[ -d "$input" ]] || die "Expected a directory"

check_target() {
    local path="$1" owner
    if owner="$(dpkg-query -S "$path" 2>/dev/null)"; then
        die "Package-managed destination: $owner (use package management instead)"
    fi
    [[ ! -L "$path" ]] || die "Refusing symbolic-link destination: $path"
    if [[ -e "$path" && ! -f "$path" ]]; then die "Not a regular file: $path"; fi
}
digest() { sha256sum -- "$1" | cut -d ' ' -f 1; }

# Atomic rename avoids truncating a library already mapped by running processes.
deploy() {
    local source="$1" target="$2" temp dir
    dir="$(dirname -- "$target")"
    sudo mkdir -p -- "$dir"
    temp="$(sudo mktemp --tmpdir="$dir" .humanqt-preview.XXXXXX)"
    if ! sudo install -m "$(stat -c '%a' -- "$source")" -- "$source" "$temp"; then
        sudo rm -f -- "$temp"
        return 1
    fi
    if ! sudo mv -fT -- "$temp" "$target"; then
        sudo rm -f -- "$temp"
        return 1
    fi
}

case "$mode" in
    --check|--install)
        [[ "$input" == "$stage_pattern"*/root ]] || die "Use the tested CMake staging root inside build/"
        count="$(find "$input" -type f | wc -l)"
        [[ "$count" == "${#files[@]}" ]] || die "Expected exactly ${#files[@]} component files"
        [[ -z "$(find "$input" -type l -print -quit)" ]] || die "Unexpected symbolic link in staged payload"
        for path in "${files[@]}"; do
            [[ -f "$input$path" && ! -L "$input$path" ]] || die "Missing staged file: $path"
            check_target "$path"
            if [[ -e "$path" ]]; then
                printf 'Replace after backup: %s\n' "$path"
            else
                printf 'New file: %s\n' "$path"
            fi
        done
        [[ "$mode" == --install ]] || { echo "PASS: deployment preflight"; exit 0; }
        if [[ "$rollback_mode" == --rollback-bundle ]]; then
            manifest="$(dirname "$input")/payload.sha256"
            [[ -f "$manifest" && ! -L "$manifest" ]] || die "Missing validated bundle manifest"
            (cd "$input" && find . -type f -print0 | sort -z | xargs -0 sha256sum) | cmp -s - "$manifest" ||
                die "Bundle differs from validated payload"
            echo "PASS: validated payload unchanged"
        fi
        sudo -v
        backup="$(mktemp -d "${backup_pattern}XXXXXX")"
        mkdir -p "$backup/original" "$backup/deployed"
        # Save all originals and payloads before touching system files.
        for path in "${files[@]}"; do
            mkdir -p "$backup/original$(dirname "$path")" "$backup/deployed$(dirname "$path")"
            cp -p -- "$input$path" "$backup/deployed$path"
            if [[ -e "$path" ]]; then
                sudo cp -a -- "$path" "$backup/original$path"
            fi
        done
        touch "$backup/complete"
        printf 'Rollback directory: %s\n' "$backup"
        printf 'Rollback command: bash %q %q %q\n' "$root/widget-lab/desktop-preview.sh" "$rollback_mode" "$backup"
        for path in "${files[@]}"; do
            check_target "$path"
            deploy "$backup/deployed$path" "$path"
            [[ "$(digest "$path")" == "$(digest "$backup/deployed$path")" ]] || die "Installed hash mismatch: $path"
        done
        echo "PASS: desktop preview installed. Select AmbianceQt and a colour scheme in System Settings."
        echo "Restart applications or log out and in to unload the previous library."
        ;;
    --rollback)
        [[ "$input" == "$backup_pattern"* && -f "$input/complete" ]] || die "Use the backup directory printed at installation"
        # Validate all destinations before making changes; accept original bytes
        # too so rollback also works after a partially completed install.
        for path in "${files[@]}"; do
            check_target "$path"
            [[ -f "$input/deployed$path" ]] || die "Incomplete backup: $path"
            if [[ -e "$path" ]]; then
                current="$(digest "$path")"
                if [[ "$current" != "$(digest "$input/deployed$path")" ]]; then
                    [[ -f "$input/original$path" && "$current" == "$(digest "$input/original$path")" ]] ||
                        die "Destination changed since deployment: $path"
                fi
            elif [[ -f "$input/original$path" ]]; then
                die "Previously existing destination disappeared: $path"
            fi
        done
        sudo -v
        for path in "${files[@]}"; do
            if [[ -f "$input/original$path" ]]; then
                temp="$(sudo mktemp --tmpdir="$(dirname "$path")" .humanqt-rollback.XXXXXX)"
                sudo cp -a -- "$input/original$path" "$temp"
                sudo mv -fT -- "$temp" "$path"
            elif [[ -f "$path" ]]; then
                sudo rm -- "$path"
            fi
        done
        echo "PASS: original application-style files restored."
        echo "Restart applications or log out and in. Select your former style and scheme if necessary."
        ;;
    *) die "Unknown mode: $mode" ;;
esac
