import QtQuick
import QtQuick.Controls.Basic

ComboBox {
    id: control
    implicitHeight: 32
    font.family: Theme.fontFamily
    font.pixelSize: 12

    contentItem: AppText {
        leftPadding: 10
        rightPadding: 24
        text: control.displayText
        verticalAlignment: Text.AlignVCenter
    }
    indicator: AppText {
        x: control.width - width - 10
        anchors.verticalCenter: parent.verticalCenter
        text: "⌄"
        color: Theme.muted
    }
    background: Rectangle {
        radius: 8
        color: Theme.field
        border.color: control.activeFocus ? "#e9ebef" : Theme.cardBorder
    }
    delegate: ItemDelegate {
        id: entry
        required property string modelData
        required property int index
        width: control.width
        height: 30
        highlighted: control.highlightedIndex === index
        contentItem: AppText { text: entry.modelData; verticalAlignment: Text.AlignVCenter }
        background: Rectangle { color: entry.highlighted ? "#2a2d33" : "transparent" }
    }
    popup.background: Rectangle { color: "#15171b"; border.color: Theme.outline; radius: 8 }
}
