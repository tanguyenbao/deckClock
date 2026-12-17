import QtQuick
import QtQuick.Layouts

RowLayout {
    id: row
    property string title
    property string detail
    property bool checked: false
    signal toggled(bool checked)

    Layout.fillWidth: true
    spacing: 12

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 0
        AppText { Layout.fillWidth: true; text: row.title; font.pixelSize: 14; font.weight: Font.Medium }
        AppText { Layout.fillWidth: true; text: row.detail; color: "#c5c6ca" }
    }
    AppSwitch {
        checked: row.checked
        onToggled: (value) => row.toggled(value)
    }
}
