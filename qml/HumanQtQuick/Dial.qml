/*
    SPDX-FileCopyrightText: 2017 Marco Martin <mart@kde.org>
    SPDX-FileCopyrightText: 2017 The Qt Company Ltd.

    SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-or-later
*/


import QtQuick
import QtQuick.Templates as T
import org.kde.qqc2desktopstyle.private as StylePrivate

T.Dial {
    id: controlRoot

    implicitWidth: 128
    implicitHeight: 128

    background: StylePrivate.StyleItem {
        control: controlRoot
        visible: true
        elementType: "dial"
        horizontal: false

        // HumanQt R49: normalized position avoids integer range collapse.
        readonly property real rangeSpan: Math.abs(controlRoot.to - controlRoot.from)
        minimum: 0
        maximum: rangeSpan > 0 ? 100000 : 0
        step: rangeSpan > 0 ? Math.round(100000 * controlRoot.stepSize / rangeSpan) : 0
        value: Math.round(maximum * controlRoot.position)

        hasFocus: controlRoot.activeFocus
        hover: controlRoot.hovered
    }
}
