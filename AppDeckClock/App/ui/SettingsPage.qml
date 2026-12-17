import QtQuick
import QtQuick.Layouts

ColumnLayout {
    id: page
    required property var backend
    spacing: 12

    component Divider: Rectangle { Layout.fillWidth: true; implicitHeight: 1; color: "#4d44474a" }

    Card {
        title: "Startup"
        SettingRow { title: "Start with Windows"; detail: "Launch DeckClock PC Link when you sign in"; checked: page.backend.startWithWindows; onToggled: (value) => page.backend.startWithWindows = value }
        Divider {}
        SettingRow { title: "Start minimized to tray"; detail: "Do not open the window at startup"; checked: page.backend.startMinimized; onToggled: (value) => page.backend.startMinimized = value }
    }
    Card {
        title: "Clock board"
        SettingRow { title: "Keep board screen on"; detail: "Stop the board from dimming or sleeping its screen"; checked: page.backend.keepScreenOn; onToggled: (value) => page.backend.keepScreenOn = value }
        Divider {}
        RowLayout {
            spacing: 12
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 0
                AppText { Layout.fillWidth: true; text: "Update firmware"; font.pixelSize: 14; font.weight: Font.Medium }
                AppText { Layout.fillWidth: true; text: "Send Firmware.bin to the clock over Wi-Fi"; color: "#c5c6ca" }
            }
            AppButton {
                text: "Choose file..."
                enabled: page.backend.connected && page.backend.transport === 0
                onClicked: page.backend.chooseFirmware()
            }
        }
        ProgressLine { visible: page.backend.uploadPercent >= 0; implicitHeight: 4; percent: page.backend.uploadPercent }
        AppText { visible: page.backend.uploadPercent >= 0; text: "Uploading " + page.backend.uploadPercent + "%"; color: "#c5c6ca" }
    }
    Card {
        title: "Background"
        SettingRow { title: "Close button hides to tray"; detail: "Keep running in the background and keep the link alive"; checked: page.backend.closeToTray; onToggled: (value) => page.backend.closeToTray = value }
        Divider {}
        SettingRow { title: "Send PC time"; detail: "Push the PC clock to the board"; checked: page.backend.sendPcTime; onToggled: (value) => page.backend.sendPcTime = value }
    }
    Card {
        AppText { text: "DeckClock PC Link  ·  Version 0.2  ·  Quit from the tray menu"; color: "#c5c6ca" }
    }
    Item { Layout.fillHeight: true }
}
