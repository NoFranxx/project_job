#ifndef COMPLAINT_H
#define COMPLAINT_H

#include <QObject>
#include <QString>
#include <QDateTime>
#include <QJsonObject>

class Patient;

class Complaint : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int id READ id WRITE setId NOTIFY idChanged)
    Q_PROPERTY(int patientId READ patientId WRITE setPatientId NOTIFY patientIdChanged)
    Q_PROPERTY(QString comment READ comment WRITE setComment NOTIFY commentChanged)
    Q_PROPERTY(double temperature READ temperature WRITE setTemperature NOTIFY temperatureChanged)
    Q_PROPERTY(double weight READ weight WRITE setWeight NOTIFY weightChanged)
    Q_PROPERTY(double height READ height WRITE setHeight NOTIFY heightChanged)
    Q_PROPERTY(int bloodPressureSystolic READ bloodPressureSystolic WRITE setBloodPressureSystolic NOTIFY bloodPressureSystolicChanged)
    Q_PROPERTY(int bloodPressureDiastolic READ bloodPressureDiastolic WRITE setBloodPressureDiastolic NOTIFY bloodPressureDiastolicChanged)
    Q_PROPERTY(QDateTime createdAt READ createdAt WRITE setCreatedAt NOTIFY createdAtChanged)
    Q_PROPERTY(QString status READ status WRITE setStatus NOTIFY statusChanged)

public:
    explicit Complaint(QObject *parent = nullptr);
    Complaint(int patientId, QObject *parent = nullptr);

    int id() const { return m_id; }
    void setId(int id);

    int patientId() const { return m_patientId; }
    void setPatientId(int patientId);

    QString comment() const { return m_comment; }
    void setComment(const QString &comment);

    double temperature() const { return m_temperature; }
    void setTemperature(double temperature);

    double weight() const { return m_weight; }
    void setWeight(double weight);

    double height() const { return m_height; }
    void setHeight(double height);

    int bloodPressureSystolic() const { return m_bloodPressureSystolic; }
    void setBloodPressureSystolic(int systolic);

    int bloodPressureDiastolic() const { return m_bloodPressureDiastolic; }
    void setBloodPressureDiastolic(int diastolic);

    QDateTime createdAt() const { return m_createdAt; }
    void setCreatedAt(const QDateTime &createdAt);

    QString status() const { return m_status; }
    void setStatus(const QString &status);

    Q_INVOKABLE QJsonObject toJson() const;
    Q_INVOKABLE QJsonObject toJsonWithPatient(const Patient *patient) const;

signals:
    void idChanged();
    void patientIdChanged();
    void commentChanged();
    void temperatureChanged();
    void weightChanged();
    void heightChanged();
    void bloodPressureSystolicChanged();
    void bloodPressureDiastolicChanged();
    void createdAtChanged();
    void statusChanged();

private:
    int m_id;
    int m_patientId;
    QString m_comment;
    double m_temperature;
    double m_weight;
    double m_height;
    int m_bloodPressureSystolic;
    int m_bloodPressureDiastolic;
    QDateTime m_createdAt;
    QString m_status;
};

#endif // COMPLAINT_H

