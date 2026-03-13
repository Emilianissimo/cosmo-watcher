//
// Created by Emil Erofeevskiy on 12/03/26.
//

#include <QApplication>
#include <QMetaType>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QAction>
#include <QFile>

#include "core/Engine.h"
#include "core/dto/ArticleDTO.h"
#include "core/dto/JwstObservationDTO.h"
#include "ui/models/ArticleModel.h"
#include "ui/models/ObservationModel.h"

using namespace Qt::StringLiterals;

void initiate_tray_menu(QApplication &app, const QQmlApplicationEngine &qmlEngine)
{
    QObject* rootWindow = qmlEngine.rootObjects().first();
    auto* trayIcon = new QSystemTrayIcon(QIcon(":/images/assets/logo.png"), &app);  // NOLINT
    trayIcon->setToolTip("CosmoWatcher");

    auto* trayMenu = new QMenu();
    QObject::connect(&app, &QCoreApplication::aboutToQuit, trayMenu, &QObject::deleteLater);
    auto* toggleAction = new QAction("Show / Hide", trayMenu);
    auto* quitAction = new QAction("Quit", trayMenu);

    QObject::connect(toggleAction, &QAction::triggered, [rootWindow]() {
        const bool isVisible = rootWindow->property("visible").toBool();
        rootWindow->setProperty("visible", !isVisible);
    });
    QObject::connect(quitAction, &QAction::triggered, &app, &QCoreApplication::quit);

    trayMenu->addAction(toggleAction);
    trayMenu->addSeparator();
    trayMenu->addAction(quitAction);
    trayIcon->setContextMenu(trayMenu);

    QObject::connect(trayIcon, &QSystemTrayIcon::activated, [rootWindow](const QSystemTrayIcon::ActivationReason reason) {
        if (reason == QSystemTrayIcon::Trigger) {
            const bool isVisible = rootWindow->property("visible").toBool();
            rootWindow->setProperty("visible", !isVisible);
        }
    });

    trayIcon->show();
}

void initiate_ssl_setup()
{
    const QString appDir = QCoreApplication::applicationDirPath();
    const QString certPath = appDir + "certs/cacert.pem";
    qputenv("SSL_CERT_FILE", QFile::encodeName(certPath));

    if (QFile certFile(certPath); certFile.open(QIODevice::ReadOnly))
    {
        const QList<QSslCertificate> certs = QSslCertificate::fromData(certFile.readAll());
        QSslConfiguration config = QSslConfiguration::defaultConfiguration();
        config.setCaCertificates(certs);
        QSslConfiguration::setDefaultConfiguration(config);
        qDebug() << "SYS_STATUS :: SSL CA Bundle loaded from resources. Certs:" << certs.size();
    } else {
        qCritical() << "SYS_CRITICAL :: Failed to load embedded SSL certificates!";
    }
}

int main(int argc, char *argv[]) {
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    QApplication::setWindowIcon(QIcon(":/qt/qml/CosmoWatcher/assets/logo.png"));
    QApplication::setQuitOnLastWindowClosed(false);
    // register custom DTO to share between threads
    qRegisterMetaType<std::vector<ArticleDTO>>("std::vector<ArticleDTO>");
    qRegisterMetaType<std::vector<JwstObservationDTO>>("std::vector<JwstObservationDTO>");

    initiate_ssl_setup();

    Engine engine;

    ArticleModel articleModel;
    ObservationModel observationModel;

    QObject::connect(&engine, &Engine::newArxivArticlesReady, &articleModel, &ArticleModel::update);
    QObject::connect(&engine, &Engine::newJwstObservationsReady, &observationModel, &ObservationModel::update);

    QQmlApplicationEngine qmlEngine;

    qmlEngine.rootContext()->setContextProperty("engine", &engine);
    qmlEngine.rootContext()->setContextProperty("arxivModel", &articleModel);
    qmlEngine.rootContext()->setContextProperty("observationModel", &observationModel);

    // black box
    QObject::connect(&qmlEngine, &QQmlApplicationEngine::objectCreationFailed,
        &app, []() { QCoreApplication::exit(-1); },
    Qt::QueuedConnection);

    const QUrl url(u"qrc:/qt/qml/CosmoWatcher/src/ui/qml/main.qml"_s);
    qmlEngine.load(url);

    if (qmlEngine.rootObjects().isEmpty()) {
        qDebug() << "CRITICAL: No root objects loaded. Check your QML path or syntax.";
        return -1;
    }

    // Tray menu/icon
    initiate_tray_menu(app, qmlEngine);

    engine.start();

    return QApplication::exec();
}
