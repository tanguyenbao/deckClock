import QtQuick
import QtQuick.Layouts

Rectangle {
    id: line
    property real percent: 0

    Layout.fillWidth: true
    implicitHeight: 8
    radius: height / 2
    color: "#07080a"
    border.color: Theme.cardBorder

    Rectangle {
        x: 1
        y: 1
        height: line.height - 2
        width: (line.width - 2) * Math.max(0, Math.min(100, line.percent)) / 100
        radius: height / 2
        color: "#d9dce2"
    }
}
