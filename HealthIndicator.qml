import QtQuick
import QtQuick.Layouts
import QtQuick.Controls

Rectangle {
    id: root
    property string title: ""
    property string icon: ""
    property color themeColor: "#2196F3"
    property color bgColor: "#e3f2fd"
    property alias value: input.text
    property string placeholder: ""
    property var validator: null

    Layout.fillWidth: true
    height: 90
    color: bgColor
    radius: 12
    border.color: Qt.lighter(themeColor, 1.2)
    
    ColumnLayout {
        anchors.centerIn: parent
        spacing: 5
        Text {
            text: icon + " " + title
            color: themeColor
            font.bold: true
            font.pixelSize: 12
        }
        TextField {
            id: input
            placeholderText: root.placeholder
            horizontalAlignment: TextInput.AlignHCenter
            leftPadding: 10
            rightPadding: 10
            topPadding: 6
            bottomPadding: 6
            font.pixelSize: 18
            font.bold: true
            color: themeColor
            validator: root.validator
            background: Rectangle {
                radius: 10
                color: Qt.rgba(1, 1, 1, 0.65)
                border.color: Qt.rgba(themeColor.r, themeColor.g, themeColor.b, 0.2)
                border.width: 1
            }
        }
    }
}
