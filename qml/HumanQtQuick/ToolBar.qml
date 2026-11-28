/*
    SPDX-FileCopyrightText: 2017 Marco Martin <mart@kde.org>
    SPDX-FileCopyrightText: 2017 The Qt Company Ltd.

    SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-or-later
*/


import QtQuick
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import "HumanColors.js" as HumanColors
import org.kde.desktop.private as Private

T.ToolBar {
    id: controlRoot

    implicitWidth: Math.max(implicitBackgroundWidth,
                            contentWidth) + leftPadding + rightPadding
    implicitHeight: Math.max(implicitBackgroundHeight,
                             contentHeight) + topPadding + bottomPadding

    padding: Kirigami.Units.smallSpacing

    // Note: relying on this heuristic might break your apps if used with other QQC2 styles.
    position: parent?.footer === controlRoot ? T.ToolBar.Footer : T.ToolBar.Header

    Kirigami.Theme.colorSet: position === T.ToolBar.Footer ? Kirigami.Theme.Window : Kirigami.Theme.Header
    Kirigami.Theme.inherit: false

    background: Rectangle {
        gradient: Gradient {
            GradientStop {
                position: 0
                color: Kirigami.Theme.backgroundColor
            }
            GradientStop {
                position: 1
                color: HumanColors.neutral(Kirigami.Theme.backgroundColor, 226, 224, 223)
            }
        }

        Rectangle {
            y: controlRoot.position === T.ToolBar.Footer ? 0 : parent.height - height
            width: parent.width
            height: 1
            color: HumanColors.neutral(Kirigami.Theme.backgroundColor, 201, 198, 195)
        }

        Rectangle {
            y: controlRoot.position === T.ToolBar.Footer ? parent.height - height : 0
            width: parent.width
            height: 1
            color: HumanColors.neutral(Kirigami.Theme.backgroundColor, 250, 250, 250)
        }
    }
}
