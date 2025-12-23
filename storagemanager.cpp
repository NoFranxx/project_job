#include "storagemanager.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDebug>

StorageManager::StorageManager(QObject *parent) : QObject(parent) {}

bool StorageManager::savePatients(const QList<Patient*> &patients, int nextId, const QString &filename)
{
    QJsonArray array;
    for (const auto *p : patients) array.append(patientToJson(p));

    QJsonObject root;
    root["patients"] = array;
    root["nextId"] = nextId;

    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) return false;
    
    file.write(QJsonDocument(root).toJson());
    return true;
}

bool StorageManager::loadPatients(QList<Patient*> &patients, int &nextId, QObject *parent, const QString &filename)
{
    QFile file(filename);
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) return false;

    auto doc = QJsonDocument::fromJson(file.readAll());
    if (doc.isNull()) return false;

    QJsonObject root = doc.object();
    nextId = root["nextId"].toInt(1);
    
    QJsonArray array = root["patients"].toArray();
    for (const auto &val : array) {
        patients.append(jsonToPatient(val.toObject(), parent));
    }
    return true;
}

QJsonObject StorageManager::patientToJson(const Patient *p) const {
    return {
        {"id", p->id()}, {"name", p->name()}, {"surname", p->surname()},
        {"birthDate", p->birthDate().toString(Qt::ISODate)},
        {"phone", p->phone()}, {"email", p->email()}
    };
}

Patient* StorageManager::jsonToPatient(const QJsonObject &obj, QObject *parent) const {
    return new Patient(
        obj["id"].toInt(), obj["name"].toString(), obj["surname"].toString(),
        QDate::fromString(obj["birthDate"].toString(), Qt::ISODate),
        obj["phone"].toString(), obj["email"].toString(), parent
    );
}

