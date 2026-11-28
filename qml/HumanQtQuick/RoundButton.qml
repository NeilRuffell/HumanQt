/*
    SPDX-FileCopyrightText: 2018 Marco Martin <mart@kde.org>
    SPDX-FileCopyrightText: 2017 The Qt Company Ltd.

    SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-or-later
*/

import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import "HumanColors.js" as HumanColors

T.RoundButton {
    id: controlRoot

    Kirigami.Theme.colorSet: Kirigami.Theme.Button
    radius: 2
    Kirigami.Theme.inherit: flat && !down && !checked

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             implicitContentHeight + topPadding + bottomPadding,
                             implicitIndicatorHeight + topPadding + bottomPadding)

    baselineOffset: contentItem.y + contentItem.baselineOffset

    icon.width: Kirigami.Units.iconSizes.smallMedium
    icon.height: Kirigami.Units.iconSizes.smallMedium

    padding: 6 // Matches the button margins of Breeze, Fusion, Oxygen and QCommonStyle
    spacing: 4 // Matches the default/hardcoded icon+label spacing of Qt Widgets

    contentItem: GridLayout {
        rowSpacing: controlRoot.spacing
        columnSpacing: controlRoot.spacing
        flow: iconContent.visible && labelContent.visible && controlRoot.display === T.AbstractButton.TextUnderIcon ? GridLayout.TopToBottom : GridLayout.LeftToRight
        Kirigami.Icon {
            id: iconContent
            Layout.alignment: {
                if (iconContent.visible && labelContent.visible) {
                    if (controlRoot.display === T.AbstractButton.TextBesideIcon) {
                        return Qt.AlignRight | Qt.AlignVCenter
                    } else if (controlRoot.display === T.AbstractButton.TextUnderIcon) {
                        return Qt.AlignHCenter | Qt.AlignBottom
                    }
                }
                return Qt.AlignCenter
            }
            color: controlRoot.icon.color // defaults to Qt::transparent
            implicitWidth: controlRoot.icon.width
            implicitHeight: controlRoot.icon.height
            visible: source.toString().length > 0 && controlRoot.display !== T.AbstractButton.TextOnly
            source: controlRoot.icon ? (controlRoot.icon.name || controlRoot.icon.source) : ""
        }
        Label {
            id: labelContent
            Layout.alignment: {
                if (iconContent.visible && labelContent.visible) {
                    if (controlRoot.display === T.AbstractButton.TextBesideIcon) {
                        return Qt.AlignLeft | Qt.AlignVCenter
                    } else if (controlRoot.display === T.AbstractButton.TextUnderIcon) {
                        return Qt.AlignHCenter | Qt.AlignTop
                    }
                }
                return Qt.AlignCenter
            }
            text: controlRoot.text
            font: controlRoot.font
            visible: text.length > 0 && controlRoot.display !== T.AbstractButton.IconOnly
        }
    }
    background: Rectangle {
        id: humanButton

        visible: !controlRoot.flat ||
                 controlRoot.hovered ||
                 controlRoot.activeFocus ||
                 controlRoot.highlighted ||
                 controlRoot.checked ||
                 controlRoot.down

        implicitWidth: Kirigami.Units.gridUnit + 12
        implicitHeight: Kirigami.Units.gridUnit + 12
        radius: controlRoot.radius

        readonly property bool sunken:
            controlRoot.enabled &&
            (controlRoot.down || controlRoot.checked)

        function shade(index) {
            const normal = [
                [241,240,240], [242,242,242],
                [233,232,230], [226,224,223]
            ]

            const pressed = [
                [209,207,205], [216,214,213],
                [209,207,205], [200,198,195]
            ]

            const disabled = [
                [239,237,237], [241,239,239],
                [238,237,236], [233,232,231]
            ]

            const rgb = (!controlRoot.enabled
                ? disabled : sunken ? pressed : normal)[index]

            return HumanColors.neutral(
                controlRoot.palette.window,
                rgb[0], rgb[1], rgb[2])
        }

        gradient: Gradient {
            GradientStop {
                position: 0
                color: humanButton.shade(0)
            }
            GradientStop {
                position: 0.49
                color: humanButton.shade(1)
            }
            GradientStop {
                position: 0.4901
                color: humanButton.shade(2)
            }
            GradientStop {
                position: 1
                color: humanButton.shade(3)
            }
        }

        border.width: 1
        border.color: controlRoot.enabled &&
            (controlRoot.activeFocus || controlRoot.highlighted)
            ? controlRoot.palette.highlight
            : !controlRoot.enabled
                ? HumanColors.neutral(
                    controlRoot.palette.window, 206,204,202)
                : sunken
                    ? HumanColors.neutral(
                        controlRoot.palette.window, 151,149,147)
                    : HumanColors.neutral(
                        controlRoot.palette.window, 171,169,167)

        Rectangle {
            anchors.fill: parent
            anchors.margins: 1
            radius: Math.max(0, parent.radius - 1)
            color: "transparent"
            border.color: HumanColors.neutral(
                controlRoot.palette.window, 235,234,232)
        }
    }
}
