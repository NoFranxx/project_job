#include "apiclient.h"
#include <QNetworkRequest>
#include <QJsonArray>
#include <QUrlQuery>
#include <QDebug>

ApiClient::ApiClient(QObject *parent)
    : QObject(parent), m_network(new QNetworkAccessManager(this)), m_serverUrl("http://localhost:8080/api/complaints")
{
    connect(m_network, &QNetworkAccessManager::finished, this, &ApiClient::onReplyFinished);
}

void ApiClient::setServerUrl(const QString &u) { if (m_serverUrl != u) { m_serverUrl = u; emit serverUrlChanged(); } }

void ApiClient::sendComplaint(const QVariantMap &data)
{
    if (m_isBusy) return emit error("Запрос уже выполняется");
    m_isBusy = true; emit isBusyChanged();

    QNetworkRequest req((QUrl(m_serverUrl)));
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    auto *reply = m_network->post(req, QJsonDocument::fromVariant(data).toJson());
    reply->setProperty("type", "send");
}

void ApiClient::fetchComplaints(int patientId)
{
    if (m_isBusy) return emit error("Запрос уже выполняется");
    m_isBusy = true; emit isBusyChanged();

    QUrl url(m_serverUrl);
    if (patientId > 0) {
        QUrlQuery q; q.addQueryItem("patientId", QString::number(patientId));
        url.setQuery(q);
    }

    auto *reply = m_network->get(QNetworkRequest(url));
    reply->setProperty("type", "fetch");
    reply->setProperty("patientId", patientId);
}

void ApiClient::onReplyFinished(QNetworkReply *reply)
{
    m_isBusy = false; emit isBusyChanged();
    if (reply->error() != QNetworkReply::NoError) return handleError(reply);

    auto obj = QJsonDocument::fromJson(reply->readAll()).object();
    QString type = reply->property("type").toString();

    if (type == "fetch") handleFetchComplaintsResponse(obj, reply->property("patientId").toInt());
    else if (type == "send") handleSendComplaintResponse(obj);

    reply->deleteLater();
}

void ApiClient::handleSendComplaintResponse(const QJsonObject &obj) { emit complaintSent(obj); }

void ApiClient::handleFetchComplaintsResponse(const QJsonObject &obj, int patientId) {
    emit complaintsFetched(patientId, obj["complaints"].toArray().toVariantList());
}

void ApiClient::handleError(QNetworkReply *reply) {
    emit error(QString("Ошибка: %1").arg(reply->errorString()));
    reply->deleteLater();
}
