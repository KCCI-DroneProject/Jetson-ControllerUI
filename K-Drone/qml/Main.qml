import QtQuick
import ControllerUIContent

// Connects the designed screens to application code.
// Layout and styling belong in the Qt Design Studio project.
Window {
    width: mainScreen.width
    height: mainScreen.height

    visible: true
    title: "ControllerUI"

    Screen01 {
        id: mainScreen

        anchors.centerIn: parent
    }
}
