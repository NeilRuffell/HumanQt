/*
    SPDX-FileCopyrightText: 2017 Marco Martin <mart@kde.org>
    SPDX-FileCopyrightText: 2017 The Qt Company Ltd.

    SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-or-later
*/


import QtQuick
import QtQuick.Window
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import org.kde.desktop.private as Private
import "human-private" as HumanPrivate
import org.kde.qqc2desktopstyle.private as StylePrivate

T.ComboBox {
    id: controlRoot

    Kirigami.Theme.colorSet: editable ? Kirigami.Theme.View : Kirigami.Theme.Button
    Kirigami.Theme.inherit: false

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             implicitContentHeight + topPadding + bottomPadding,
                             implicitIndicatorHeight + topPadding + bottomPadding,
                             Math.ceil(fontMetrics.height) + topPadding + bottomPadding)

    baselineOffset: contentItem.y + contentItem.baselineOffset

    hoverEnabled: true
    wheelEnabled: true

    padding: 5
    leftPadding: editable && mirrored ? 24 : padding
    rightPadding: editable && !mirrored ? 24 : padding

    delegate: MenuItem {
        required property var model
        required property int index
        text: model[controlRoot.textRole]
        font: controlRoot.font
        highlighted: controlRoot.highlightedIndex === index
    }

    indicator: Item {}

    // HumanQt R51: refresh sizing after model and font changes.
    function updateHumanContentWidth() {
        let maxWidth = 75
        for (let i = 0; i < count; ++i) {
            maxWidth = Math.max(maxWidth, fontMetrics.boundingRect(controlRoot.textAt(i)).width)
        }
        styleitem.contentWidth = maxWidth
    }

    onCountChanged: Qt.callLater(updateHumanContentWidth)
    onModelChanged: Qt.callLater(updateHumanContentWidth)
    onTextRoleChanged: Qt.callLater(updateHumanContentWidth)
    onFontChanged: Qt.callLater(updateHumanContentWidth)
    Component.onCompleted: Qt.callLater(updateHumanContentWidth)

    FontMetrics {
        id: fontMetrics
        font: controlRoot.font
    }

    contentItem: T.TextField {
        implicitHeight: Math.ceil(fontMetrics.height)
        padding: 0
        text: controlRoot.editable ? controlRoot.editText : controlRoot.displayText

        enabled: controlRoot.editable
        autoScroll: controlRoot.editable
        readOnly: controlRoot.down
        focus: true

        visible: controlRoot.editable
        inputMethodHints: controlRoot.inputMethodHints
        validator: controlRoot.validator

        // Work around Qt bug where NativeRendering breaks for non-integer scale factors
        // https://bugreports.qt.io/browse/QTBUG-67007
        renderType: Screen.devicePixelRatio % 1 !== 0 ? Text.QtRendering : Text.NativeRendering
        color: controlRoot.enabled ? Kirigami.Theme.textColor : Kirigami.Theme.disabledTextColor
        selectionColor: Kirigami.Theme.highlightColor
        selectedTextColor: Kirigami.Theme.highlightedTextColor

        selectByMouse: !Kirigami.Settings.tabletMode
        cursorDelegate: Kirigami.Settings.tabletMode ? mobileCursor : null

        font: controlRoot.font
        horizontalAlignment: Text.AlignLeft
        verticalAlignment: Text.AlignVCenter

        onFocusChanged: {
            if (focus) {
                HumanPrivate.MobileTextActionsToolBar.controlRoot = this;
            }
        }

        onTextChanged: HumanPrivate.MobileTextActionsToolBar.shouldBeVisible = false;
        onPressed: HumanPrivate.MobileTextActionsToolBar.shouldBeVisible = true;

        onPressAndHold: {
            if (!Kirigami.Settings.tabletMode) {
                return;
            }
            forceActiveFocus();
            cursorPosition = positionAt(event.x, event.y);
            selectWord();
        }
    }

    Component {
        id: mobileCursor
        HumanPrivate.MobileCursor {
            target: controlRoot.contentItem
        }
    }

    HumanPrivate.MobileCursor {
        target: controlRoot.contentItem
        selectionStartHandle: true
        readonly property rect rect: target.positionToRectangle(target.selectionStart)
        x: rect.x + 5
        y: rect.y + 6
    }

    background: StylePrivate.StyleItem {
        id: styleitem
        control: controlRoot
        elementType: "combobox"
        flat: controlRoot.flat
        anchors.fill: parent
        hover: controlRoot.hovered
        on: controlRoot.down && !controlRoot.popup.exit.running
        hasFocus: controlRoot.activeFocus
        enabled: controlRoot.enabled
        // HumanQt R52: use the control font for sizing and native label painting.
        readonly property font humanComboLabelFont: controlRoot.font
        contentHeight: Math.max(Math.ceil(textHeight("")), Math.ceil(fontMetrics.height), 14) + 2
        text: controlRoot.displayText
        properties: {
            "editable": controlRoot.editable,
            "currentIcon": controlRoot.Kirigami.StyleHints.iconName || controlRoot.Kirigami.StyleHints.iconSource,
            "iconColor": controlRoot.Kirigami.Theme.textColor
        }
    }

    popup: Menu {
        y: controlRoot.height
        implicitWidth: {
            let max = 0;
            for (let i = 0; i < count; i++) {
                max = Math.max(max, itemAt(i)?.implicitWidth ?? 0);
            }
            return Math.max(controlRoot.width, max + leftPadding + rightPadding);
        }
        Repeater {
            id: repeater
            model: controlRoot.delegateModel
        }
    }
}

// HumanQt R36: consistent disabled text contrast.
