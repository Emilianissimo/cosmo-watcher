//
// Created by Emil Erofeevskiy on 12/03/26.
//

#include "RequestClient.h"

#include <QNetworkReply>

RequestClient::RequestClient(QNetworkAccessManager* manager, QObject* parent)
    : QObject(parent), m_manager(manager) {
    Q_ASSERT_X(m_manager != nullptr, "RequestClient", "Manager manager must not be nullptr");
}

QNetworkRequest RequestClient::buildRequest(const QUrl& url) const
{
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "CosmoWatcher/1.0 (Contact: emilerofeevskiy.com)");
    request.setAttribute(QNetworkRequest::Http2AllowedAttribute, false);
    request.setRawHeader("Accept", "application/xml, application/json, */*");

    if (url.host() == m_jwstHOST)
    {
        if (const QString apiKey = qEnvironmentVariable("JWST_API_KEY"); !apiKey.isEmpty())
        {
            request.setRawHeader("X-API-KEY", apiKey.toUtf8());
        } else {
            qWarning() << "CRITICAL: JWST_API_KEY environment variable is not set!";
        }
    }
    return request;
}

void RequestClient::get(const QUrl& url) {
    const QNetworkRequest request = buildRequest(url);
    QNetworkReply* reply = m_manager->get(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError) {
            emit onError(QString("Network error: %1").arg(reply->errorString()));
            return;
        }

        if (int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt(); statusCode < 300) {
            emit onSuccess(reply->readAll());
        } else {
            emit onError(QString("HTTP Error: %1. URL: %2")
                .arg(statusCode)
                .arg(reply->url().toString()));
        }
    });
}
