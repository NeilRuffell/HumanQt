// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtQuick.Controls as C
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

C.ApplicationWindow {
    id: root
    visible: true
    width: 660
    height: 700
    title: "AmbianceQt — native KDE Quick bridge"
    readonly property color ambianceKirigamiAccent: Kirigami.Theme.highlightColor
    readonly property color ambianceKirigamiWindow: Kirigami.Theme.backgroundColor
    readonly property bool ambianceBridgeVerified:
        normal.background !== null &&
        typeof normal.background.pixelMetric === "function" &&
        normal.background.pixelMetric("taboverlap") === -1 &&
        normal.background.pixelMetric("scrollbarExtent") === 13
    menuBar: C.MenuBar {
        C.Menu {
            title: "File"
            C.MenuItem { text: "Open dialog"; onTriggered: dialog.open() }
            C.MenuItem { text: "Checked"; checkable: true; checked: true }
            C.MenuItem { text: "Disabled"; enabled: false }
            C.MenuSeparator {}
            C.MenuItem { text: "Quit"; onTriggered: Qt.quit() }
        }
        C.Menu {
            title: "Edit"
            C.MenuItem { text: "Copy" }
        }
    }
    header: C.ToolBar {
        RowLayout {
            anchors.fill: parent
            C.ToolButton { text: "Dialog"; onClicked: dialog.open() }
            C.ToolSeparator {}
            C.ToolButton { text: "Options"; onClicked: combo.popup.open() }
            Item { Layout.fillWidth: true }
        }
    }
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        Kirigami.Heading { text: "Qt Quick and Kirigami"; level: 2 }
        C.GroupBox {
            title: "Buttons and input"
            Layout.fillWidth: true
            ColumnLayout {
                anchors.fill: parent
                RowLayout {
                    C.Button { id: normal; text: "Normal"; Layout.fillWidth: true }
                    C.Button { text: "Toggle"; checkable: true; checked: true; Layout.fillWidth: true }
                    C.Button { text: "Disabled"; enabled: false; Layout.fillWidth: true }
                    C.Button { text: "Highlighted"; highlighted: true; Layout.fillWidth: true }
                }
                C.TextField { text: "Editable text"; Layout.fillWidth: true }
                C.TextField { text: "password"; echoMode: TextInput.Password; Layout.fillWidth: true }
                RowLayout {
                    C.ComboBox { id: combo; model: ["First option","Second option"]; Layout.fillWidth: true }
                    C.ComboBox { editable: true; model: ["Editable option","Second option"]; Layout.fillWidth: true }
                    C.SpinBox { value: 42; editable: true }
                }
            }
        }
        C.GroupBox {
            title: "Selection and range controls"
            Layout.fillWidth: true
            ColumnLayout {
                anchors.fill: parent
                RowLayout {
                    C.CheckBox { text: "Unchecked" }
                    C.CheckBox { text: "Checked"; checked: true }
                    C.CheckBox { text: "Mixed"; tristate: true; checkState: Qt.PartiallyChecked }
                }
                RowLayout {
                    C.RadioButton { text: "Selected"; checked: true }
                    C.RadioButton { text: "Unselected" }
                    C.Switch { text: "Switch"; checked: true }
                }
                C.Slider { id: slider; value: 0.45; Layout.fillWidth: true }
                C.ProgressBar { value: slider.value; Layout.fillWidth: true }
                C.RangeSlider { first.value: 0.25; second.value: 0.75; Layout.fillWidth: true }
            }
        }
        C.TabBar {
            id: tabs
            Layout.fillWidth: true
            C.TabButton { text: "General" }
            C.TabButton { text: "Advanced" }
        }
        C.Frame {
            Layout.fillWidth: true
            Layout.fillHeight: true
            C.ScrollView {
                anchors.fill: parent
                C.TextArea {
                    text: (tabs.currentIndex === 0 ? "General" : "Advanced") + "\nScrollable content\n".repeat(20)
                    readOnly: true
                }
            }
        }
        C.Label { text: "Kirigami foreground and background sample" }
        RowLayout {
            Rectangle { width: 24; height: 24; color: Kirigami.Theme.backgroundColor; border.color: Kirigami.Theme.textColor }
            Rectangle { width: 24; height: 24; color: Kirigami.Theme.highlightColor }
            C.Label { text: "Native theme roles" }
        }
    }
    C.Dialog {
        id: dialog
        title: "Dialog test"
        anchors.centerIn: parent
        modal: true
        standardButtons: C.Dialog.Ok | C.Dialog.Cancel
        contentItem: C.Label { text: "Native desktop bridge dialog" }
    }
}
