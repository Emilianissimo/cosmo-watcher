#include "NetworkManager.h"
#include "RequestClient.h"
#include <QUrl>
#include <QtConcurrent>
#include <QFutureWatcher>
#include "../parser/Parser.h"

NetworkManager::NetworkManager(QObject* parent) : QObject(parent){};

void NetworkManager::fetchArxivLatest() {
    const QString arxivLatestURL = (
        m_arxivURL +
        "query?search_query=cat:astro-ph.CO+AND+all:JWST&sortBy=submittedDate&sortOrder=descending&max_results=5"
    );
    const QUrl url(arxivLatestURL);
    auto* requestClient = new RequestClient(&m_manager, this);

    connect(requestClient, &RequestClient::onSuccess, this, [this, requestClient] (const QByteArray& payload) {
        requestClient->deleteLater();
        // watcher which awaits end of request
        // this ensures that he lives in the main thread
        auto* watcher = new QFutureWatcher<std::vector<ArticleDTO>>(this);

        connect(watcher, &QFutureWatcher<std::vector<ArticleDTO>>::finished, this, [this, watcher] {
            const std::vector<ArticleDTO> parsedArticles = watcher->result();

            emit arxivDataReady(parsedArticles);

            watcher->deleteLater();
        });

        // CPU-bound parse into another thread
        const QFuture<std::vector<ArticleDTO>> future = QtConcurrent::run([payload]() {
            const std::string_view xmlView(payload.constData(), payload.size());
            return Parser::parseArxivXMl(xmlView);
        });
        watcher->setFuture(future);
    });

    connect(requestClient, &RequestClient::onError, this, [this, requestClient] (const QString& errorMsg) {
        qWarning() << "ArXiv Network Error:" << errorMsg;

        emit arxivDataReady(std::vector<ArticleDTO>{});
        emit errorOccurred("ArXiv: " + errorMsg);

        requestClient->deleteLater();
    });

    requestClient->get(url);
}

void NetworkManager::fetchJwstLatestObservations() {
    const QUrl url(m_jwstURL + "all/type/jpg?perPage=10&page=1");

    auto* requestClient = new RequestClient(&m_manager, this);
    requestClient->setApiKey(m_jwstApiKey);

    connect(requestClient, &RequestClient::onSuccess, this, [this, requestClient] (const QByteArray& payload) {
        requestClient->deleteLater();

        auto* watcher = new QFutureWatcher<std::vector<JwstObservationDTO>>(this);

        connect(watcher, &QFutureWatcher<std::vector<JwstObservationDTO>>::finished, this, [this, watcher] {
            const std::vector<JwstObservationDTO> observations = watcher->result();
            emit jwstDataReady(observations);
            watcher->deleteLater();
        });

        // CPU-bound parse into another thread
        const QFuture<std::vector<JwstObservationDTO>> future = QtConcurrent::run([payload]() {
            const std::string_view jsonView(payload.constData(), payload.size());
            return Parser::parseJwstJson(jsonView);
        });

        watcher->setFuture(future);
    });

    connect(requestClient, &RequestClient::onError, this, [this, requestClient] (const QString& errorMsg) {
        qWarning() << "JWST Network Error:" << errorMsg;

        emit jwstDataReady(std::vector<JwstObservationDTO>{});
        emit errorOccurred("JWST: " + errorMsg);

        requestClient->deleteLater();
    });

    requestClient->get(url);
}
