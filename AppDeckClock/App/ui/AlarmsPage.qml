import QtQuick
import QtQuick.Layouts

ColumnLayout {
    id: page
    required property var backend
    property int expandedIndex: 0
    readonly property int alarmLimit: 8
    readonly property var dayNames: ["M", "T", "W", "T", "F", "S", "S"]
    spacing: 8

    function twoDigits(value) { return String(value).padStart(2, "0") }

    Rectangle {
        Layout.fillWidth: true
        implicitHeight: 36
        radius: 8
        color: "#0d0e11"
        border.color: Theme.cardBorder
        AppText {
            anchors { fill: parent; leftMargin: 12; rightMargin: 12 }
            verticalAlignment: Text.AlignVCenter
            color: "#c5c6ca"
            text: page.backend.connected ? "Alarms are synced with the clock." : "Connect to the clock to edit alarms."
        }
    }

    ListView {
        Layout.fillWidth: true
        Layout.fillHeight: true
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        model: page.backend.alarms
        enabled: page.backend.connected
        delegate: Rectangle {
            id: alarm
            required property int index
            required property int hour
            required property int minute
            required property string label
            required property int days      // bit 0 = Sunday, as in the protocol
            required property bool active
            readonly property bool expanded: page.expandedIndex === index

            width: ListView.view.width
            height: expanded ? 122 : 76
            color: expanded ? "#17191e" : "transparent"

            function store(role, value) { page.backend.alarms.setProperty(index, role, value) }

            ColumnLayout {
                anchors { fill: parent; leftMargin: 10; rightMargin: 10; topMargin: 8; bottomMargin: 10 }
                spacing: 10

                RowLayout {
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 4
                        RowLayout {
                            spacing: 10
                            AppText { text: page.twoDigits(alarm.hour) + ":" + page.twoDigits(alarm.minute); font.pixelSize: 24; font.weight: Font.DemiBold; color: alarm.active ? Theme.text : "#8f9194" }
                            AppText { Layout.fillWidth: true; text: alarm.label; color: alarm.active ? "#c5c6ca" : "#8f9194" }
                        }
                        Row {
                            spacing: 4
                            Repeater {
                                model: page.dayNames
                                Rectangle {
                                    id: chip
                                    required property int index
                                    required property string modelData
                                    readonly property int bit: 1 << ((index + 1) % 7)
                                    readonly property bool selected: (alarm.days & bit) !== 0
                                    width: 20; height: 20; radius: 3
                                    color: selected ? "#d9dce2" : "#0c0d10"
                                    border.color: selected ? "#e9ebef" : Theme.cardBorder
                                    AppText { anchors.centerIn: parent; text: chip.modelData; font.pixelSize: 10; font.weight: Font.DemiBold; color: chip.selected ? Theme.ink : "#8f9194" }
                                    TapHandler { onTapped: alarm.store("days", alarm.days ^ chip.bit) }
                                }
                            }
                        }
                    }
                    AppSwitch { checked: alarm.active; onToggled: (value) => alarm.store("active", value) }
                }

                RowLayout {
                    visible: alarm.expanded
                    spacing: 6
                    AppField {
                        implicitWidth: 44
                        horizontalAlignment: TextInput.AlignHCenter
                        text: page.twoDigits(alarm.hour)
                        validator: IntValidator { bottom: 0; top: 23 }
                        onEditingFinished: alarm.store("hour", Number(text))
                    }
                    AppText { text: ":"; color: Theme.outline }
                    AppField {
                        implicitWidth: 44
                        horizontalAlignment: TextInput.AlignHCenter
                        text: page.twoDigits(alarm.minute)
                        validator: IntValidator { bottom: 0; top: 59 }
                        onEditingFinished: alarm.store("minute", Number(text))
                    }
                    AppField {
                        Layout.fillWidth: true
                        placeholderText: "Label"
                        maximumLength: 24
                        text: alarm.label
                        onTextEdited: alarm.store("label", text)
                    }
                    AppButton {
                        text: "Delete"
                        onClicked: {
                            const removed = alarm.index
                            page.expandedIndex = -1
                            page.backend.removeAlarm(removed)
                        }
                    }
                }
            }
            Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: "#4d44474a" }
            TapHandler { onTapped: page.expandedIndex = alarm.expanded ? -1 : alarm.index }
        }
    }

    RowLayout {
        AppText { Layout.fillWidth: true; text: page.backend.alarms.count + " / " + page.alarmLimit; color: "#8f9194"; font.weight: Font.DemiBold }
        AppButton {
            text: "Add alarm"
            silver: true
            radius: 12
            enabled: page.backend.connected && page.backend.alarms.count < page.alarmLimit
            onClicked: { page.backend.addAlarm(); page.expandedIndex = page.backend.alarms.count - 1 }
        }
    }
}
