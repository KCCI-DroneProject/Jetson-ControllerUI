#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include "environment.h"

int main(int argc, char* argv[])
{
    KDrone::SetQtEnvironment();
    QGuiApplication app(argc, argv);
    QCoreApplication::setApplicationName("ControllerUI");

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreationFailed, &app, [] { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.loadFromModule("KDrone", "Main");

    return app.exec();
}
