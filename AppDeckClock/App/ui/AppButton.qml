import QtQuick
import QtQuick.Controls.Basic

Button {
    id: control
    property bool silver: false
    property int radius: 8

    implicitHeight: 32
    leftPadding: 12
    rightPadding: 12
    scale: down ? 0.98 : 1
    opacity: enabled ? 1 : 0.4

    contentItem: AppText {
        text: control.text
        color: control.silver ? Theme.ink : Theme.text
        font.weight: Font.DemiBold
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }
    background: Rectangle {
        radius: control.radius
        gradient: control.silver ? Theme.silverFill : Theme.darkFill
        border.color: control.silver || control.hovered ? "#e9ebef" : Theme.outline
    }
}
