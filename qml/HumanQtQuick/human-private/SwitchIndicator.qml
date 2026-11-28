/*
    SPDX-FileCopyrightText: 2022 Tanbir Jishan <tantalising007@gmail.com>
    SPDX-FileCopyrightText: 2017 The Qt Company Ltd.

    SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-or-later
*/


import QtQuick
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import "../HumanColors.js" as HumanColors

Item {
    id: indicator

    property T.AbstractButton control
    property alias handle: handle

    implicitWidth: implicitHeight * 2
    implicitHeight: Kirigami.Units.gridUnit

    opacity: control.enabled ? 1 : 0.55

    Rectangle {
        id: track
        anchors.fill: parent
        anchors.topMargin: 3
        anchors.bottomMargin: 3

        radius: 2
        color: indicator.control.checked
            ? indicator.control.palette.highlight
            : HumanColors.neutral(
                indicator.control.palette.window, 210, 208, 206)

        border.color: indicator.control.checked
            ? HumanColors.accent(
                indicator.control.palette.highlight, 88, 131, 184)
            : HumanColors.neutral(
                indicator.control.palette.window, 177, 173, 170)
    }

    Rectangle {
        id: handle

        x: Math.max(0, Math.min(parent.width - width,
            indicator.control.visualPosition *
            parent.width - width / 2))

        anchors.top: parent.top
        anchors.bottom: parent.bottom

        width: height
        radius: 2

        border.color: indicator.control.visualFocus
            ? indicator.control.palette.highlight
            : HumanColors.neutral(
                indicator.control.palette.window, 177, 173, 170)

        gradient: Gradient {
        orientation: Gradient.Vertical
        GradientStop { position: 0; color: HumanColors.neutral(indicator.control.palette.window, 248, 248, 247) }
GradientStop { position: 0.49; color: HumanColors.neutral(indicator.control.palette.window, 244, 243, 242) }
GradientStop { position: 0.4901; color: HumanColors.neutral(indicator.control.palette.window, 226, 224, 223) }
GradientStop { position: 1; color: HumanColors.neutral(indicator.control.palette.window, 219, 217, 215) }
    }

        Behavior on x {
            enabled: !indicator.control.pressed
            SmoothedAnimation {
                duration: Kirigami.Units.shortDuration
            }
        }
    }
}
