#ifndef APICLIENT_H
#define APICLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonObject>
#include <QJsonDocument>
#include <QVariantList>
#include <QVariantMap>
#include <QUrl>

class ApiClient : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString serverUrl READ serverUrl WRITE setServerUrl NOTIFY serverUrlChanged)
    Q_PROPERTY(bool isBusy READ isBusy NOTIFY isBusyChanged)

public:
    explicit ApiClient(QObject *parent = nullptr);

    QString serverUrl() const { return m_serverUrl; }
    void setServerUrl(const QString &url);
    bool isBusy() const { return m_isBusy; }

    Q_INVOKABLE void sendComplaint(const QVariantMap &data);
    Q_INVOKABLE void fetchComplaints(int patientId = -1);

signals:
    void serverUrlChanged();
    void isBusyChanged();
    void complaintSent(const QJsonObject &response);
    void complaintsFetched(int patientId, const QVariantList &complaints);
    void error(const QString &msg);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    void handleSendComplaintResponse(const QJsonObject &obj);
    void handleFetchComplaintsResponse(const QJsonObject &obj, int patientId);
    void handleError(QNetworkReply *reply);

    QNetworkAccessManager *m_network;
    QString m_serverUrl;
    bool m_isBusy = false;
};

#endif // APICLIENT_H
