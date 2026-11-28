/*
    SPDX-FileCopyrightText: 2020 Noah Davis <noahadvs@gmail.com>

    SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-or-later
*/


import QtQuick
import HumanQtQuickConfig 1.0 as HumanConfig
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import "HumanColors.js" as HumanColors

T.ToolSeparator {
    id: controlRoot

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             implicitContentHeight + topPadding + bottomPadding)

    contentItem: Item {
        visible: HumanConfig.Settings.toolbarSeparators
        implicitWidth: controlRoot.horizontal ? 40 - Kirigami.Units.smallSpacing * 2 : 2
        implicitHeight: controlRoot.horizontal ? 2 : 40 - Kirigami.Units.smallSpacing * 2

        Rectangle {
            width: controlRoot.horizontal ? parent.width : 1
            height: controlRoot.horizontal ? 1 : parent.height
            x: controlRoot.horizontal ? 0 : Math.floor((parent.width - 2) / 2)
            y: controlRoot.horizontal ? Math.floor((parent.height - 2) / 2) : 0
            color: HumanColors.neutral(controlRoot.palette.window, 175,172,169)
            opacity: 0.5
        }
        Rectangle {
            width: controlRoot.horizontal ? parent.width : 1
            height: controlRoot.horizontal ? 1 : parent.height
            x: controlRoot.horizontal ? 0 : Math.floor((parent.width - 2) / 2) + 1
            y: controlRoot.horizontal ? Math.floor((parent.height - 2) / 2) + 1 : 0
            color: HumanColors.neutral(controlRoot.palette.window, 255,255,255)
            opacity: 0.5
        }
    }
}
