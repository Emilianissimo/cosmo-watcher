//
// Created by Emil Erofeevskiy on 12/03/26.
//

#include "CacheManager.h"
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QDateTime>
#include <nlohmann/json.hpp>
#include <iostream>
#include <QThreadPool>

using json = nlohmann::json;

CacheManager::CacheManager() {
    m_ttlSeconds = 14 * 24 * 60 * 60; // 14 days
    const QString appDataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    const QDir dir(appDataDir);

    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            std::cerr << "[CacheManager] CRITICAL: Failed to create cache directory at "
                      << appDataDir.toStdString() << '\n';
        }
    }

    m_cacheFilePath = dir.absoluteFilePath("cache.json");
    loadAndPrune();
}

CacheManager::~CacheManager() {
    flushToDisk();
}

long long CacheManager::currentUnixTime() {
    return QDateTime::currentSecsSinceEpoch();
}

void CacheManager::loadAndPrune() {
    QFile file(m_cacheFilePath);

    if (!file.exists() || !file.open(QIODevice::ReadOnly | QIODevice::Text)) return;

    QByteArray data = file.readAll();
    file.close();

    try {
        json root = json::parse(data.toStdString());
        const long long now = currentUnixTime();

        if (root.contains("articles")) {
            for (auto& [id, ts] : root["articles"].items()) {
                if (const long long timestamp = ts.get<long long>(); now - timestamp <= m_ttlSeconds) {
                    m_seenObservations[id] = {timestamp};
                }
            }
        }
        if (root.contains("observations")) {
            for (auto& [id, ts] : root["observations"].items()) {
                if (const long long timestamp = ts.get<long long>(); now - timestamp <= m_ttlSeconds) {
                    m_seenObservations[id] = {timestamp};
                }
            }
        }
    } catch (const json::exception& e) {
        std::cerr << "[CacheManager] Failed to parse cache, starting fresh. Reason: " << e.what() << '\n';
    }
}

std::vector<ArticleDTO> CacheManager::filterNewArticles(const std::vector<ArticleDTO>& fetched) {
    std::vector<ArticleDTO> newArticles;
    const long long now = currentUnixTime();
    bool hasNew = false;

    for (const auto& article : fetched) {
        if (!m_seenArticles.contains(article.id)) {
            m_seenArticles[article.id] = {now};
            newArticles.push_back(article);
            hasNew = true;
        }
    }

    if (hasNew) flushToDisk();

    return newArticles;
}

std::vector<JwstObservationDTO> CacheManager::filterNewObservations(const std::vector<JwstObservationDTO>& fetched) {
    std::vector<JwstObservationDTO> newObs;
    const long long now = currentUnixTime();
    bool hasNew = false;

    for (const auto& obs : fetched) {
        if (!m_seenObservations.contains(obs.id)) {
            m_seenObservations[obs.id] = {now};
            newObs.push_back(obs);
            hasNew = true;
        }
    }

    if (hasNew) flushToDisk();

    return newObs;
}

void CacheManager::flushToDisk() const {
    // Thread safe snapshots
    auto articlesSnapshot = m_seenArticles;
    auto obsSnapshot = m_seenObservations;
    QString filePath = m_cacheFilePath;

    // Not QtConcurrent as far as we don't need [[nodiscard]] QFuture and just using FAF (fire and forget)
    // QThreadPool return void
    QThreadPool::globalInstance()->start([articlesSnapshot, obsSnapshot, filePath]() {
        json root;

        for (const auto& [id, entry] : articlesSnapshot) {
            root["articles"][id] = entry.timestamp;
        }
        for (const auto& [id, entry] : obsSnapshot) {
            root["observations"][id] = entry.timestamp;
        }

        QFile file(filePath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            const std::string dumped = root.dump(4);
            file.write(dumped.c_str(), dumped.size());
            file.close();
        }
    });
}
