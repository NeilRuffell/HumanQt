// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtQuick.Controls as C
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

// Candidate fixture: native KDE controls with only the experimental visual overrides.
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
                AmbianceTextField {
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
                    AmbianceRangeSlider {
                        id: horizontalRange
                        first.value: 0.25
                        second.value: 0.75
                        Layout.fillWidth: true
                    }
                    AmbianceRangeSlider {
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
                AmbianceRangeSlider {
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
                    AmbianceSwitch { id: offSwitch; text: "Off" }
                    AmbianceSwitch { id: onSwitch; text: "On"; checked: true }
                    AmbianceSwitch { text: "Disabled"; checked: true; enabled: false }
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
