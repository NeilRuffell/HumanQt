/*
    SPDX-FileCopyrightText: 2017 Marco Martin <mart@kde.org>
    SPDX-FileCopyrightText: 2017 The Qt Company Ltd.

    SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-or-later
*/


import QtQuick
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import "HumanColors.js" as HumanColors

T.MenuBarItem {
    id: controlRoot

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             implicitContentHeight + topPadding + bottomPadding,
                             implicitIndicatorHeight + topPadding + bottomPadding)

    topPadding: Kirigami.Units.smallSpacing
    leftPadding: Kirigami.Units.largeSpacing
    rightPadding: Kirigami.Units.largeSpacing
    bottomPadding: Kirigami.Units.smallSpacing
    hoverEnabled: true

    Kirigami.MnemonicData.enabled: enabled && visible
    Kirigami.MnemonicData.controlType: Kirigami.MnemonicData.MenuItem
    Kirigami.MnemonicData.label: text

    Shortcut {
        //in case of explicit & the button manages it by itself
        enabled: controlRoot.enabled && controlRoot.visible &&
            !(RegExp(/\&[^\&]/).test(controlRoot.text))
        sequence: controlRoot.Kirigami.MnemonicData.sequence
        onActivated: controlRoot.click()
    }

    contentItem: Label {
        text: controlRoot.Kirigami.MnemonicData.richTextLabel
        font: controlRoot.font
        color: !controlRoot.enabled
            ? Kirigami.Theme.disabledTextColor
            : (controlRoot.down || controlRoot.highlighted)
                ? Kirigami.Theme.highlightedTextColor
                : Kirigami.Theme.textColor
        elide: Text.ElideRight
        visible: controlRoot.text
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }

    background: Rectangle {
        implicitWidth: 40
        implicitHeight: Kirigami.Units.gridUnit + 2 * Kirigami.Units.smallSpacing
        opacity: controlRoot.enabled &&
                 (controlRoot.down || controlRoot.highlighted) ? 1 : 0

        radius: 2
        border.width: 1
        border.color: HumanColors.accent(
            Kirigami.Theme.highlightColor, 86, 129, 183)

        gradient: Gradient {
            GradientStop {
                position: 0
                color: HumanColors.accent(
                    Kirigami.Theme.highlightColor, 144, 179, 222)
            }
            GradientStop {
                position: 0.5
                color: HumanColors.accent(
                    Kirigami.Theme.highlightColor, 125, 164, 212)
            }
            GradientStop {
                position: 0.5001
                color: HumanColors.accent(
                    Kirigami.Theme.highlightColor, 125, 164, 212)
            }
            GradientStop {
                position: 1
                color: HumanColors.accent(
                    Kirigami.Theme.highlightColor, 126, 164, 212)
            }
        }

        Behavior on opacity {
            enabled: Kirigami.Units.shortDuration > 0
            NumberAnimation {
                duration: Kirigami.Units.shortDuration
            }
        }
    }
}
