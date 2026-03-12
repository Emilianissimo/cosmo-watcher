//
// Created by Emil Erofeevskiy on 12/03/26.
//

#ifndef COSMOWATCHER_CACHEMANAGER_H
#define COSMOWATCHER_CACHEMANAGER_H
#include "../dto/ArticleDTO.h"
#include "../dto/JwstObservationDTO.h"

#include <QString>


class CacheManager {
public:
    CacheManager();
    ~CacheManager();

    std::vector<ArticleDTO> filterNewArticles(const std::vector<ArticleDTO>& fetched);
    std::vector<JwstObservationDTO> filterNewObservations(const std::vector<JwstObservationDTO>& fetched);

    void flushToDisk() const;

private:
    QString m_cacheFilePath;
    long long m_ttlSeconds;

    struct CacheEntry {
        long long timestamp;
    };

    std::unordered_map<std::string, CacheEntry> m_seenArticles;
    std::unordered_map<std::string, CacheEntry> m_seenObservations;

    void loadAndPrune();

    static long long currentUnixTime();
};


#endif //COSMOWATCHER_CACHEMANAGER_H
