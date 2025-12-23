import QtQuick
import QtQuick.Layouts
import QtQuick.Controls

Rectangle {
    id: card
    property var patientData: null
    signal clicked()
    signal complaintRequested()
    signal editRequested()
    signal deleteRequested()

    width: parent.width - 10
    height: 100
    color: "white"
    radius: 15
    border.color: mouseArea.hovered ? "#2196F3" : "transparent"
    border.width: 1

    Rectangle {
        anchors.fill: parent
        z: -1
        color: "#10000000"
        radius: 15
        anchors.margins: -2
    }

    MouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: true
        onClicked: card.clicked()
    }

    RowLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 20

        Rectangle {
            width: 60
            height: 60
            radius: 30
            color: "#e3f2fd"
            Text {
                anchors.centerIn: parent
                text: patientData ? (patientData.name[0] + patientData.surname[0]) : ""
                color: "#2196F3"
                font.bold: true
                font.pixelSize: 20
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 5
            Text {
                text: patientData ? (patientData.name + " " + patientData.surname) : ""
                font.pixelSize: 18
                font.bold: true
                color: "#2c3e50"
            }
            RowLayout {
                spacing: 15
                Text {
                    text: "📞 " + (patientData ? patientData.phone : "")
                    font.pixelSize: 13
                    color: "#7f8c8d"
                }
                Text {
                    text: "📧 " + (patientData ? patientData.email : "")
                    font.pixelSize: 13
                    color: "#7f8c8d"
                }
            }
        }

        Item { Layout.fillWidth: true }

        RowLayout {
            spacing: 12
            MedButton {
                text: "Новая жалоба"
                color: "transparent"
                textColor: "#4CAF50"
                background: Rectangle {
                    radius: 10
                    border.color: "#4CAF50"
                    border.width: 1.5
                    color: "transparent"
                }
                onClicked: card.complaintRequested()
            }
            ToolButton {
                text: "✏️"
                onClicked: card.editRequested()
            }
            ToolButton {
                text: "🗑️"
                onClicked: card.deleteRequested()
            }
        }
    }
}
