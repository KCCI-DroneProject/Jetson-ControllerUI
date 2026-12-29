#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include "System/KDefine.h"

int main(int argc, char* argv[])
{
    QGuiApplication guiApp(argc, argv);
    QGuiApplication::setApplicationName("ControllerUI");
    QGuiApplication::setApplicationVersion(KDrone::K_CONTROLLER_UI_VERSION);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreationFailed, &guiApp, []()
        {
            QCoreApplication::exit(EXIT_FAILURE);
        },
        Qt::QueuedConnection);
    engine.loadFromModule("KDrone", "Main");

    const int exitCode = QGuiApplication::exec();
    return exitCode;
}
