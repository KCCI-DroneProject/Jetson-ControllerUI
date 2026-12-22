#include <QGuiApplication>
#include <QQmlApplicationEngine>

int main(int argc, char* argv[])
{
    QGuiApplication guiApp(argc, argv);
    QGuiApplication::setApplicationName("ControllerUI");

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
