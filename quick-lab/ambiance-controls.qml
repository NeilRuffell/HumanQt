// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtQuick.Controls as C
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

// Ordinary application imports only. The selected style must supply the overrides.
C.ApplicationWindow {
    id: root
    visible: true
    width: 640
    height: 550
    title: "AmbianceQt — Quick control comparison"
    readonly property color ambianceKirigamiAccent: Kirigami.Theme.highlightColor
    readonly property color ambianceKirigamiWindow: Kirigami.Theme.backgroundColor
    readonly property bool ambianceBridgeVerified:
        normal.background !== null &&
        typeof normal.background.pixelMetric === "function" &&
        normal.background.pixelMetric("taboverlap") === -1 &&
        normal.background.pixelMetric("scrollbarExtent") === 13

    // Validate that the diagnostic is actually exercising real, visible controls.
    // Do not confuse these basic state checks with historical visual equivalence.
    // These assertions follow the current control state, not the initial
    // test values. The strict startup fixture below remains unchanged.
    readonly property bool liveHandlesPresent:
        normalSlider.handle !== null &&
        horizontalRange.first.handle !== null && horizontalRange.second.handle !== null &&
        verticalRange.first.handle !== null && verticalRange.second.handle !== null
    readonly property bool liveHandleMetrics: liveHandlesPresent &&
        horizontalRange.ambianceRangeCandidate && verticalRange.ambianceRangeCandidate &&
        horizontalRange.first.handle.width === normalSlider.handle.width &&
        horizontalRange.first.handle.height === normalSlider.handle.height &&
        horizontalRange.second.handle.width === normalSlider.handle.width &&
        horizontalRange.second.handle.height === normalSlider.handle.height &&
        verticalRange.first.handle.width === normalSlider.handle.height &&
        verticalRange.first.handle.height === normalSlider.handle.width &&
        verticalRange.second.handle.width === normalSlider.handle.height &&
        verticalRange.second.handle.height === normalSlider.handle.width
    // Equal values and equal pixel positions are valid during interaction.
    readonly property bool liveRangeOrder: liveHandlesPresent &&
        (horizontalRange.mirrored
            ? horizontalRange.first.handle.x >= horizontalRange.second.handle.x
            : horizontalRange.first.handle.x <= horizontalRange.second.handle.x) &&
        verticalRange.first.handle.y >= verticalRange.second.handle.y
    readonly property bool liveSwitchGeometry:
        onSwitch.indicator !== null && offSwitch.indicator !== null &&
        onSwitch.ambianceSwitchCandidate && offSwitch.ambianceSwitchCandidate &&
        onSwitch.indicator.switchIndicator && offSwitch.indicator.switchIndicator &&
        onSwitch.indicator.width > 0 && onSwitch.indicator.height > 0 &&
        offSwitch.indicator.width > 0 && offSwitch.indicator.height > 0
    readonly property bool liveSwitchState: liveSwitchGeometry &&
        onSwitch.indicator.checked === onSwitch.checked &&
        offSwitch.indicator.checked === offSwitch.checked
    readonly property bool liveRangePalette: liveHandlesPresent &&
        horizontalRange.background !== null &&
        horizontalRange.first.handle.themeBackground === normalSlider.Kirigami.Theme.backgroundColor &&
        horizontalRange.background.themeBackground === normalSlider.Kirigami.Theme.backgroundColor
    readonly property bool liveMaskGlyph: passwordField.passwordCharacter === "\u2022"
    // During editing Qt may briefly reveal the most recent password character.
    // Report mask configuration, never user-entered text or displayText.
    readonly property string ambianceLiveFailures: [
        ambianceBridgeVerified ? "" : "bridge-metrics",
        liveHandleMetrics ? "" : "range-handle-metrics",
        liveRangeOrder ? "" : "range-order",
        liveSwitchGeometry ? "" : "switch-geometry",
        liveSwitchState ? "" : "switch-state",
        liveRangePalette ? "" : "range-palette",
        liveMaskGlyph ? "" : "password-glyph"
    ].filter(function(name) { return name.length > 0 }).join(",")
    readonly property bool ambianceLiveGeometryVerified:
        ambianceBridgeVerified && liveHandleMetrics && liveRangeOrder && liveSwitchGeometry

    readonly property bool ambianceControlFixtureVerified:
        passwordField.displayText.length === passwordField.text.length &&
        passwordField.displayText !== passwordField.text &&
        passwordField.passwordCharacter === "\u2022" &&
        passwordField.displayText === passwordField.passwordCharacter.repeat(passwordField.text.length) &&
        horizontalRange.first.handle !== null &&
        horizontalRange.second.handle !== null &&
        verticalRange.first.handle !== null &&
        verticalRange.second.handle !== null &&
        horizontalRange.ambianceRangeCandidate &&
        horizontalRange.first.handle.width === normalSlider.handle.width &&
        horizontalRange.first.handle.height === normalSlider.handle.height &&
        horizontalRange.second.handle.width === normalSlider.handle.width &&
        horizontalRange.second.handle.height === normalSlider.handle.height &&
        verticalRange.first.handle.width === normalSlider.handle.height &&
        verticalRange.first.handle.height === normalSlider.handle.width &&
        verticalRange.second.handle.width === normalSlider.handle.height &&
        verticalRange.second.handle.height === normalSlider.handle.width &&
        (rtl.checked ? horizontalRange.first.handle.x > horizontalRange.second.handle.x
                     : horizontalRange.first.handle.x < horizontalRange.second.handle.x) &&
        verticalRange.first.handle.y > verticalRange.second.handle.y &&
        onSwitch.indicator !== null &&
        offSwitch.indicator !== null &&
        horizontalRange.first.handle.themeBackground === normalSlider.Kirigami.Theme.backgroundColor &&
        horizontalRange.background.themeBackground === normalSlider.Kirigami.Theme.backgroundColor &&
        onSwitch.ambianceSwitchCandidate && offSwitch.ambianceSwitchCandidate &&
        onSwitch.indicator.switchIndicator && offSwitch.indicator.switchIndicator &&
        onSwitch.indicator.checked && !offSwitch.indicator.checked &&
        onSwitch.indicator.width > 0 && offSwitch.indicator.width > 0
    readonly property string ambianceControlFixtureSummary:
        "Quick password glyph U+" + passwordField.passwordCharacter.charCodeAt(0).toString(16).toUpperCase() +
        " | mask length " + passwordField.displayText.length +
        " | normal slider handle " + normalSlider.handle.width + "x" + normalSlider.handle.height +
        " | range handles " + horizontalRange.first.handle.width + "x" + horizontalRange.first.handle.height +
        " / " + horizontalRange.second.handle.width + "x" + horizontalRange.second.handle.height +
        " | range palette " + horizontalRange.background.themeBackground +
        " | switch indicator " + onSwitch.indicator.width + "x" + onSwitch.indicator.height

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        RowLayout {
            C.Button { id: normal; text: "Native button" }
            C.CheckBox { id: rtl; text: "Right to left" }
            Item { Layout.fillWidth: true }
        }
        C.GroupBox {
            title: "Password and text field"
            Layout.fillWidth: true
            ColumnLayout {
                anchors.fill: parent
                C.TextField {
                    text: "password"
                    Layout.fillWidth: true
                }
                C.TextField {
                    id: passwordField
                    text: "password"
                    echoMode: TextInput.Password
                    Layout.fillWidth: true
                }
                C.Label {
                    text: "Mask: U+" + passwordField.passwordCharacter.charCodeAt(0).toString(16).toUpperCase()
                }
            }
        }
        C.GroupBox {
            title: "Single and dual-handle sliders"
            Layout.fillWidth: true
            RowLayout {
                anchors.fill: parent
                LayoutMirroring.enabled: rtl.checked
                LayoutMirroring.childrenInherit: true
                ColumnLayout {
                    Layout.fillWidth: true
                    C.Label { text: "Ordinary slider (native QStyle bridge)" }
                    C.Slider { id: normalSlider; value: 0.45; Layout.fillWidth: true }
                    C.Label { text: "Range slider" }
                    C.RangeSlider {
                        id: horizontalRange
                        first.value: 0.25
                        second.value: 0.75
                        Layout.fillWidth: true
                    }
                    C.RangeSlider {
                        first.value: 0.25
                        second.value: 0.75
                        enabled: false
                        Layout.fillWidth: true
                    }
                }
                C.Slider {
                    orientation: Qt.Vertical
                    value: 0.45
                    Layout.preferredHeight: 120
                }
                C.RangeSlider {
                    id: verticalRange
                    orientation: Qt.Vertical
                    first.value: 0.25
                    second.value: 0.75
                    Layout.preferredHeight: 120
                }
            }
        }
        C.GroupBox {
            title: "Switch and check box"
            Layout.fillWidth: true
            ColumnLayout {
                anchors.fill: parent
                LayoutMirroring.enabled: rtl.checked
                LayoutMirroring.childrenInherit: true
                RowLayout {
                    C.Switch { id: offSwitch; text: "Off" }
                    C.Switch { id: onSwitch; text: "On"; checked: true }
                    C.Switch { text: "Disabled"; checked: true; enabled: false }
                }
                RowLayout {
                    C.CheckBox { text: "Unchecked" }
                    C.CheckBox { text: "Checked"; checked: true }
                    C.CheckBox { text: "Disabled"; checked: true; enabled: false }
                }
            }
        }
        Item { Layout.fillHeight: true }
    }
}
