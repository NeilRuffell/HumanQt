// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtQuick.Controls as C
import org.kde.kirigami as Kirigami
import HumanQt.AmbiancePreview 1.0

// Preserve the upstream template, input handling, keyboard navigation,
// accessibility, and value semantics. Only replace its visual delegates.
C.RangeSlider {
    id: control
    readonly property bool nativeHorizontal: orientation === Qt.Horizontal
    readonly property bool ambianceRangeCandidate: true
    Kirigami.Theme.colorSet: Kirigami.Theme.Button

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            leftPadding + rightPadding + (nativeHorizontal
                                ? implicitBackgroundWidth + first.implicitHandleWidth
                                : Math.max(implicitBackgroundWidth, first.implicitHandleWidth)))
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             topPadding + bottomPadding + (nativeHorizontal
                                ? Math.max(implicitBackgroundHeight, first.implicitHandleHeight)
                                : implicitBackgroundHeight + first.implicitHandleHeight))
    hoverEnabled: true

    component NativeHandle: AmbianceQuickSurface {
        required property var node
        handle: true
        themeBackground: control.Kirigami.Theme.backgroundColor
        themeForeground: control.Kirigami.Theme.textColor
        themeHighlight: control.Kirigami.Theme.highlightColor
        themeHighlightedText: control.Kirigami.Theme.highlightedTextColor
        horizontal: control.nativeHorizontal
        pressed: node.pressed
        hovered: node.hovered
        implicitWidth: horizontal ? handleLength : handleThickness
        implicitHeight: horizontal ? handleThickness : handleLength
        x: control.leftPadding + Math.round(horizontal
            ? node.visualPosition * Math.max(0,control.availableWidth-width)
            : (control.availableWidth-width)/2)
        y: control.topPadding + Math.round(horizontal
            ? (control.availableHeight-height)/2
            : node.visualPosition * Math.max(0,control.availableHeight-height))
    }

    first.handle: NativeHandle { node: control.first }
    second.handle: NativeHandle { node: control.second }

    background: AmbianceQuickSurface {
        id: track
        themeBackground: control.Kirigami.Theme.backgroundColor
        themeForeground: control.Kirigami.Theme.textColor
        themeHighlight: control.Kirigami.Theme.highlightColor
        themeHighlightedText: control.Kirigami.Theme.highlightedTextColor
        horizontal: control.nativeHorizontal
        start: control.first.visualPosition
        end: control.second.visualPosition
        implicitWidth: horizontal ? 200 : grooveThickness
        implicitHeight: horizontal ? grooveThickness : 200
        width: horizontal ? Math.max(0,control.availableWidth-control.first.handle.width) : implicitWidth
        height: horizontal ? implicitHeight : Math.max(0,control.availableHeight-control.first.handle.height)
        x: control.leftPadding + (control.availableWidth-width)/2
        y: control.topPadding + (control.availableHeight-height)/2

        // Keyboard focus remains visible; this is a Qt adaptation.
        Rectangle {
            anchors.centerIn: parent
            width: track.horizontal ? track.width+2 : track.width+6
            height: track.horizontal ? track.height+6 : track.height+2
            radius: 3
            color: "transparent"
            border.color: control.palette.highlight
            visible: control.visualFocus && control.enabled
        }
    }
}
