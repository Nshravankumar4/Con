#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QUrl>

#include "DltLogger.h"
#include "SfcClient.h"
#include "HmiController.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setApplicationName("Automotive SFC HMI Simulator");

    DltLogger::init();

    SfcClient sfcClient;
    HmiController hmiController(&sfcClient);

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("sfcClient", &sfcClient);
    engine.rootContext()->setContextProperty("hmiController", &hmiController);

    sfcClient.initialize();
    engine.load(QUrl(QStringLiteral("qrc:/qt/qml/SfcHmiSimulator/Main.qml")));

    if (engine.rootObjects().isEmpty()) {
        DltLogger::warning("QML load failed");
        DltLogger::shutdown();
        return -1;
    }

    DltLogger::info("HMI application started");
    const int result = app.exec();
    DltLogger::shutdown();
    return result;
}
