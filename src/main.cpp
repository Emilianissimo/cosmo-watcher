//
// Created by Emil Erofeevskiy on 12/03/26.
//

#include <QApplication>
#include <QMetaType>

#include "core/Engine.h"
#include "core/dto/ArticleDTO.h"
#include "core/dto/JwstObesrvationDTO.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    // register custom DTO to share between threads
    qRegisterMetaType<std::vector<ArticleDTO>>("std::vector<ArticleDTO>");
    qRegisterMetaType<std::vector<JwstObservationDTO>>("std::vector<JwstObservationDTO>");

    Engine engine;
    // Widgets are here
    engine.start();

    return QApplication::exec();
};
