#ifndef PATIENTLISTMODEL_H
#define PATIENTLISTMODEL_H

#include <QAbstractListModel>
#include <QList>
#include <QVariant>
#include "patient.h"
#include "storagemanager.h"

class PatientListModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)

public:
    enum PatientRoles {
        IdRole = Qt::UserRole + 1, NameRole, SurnameRole, BirthDateRole, PhoneRole, EmailRole, FullNameRole
    };

    explicit PatientListModel(QObject *parent = nullptr);
    ~PatientListModel() override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    int count() const { return m_patients.size(); }

    Q_INVOKABLE Patient* get(int index) const;
    Q_INVOKABLE void addPatient(const QString &name, const QString &surname, const QVariant &birthDate, 
                                 const QString &phone, const QString &email);
    Q_INVOKABLE void removePatient(int index);
    Q_INVOKABLE void updatePatient(int index, const QVariantMap &data);

signals:
    void countChanged();

private:
    void save();
    void load();
    QDate parseDate(const QVariant &dateVar) const;

    QList<Patient*> m_patients;
    StorageManager *m_storage;
    int m_nextId;
};

#endif // PATIENTLISTMODEL_H
