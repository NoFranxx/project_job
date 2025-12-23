import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Dialog {
    id: dialog
    width: 460
    height: 580
    modal: true
    anchors.centerIn: Overlay.overlay
    property var patient: null
    signal accepted(var data)

    function reset() {
        if (patient) {
            n.text = patient.name;
            s.text = patient.surname; 
            b.text = Qt.formatDate(patient.birthDate, "yyyy-MM-dd");
            p.text = patient.phone;
            e.text = patient.email;
        } else {
            n.text = "";
            s.text = "";
            b.text = "";
            p.text = "";
            e.text = "";
        }
    }
    onOpened: reset()

    background: Rectangle { color: "white"; radius: 20 }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 30
        spacing: 20
        Text {
            text: patient ? "Профиль пациента" : "Новый пациент"
            font.pixelSize: 24
            font.bold: true
            color: MedStyle.textPrimary
        }
        
        GridLayout {
            columns: 1
            Layout.fillWidth: true
            rowSpacing: 15
            MedInput { id: n; label: "Имя"; placeholder: "Напр. Александр" }
            MedInput { id: s; label: "Фамилия"; placeholder: "Напр. Петров" }
            MedInput { id: b; label: "Дата рождения"; placeholder: "ГГГГ-ММ-ДД" }
            MedInput { id: p; label: "Телефон"; placeholder: "+7 (___) ___-__-__" }
            MedInput { id: e; label: "Email"; placeholder: "example@mail.com" }
        }

        Item { Layout.fillHeight: true }
        RowLayout {
            Layout.fillWidth: true
            spacing: 15
            MedButton {
                text: "Отмена"
                Layout.fillWidth: true
                color: "#ecf0f1"
                textColor: MedStyle.textSecondary
                onClicked: dialog.reject()
            }
            MedButton {
                text: patient ? "Сохранить" : "Создать"
                Layout.fillWidth: true
                enabled: n.text.trim() !== "" && s.text.trim() !== ""
                onClicked: {
                    dialog.accepted({
                        name: n.text,
                        surname: s.text,
                        birthDate: b.text,
                        phone: p.text,
                        email: e.text
                    });
                    dialog.accept();
                }
            }
        }
    }
}
