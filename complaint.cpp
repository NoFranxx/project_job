#include "complaint.h"
#include "patient.h"
#include <QJsonObject>
#include <QJsonDocument>

Complaint::Complaint(QObject *parent)
    : QObject(parent)
    , m_id(0)
    , m_patientId(0)
    , m_comment("")
    , m_temperature(0.0)
    , m_weight(0.0)
    , m_height(0.0)
    , m_bloodPressureSystolic(0)
    , m_bloodPressureDiastolic(0)
    , m_createdAt(QDateTime::currentDateTime())
    , m_status("pending")
{
}

Complaint::Complaint(int patientId, QObject *parent)
    : QObject(parent)
    , m_id(0)
    , m_patientId(patientId)
    , m_comment("")
    , m_temperature(0.0)
    , m_weight(0.0)
    , m_height(0.0)
    , m_bloodPressureSystolic(0)
    , m_bloodPressureDiastolic(0)
    , m_createdAt(QDateTime::currentDateTime())
    , m_status("pending")
{
}

void Complaint::setId(int id)
{
    if (m_id != id) {
        m_id = id;
        emit idChanged();
    }
}

void Complaint::setPatientId(int patientId)
{
    if (m_patientId != patientId) {
        m_patientId = patientId;
        emit patientIdChanged();
    }
}

void Complaint::setComment(const QString &comment)
{
    if (m_comment != comment) {
        m_comment = comment;
        emit commentChanged();
    }
}

void Complaint::setTemperature(double temperature)
{
    if (qAbs(m_temperature - temperature) > 0.01) {
        m_temperature = temperature;
        emit temperatureChanged();
    }
}

void Complaint::setWeight(double weight)
{
    if (qAbs(m_weight - weight) > 0.01) {
        m_weight = weight;
        emit weightChanged();
    }
}

void Complaint::setHeight(double height)
{
    if (qAbs(m_height - height) > 0.01) {
        m_height = height;
        emit heightChanged();
    }
}

void Complaint::setBloodPressureSystolic(int systolic)
{
    if (m_bloodPressureSystolic != systolic) {
        m_bloodPressureSystolic = systolic;
        emit bloodPressureSystolicChanged();
    }
}

void Complaint::setBloodPressureDiastolic(int diastolic)
{
    if (m_bloodPressureDiastolic != diastolic) {
        m_bloodPressureDiastolic = diastolic;
        emit bloodPressureDiastolicChanged();
    }
}

void Complaint::setCreatedAt(const QDateTime &createdAt)
{
    if (m_createdAt != createdAt) {
        m_createdAt = createdAt;
        emit createdAtChanged();
    }
}

void Complaint::setStatus(const QString &status)
{
    if (m_status != status) {
        m_status = status;
        emit statusChanged();
    }
}

QJsonObject Complaint::toJson() const
{
    QJsonObject obj;
    obj["id"] = m_id;
    obj["patientId"] = m_patientId;
    obj["comment"] = m_comment;
    obj["temperature"] = m_temperature;
    obj["weight"] = m_weight;
    obj["height"] = m_height;
    obj["bloodPressureSystolic"] = m_bloodPressureSystolic;
    obj["bloodPressureDiastolic"] = m_bloodPressureDiastolic;
    obj["createdAt"] = m_createdAt.toString(Qt::ISODate);
    obj["status"] = m_status;
    return obj;
}

QJsonObject Complaint::toJsonWithPatient(const Patient *patient) const
{
    QJsonObject obj = toJson();
    
    if (patient) {
        QJsonObject patientObj;
        patientObj["id"] = patient->id();
        patientObj["name"] = patient->name();
        patientObj["surname"] = patient->surname();
        patientObj["birthDate"] = patient->birthDate().toString(Qt::ISODate);
        patientObj["phone"] = patient->phone();
        patientObj["email"] = patient->email();
        obj["patient"] = patientObj;
    }
    
    return obj;
}

