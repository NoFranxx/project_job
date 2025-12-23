#include "patientlistmodel.h"
#include <QDebug>

PatientListModel::PatientListModel(QObject *parent)
    : QAbstractListModel(parent), m_storage(new StorageManager(this)), m_nextId(1)
{
    load();
}

PatientListModel::~PatientListModel() {
    qDeleteAll(m_patients);
}

int PatientListModel::rowCount(const QModelIndex &) const { return m_patients.size(); }

QVariant PatientListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_patients.size()) return {};
    Patient *p = m_patients.at(index.row());
    switch (role) {
        case IdRole: return p->id();
        case NameRole: return p->name();
        case SurnameRole: return p->surname();
        case BirthDateRole: return p->birthDate();
        case PhoneRole: return p->phone();
        case EmailRole: return p->email();
        case FullNameRole: return p->fullName();
        default: return {};
    }
}

QHash<int, QByteArray> PatientListModel::roleNames() const {
    return {
        {IdRole, "patientId"}, {NameRole, "name"}, {SurnameRole, "surname"},
        {BirthDateRole, "birthDate"}, {PhoneRole, "phone"}, {EmailRole, "email"}, {FullNameRole, "fullName"}
    };
}

Patient* PatientListModel::get(int index) const {
    return (index >= 0 && index < m_patients.size()) ? m_patients.at(index) : nullptr;
}

void PatientListModel::addPatient(const QString &n, const QString &s, const QVariant &d, const QString &p, const QString &e)
{
    beginInsertRows({}, m_patients.size(), m_patients.size());
    m_patients.append(new Patient(m_nextId++, n, s, parseDate(d), p, e, this));
    endInsertRows();
    emit countChanged();
    save();
}

void PatientListModel::removePatient(int index) {
    if (index < 0 || index >= m_patients.size()) return;
    beginRemoveRows({}, index, index);
    m_patients.takeAt(index)->deleteLater();
    endRemoveRows();
    emit countChanged();
    save();
}

void PatientListModel::updatePatient(int index, const QVariantMap &data) {
    Patient *p = get(index);
    if (!p) return;
    if (data.contains("name")) p->setName(data["name"].toString());
    if (data.contains("surname")) p->setSurname(data["surname"].toString());
    if (data.contains("phone")) p->setPhone(data["phone"].toString());
    if (data.contains("email")) p->setEmail(data["email"].toString());
    if (data.contains("birthDate")) p->setBirthDate(parseDate(data["birthDate"]));
    emit dataChanged(this->index(index), this->index(index));
    save();
}

void PatientListModel::save() { m_storage->savePatients(m_patients, m_nextId); }
void PatientListModel::load() { m_storage->loadPatients(m_patients, m_nextId, this); emit countChanged(); }

QDate PatientListModel::parseDate(const QVariant &v) const {
    if (v.canConvert<QDate>()) return v.toDate();
    QDate d = QDate::fromString(v.toString(), Qt::ISODate);
    return d.isValid() ? d : QDate::fromString(v.toString(), "yyyy-MM-dd");
}
