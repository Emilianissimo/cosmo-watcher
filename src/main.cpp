//
// Created by Emil Erofeevskiy on 12/03/26.
//

#include <QApplication>
#include <QMetaType>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "core/Engine.h"
#include "core/dto/ArticleDTO.h"
#include "core/dto/JwstObesrvationDTO.h"
#include "ui/models/ArticleModel.h"
#include "ui/models/ObservationModel.h"

using namespace Qt::StringLiterals;

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    // register custom DTO to share between threads
    qRegisterMetaType<std::vector<ArticleDTO>>("std::vector<ArticleDTO>");
    qRegisterMetaType<std::vector<JwstObservationDTO>>("std::vector<JwstObservationDTO>");

    Engine engine;

    ArticleModel articleModel;
    ObservationModel observationModel;

    QObject::connect(&engine, &Engine::newArxivArticlesReady, &articleModel, &ArticleModel::update);
    QObject::connect(&engine, &Engine::newJwstObservationsReady, &observationModel, &ObservationModel::update);

    QQmlApplicationEngine qmlEngine;

    qmlEngine.rootContext()->setContextProperty("arxivModel", &articleModel);
    qmlEngine.rootContext()->setContextProperty("observationModel", &observationModel);

    const QUrl url(u"qrc:/CosmoWatcher/src/ui/qml/main.qml"_s);
    qmlEngine.load(url);

    engine.start();

    return QApplication::exec();
};
