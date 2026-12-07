// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtQuick.Controls as C
import org.kde.kirigami as Kirigami
import HumanQt.AmbiancePreview 1.0

// Keep KDE's Switch template, labels, mnemonic, accessibility and drag
// semantics. Only supply the candidate visual indicator.
C.Switch {
    id: control
    readonly property bool ambianceSwitchCandidate: true
    indicator: AmbianceQuickSurface {
        id: surface
        switchIndicator: true
        checked: control.checked
        pressed: control.pressed
        hovered: control.hovered
        focused: control.visualFocus
        visualPosition: control.visualPosition
        implicitHeight: Kirigami.Units.gridUnit
        implicitWidth: implicitHeight*2
        Kirigami.Theme.colorSet: Kirigami.Theme.Button
        Kirigami.Theme.inherit: false
        themeBackground: Kirigami.Theme.backgroundColor
        themeForeground: Kirigami.Theme.textColor
        themeHighlight: Kirigami.Theme.highlightColor
        themeHighlightedText: Kirigami.Theme.highlightedTextColor
        x: control.contentItem && control.contentItem.width > 0
            ? (control.mirrored ? control.width-width-control.rightPadding : control.leftPadding)
            : control.leftPadding+(control.availableWidth-width)/2
        y: control.contentItem && control.contentItem.lineCount > 1
            ? control.topPadding
            : control.topPadding+Math.round((control.availableHeight-height)/2)
        Behavior on visualPosition {
            enabled: !control.pressed && Kirigami.Units.shortDuration > 0
            SmoothedAnimation { duration: Kirigami.Units.shortDuration }
        }
    }
}
