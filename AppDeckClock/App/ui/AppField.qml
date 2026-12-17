import QtQuick
import QtQuick.Controls.Basic

TextField {
    id: control
    implicitHeight: 32
    leftPadding: 8
    rightPadding: 8
    color: Theme.text
    placeholderTextColor: Theme.outline
    font.family: Theme.fontFamily
    font.pixelSize: 12
    selectByMouse: true
    Component.onCompleted: cursorPosition = 0   // long paths show their start
    background: Rectangle {
        radius: 6
        color: Theme.field
        border.color: control.activeFocus ? "#e9ebef" : Theme.cardBorder
    }
}
