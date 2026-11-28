import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Qt.labs.qmlmodels
import QtQml.Models
import HumanQtQuickConfig 1.0 as HumanConfig

ApplicationWindow {
    visible: true
    width: 700
    height: 740
    title: "HumanQt Quick Widget Lab"

    function reportHumanSettings() {
        console.log("HumanQt settings:",
                    "separators=" + HumanConfig.Settings.toolbarSeparators,
                    "extendedResize=" + HumanConfig.Settings.extendedResize,
                    "resizeWidth=" + HumanConfig.Settings.resizeWidth,
                    "sliderTicks=" + HumanConfig.Settings.sliderTicks)
    }

    Action {
        id: menuShortcutProbe
        text: "Shortcut test"
        shortcut: "Ctrl+Shift+J"
        onTriggered: console.log("R48 menu action triggered")
    }
    ActionGroup { id: menuRadioGroup; exclusive: true }
    Action { id: menuRadioA; text: "Radio A"; checkable: true; checked: true; ActionGroup.group: menuRadioGroup }
    Action { id: menuRadioB; text: "Radio B"; checkable: true; ActionGroup.group: menuRadioGroup }

    menuBar: MenuBar {
        Menu {
            title: "Menu states"
            MenuItem { action: menuShortcutProbe }
            MenuItem {
                text: "Numeric input tests"
                onClicked: testNumericDialog.open()
            }
            MenuItem {
                text: "Font compatibility tests"
                onClicked: testFontDialog.open()
            }
            MenuItem {
                text: "Combo box tests"
                onClicked: testComboDialog.open()
            }
            MenuItem {
                text: "Range and dial tests"
                onClicked: testPrecisionDialog.open()
            }
            MenuSeparator {}
            MenuItem { text: "Checked option"; checkable: true; checked: true }
            MenuItem { text: "Unchecked option"; checkable: true }
            MenuItem { text: "Disabled checked"; checkable: true; checked: true; enabled: false }
            MenuSeparator {}
            MenuItem { action: menuRadioA }
            MenuItem { action: menuRadioB }
            MenuSeparator {}
            Menu {
                title: "Submenu"
                MenuItem { text: "Child item" }
            }
        }
    }

    Component.onCompleted: reportHumanSettings()

    Connections {
        target: HumanConfig.Settings
        function onChanged() { reportHumanSettings() }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12

        GroupBox {
            title: "Range sliders"
            Layout.fillWidth: true

            ColumnLayout {
                anchors.fill: parent

                RangeSlider {
                    Layout.fillWidth: true
                    first.value: 0.25
                    second.value: 0.75
                }

                RangeSlider {
                    Layout.fillWidth: true
                    enabled: false
                    first.value: 0.25
                    second.value: 0.75
                }

                RangeSlider {
                    orientation: Qt.Vertical
                    Layout.preferredHeight: 150
                    first.value: 0.25
                    second.value: 0.75
                }
            }
        }

        GroupBox {
            title: "Switches"
            Layout.fillWidth: true

            ColumnLayout {
                anchors.fill: parent
                Switch { text: "Enabled"; checked: true }
                Switch { text: "Unchecked" }
                Switch {
                    text: "Disabled"
                    checked: true
                    enabled: false
                }
                SwitchDelegate {
                    text: "Switch delegate"
                    checked: true
                    Layout.fillWidth: true
                }
            }
        }

        GroupBox {
            title: "Additional controls"
            Layout.fillWidth: true

            RowLayout {
                anchors.fill: parent

                RoundButton { text: "+" }
                PageIndicator { count: 5; currentIndex: 2 }
                ComboBox { model: ["First", "Second", "Third"] }
                SpinBox { value: 42 }
            }
        }


        GroupBox {
            title: "Text editing"
            Layout.fillWidth: true

            ColumnLayout {
                anchors.fill: parent

                TextField {
                    Layout.fillWidth: true
                    text: "Select and right-click this text"
                }

                TextArea {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 65
                    text: "Multiline text editing test"
                    wrapMode: TextEdit.Wrap
                }

                ComboBox {
                    Layout.fillWidth: true
                    editable: true
                    model: ["Editable option", "Second option"]
                }
            }
        }

        GroupBox {
            title: "Container tests"
            Layout.fillWidth: true

            ToolBar {
                anchors.fill: parent

                RowLayout {
                    anchors.fill: parent

                    ToolButton {
                        text: "Drawer"
                        onClicked: testDrawer.open()
                    }

                    ToolSeparator {}

                    ToolButton {
                        text: "Dialog"
                        onClicked: testDialog.open()
                    }

                    ToolSeparator {}

                    ToolButton {
                        text: "Tree"
                        onClicked: testTreeDialog.open()
                    }

                    ToolSeparator {}

                    ToolButton {
                        text: "Scroll"
                        onClicked: testScrollDialog.open()
                    }

                    ToolSeparator {}

                    ToolButton {
                        text: "Table"
                        onClicked: testTableDialog.open()
                    }

                    ToolSeparator {}

                    ToolButton {
                        text: "Split"
                        onClicked: testSplitterDialog.open()
                    }

                    ToolSeparator {}

                    ToolButton {
                        text: "Tabs"
                        onClicked: testTabsDialog.open()
                    }

                    ToolSeparator {}

                    ToolButton {
                        text: "Slider"
                        onClicked: testSliderDialog.open()
                    }

                    ToolSeparator {}

                    ToolButton {
                        text: "States"
                        onClicked: testStatesDialog.open()
                    }







                    Item { Layout.fillWidth: true }
                }
            }
        }

        Item { Layout.fillHeight: true }
    }
    Drawer {
        id: testDrawer
        width: 220
        height: parent.height

        ColumnLayout {
            anchors.fill: parent
            Label { text: "Human drawer" }
            Button {
                text: "Close"
                onClicked: testDrawer.close()
            }
            Item { Layout.fillHeight: true }
        }
    }

    Dialog {
        id: testDialog
        title: "Human dialog"
        width: 360
        height: 260
        modal: true
        standardButtons: Dialog.Ok | Dialog.Cancel

        contentItem: Flickable {
            clip: true
            contentHeight: 400
            Text { text: "Scrollable dialog content" }
        }
    }


    Dialog {
        id: testTreeDialog
        title: "Tree indicators"
        width: 440
        height: 340
        modal: true
        standardButtons: Dialog.Close

        onOpened: {
            treeTest.forceActiveFocus(Qt.TabFocusReason)
            if (treeTest.rows > 0 && treeTest.currentRow < 0) {
                treeTest.selectionModel.setCurrentIndex(
                    treeTest.index(0, 0),
                    ItemSelectionModel.NoUpdate)
            }
        }

        contentItem: TreeView {
            id: treeTest
            clip: true
            focus: true
            activeFocusOnTab: true
            keyNavigationEnabled: true
            selectionModel: ItemSelectionModel {}

            columnWidthProvider: function(column) {
                return treeTest.width
            }

            model: TreeModel {
                TableModelColumn {
                    display: "name"
                }

                rows: [
                    {
                        name: "Group 1",
                        rows: [
                            { name: "Child 1" },
                            { name: "Child 2" }
                        ]
                    },
                    {
                        name: "Group 2",
                        rows: [
                            { name: "Child 3" },
                            { name: "Child 4" }
                        ]
                    },
                    { name: "Standalone leaf" },
                    {
                        name: "Group 3",
                        rows: [
                            { name: "Child 5" }
                        ]
                    }
                ]
            }

            delegate: TreeViewDelegate {}
        }
    }


    Dialog {
        id: testScrollDialog
        title: "Scroll view geometry"
        width: 440
        height: 460
        modal: true
        standardButtons: Dialog.Close

        contentItem: ColumnLayout {
            CheckBox {
                id: horizontalInteractive
                text: "Horizontal interactive"
                checked: true
            }

            CheckBox {
                id: verticalInteractive
                text: "Vertical interactive"
                checked: true
            }

            CheckBox {
                id: fitScrollContent
                text: "Content fits viewport"
            }

            ComboBox {
                id: scrollbarPolicy
                model: ["As needed", "Always on", "Always off"]
            }

            ScrollView {
                id: scrollTest

                ScrollBar.horizontal.policy: [
                    ScrollBar.AsNeeded,
                    ScrollBar.AlwaysOn,
                    ScrollBar.AlwaysOff
                ][scrollbarPolicy.currentIndex]

                ScrollBar.vertical.policy: ScrollBar.horizontal.policy
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true
                contentWidth: fitScrollContent.checked ? 100 : 800
                contentHeight: fitScrollContent.checked ? 100 : 600

                ScrollBar.horizontal.interactive:
                    horizontalInteractive.checked

                ScrollBar.vertical.interactive:
                    verticalInteractive.checked

                Rectangle {
                    width: scrollTest.contentWidth
                    height: scrollTest.contentHeight
                    color: scrollTest.palette.base
                    border.color: scrollTest.palette.mid

                    Grid {
                        anchors.fill: parent
                        columns: fitScrollContent.checked ? 1 : 8

                        Repeater {
                            model: fitScrollContent.checked ? 1 : 48

                            Rectangle {
                                required property int index
                                width: 100
                                height: 100
                                color: index % 2
                                    ? scrollTest.palette.base
                                    : scrollTest.palette.alternateBase

                                border.color: scrollTest.palette.mid

                                Label {
                                    anchors.centerIn: parent
                                    text: index + 1
                                }
                            }
                        }
                    }
                }
            }
        }
    }


    Dialog {
        id: testTableDialog
        title: "Table header rendering"
        width: 540
        height: 400
        modal: true
        standardButtons: Dialog.Close

        contentItem: ColumnLayout {
            CheckBox {
                id: singleSection
                text: "Single section"
            }

            GridLayout {
                columns: 2
                rowSpacing: 0
                columnSpacing: 0
                Layout.fillWidth: true
                Layout.fillHeight: true

                Item {
                    Layout.preferredWidth: verticalHeader.width
                    Layout.preferredHeight: horizontalHeader.height
                }

                HorizontalHeaderView {
                    id: horizontalHeader
                    syncView: headerTable
                    Layout.fillWidth: true
                    clip: true
                    resizableColumns: true
                }

                VerticalHeaderView {
                    id: verticalHeader
                    syncView: headerTable
                    Layout.fillHeight: true
                    clip: true
                    resizableRows: true
                }

                TableView {
                    id: headerTable
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    columnSpacing: 1
                    rowSpacing: 1

                    model: singleSection.checked
                        ? singleTableModel
                        : multiTableModel

                    delegate: Rectangle {
                        implicitWidth: 100
                        implicitHeight: 36
                        color: headerTable.palette.base

                        required property var display

                        Label {
                            anchors.centerIn: parent
                            text: parent.display
                        }
                    }
                }
            }
        }
    }

    TableModel {
        id: singleTableModel

        TableModelColumn { display: "a" }

        rows: [
            { a: "Single cell" }
        ]
    }

    TableModel {
        id: multiTableModel

        TableModelColumn { display: "a" }
        TableModelColumn { display: "b" }
        TableModelColumn { display: "c" }

        rows: [
            { a: "A1", b: "B1", c: "C1" },
            { a: "A2", b: "B2", c: "C2" },
            { a: "A3", b: "B3", c: "C3" },
            { a: "A4", b: "B4", c: "C4" }
        ]
    }


    Dialog {
        id: testSplitterDialog
        title: "Splitter geometry"
        width: 500
        height: 440
        modal: true
        standardButtons: Dialog.Close

        contentItem: ColumnLayout {
            spacing: 8

            Label {
                text: "Horizontal split — extended resize: "
                    + (HumanConfig.Settings.extendedResize ? "on" : "off")
            }

            SplitView {
                Layout.fillWidth: true
                Layout.fillHeight: true
                orientation: Qt.Horizontal

                Rectangle {
                    SplitView.preferredWidth: 200
                    SplitView.minimumWidth: 60
                    color: testSplitterDialog.palette.base

                    Label {
                        anchors.centerIn: parent
                        text: "Left"
                    }
                }

                Rectangle {
                    SplitView.fillWidth: true
                    SplitView.minimumWidth: 60
                    color: testSplitterDialog.palette.base

                    Label {
                        anchors.centerIn: parent
                        text: "Right"
                    }
                }
            }

            Label {
                text: "Vertical split"
            }

            SplitView {
                Layout.fillWidth: true
                Layout.fillHeight: true
                orientation: Qt.Vertical

                Rectangle {
                    SplitView.preferredHeight: 70
                    SplitView.minimumHeight: 30
                    color: testSplitterDialog.palette.base

                    Label {
                        anchors.centerIn: parent
                        text: "Top"
                    }
                }

                Rectangle {
                    SplitView.fillHeight: true
                    SplitView.minimumHeight: 30
                    color: testSplitterDialog.palette.base

                    Label {
                        anchors.centerIn: parent
                        text: "Bottom"
                    }
                }
            }
        }
    }


    Dialog {
        id: testTabsDialog
        title: "Notebook geometry"
        width: 500
        height: 380
        modal: true
        standardButtons: Dialog.Close

        contentItem: ColumnLayout {
            CheckBox {
                id: emptyTabs
                text: "Empty tab bars"
            }

            Label { text: "Header tabs" }

            ColumnLayout {
                spacing: 0
                Layout.fillWidth: true
                Layout.fillHeight: true

                TabBar {
                    id: headerTabs
                    position: TabBar.Header
                    Layout.fillWidth: true

                    Repeater {
                        model: emptyTabs.checked ? 0 : 3

                        TabButton {
                            required property int index
                            text: ["First", "Second", "Disabled"][index]
                            enabled: index !== 2
                        }
                    }
                }

                Frame {
                    Layout.fillWidth: true
                    Layout.fillHeight: true

                    Label {
                        anchors.centerIn: parent
                        text: "Selected tab: " + headerTabs.currentIndex
                    }
                }
            }

            Label { text: "Footer tabs" }

            ColumnLayout {
                spacing: 0
                Layout.fillWidth: true
                Layout.fillHeight: true

                Frame {
                    Layout.fillWidth: true
                    Layout.fillHeight: true

                    Label {
                        anchors.centerIn: parent
                        text: "Selected tab: " + footerTabs.currentIndex
                    }
                }

                TabBar {
                    id: footerTabs
                    position: TabBar.Footer
                    Layout.fillWidth: true

                    Repeater {
                        model: emptyTabs.checked ? 0 : 3

                        TabButton {
                            required property int index
                            text: ["First", "Second", "Disabled"][index]
                            enabled: index !== 2
                        }
                    }
                }
            }
        }
    }


    Dialog {
        id: testSliderDialog
        title: "Slider geometry"
        width: 480
        height: 360
        modal: true
        standardButtons: Dialog.Close

        contentItem: ColumnLayout {
            CheckBox {
                id: verticalSlider
                text: "Vertical orientation"
            }

            CheckBox {
                id: reverseSlider
                text: "Reversed range"
            }

            CheckBox {
                id: fixedSlider
                text: "Fixed range"
            }

            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true

                Slider {
                    id: geometrySlider
                    anchors.centerIn: parent

                    orientation: verticalSlider.checked
                        ? Qt.Vertical : Qt.Horizontal

                    width: verticalSlider.checked ? 48 : 300
                    height: verticalSlider.checked ? 160 : 48

                    from: fixedSlider.checked
                        ? 50 : (reverseSlider.checked ? 100 : 0)

                    to: fixedSlider.checked
                        ? 50 : (reverseSlider.checked ? 0 : 100)

                    stepSize: 10
                    value: 50
                }
            }

            Label {
                text: "Value: " + geometrySlider.value
            }

            Label {
                text: "Handle: "
                    + geometrySlider.handle.width
                    + " x "
                    + geometrySlider.handle.height
            }
        }
    }


    Dialog {
        id: testStatesDialog
        title: "Disabled text states"
        width: 480
        height: 640
        modal: true
        standardButtons: Dialog.Close

        contentItem: ColumnLayout {
            CheckBox {
                id: disableTestControls
                text: "Disable controls"
            }

            ColumnLayout {
                Layout.fillWidth: true
                enabled: !disableTestControls.checked

                RowLayout {
                    Label { text: "Integer" }

                    SpinBox {
                        from: -100
                        to: 100
                        value: 42
                    }

                    Label { text: "Decimal" }

                    DoubleSpinBox {
                        from: 0
                        to: 100
                        value: 12.5
                        decimals: 2
                    }
                }


                GroupBox {
                    title: "Disabled group title"
                    Layout.fillWidth: true

                    ColumnLayout {
                        anchors.fill: parent

                        RowLayout {
                            CheckBox {
                                text: "Check"
                                checked: true
                            }

                            RadioButton {
                                text: "Radio"
                                checked: true
                            }

                            Switch {
                                text: "Switch"
                                checked: true
                            }
                        }

                        RowLayout {
                            ComboBox {
                                Layout.fillWidth: true
                                editable: true
                                model: ["Editable option", "Second option"]
                            }

                            SearchField {
                                Layout.fillWidth: true
                                text: "Search value"
                            }
                        }
                    }
                }

                TextArea {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 70
                    text: "Multiline text state"
                }

                CheckDelegate {
                    Layout.fillWidth: true
                    text: "Check delegate"
                    checked: true
                }

                RadioDelegate {
                    Layout.fillWidth: true
                    text: "Radio delegate"
                    checked: true
                }

                ItemDelegate {
                    Layout.fillWidth: true
                    text: "Highlighted item delegate"
                    highlighted: true
                }

                SwipeDelegate {
                    Layout.fillWidth: true
                    text: "Highlighted swipe delegate"
                    highlighted: true
                }

                SwitchDelegate {
                    Layout.fillWidth: true
                    text: "Switch delegate"
                    checked: true
                }
            }

            Item { Layout.fillHeight: true }
        }
    }


    Dialog {
        id: testPrecisionDialog
        title: "Range and dial geometry"
        width: 480
        height: 560
        modal: true
        standardButtons: Dialog.Close

        contentItem: ColumnLayout {
            CheckBox {
                id: reverseDial
                text: "Reverse dial range"
            }

            Dial {
                id: tinyDial
                Layout.alignment: Qt.AlignHCenter
                from: reverseDial.checked ? 0.006 : 0.002
                to: reverseDial.checked ? 0.002 : 0.006
                stepSize: 0.001
                value: 0.004
            }

            Label {
                text: "Dial value: " + tinyDial.value.toFixed(4)
                    + " | position: " + tinyDial.position.toFixed(2)
            }

            CheckBox {
                id: mirrorRange
                text: "Mirror horizontal slider (RTL)"
            }

            Label { text: "Asymmetric padding — horizontal and vertical" }

            RangeSlider {
                id: horizontalRangeTest
                LayoutMirroring.enabled: mirrorRange.checked
                Layout.fillWidth: true
                Layout.preferredHeight: 40
                leftPadding: 45
                rightPadding: 8
                first.value: 0.0
                second.value: 1.0
            }

            RangeSlider {
                id: verticalRangeTest
                Layout.alignment: Qt.AlignHCenter
                Layout.preferredWidth: 48
                Layout.minimumHeight: 160
                Layout.preferredHeight: 200
                Layout.fillHeight: true
                orientation: Qt.Vertical
                topPadding: 8
                bottomPadding: 35
                first.value: 0.0
                second.value: 1.0
            }

            Label {
                text: "Vertical travel: " + Math.max(0,
                    verticalRangeTest.availableHeight
                    - verticalRangeTest.first.handle.height).toFixed(0)
                    + " px | Values: "
                    + verticalRangeTest.first.value.toFixed(2)
                    + " — "
                    + verticalRangeTest.second.value.toFixed(2)
            }
        }
    }


    Dialog {
        id: testComboDialog
        title: "Combo box geometry"
        width: 480
        height: 320
        modal: true
        standardButtons: Dialog.Close

        contentItem: ColumnLayout {
            CheckBox {
                id: longComboLabels
                text: "Replace model with longer labels"
            }

            CheckBox {
                id: largeComboFont
                text: "Larger font"
            }

            ComboBox {
                id: comboGeometry
                Layout.fillWidth: true
                font.pointSize: largeComboFont.checked ? 16 : 10
                model: longComboLabels.checked
                    ? ["Longer first option", "Longer second option"]
                    : ["First", "Second"]
            }

            ComboBox {
                Layout.fillWidth: true
                editable: true
                font.pointSize: comboGeometry.font.pointSize
                model: comboGeometry.model
            }

            Label {
                text: "Control width: " + comboGeometry.width.toFixed(0)
                    + " | Popup width: " + comboGeometry.popup.width.toFixed(0)
            }

            Item { Layout.fillHeight: true }
        }
    }


    Dialog {
        id: testFontDialog
        title: "Font compatibility"
        width: 540
        height: 400
        modal: true
        standardButtons: Dialog.Close

        readonly property real testSize: largeControlFont.checked ? 16 : 10

        contentItem: ColumnLayout {
            CheckBox {
                id: largeControlFont
                text: "Larger control fonts"
            }

            RowLayout {
                Button {
                    text: "Push button"
                    font.pointSize: testFontDialog.testSize
                    icon.name: "document-open"
                }

                ToolButton {
                    text: "Tool button"
                    flat: false
                    font.pointSize: testFontDialog.testSize
                }
            }

            RowLayout {
                DelayButton {
                    text: "Delay button"
                    font.pointSize: testFontDialog.testSize
                    delay: 1000
                }

                RoundButton {
                    text: "Round button"
                    font.pointSize: testFontDialog.testSize
                }
            }

            CheckBox {
                text: "Checkbox"
                checked: true
                font.pointSize: testFontDialog.testSize
            }

            RadioButton {
                text: "Radio button"
                checked: true
                font.pointSize: testFontDialog.testSize
            }

            Switch {
                text: "Switch"
                checked: true
                font.pointSize: testFontDialog.testSize
            }

            TabBar {
                Layout.fillWidth: true

                TabButton {
                    text: "Normal"
                    font.pointSize: 10
                }

                TabButton {
                    text: "Larger tab"
                    font.pointSize: testFontDialog.testSize
                }

                TabButton {
                    text: "Disabled"
                    enabled: false
                    font.pointSize: testFontDialog.testSize
                }
            }

            Item { Layout.fillHeight: true }
        }
    }


    Dialog {
        id: testNumericDialog
        title: "Numeric input compatibility"
        width: 440
        height: 300
        modal: true
        standardButtons: Dialog.Close

        contentItem: ColumnLayout {
            CheckBox { id: numericLarge; text: "Larger font" }
            CheckBox { id: numericWrap; text: "Wrap values" }

            SpinBox {
                id: integerProbe
                from: -123456
                to: 9
                value: 9
                wrap: numericWrap.checked
                font.pointSize: numericLarge.checked ? 16 : 10
            }

            DoubleSpinBox {
                id: decimalProbe
                from: -1234.50
                to: 9.75
                value: 9.75
                decimals: 2
                stepSize: 0.25
                wrap: numericWrap.checked
                font.pointSize: numericLarge.checked ? 16 : 10
            }

            Label {
                text: "Integer: " + integerProbe.value
                    + " | Decimal: " + decimalProbe.value.toFixed(2)
            }

            Item { Layout.fillHeight: true }
        }
    }

}
