import QtQuick
import QtQuick.Layouts

Rectangle {
    id: card
    default property alias content: body.data
    property string title: ""

    Layout.fillWidth: true
    implicitHeight: body.implicitHeight + 24
    radius: 12
    gradient: Theme.cardFill
    border.color: Theme.cardBorder

    ColumnLayout {
        id: body
        anchors { fill: parent; margins: 12; leftMargin: 14; rightMargin: 14 }
        spacing: 8
        AppText {
            visible: card.title !== ""
            text: card.title
            color: Theme.muted
            font.pixelSize: 10
            font.weight: Font.DemiBold
            font.capitalization: Font.AllUppercase
            font.letterSpacing: 0.6
        }
    }
}
