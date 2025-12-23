#ifndef STORAGEMANAGER_H
#define STORAGEMANAGER_H

#include <QObject>
#include <QString>
#include <QList>
#include "patient.h"

class StorageManager : public QObject
{
    Q_OBJECT
public:
    explicit StorageManager(QObject *parent = nullptr);

    bool savePatients(const QList<Patient*> &patients, int nextId, const QString &filename = "patients.json");
    bool loadPatients(QList<Patient*> &patients, int &nextId, QObject *modelParent, const QString &filename = "patients.json");

private:
    QJsonObject patientToJson(const Patient *patient) const;
    Patient* jsonToPatient(const QJsonObject &obj, QObject *parent) const;
};

#endif // STORAGEMANAGER_H

