/*
    SPDX-FileCopyrightText: 2017 Marco Martin <mart@kde.org>
    SPDX-FileCopyrightText: 2017 The Qt Company Ltd.

    SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-or-later
*/


import QtQuick
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import "HumanColors.js" as HumanColors

T.GroupBox {
    id: control

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            contentWidth + leftPadding + rightPadding,
                            implicitLabelWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             contentHeight + topPadding + bottomPadding)

    padding: 6
    topPadding: padding + (label && label.implicitWidth > 0 ? label.implicitHeight + spacing : 0)

    label: Label {
        x: control.leftPadding
        width: control.availableWidth

        text: control.title
        font: control.font
        color: control.enabled ? Kirigami.Theme.textColor : Kirigami.Theme.disabledTextColor
        elide: Text.ElideRight
        horizontalAlignment: Text.AlignLeft
        verticalAlignment: Text.AlignVCenter
    }

    background: Item {
        id: frame

        readonly property color outline:
            HumanColors.neutral(
                control.palette.window, 200,198,195)

        readonly property bool hasTitle:
            control.title.length > 0 && control.label !== null

        readonly property real topEdge: hasTitle
            ? Math.max(0, Math.round(
                control.label.y - y +
                control.label.height / 2))
            : 0

        readonly property real gapStart: hasTitle
            ? Math.max(0, control.label.x - x - 3)
            : width

        readonly property real gapEnd: hasTitle
            ? Math.min(width, control.label.x - x +
                Math.min(control.label.width,
                         control.label.contentWidth) + 3)
            : width

        Rectangle {
            y: frame.topEdge
            width: frame.gapStart
            height: 1
            color: frame.outline
        }

        Rectangle {
            x: frame.gapEnd
            y: frame.topEdge
            width: Math.max(0, frame.width - x)
            height: 1
            color: frame.outline
        }

        Rectangle {
            y: frame.topEdge
            width: 1
            height: Math.max(0, frame.height - y)
            color: frame.outline
        }

        Rectangle {
            x: frame.width - 1
            y: frame.topEdge
            width: 1
            height: Math.max(0, frame.height - y)
            color: frame.outline
        }

        Rectangle {
            y: frame.height - 1
            width: frame.width
            height: 1
            color: frame.outline
        }
    }
}

// HumanQt R36: consistent disabled text contrast.
