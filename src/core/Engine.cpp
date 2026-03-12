//
// Created by Emil Erofeevskiy on 12/03/26.
//

#include "Engine.h"

#include <qsettings.h>
#include <QCoreApplication>

Engine::Engine(QObject* parent) : QObject(parent) {
    const QString configPath = QCoreApplication::applicationDirPath() + "/conf.ini";
    QSettings settings(configPath, QSettings::IniFormat);

    const QString jwstApiKey = settings.value("API/JWST_KEY", "").toString();

    if (jwstApiKey.isEmpty() || jwstApiKey == "INSERT_YOUR_MAST_API_KEY_HERE") {
        settings.setValue("API/JWST_KEY", "INSERT_YOUR_MAST_API_KEY_HERE");
        settings.sync();

        QTimer::singleShot(1000, this, [this]() {
            emit globalError("API_KEY MISSING. CHECK CONF.INI");
            emit statusUpdated("API_ERR: NO KEY");
        });
    } else {
        m_network.setApiKey(jwstApiKey);
    }

    m_heartbeatTimer.setInterval(HEARTBEAT_INTERNAL_MS);
    connect(&m_heartbeatTimer, &QTimer::timeout, this, &Engine::onHeartbeatTick);

    connect(&m_network, &NetworkManager::arxivDataReady, this, [this] (const std::vector<ArticleDTO>& fetched) {
        const auto newArticles = m_cache.filterNewArticles(fetched);

        emit newArxivArticlesReady(fetched);

        emit statusUpdated(QString("arXiv: %1 new records | Total: %2").arg(newArticles.size()).arg(fetched.size()));
    });

    connect(&m_network, &NetworkManager::jwstDataReady, this, [this] (const std::vector<JwstObservationDTO>& fetched) {
        const auto newObservations = m_cache.filterNewObservations(fetched);

        emit newJwstObservationsReady(fetched);
        emit statusUpdated(QString("JWST: %1 new telemetry packets").arg(newObservations.size()));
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
