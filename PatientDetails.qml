import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Dialog {
    id: dialog
    width: 700
    height: 650
    modal: true
    anchors.centerIn: Overlay.overlay
    property var patient: null
    property var apiClient: null
    signal createComplaintRequested(var patient)

    ListModel { id: complaintsModel }

    function refresh() {
        complaintsModel.clear()
        if (apiClient && patient) apiClient.fetchComplaints(patient.id)
    }

    function getStatusText(status) {
        if (status === "pending") return "На рассмотрении"
        if (status === "accepted") return "Принято"
        if (status === "rejected") return "Отклонено"
        return status || "На рассмотрении"
    }

    onOpened: refresh()

    background: Rectangle { color: MedStyle.background; radius: 20 }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 30
        spacing: 16
        Text {
            text: "Профиль пациента"
            font.pixelSize: 24
            font.bold: true
            color: MedStyle.textPrimary
        }

        Rectangle {
            Layout.fillWidth: true
            color: "#e3f2fd"
            radius: 12
            height: 80
            RowLayout {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 12
                Rectangle {
                    width: 48
                    height: 48
                    radius: 24
                    color: "white"
                    Text {
                        anchors.centerIn: parent
                        text: patient ? (patient.name[0] + patient.surname[0]) : ""
                        font.bold: true
                        color: MedStyle.primary
                    }
                }
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4
                    Text {
                        text: patient ? patient.fullName : ""
                        font.pixelSize: 18
                        font.bold: true
                        color: MedStyle.primaryDark
                    }
                    Text {
                        text: patient ? ("📞 " + patient.phone + "   •   📧 " + patient.email) : ""
                        font.pixelSize: 12
                        color: MedStyle.textSecondary
                    }
                }
                Item { Layout.fillWidth: true }
                MedButton {
                    text: "Создать жалобу"
                    color: MedStyle.success
                    onClicked: dialog.createComplaintRequested(patient)
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Text {
                text: "История жалоб"
                font.pixelSize: 18
                font.bold: true
                color: MedStyle.textPrimary
            }
            Item { Layout.fillWidth: true }
            Button {
                text: "Обновить"
                onClicked: refresh()
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "white"
            radius: 14
            border.color: "#e6edf2"
            ListView {
                anchors.fill: parent
                anchors.margins: 12
                clip: true
                spacing: 10
                model: complaintsModel
                delegate: Rectangle {
                    width: ListView.view.width
                    height: 70
                    radius: 12
                    color: "#f8f9fa"
                    border.color: "#eef2f5"
                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: 12
                        Rectangle {
                            width: 6
                            height: parent.height
                            radius: 3
                            color: status === "accepted" ? MedStyle.success : (status === "rejected" ? MedStyle.danger : "#FFB300")
                        }
                        ColumnLayout {
                            Layout.fillWidth: true
                            RowLayout {
                                Layout.fillWidth: true
                                Text {
                                    text: "Жалоба #" + id
                                    font.bold: true
                                    color: MedStyle.textPrimary
                                }
                                Item { Layout.fillWidth: true }
                                Text {
                                    text: getStatusText(status)
                                    color: MedStyle.textSecondary
                                    font.bold: true
                                }
                            }
                            Text {
                                text: comment || "(без комментария)"
                                color: MedStyle.textSecondary
                                font.pixelSize: 13
                                elide: Text.ElideRight
                            }
                        }
                    }
                }
            }
            Text {
                anchors.centerIn: parent
                visible: complaintsModel.count === 0
                text: "Жалоб пока нет"
                color: MedStyle.textSecondary
            }
        }
        MedButton {
            text: "Закрыть"
            Layout.alignment: Qt.AlignRight
            color: "#ecf0f1"
            textColor: MedStyle.textSecondary
            onClicked: dialog.close()
        }
    }

    Connections {
        target: apiClient
        function onComplaintsFetched(patientId, complaints) {
            if (!dialog.patient || patientId !== dialog.patient.id) return
            complaintsModel.clear()
            for (var i = 0; i < complaints.length; i++) {
                var rec = complaints[i]
                var comp = rec.complaint || {}
                complaintsModel.append({
                    id: rec.id || comp.id || 0,
                    status: rec.status || comp.status || "pending",
                    comment: comp.comment || ""
                })
            }
        }
    }
}
