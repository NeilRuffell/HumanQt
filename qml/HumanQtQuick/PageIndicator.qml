/*
    SPDX-FileCopyrightText: 2017 The Qt Company Ltd.
    SPDX-FileCopyrightText: 2020 Noah Davis <noahadvs@gmail.com>
    SPDX-FileCopyrightText: 2023 ivan tkachenko <me@ratijas.tk>

    SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-or-later
*/

import QtQuick
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import "HumanColors.js" as HumanColors

T.PageIndicator {
    id: control

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             implicitContentHeight + topPadding + bottomPadding)

    padding: Kirigami.Units.largeSpacing
    spacing: Kirigami.Units.largeSpacing

    delegate: Rectangle {
        required property int index

        readonly property bool selected:
            index === control.currentIndex

        implicitWidth: Kirigami.Units.largeSpacing
        implicitHeight: Kirigami.Units.largeSpacing

        radius: 1
        border.width: 1

        border.color: selected
            ? HumanColors.accent(
                control.palette.highlight, 86,129,183)
            : HumanColors.neutral(
                control.palette.window, 171,169,167)

        gradient: Gradient {
            GradientStop {
                position: 0
                color: selected
                    ? HumanColors.accent(
                        control.palette.highlight, 144,179,222)
                    : HumanColors.neutral(
                        control.palette.window, 248,248,247)
            }
            GradientStop {
                position: 1
                color: selected
                    ? HumanColors.accent(
                        control.palette.highlight, 109,150,201)
                    : HumanColors.neutral(
                        control.palette.window, 210,208,206)
            }
        }

        opacity: !control.enabled ? 0.5 : pressed ? 0.8 : 1
    }

    // Can't be center-aligned, because (1) an approach of setting x/width
    // manually gets overridden by automatic sizing of Control; and
    // (2) wrapping in an Item breaks delegates for which T.PageIndicator
    // injects `pressed` context property; (3) RowLayout with center
    // alignment tends to distribute its items across width, which looks odd,
    // and again due to custom C++ magic relying on children index of
    // contentItem, we can't insert fillers on the left and right.
    contentItem: Row {
        LayoutMirroring.enabled: control.mirrored
        spacing: control.spacing

        Repeater {
            model: control.count
            delegate: control.delegate
        }
    }
}
