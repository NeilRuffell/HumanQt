/*
    SPDX-FileCopyrightText: 2017 Marco Martin <mart@kde.org>
    SPDX-FileCopyrightText: 2017 The Qt Company Ltd.
    SPDX-FileCopyrightText: 2023 ivan tkachenko <me@ratijas.tk>

    SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-or-later
*/


import QtQuick
import HumanQtQuickConfig 1.0 as HumanConfig
import org.kde.kirigami as Kirigami
import QtQuick.Templates as T
import org.kde.qqc2desktopstyle.private as StylePrivate

T.TabBar {
    id: controlRoot

    Kirigami.Theme.colorSet: Kirigami.Theme.Window
    Kirigami.Theme.inherit: false

    //Some QStyles seem to not return sensible pixelmetrics here
    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            contentWidth + (HumanConfig.Settings.centerTabs
                                ? 2 * horizontalPadding : leftPadding + rightPadding),
                            Kirigami.Units.gridUnit * 6)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             contentHeight + topPadding + bottomPadding)

    spacing: 0

    readonly property real humanCenterInset: HumanConfig.Settings.centerTabs
        ? Math.max(0, (width - 2 * horizontalPadding - contentWidth) / 2) : 0
    leftPadding: horizontalPadding + humanCenterInset
    rightPadding: horizontalPadding + humanCenterInset

    contentItem: ListView {
        implicitWidth: contentWidth
        // HumanQt R30: handle empty and dynamically populated tab bars.
        implicitHeight: {
            let result = 0;
            for (let i = 0; i < controlRoot.count; ++i) {
                const tab = controlRoot.itemAt(i);
                if (tab && tab.visible)
                    result = Math.max(result, tab.implicitHeight);
            }
            return result;
        }

        model: controlRoot.contentModel
        currentIndex: controlRoot.currentIndex

        spacing: -styleItem.pixelMetric("tabOverlap")
        orientation: ListView.Horizontal
        boundsBehavior: Flickable.StopAtBounds
        flickableDirection: Flickable.AutoFlickIfNeeded
        snapMode: ListView.SnapToItem

        highlightMoveDuration: 0
        highlightRangeMode: ListView.ApplyRange
        preferredHighlightBegin: 40
        preferredHighlightEnd: width - 40
    }

    StylePrivate.StyleItem {
        id: styleItem
        control: controlRoot
        visible: false
        elementType: "tabframe"
        properties: {
            "orientation": controlRoot.position === T.TabBar.Header ? "Top" : "Bottom"
        }
    }

    background: MouseArea {
        acceptedButtons: Qt.NoButton
        onWheel: (wheel) => {
            const movement = wheel.pixelDelta.y || wheel.angleDelta.y;
            if (!movement) {
                wheel.accepted = false;
                return;
            }
            const delta = movement < 0 ? 1 : -1;
            for (let i = controlRoot.currentIndex + delta; i >= 0 && i < controlRoot.contentModel.count; i += delta) {
                const tab = controlRoot.itemAt(i);
                if (tab && tab.enabled && tab.visible) {
                    controlRoot.currentIndex = i;
                    break;
                }
            }
        }
    }
}
