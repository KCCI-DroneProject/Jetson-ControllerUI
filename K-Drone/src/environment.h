#pragma once

#include <QtGlobal>
#include <QtQml/qqmlextensionplugin.h>

Q_IMPORT_QML_PLUGIN(ControllerUIPlugin)
Q_IMPORT_QML_PLUGIN(ControllerUIContentPlugin)

namespace KDrone
{
// Design/ControllerUI.qmlproject의 Environment 블록과 같은 값을 유지합니다.
inline void SetQtEnvironment()
{
    qputenv("QML_COMPAT_RESOLVE_URLS_ON_ASSIGNMENT", "1");
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");
    qputenv("QT_LOGGING_RULES", "qt.qml.connections=false");
    qputenv("QT_QUICK_CONTROLS_CONF", ":/qtquickcontrols2.conf");
}
} // namespace KDrone
