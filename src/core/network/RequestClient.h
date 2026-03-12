//
// Created by Emil Erofeevskiy on 12/03/26.
//

#ifndef COSMOWATCHER_REQUESTCLIENT_H
#define COSMOWATCHER_REQUESTCLIENT_H
#include <QNetworkAccessManager>
#include <QObject>


class RequestClient final : public QObject {
    Q_OBJECT

public:
    explicit RequestClient(QNetworkAccessManager* manager, QObject* parent = nullptr);
    ~RequestClient() override = default;

    void setApiKey(const QString& key) { m_jwstApiKey = key; }

    void get(const QUrl& url);

signals:
    void onSuccess(const QByteArray& payload);
    void onError(const QString& errorMessage);

private:
    QNetworkAccessManager* m_manager;
    const QString m_jwstHOST = "api.jwstapi.com";

    QNetworkRequest buildRequest(const QUrl& url) const;
    QString m_jwstApiKey;
};


#endif //COSMOWATCHER_REQUESTCLIENT_H