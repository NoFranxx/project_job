#ifndef PATIENT_H
#define PATIENT_H

#include <QObject>
#include <QString>
#include <QDate>

class Patient : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int id READ id WRITE setId NOTIFY idChanged)
    Q_PROPERTY(QString name READ name WRITE setName NOTIFY nameChanged)
    Q_PROPERTY(QString surname READ surname WRITE setSurname NOTIFY surnameChanged)
    Q_PROPERTY(QDate birthDate READ birthDate WRITE setBirthDate NOTIFY birthDateChanged)
    Q_PROPERTY(QString phone READ phone WRITE setPhone NOTIFY phoneChanged)
    Q_PROPERTY(QString email READ email WRITE setEmail NOTIFY emailChanged)
    Q_PROPERTY(QString fullName READ fullName NOTIFY nameChanged)

public:
    explicit Patient(QObject *parent = nullptr);
    Patient(int id, const QString &name, const QString &surname, 
            const QDate &birthDate, const QString &phone, const QString &email,
            QObject *parent = nullptr);

    int id() const { return m_id; }
    void setId(int id);

    QString name() const { return m_name; }
    void setName(const QString &name);

    QString surname() const { return m_surname; }
    void setSurname(const QString &surname);

    QDate birthDate() const { return m_birthDate; }
    void setBirthDate(const QDate &birthDate);

    QString phone() const { return m_phone; }
    void setPhone(const QString &phone);

    QString email() const { return m_email; }
    void setEmail(const QString &email);

    QString fullName() const;

signals:
    void idChanged();
    void nameChanged();
    void surnameChanged();
    void birthDateChanged();
    void phoneChanged();
    void emailChanged();

private:
    int m_id;
    QString m_name;
    QString m_surname;
    QDate m_birthDate;
    QString m_phone;
    QString m_email;
};

#endif // PATIENT_H

