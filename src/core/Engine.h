//
// Created by Emil Erofeevskiy on 12/03/26.
//

#ifndef COSMOWATCHER_ENGINE_H
#define COSMOWATCHER_ENGINE_H
#include <QTimer>

#include "caching/CacheManager.h"
#include "dto/ArticleDTO.h"
#include "dto/JwstObservationDTO.h"
#include "network/NetworkManager.h"


class Engine final : public QObject {
    Q_OBJECT

public:
    explicit Engine(QObject* parent = nullptr);
    ~Engine() override = default;

    void start();
signals:
    void newArxivArticlesReady(const std::vector<ArticleDTO>& articles);
    void newJwstObservationsReady(const std::vector<JwstObservationDTO>& observations);

    void statusUpdated(const QString& statusMsg);
    void globalError(const QString& statusMsg);

private slots:
    void onHeartbeatTick();

private:
    NetworkManager m_network;
    CacheManager m_cache;
    QTimer m_heartbeatTimer;
    QDate m_lastFetchDateUTC;

    // 1 hour
    static constexpr int HEARTBEAT_INTERNAL_MS = 60 * 60 * 1000;
};


#endif //COSMOWATCHER_ENGINE_H
