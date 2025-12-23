import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Dialog {
    id: dialog
    width: 600
    height: 720
    modal: true
    anchors.centerIn: Overlay.overlay
    property var patient: null
    property var apiClient: null
    signal complaintSent()

    background: Rectangle { color: "#fdfdfd"; radius: 20 }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 30
        spacing: 20
        Text {
            text: "Новое обращение"
            font.pixelSize: 24
            font.bold: true
            color: MedStyle.textPrimary
        }

        Rectangle {
            Layout.fillWidth: true
            height: 70
            color: "#e3f2fd"
            radius: 12
            Text {
                anchors.centerIn: parent
                text: "👤 Пациент: " + (patient ? patient.fullName : "")
                font.pixelSize: 18
                font.bold: true
                color: MedStyle.primaryDark
            }
        }

        ColumnLayout {
            spacing: 8
            Layout.fillWidth: true
            Label { text: "Описание жалоб"; font.bold: true; color: MedStyle.textPrimary }
            TextArea {
                id: comm
                Layout.fillWidth: true
                Layout.preferredHeight: 140
                wrapMode: TextArea.Wrap
                background: Rectangle { radius: 10; border.color: "#dcdde1" }
            }
        }

        GridLayout {
            columns: 2
            Layout.fillWidth: true
            columnSpacing: 20
            rowSpacing: 15
            HealthIndicator {
                id: t
                title: "Температура"
                icon: "🌡️"
                themeColor: "#c62828"
                bgColor: "#fff5f5"
                placeholder: "36,6"
                validator: DoubleValidator { bottom: 35; top: 42 }
            }
            HealthIndicator {
                id: w
                title: "Вес (кг)"
                icon: "⚖️"
                themeColor: "#33691e"
                bgColor: "#f1f8e9"
                placeholder: "75"
                validator: IntValidator { bottom: 1; top: 300 }
            }
            HealthIndicator {
                id: h
                title: "Рост (см)"
                icon: "📏"
                themeColor: "#6a1b9a"
                bgColor: "#f3e5f5"
                placeholder: "175"
                validator: IntValidator { bottom: 50; top: 250 }
            }
            
            Rectangle {
                Layout.fillWidth: true
                height: 90
                color: "#e8f5e9"
                radius: 12
                border.color: "#c8e6c9"
                ColumnLayout {
                    anchors.centerIn: parent
                    spacing: 5
                    Text { text: "💓 Давление"; color: "#2e7d32"; font.bold: true; font.pixelSize: 12 }
                    RowLayout {
                        spacing: 8
                        TextField {
                            id: sys
                            placeholderText: "120"
                            implicitWidth: 60
                            font.bold: true
                            horizontalAlignment: TextInput.AlignHCenter
                            background: Item {}
                        }
                        Text { text: "/"; font.bold: true; color: "#2e7d32" }
                        TextField {
                            id: dia
                            placeholderText: "80"
                            implicitWidth: 60
                            font.bold: true
                            horizontalAlignment: TextInput.AlignHCenter
                            background: Item {}
                        }
                    }
                }
            }
        }

        Item { Layout.fillHeight: true }
        MedButton {
            text: apiClient && apiClient.isBusy ? "Отправка..." : "Зарегистрировать"
            Layout.fillWidth: true
            color: MedStyle.success
            onClicked: {
                if (!patient) return;
                var data = {
                    patient: { id: patient.id, name: patient.name, surname: patient.surname, phone: patient.phone, email: patient.email },
                    complaint: { 
                        patientId: patient.id, comment: comm.text,
                        temperature: parseFloat(t.value.replace(",", ".")), weight: parseInt(w.value),
                        height: parseInt(h.value), systolic: parseInt(sys.text), diastolic: parseInt(dia.text)
                    }
                };
                apiClient.sendComplaint(data);
            }
        }
    }

    Connections {
        target: apiClient
        function onComplaintSent() { dialog.complaintSent(); dialog.accept(); }
        function onError(m) { errorDlg.text = m; errorDlg.open(); }
    }

    Dialog {
        id: errorDlg
        width: 400
        height: 200
        modal: true
        anchors.centerIn: Overlay.overlay
        property string text: ""
        background: Rectangle { color: "white"; radius: 15 }
        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 25
            Text { text: errorDlg.text; Layout.fillWidth: true; wrapMode: Text.Wrap; color: "#c62828" }
            Item { Layout.fillHeight: true }
            Button { text: "Закрыть"; Layout.alignment: Qt.AlignRight; onClicked: errorDlg.close() }
        }
    }
}
