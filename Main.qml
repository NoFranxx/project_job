import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: window
    width: 1000
    height: 750
    visible: true
    title: "MedControl — Управление данными пациентов"
    color: MedStyle.background

    PatientListModel { id: patientListModel }
    ApiClient {
        id: api
        serverUrl: "http://localhost:8080/api/complaints"
    }

    PatientForm {
        id: patientForm
        onAccepted: function(data) {
            if (patientForm.patient) patientListModel.updatePatient(patientListView.currentIndex, data);
            else patientListModel.addPatient(data.name, data.surname, data.birthDate, data.phone, data.email);
        }
    }

    ComplaintForm {
        id: complaintForm
        apiClient: api
        onComplaintSent: {
            messageDialog.text = "Жалоба успешно отправлена! Ожидайте ответа от врача.";
            messageDialog.open();
            if (details.visible && details.patient) api.fetchComplaints(details.patient.id);
        }
    }

    PatientDetails {
        id: details
        apiClient: api
        onCreateComplaintRequested: function(p) {
            complaintForm.patient = p;
            complaintForm.open();
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: MedStyle.padding
        spacing: 25

        RowLayout {
            Layout.fillWidth: true
            ColumnLayout {
                spacing: 2
                Text {
                    text: "База пациентов"
                    font.pixelSize: 28
                    font.bold: true
                    color: MedStyle.textPrimary
                }
                Text {
                    text: "Всего в системе: " + patientListModel.count
                    font.pixelSize: 14
                    color: MedStyle.textSecondary
                }
            }
            Item { Layout.fillWidth: true }
            MedButton {
                text: "+ Добавить пациента"
                onClicked: {
                    patientForm.patient = null;
                    patientForm.open();
                }
            }
        }

        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            ListView {
                id: patientListView
                model: patientListModel
                spacing: 15
                delegate: PatientCard {
                    patientData: model
                    onClicked: {
                        patientListView.currentIndex = index;
                        details.patient = patientListModel.get(index);
                        details.open();
                    }
                    onComplaintRequested: {
                        complaintForm.patient = patientListModel.get(index);
                        complaintForm.open();
                    }
                    onEditRequested: {
                        patientForm.patient = patientListModel.get(index);
                        patientForm.open();
                    }
                    onDeleteRequested: patientListModel.removePatient(index)
                }
            }
        }
    }

    Dialog {
        id: messageDialog
        width: 400
        height: 180
        modal: true
        anchors.centerIn: Overlay.overlay
        property string text: ""
        background: Rectangle { color: "white"; radius: 15 }
        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 25
            Text {
                text: "Уведомление"
                font.bold: true
                color: MedStyle.textPrimary
            }
            Text {
                text: messageDialog.text
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                color: MedStyle.textPrimary
            }
            Item { Layout.fillHeight: true }
            Button {
                text: "Понятно"
                Layout.alignment: Qt.AlignRight
                onClicked: messageDialog.close()
            }
        }
    }
}
