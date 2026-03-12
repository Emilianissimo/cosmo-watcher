//
// Created by Emil Erofeevskiy on 11/03/26.
//

#ifndef COSMO_WATCHER_NETWORKMANAGER_H
#define COSMO_WATCHER_NETWORKMANAGER_H

#include <QNetworkReply>
#include <QString>

#include "../dto/ArticleDTO.h"
#include "../dto/JwstObservationDTO.h"

class NetworkManager final : public QObject {
    Q_OBJECT

public:

    explicit NetworkManager(QObject* parent = nullptr);
    ~NetworkManager() override = default;

    void setApiKey(const QString& key) { m_jwstApiKey = key; }

    void fetchArxivLatest();
    void fetchJwstLatestObservations();

signals:
    void arxivDataReady(const std::vector<ArticleDTO>& articles);
    void jwstDataReady(const std::vector<JwstObservationDTO>& observations);
    void errorOccurred(const QString& errorMessage);

private:
    QNetworkAccessManager m_manager;
    const QString m_arxivURL = "https://export.arxiv.org/api/";
    const QString m_jwstURL = "https://api.jwstapi.com/";
    QString m_jwstApiKey;
};

#endif //COSMO_WATCHER_NETWORKMANAGER_H
