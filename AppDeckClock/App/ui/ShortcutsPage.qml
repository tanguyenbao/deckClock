import QtQuick
import QtQuick.Layouts

ColumnLayout {
    id: page
    required property var backend
    spacing: 6

    component Note: AppText {
        Layout.fillWidth: true
        color: "#b2b9c5"
        font.pixelSize: 11
        wrapMode: Text.WordWrap
    }

    Note { text: "Shown on the clock's Quick Launch page. Tile 8 is the Alarm tile and cannot be changed." }

    ListView {
        Layout.fillWidth: true
        Layout.fillHeight: true
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        model: page.backend.shortcuts
        delegate: Item {
            id: tile
            required property int index
            required property string label
            required property string program
            required property string arguments
            width: ListView.view.width
            height: 68

            RowLayout {
                anchors.fill: parent
                spacing: 8
                Rectangle {
                    implicitWidth: 20; implicitHeight: 20; radius: 10
                    color: "#1b1b1f"; border.color: Theme.cardBorder
                    AppText { anchors.centerIn: parent; text: tile.index + 1; color: "#c5c6ca"; font.pixelSize: 10 }
                }
                Rectangle {
                    implicitWidth: 32; implicitHeight: 32; radius: 6
                    color: "#0d0e11"; border.color: Theme.cardBorder
                    AppText { anchors.centerIn: parent; text: tile.label ? tile.label.charAt(0) : "+"; color: "#c5c6ca"; font.pixelSize: 15 }
                }
                AppField {
                    implicitWidth: 76
                    placeholderText: "Label"
                    text: tile.label
                    onTextEdited: page.backend.shortcuts.setProperty(tile.index, "label", text)
                }
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4
                    RowLayout {
                        spacing: 4
                        AppField {
                            Layout.fillWidth: true
                            implicitHeight: 24
                            font.pixelSize: 11
                            placeholderText: "Program path..."
                            text: tile.program
                            onTextEdited: page.backend.shortcuts.setProperty(tile.index, "program", text)
                        }
                        AppButton { text: "..."; implicitWidth: 24; implicitHeight: 24; leftPadding: 0; rightPadding: 0; radius: 4; onClicked: page.backend.browseProgram(tile.index) }
                    }
                    AppField {
                        Layout.fillWidth: true
                        implicitHeight: 22
                        font.pixelSize: 10
                        placeholderText: "Arguments (optional)"
                        text: tile.arguments
                        onTextEdited: page.backend.shortcuts.setProperty(tile.index, "arguments", text)
                    }
                }
                AppButton { text: "▷"; implicitWidth: 28; implicitHeight: 28; leftPadding: 0; rightPadding: 0; radius: 14; enabled: tile.program !== ""; onClicked: page.backend.testShortcut(tile.index) }
            }
            Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: "#4d6f7681" }
        }
    }

    Note { text: "Icons are read from the programs and sent to the clock only when its Quick Launch page opens." }
    AppButton { text: "Save"; silver: true; radius: 6; implicitWidth: 72; Layout.alignment: Qt.AlignRight; onClicked: page.backend.saveShortcuts() }
}
