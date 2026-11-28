/*
    SPDX-FileCopyrightText: 2017 Marco Martin <mart@kde.org>
    SPDX-FileCopyrightText: 2017 The Qt Company Ltd.

    SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-or-later
*/


import QtQuick
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import "HumanColors.js" as HumanColors

T.RangeSlider {
    id: control

    // HumanQt R50: reserve the groove, handle extent and padding.
    readonly property real humanHandleWidth: Math.max(first.implicitHandleWidth, second.implicitHandleWidth)
    readonly property real humanHandleHeight: Math.max(first.implicitHandleHeight, second.implicitHandleHeight)

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            leftPadding + rightPadding + (orientation === Qt.Horizontal
                                ? implicitBackgroundWidth + humanHandleWidth
                                : Math.max(implicitBackgroundWidth, humanHandleWidth)))

    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             topPadding + bottomPadding + (orientation === Qt.Vertical
                                 ? implicitBackgroundHeight + humanHandleHeight
                                 : Math.max(implicitBackgroundHeight, humanHandleHeight)))

    padding: 6


    first.handle: Rectangle {
        readonly property bool horizontal:
            control.orientation === Qt.Horizontal

        x: control.leftPadding + (horizontal
            ? control.first.visualPosition *
              Math.max(0, control.availableWidth - width)
            : (control.availableWidth - width) / 2)

        y: control.topPadding + (horizontal
            ? (control.availableHeight - height) / 2
            : control.first.visualPosition *
              Math.max(0, control.availableHeight - height))

        implicitWidth: horizontal ? 20 : 13
        implicitHeight: horizontal ? 13 : 20

        radius: 2
        border.width: 1
        opacity: control.enabled ? 1 : 0.65

        border.color: control.enabled && control.activeFocus
            ? control.palette.highlight
            : HumanColors.neutral(
                control.palette.window, 177, 173, 170)

        gradient: Gradient {
        orientation: horizontal ? Gradient.Vertical : Gradient.Horizontal
        GradientStop { position: 0; color: HumanColors.neutral(control.palette.window, 248, 248, 247) }
GradientStop { position: 0.49; color: HumanColors.neutral(control.palette.window, 244, 243, 242) }
GradientStop { position: 0.4901; color: HumanColors.neutral(control.palette.window, 226, 224, 223) }
GradientStop { position: 1; color: HumanColors.neutral(control.palette.window, 219, 217, 215) }
    }
    }

    second.handle: Rectangle {
        readonly property bool horizontal:
            control.orientation === Qt.Horizontal

        x: control.leftPadding + (horizontal
            ? control.second.visualPosition *
              Math.max(0, control.availableWidth - width)
            : (control.availableWidth - width) / 2)

        y: control.topPadding + (horizontal
            ? (control.availableHeight - height) / 2
            : control.second.visualPosition *
              Math.max(0, control.availableHeight - height))

        implicitWidth: horizontal ? 20 : 13
        implicitHeight: horizontal ? 13 : 20

        radius: 2
        border.width: 1
        opacity: control.enabled ? 1 : 0.65

        border.color: control.enabled && control.activeFocus
            ? control.palette.highlight
            : HumanColors.neutral(
                control.palette.window, 177, 173, 170)

        gradient: Gradient {
        orientation: horizontal ? Gradient.Vertical : Gradient.Horizontal
        GradientStop { position: 0; color: HumanColors.neutral(control.palette.window, 248, 248, 247) }
GradientStop { position: 0.49; color: HumanColors.neutral(control.palette.window, 244, 243, 242) }
GradientStop { position: 0.4901; color: HumanColors.neutral(control.palette.window, 226, 224, 223) }
GradientStop { position: 1; color: HumanColors.neutral(control.palette.window, 219, 217, 215) }
    }
    }

    background: Rectangle {
        id: groove

        readonly property bool horizontal:
            control.orientation === Qt.Horizontal

        implicitWidth: horizontal ? 200 : 5
        implicitHeight: horizontal ? 5 : 200

        width: horizontal
            ? Math.max(0, control.availableWidth -
                       control.first.handle.width)
            : implicitWidth

        height: horizontal ? implicitHeight
            : Math.max(0, control.availableHeight -
                       control.first.handle.height)

        // HumanQt R49: align the groove with the padded handle travel area.
        x: control.leftPadding + (control.availableWidth - width) / 2
        y: control.topPadding + (control.availableHeight - height) / 2

        radius: 2
        color: HumanColors.neutral(
            control.palette.window, 210, 208, 206)

        border.color: HumanColors.neutral(
            control.palette.window, 177, 173, 170)

        Rectangle {
            readonly property real lower: Math.min(
                control.first.visualPosition,
                control.second.visualPosition)

            readonly property real span: Math.abs(
                control.second.visualPosition -
                control.first.visualPosition)

            x: groove.horizontal ? lower * parent.width : 0
            y: groove.horizontal ? 0 : lower * parent.height

            width: groove.horizontal
                ? span * parent.width : parent.width

            height: groove.horizontal
                ? parent.height : span * parent.height

            visible: control.enabled && span > 0
            radius: 2

            border.color: HumanColors.accent(
                control.palette.highlight, 88, 131, 184)

            gradient: Gradient {
        orientation: groove.horizontal ? Gradient.Vertical : Gradient.Horizontal
        GradientStop { position: 0; color: HumanColors.accent(control.palette.highlight, 143, 178, 222) }
GradientStop { position: 0.49; color: HumanColors.accent(control.palette.highlight, 131, 169, 215) }
GradientStop { position: 0.4901; color: HumanColors.accent(control.palette.highlight, 109, 150, 201) }
GradientStop { position: 1; color: HumanColors.accent(control.palette.highlight, 99, 141, 193) }
    }
        }
    }
}
