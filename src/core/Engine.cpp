//
// Created by Emil Erofeevskiy on 12/03/26.
//

#include "Engine.h"

Engine::Engine(QObject* parent) : QObject(parent) {
    m_heartbeatTimer.setInterval(HEARTBEAT_INTERNAL_MS);
    connect(&m_heartbeatTimer, &QTimer::timeout, this, &Engine::onHeartbeatTick);

    connect(&m_network, &NetworkManager::arxivDataReady, this, [this] (const std::vector<ArticleDTO>& fetched) {
        const auto newArticles = m_cache.filterNewArticles(fetched);
        if (!newArticles.empty()) {
            emit newArxivArticlesReady(newArticles);
        }
        emit statusUpdated(QString("arXiv: %1 new articles").arg(newArticles.size()));
    });

    connect(&m_network, &NetworkManager::jwstDataReady, this, [this] (const std::vector<JwstObservationDTO>& fetched) {
        const auto newObservations = m_cache.filterNewObservations(fetched);
        if (!newObservations.empty()) {
            emit newJwstObservationsReady(newObservations);
        }
        emit statusUpdated(QString("JWST: %1 new observations").arg(newObservations.size()));
    });

    connect(&m_network, &NetworkManager::errorOccurred, this, &Engine::globalError);

    connect(&m_network, &NetworkManager::errorOccurred, this, [this] (const QString& errorMessage) {
        emit statusUpdated(QString("Error: %1").arg(errorMessage));
    });
}

void Engine::start() {
    onHeartbeatTick();
    m_heartbeatTimer.start();
}

void Engine::onHeartbeatTick() {
    const QDateTime nowUTC = QDateTime::currentDateTimeUtc();
    const QDate currentDate = nowUTC.date();

    if (m_lastFetchDateUTC != currentDate) {
        m_lastFetchDateUTC = currentDate;
        emit statusUpdated("Fetching data...");

        m_network.fetchArxivLatest();
        m_network.fetchJwstLatestObservations();
    }
}
