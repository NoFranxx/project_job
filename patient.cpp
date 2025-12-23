#include "patient.h"

Patient::Patient(QObject *parent)
    : QObject(parent)
    , m_id(0)
    , m_name("")
    , m_surname("")
    , m_birthDate(QDate::currentDate())
    , m_phone("")
    , m_email("")
{
}

Patient::Patient(int id, const QString &name, const QString &surname,
                 const QDate &birthDate, const QString &phone, const QString &email,
                 QObject *parent)
    : QObject(parent)
    , m_id(id)
    , m_name(name)
    , m_surname(surname)
    , m_birthDate(birthDate)
    , m_phone(phone)
    , m_email(email)
{
}

void Patient::setId(int id)
{
    if (m_id != id) {
        m_id = id;
        emit idChanged();
    }
}

void Patient::setName(const QString &name)
{
    if (m_name != name) {
        m_name = name;
        emit nameChanged();
    }
}

void Patient::setSurname(const QString &surname)
{
    if (m_surname != surname) {
        m_surname = surname;
        emit surnameChanged();
    }
}

void Patient::setBirthDate(const QDate &birthDate)
{
    if (m_birthDate != birthDate) {
        m_birthDate = birthDate;
        emit birthDateChanged();
    }
}

void Patient::setPhone(const QString &phone)
{
    if (m_phone != phone) {
        m_phone = phone;
        emit phoneChanged();
    }
}

void Patient::setEmail(const QString &email)
{
    if (m_email != email) {
        m_email = email;
        emit emailChanged();
    }
}

QString Patient::fullName() const
{
    return QString("%1 %2").arg(m_name, m_surname);
}

