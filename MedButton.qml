import QtQuick
import QtQuick.Controls

Button {
    id: control
    property color color: "#2196F3"
    property color textColor: "white"
    property int borderRadius: 12

    contentItem: Text {
        text: control.text
        font.bold: true
        color: control.textColor
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }

    background: Rectangle {
        implicitHeight: 45
        color: control.pressed ? Qt.darker(control.color, 1.2) : (control.hovered ? Qt.lighter(control.color, 1.1) : control.color)
        radius: control.borderRadius
    }
}

