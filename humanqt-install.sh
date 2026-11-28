#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$(readlink -f "$0")")"

mode="${1:-}"
manifest="/var/lib/humanqt/manual-install.sha256"
stage=""

files=(
    /usr/lib64/qt6/plugins/styles/humanqt6.so
    /usr/lib64/qt6/plugins/kstyle_config/humanqtstyleconfig.so
    /usr/bin/humanqt-settings6
    /usr/share/kstyle/themes/humanqt.themerc
    /usr/share/config.kcfg/humanqt.kcfg
    /usr/share/applications/humanqtstyleconfig.desktop
)

# HumanQt R39: managed Qt Quick modules.
native_files=("${files[@]}")
qml_base=/usr/lib64/qt6/qml

mapfile -t qml_sources < <(
    find qml/HumanQtQuick -type f \
        \( -name '*.qml' -o -name '*.js' -o -name qmldir \) \
        -print | LC_ALL=C sort
)

[[ ${#qml_sources[@]} -gt 0 ]] || {
    echo "Missing HumanQtQuick sources" >&2
    exit 1
}

for source in "${qml_sources[@]}"; do
    files+=("$qml_base/${source#qml/}")
done

files+=(
    "$qml_base/HumanQtQuickConfig/qmldir"
    "$qml_base/HumanQtQuickConfig/libhumanqtquickconfig.so"
)

installed_files=()

fail() {
    echo "ERROR: $*" >&2
    exit 1
}

cleanup() {
    if [[ -n "$stage" ]]; then
        rm -rf -- "$stage"
    fi
}

trap cleanup EXIT

case "$mode" in
    install|update|uninstall) ;;
    *) fail "Usage: $0 {install|update|uninstall}" ;;
esac

# Refuse redirected QML module destinations.
for directory in "$qml_base" "$qml_base/HumanQtQuick" \
    "$qml_base/HumanQtQuick/human-private" \
    "$qml_base/HumanQtQuickConfig"; do
    [[ ! -L "$directory" ]] ||
        fail "Symbolic-link directory: $directory"
done

# Refuse to modify RPM-owned files or symbolic links.
for file in "${files[@]}"; do
    if rpm -qf "$file" >/dev/null 2>&1; then
        fail "RPM-owned destination: $file"
    fi

    [[ ! -L "$file" ]] ||
        fail "Symbolic-link destination: $file"
done

verify_installed() {
    [[ -f "$manifest" && ! -L "$manifest" ]] ||
        fail "No valid HumanQt installation manifest."

    # Accept legacy native or complete integrated manifest.
    mapfile -t installed_files < <(cut -c67- "$manifest")

    # HumanQt R43: permit managed file additions.
    local file
    local -A tracked=()

    for file in "${installed_files[@]}"; do
        printf '%s\n' "${files[@]}" | grep -Fxq -- "$file" ||
            fail "Unexpected manifest path: $file"

        [[ ! ${tracked[$file]+yes} ]] ||
            fail "Duplicate manifest path: $file"

        tracked[$file]=1
    done

    for file in "${native_files[@]}"; do
        [[ ${tracked[$file]+yes} ]] ||
            fail "Missing native manifest path: $file"
    done

    for file in "${installed_files[@]}"; do
        [[ -f "$file" && ! -L "$file" ]] ||
            fail "Missing or invalid installed file: $file"
    done

    cmp -s "$manifest" <(sha256sum "${installed_files[@]}") ||
        fail "Installed files differ from recorded hashes."
}

# Uninstall only verified HumanQt files.
if [[ "$mode" == uninstall ]]; then

    selected="$(kreadconfig6 --file kdeglobals \
        --group KDE --key widgetStyle)"

    [[ "${selected,,}" != humanqt ]] ||
        fail "Select another application style before uninstalling."

    verify_installed

    sudo rm -- "${installed_files[@]}" "$manifest"
    kbuildsycoca6 --noincremental

    echo "HumanQt uninstalled. User settings preserved."
    exit 0
fi

if [[ "$mode" == update ]]; then
    verify_installed
elif [[ -e "$manifest" || -L "$manifest" ]]; then
    fail "Installation already tracked. Use update."
fi

# Build without elevated privileges.
cmake --build build \
    --target breeze6 humanqtstyleconfig humanqt-settings \
    -j "$(nproc)"

# Build the independent QML configuration plugin.
cmake -S qml-config -B qml-config/build
cmake --build qml-config/build -j "$(nproc)"

# Stage the application style and both QML modules.
stage="$(mktemp -d /tmp/humanqt-install.XXXXXX)"
DESTDIR="$stage" cmake -P build/kstyle6/cmake_install.cmake

for source in "${qml_sources[@]}"; do
    destination="$stage$qml_base/${source#qml/}"
    install -D -m 644 "$source" "$destination"
done

for name in qmldir libhumanqtquickconfig.so; do
    install -D -m 644 \
        "qml-config/build/imports/HumanQtQuickConfig/$name" \
        "$stage$qml_base/HumanQtQuickConfig/$name"
done

# Reject unexpected installation destinations.
expected="$(printf '%s\n' "${files[@]}" | sort)"
actual="$(find "$stage" \( -type f -o -type l \) \
    -printf '/%P\n' | sort)"

[[ "$expected" == "$actual" ]] ||
    fail "Unexpected staging contents."

for file in "${files[@]}"; do
    [[ -f "$stage$file" && ! -L "$stage$file" ]] ||
        fail "Invalid staged file: $file"

    # Never replace differing, untracked files.
    if [[ -e "$file" ]] &&
        ! printf '%s\n' "${installed_files[@]}" |
            grep -Fxq -- "$file"; then
        cmp -s "$stage$file" "$file" ||
            fail "Existing file differs: $file"
    fi
done

# Check runtime dependencies.
for file in "${files[@]}"; do
    case "$file" in
        *.so|/usr/bin/*)
            dependencies="$(ldd "$stage$file")"
            if grep -q 'not found' <<< "$dependencies"; then
                fail "Unresolved dependencies: $file"
            fi
            ;;
    esac
done

sudo -v

# Replace each file atomically.
install_file() {
    local source="$1"
    local destination="$2"
    local permissions="$3"
    local temporary

    sudo mkdir -p "$(dirname "$destination")"
    temporary="$(sudo mktemp "${destination}.XXXXXX")"

    sudo install -m "$permissions" "$source" "$temporary"
    sudo mv -T "$temporary" "$destination"
}

for file in "${files[@]}"; do

    if cmp -s "$stage$file" "$file"; then
        echo "Unchanged: $file"
        continue
    fi

    permissions=644

    if [[ "$file" == /usr/bin/* ]]; then
        permissions=755
    fi

    install_file "$stage$file" "$file" "$permissions"
    echo "Installed: $file"
done

# Record the exact installed files and their hashes.
sha256sum "${files[@]}" > "$stage/manifest.sha256"

install_file \
    "$stage/manifest.sha256" \
    "$manifest" 644

kbuildsycoca6 --noincremental

echo "HumanQt $mode successful."
