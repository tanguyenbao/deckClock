import QtQuick
import QtQuick.Window
import QtQuick.Layouts

Window {
    id: window
    property int currentTab: 0
    property var backend: DemoBackend {}

    width: 460
    height: 700
    visible: true
    onClosing: (close) => {
        if (window.backend.closeToTray && window.backend.hasTray) {
            close.accepted = false
            window.hide()
        } else {
            Qt.quit()
        }
    }
    title: "DeckClock PC Link"
    flags: Qt.Window | Qt.FramelessWindowHint
    color: "transparent"

    Rectangle {
        id: shell
        anchors.fill: parent
        radius: 22
        gradient: Theme.windowFill
        border.color: Theme.cardBorder

        ColumnLayout {
            anchors { fill: parent; margins: 14; topMargin: 8 }
            spacing: 10

            Item {
                Layout.fillWidth: true
                implicitHeight: 34
                DragHandler { target: null; onActiveChanged: if (active) window.startSystemMove() }
                RowLayout {
                    anchors.fill: parent
                    spacing: 8
                    Rectangle { width: 8; height: 8; radius: 4; color: Theme.text }
                    AppText { Layout.fillWidth: true; text: window.title; font.pixelSize: 15; font.weight: Font.DemiBold }
                    AppText { text: "—"; color: Theme.muted; padding: 6; TapHandler { onTapped: window.showMinimized() } }
                    AppText { text: "×"; color: Theme.muted; font.pixelSize: 18; padding: 6; TapHandler { onTapped: window.close() } }
                }
            }

            Row {
                id: tabs
                Layout.fillWidth: true
                Repeater {
                    model: ["Link", "Shortcuts", "Alarms", "Settings"]
                    Rectangle {
                        id: tab
                        required property int index
                        required property string modelData
                        readonly property bool current: window.currentTab === index
                        width: tabs.width / 4
                        height: 36
                        topLeftRadius: index === 0 ? 8 : 0
                        bottomLeftRadius: index === 0 ? 8 : 0
                        topRightRadius: index === 3 ? 8 : 0
                        bottomRightRadius: index === 3 ? 8 : 0
                        gradient: current ? Theme.silverFill : Theme.darkFill
                        border.color: current ? "#e9ebef" : Theme.outline
                        AppText { anchors.centerIn: parent; text: tab.modelData; color: tab.current ? Theme.ink : Theme.text; font.weight: Font.DemiBold }
                        TapHandler { onTapped: window.currentTab = tab.index }
                    }
                }
            }

            StackLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                currentIndex: window.currentTab
                LinkPage { backend: window.backend; onHideRequested: window.backend.hasTray ? window.hide() : window.showMinimized() }
                ShortcutsPage { backend: window.backend }
                AlarmsPage { backend: window.backend }
                SettingsPage { backend: window.backend }
            }
        }
    }
}
