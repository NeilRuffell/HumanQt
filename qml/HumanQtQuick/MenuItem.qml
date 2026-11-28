/*
    SPDX-FileCopyrightText: 2017 Marco Martin <mart@kde.org>
    SPDX-FileCopyrightText: 2017 The Qt Company Ltd.
    SPDX-FileCopyrightText: 2023 ivan tkachenko <me@ratijas.tk>

    SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-or-later
*/


import QtQuick
import QtQuick.Layouts
import QtQuick.Shapes
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import "HumanColors.js" as HumanColors

T.MenuItem {
    id: controlRoot

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            implicitContentWidth + leftPadding + rightPadding)

    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             implicitContentHeight + topPadding + bottomPadding,
                             implicitIndicatorHeight + topPadding + bottomPadding)

    baselineOffset: contentItem.y + contentItem.baselineOffset

    // width is set in https://invent.kde.org/qt/qt/qtdeclarative/-/blob/1e6cb2462ee87476a5eab7c71735c001a46c7b55/src/quicktemplates/qquickmenu.cpp#L332
    // Note: Binding height here to make sure menu items that are not visible are
    // properly collapsed, otherwise they will still occupy space inside the menu.
    height: visible ? undefined : 0

    padding: Kirigami.Units.smallSpacing
    leftPadding: padding + (mirrored && subMenu ? arrow.width : 0)
    rightPadding: padding + (!mirrored && subMenu ? arrow.width : 0)
    verticalPadding: Kirigami.Settings.hasTransientTouchInput ? 8 : 4 // Hardcoded to the Breeze theme value
    hoverEnabled: !Kirigami.Settings.isMobile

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

    contentItem: RowLayout {
        Item {
            Layout.preferredWidth: (controlRoot.ListView.view && controlRoot.ListView.view.hasCheckables) || controlRoot.checkable ? controlRoot.indicator.width : Kirigami.Units.smallSpacing
        }
        Kirigami.Icon {
            Layout.alignment: Qt.AlignVCenter
            visible: (controlRoot.ListView.view && controlRoot.ListView.view.hasIcons)
                || (controlRoot.icon.name !== "" || controlRoot.icon.source.toString() !== "")
            source: controlRoot.icon.name !== "" ? controlRoot.icon.name : controlRoot.icon.source
            color: controlRoot.icon.color
            selected: controlRoot.enabled && (controlRoot.highlighted || controlRoot.down)
            Layout.preferredHeight: Kirigami.Settings.hasTransientTouchInput ? Kirigami.Units.iconSizes.smallMedium : Kirigami.Units.iconSizes.small
            Layout.preferredWidth: Layout.preferredHeight
        }
        Label {
            id: label
            Layout.alignment: Qt.AlignVCenter
            Layout.fillWidth: true

            text: controlRoot.Kirigami.MnemonicData.richTextLabel
            font: controlRoot.font
            color: !controlRoot.enabled
                ? Kirigami.Theme.disabledTextColor
                : (controlRoot.highlighted || controlRoot.down)
                    ? Kirigami.Theme.highlightedTextColor
                    : Kirigami.Theme.textColor
            elide: Text.ElideRight
            visible: controlRoot.text
            horizontalAlignment: Text.AlignLeft
            verticalAlignment: Text.AlignVCenter
        }
        Label {
            id: shortcut
            Layout.alignment: Qt.AlignVCenter
            visible: itemShortcut.nativeText.length > 0

            Shortcut {
                id: itemShortcut
                enabled: false
                sequence: controlRoot.action ? controlRoot.action.shortcut : ""
            }

            text: visible ? itemShortcut.nativeText : ""
            font: controlRoot.font
            color: label.color
            horizontalAlignment: Text.AlignRight
            verticalAlignment: Text.AlignVCenter
        }
        Item {
            Layout.preferredWidth: Kirigami.Units.smallSpacing
        }
    }

    // HumanQt R48: native submenu artwork.
    arrow: Item {
        x: controlRoot.mirrored ? controlRoot.padding : controlRoot.width - width - controlRoot.padding
        y: controlRoot.topPadding + (controlRoot.availableHeight - height) / 2
        width: 20
        height: width
        visible: !!controlRoot.subMenu

        Shape {
            anchors.centerIn: parent
            width: 16
            height: 16
            scale: 14 / 16
            rotation: controlRoot.mirrored ? 90 : -90
            preferredRendererType: Shape.CurveRenderer

            ShapePath {
                strokeWidth: -1
                fillColor: label.color
                PathSvg { path: "m2.78 4a1.0001 1.0001 0 0 0-0.5 1.7188l5 5 0.71875 0.6875 0.71875-0.6875 5-5a1.0165 1.0165 0 1 0-1.4375-1.4375l-4.2812 4.2812-4.2812-4.2812a1.0001 1.0001 0 0 0-0.9375-0.28125z" }
            }
        }
    }

    // Human menu marks: original 16 x 16 artwork, palette-coloured.
    indicator: Canvas {
        implicitWidth: 16
        implicitHeight: 16
        width: implicitWidth
        height: implicitHeight
        x: controlRoot.mirrored ? controlRoot.width - width - controlRoot.rightPadding : controlRoot.leftPadding
        y: controlRoot.topPadding + (controlRoot.availableHeight - height) / 2
        visible: controlRoot.checkable

        readonly property bool marked: controlRoot.checked
        readonly property color markColor: label.color

        readonly property bool exclusive: controlRoot.autoExclusive
            || (controlRoot.action !== null && controlRoot.action.T.ActionGroup.group !== null && controlRoot.action.T.ActionGroup.group.exclusive)
            || (controlRoot.T.ButtonGroup.group !== null && controlRoot.T.ButtonGroup.group.exclusive)

        onMarkedChanged: requestPaint()
        onMarkColorChanged: requestPaint()
        onExclusiveChanged: requestPaint()
        onVisibleChanged: requestPaint()

        onPaint: {
            const c = getContext("2d")
            c.clearRect(0, 0, width, height)
            if (!marked) return
            c.fillStyle = markColor
            c.beginPath()

            if (exclusive) {
                c.arc(8, 8, 3, 0, 2 * Math.PI)
            } else {
                c.moveTo(2.3, 8.65)
                c.lineTo(5.585, 12.65)
                c.lineTo(7.095, 12.65)
                c.lineTo(13.7, 3.7)
                c.lineTo(13.35, 3.35)
                c.lineTo(6.35, 10.35)
                c.lineTo(3.38, 7.38)
                c.closePath()
            }
            c.fill()
        }
    }

    background: Rectangle {
        id: humanSelection

        implicitWidth: Kirigami.Units.gridUnit * 8

        opacity: controlRoot.enabled &&
                 (controlRoot.highlighted || controlRoot.down)
                 ? 1 : 0

        function accent(r, g, b) {
            return HumanColors.accent(Kirigami.Theme.highlightColor, r, g, b)
        }

        gradient: Gradient {
            GradientStop {
                position: 0
                color: humanSelection.accent(144, 179, 222)
            }
            GradientStop {
                position: 0.5
                color: humanSelection.accent(125, 164, 212)
            }
            GradientStop {
                position: 0.5001
                color: humanSelection.accent(125, 164, 212)
            }
            GradientStop {
                position: 1
                color: humanSelection.accent(126, 164, 212)
            }
        }

        border.color: accent(86, 129, 183)
        border.width: 1
        radius: 2
    }
}
