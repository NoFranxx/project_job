import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ColumnLayout {
    spacing: 5
    property alias label: labelText.text
    property alias text: input.text
    property alias placeholder: input.placeholderText
    property alias inputMethodHints: input.inputMethodHints
    property alias validator: input.validator

    Label {
        id: labelText
        font.bold: true
        color: "#7f8c8d"
        font.pixelSize: 12
    }

    TextField {
        id: input
        Layout.fillWidth: true
        background: Rectangle {
            radius: 10
            border.color: input.activeFocus ? "#2196F3" : "#dcdde1"
            border.width: 1
        }
    }
}

