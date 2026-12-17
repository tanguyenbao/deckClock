import QtQuick

Rectangle {
    id: control
    property bool checked: false
    signal toggled(bool checked)

    implicitWidth: 44
    implicitHeight: 24
    radius: height / 2
    gradient: checked ? Theme.silverFill : Theme.cardFill
    border.color: checked ? "#e9ebef" : Theme.outline

    Rectangle {
        width: 18
        height: 18
        radius: 9
        y: 3
        x: control.checked ? control.width - width - 3 : 3
        color: control.checked ? Theme.ink : "#a9adb3"
        Behavior on x { NumberAnimation { duration: 150 } }
    }
    TapHandler { onTapped: control.toggled(!control.checked) }
}
