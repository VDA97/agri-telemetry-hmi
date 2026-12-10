#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "TelemetryController.h"

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);

    TelemetryController controller;
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("telemetry", &controller);

    const QUrl url(QStringLiteral("qrc:/src/Main.qml"));
    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreated, &app,
        [url](QObject* obj, const QUrl& objUrl) {
            if (!obj && url == objUrl) QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection
    );

    engine.load(url);
    return app.exec();
}
