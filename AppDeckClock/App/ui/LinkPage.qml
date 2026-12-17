import QtQuick
import QtQuick.Layouts

ColumnLayout {
    id: page
    required property var backend
    signal hideRequested()
    spacing: 10

    component Label: AppText { color: Theme.muted }
    component ValueRow: RowLayout {
        property alias name: nameText.text
        property alias value: valueText.text
        Layout.fillWidth: true
        AppText { id: nameText; color: Theme.muted }
        AppText { // takes the rest of the row; a long value ends in "…"
            id: valueText
            font.weight: Font.Medium
            horizontalAlignment: Text.AlignRight
            Layout.fillWidth: true
            Layout.preferredWidth: 0
        }
    }

    Card {
        RowLayout {
            Label { text: "Transport"; Layout.fillWidth: true }
            AppCombo {
                implicitWidth: 144
                model: ["Wi-Fi", "BLE"]
                currentIndex: page.backend.transport
                onActivated: (index) => page.backend.transport = index
            }
        }
        RowLayout {
            spacing: 8
            Rectangle { width: 10; height: 10; radius: 5; color: page.backend.connected ? Theme.text : Theme.outline }
            AppText { Layout.fillWidth: true; text: page.backend.statusText; font.weight: Font.Medium }
        }
        RowLayout {
            visible: page.backend.transport === 0
            spacing: 8
            ColumnLayout {
                Layout.fillWidth: true
                Layout.preferredWidth: 3
                spacing: 4
                Label { text: "Board address (name or IP)" }
                AppField {
                    Layout.fillWidth: true
                    text: page.backend.address
                    onEditingFinished: page.backend.address = text
                }
            }
            ColumnLayout {
                Layout.fillWidth: true
                Layout.preferredWidth: 2
                spacing: 4
                Label { text: "Token" }
                AppField {
                    Layout.fillWidth: true
                    echoMode: TextInput.Password
                    placeholderText: "from the clock"
                    text: page.backend.token
                    onEditingFinished: page.backend.token = text
                }
            }
        }
        ColumnLayout {
            visible: page.backend.transport === 1
            spacing: 4
            Label { text: "Device" }
            RowLayout {
                AppCombo { Layout.fillWidth: true; model: page.backend.devices; onActivated: (index) => page.backend.deviceIndex = index }
                AppButton { text: "Scan"; radius: 16; onClicked: page.backend.scan() }
            }
        }
        RowLayout {
            Label { text: "Auto-connect"; Layout.fillWidth: true }
            AppSwitch { checked: page.backend.autoConnect; onToggled: (value) => page.backend.autoConnect = value }
        }
        RowLayout {
            spacing: 8
            AppButton { text: "Connect"; silver: true; radius: 16; Layout.fillWidth: true; Layout.preferredWidth: 1; onClicked: page.backend.connectBoard() }
            AppButton { text: "Disconnect"; radius: 16; Layout.fillWidth: true; Layout.preferredWidth: 1; onClicked: page.backend.disconnectBoard() }
        }
    }

    Card {
        AppText { text: "Bridge to the clock"; font.weight: Font.DemiBold }
        ValueRow { name: "Time"; value: page.backend.clockTime }
        ValueRow { name: "Now playing"; value: (page.backend.playing ? "▶  " : "❚❚  ") + page.backend.nowPlaying }
        Repeater {
            model: [
                { name: "CPU", percent: page.backend.cpu },
                { name: "GPU", percent: page.backend.gpu },
                { name: "RAM", percent: page.backend.ram },
                { name: "Storage", percent: page.backend.disk }
            ]
            ColumnLayout {
                id: meter
                required property var modelData
                spacing: 3
                ValueRow { name: meter.modelData.name; value: meter.modelData.percent < 0 ? "--" : meter.modelData.percent + "%" }
                ProgressLine { percent: meter.modelData.percent }
            }
        }
        Label { text: "Last sent " + page.backend.lastSent; font.pixelSize: 10 }
    }

    Rectangle {
        Layout.fillWidth: true
        Layout.fillHeight: true
        Layout.minimumHeight: 48
        radius: 16
        color: "#060709"
        border.color: Theme.cardBorder
        clip: true
        ListView {
            anchors { fill: parent; margins: 8; leftMargin: 11; rightMargin: 11 }
            model: page.backend.logLines
            clip: true
            onCountChanged: positionViewAtEnd()
            delegate: AppText {
                required property string modelData
                width: ListView.view.width
                text: modelData
                color: modelData.startsWith("RX") ? Theme.text : Theme.muted
                font.family: "Consolas"
                font.pixelSize: 11
            }
        }
    }

    AppButton { text: "Hide to tray"; radius: 16; Layout.fillWidth: true; onClicked: page.hideRequested() }
}
