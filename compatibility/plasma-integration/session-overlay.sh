#!/bin/sh
# SPDX-License-Identifier: GPL-2.0-or-later
# Candidate Plasma login environment hook. Source, do not execute.
# A package change disables this optional local ABI-sensitive overlay.
humanqt_platform_package_snapshot() {
    dpkg-query -W -f='${db:Status-Status}\t${binary:Package}\t${Version}\n' \
        'libqt6*' 'libkf6*' plasma-integration 2>/dev/null |
        awk '$1 == "installed" {print $2 "\t" $3}' | LC_ALL=C sort
}
humanqt_platform_overlay_activate() {
    _hq_overlay="${XDG_DATA_HOME:-$HOME/.local/share}/humanqt/platform-overlay"
    _hq_plugins="$_hq_overlay/qt6/plugins"
    # Remove our own inherited path before rechecking the guard. Other
    # nonempty plugin paths retain their original order.
    case ":${QT_PLUGIN_PATH:-}:" in
        *":$_hq_plugins:"*)
            _hq_remaining="${QT_PLUGIN_PATH:-}"
            _hq_filtered=
            while [ -n "$_hq_remaining" ]; do
                _hq_entry="${_hq_remaining%%:*}"
                case "$_hq_remaining" in
                    *:*) _hq_remaining="${_hq_remaining#*:}" ;;
                    *) _hq_remaining= ;;
                esac
                if [ -n "$_hq_entry" ] && [ "$_hq_entry" != "$_hq_plugins" ]; then
                    _hq_filtered="${_hq_filtered:+$_hq_filtered:}$_hq_entry"
                fi
            done
            if [ -n "$_hq_filtered" ]; then
                QT_PLUGIN_PATH="$_hq_filtered"
                export QT_PLUGIN_PATH
            else
                unset QT_PLUGIN_PATH
            fi
            ;;
    esac
    [ -f "$_hq_overlay/runtime-packages" ] &&
        [ -f "$_hq_overlay/platform.sha256" ] &&
        [ -f "$_hq_plugins/platformthemes/KDEPlasmaPlatformTheme6.so" ] || return 0
    # The exact installed package set must match the tested snapshot.
    _hq_current="$(humanqt_platform_package_snapshot)"
    [ -n "$_hq_current" ] &&
        [ "$_hq_current" = "$(cat "$_hq_overlay/runtime-packages")" ] || return 0
    (cd "$_hq_overlay" && sha256sum --status -c platform.sha256) || return 0
    # Do not override another explicitly requested platform theme.
    case "${QT_QPA_PLATFORMTHEME:-}" in
        ""|kde) ;;
        *) return 0 ;;
    esac
    case ":${QT_PLUGIN_PATH:-}:" in
        *":$_hq_plugins:"*) ;;
        *) QT_PLUGIN_PATH="$_hq_plugins${QT_PLUGIN_PATH:+:$QT_PLUGIN_PATH}" ;;
    esac
    export QT_PLUGIN_PATH
}
humanqt_platform_overlay_activate
unset _hq_overlay _hq_plugins _hq_current _hq_remaining _hq_entry _hq_filtered
unset -f humanqt_platform_overlay_activate humanqt_platform_package_snapshot
