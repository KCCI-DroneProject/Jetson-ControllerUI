cmake_minimum_required(VERSION 3.21.1)

project(ControllerUI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(QT_QML_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/qml)
set(QML_IMPORT_PATH ${QT_QML_OUTPUT_DIRECTORY}
    CACHE STRING "Import paths for Qt Creator's code model"
    FORCE
)

find_package(Qt6 6.8 REQUIRED COMPONENTS Quick QuickControls2)
qt_standard_project_setup(REQUIRES 6.8)

# --- Design: QML only, edited in Qt Design Studio -----------------------------
set(DESIGN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Design")
cmake_path(NORMAL_PATH DESIGN_DIR)

include(cmake/DesignModule.cmake)
add_design_module(ControllerUI)
add_design_module(ControllerUIContent)

# --- Application --------------------------------------------------------------
# "ControllerUI" is the design's QML module, so the executable target has a suffix.
qt_add_executable(ControllerUIApp
    src/environment.h
    src/main.cpp
)
set_target_properties(ControllerUIApp PROPERTIES OUTPUT_NAME "ControllerUI")

qt_add_qml_module(ControllerUIApp
    URI KDrone
    VERSION 1.0
    RESOURCE_PREFIX "/qt/qml"
    QML_FILES
        qml/Main.qml
)

set_source_files_properties(${DESIGN_DIR}/qtquickcontrols2.conf
    PROPERTIES QT_RESOURCE_ALIAS qtquickcontrols2.conf
)
qt_add_resources(ControllerUIApp "configuration"
    PREFIX "/"
    FILES ${DESIGN_DIR}/qtquickcontrols2.conf
)

target_link_libraries(ControllerUIApp PRIVATE
    Qt6::Quick
    Qt6::QuickControls2
    ControllerUIplugin
    ControllerUIContentplugin
)

target_compile_options(ControllerUIApp PRIVATE -Wall -Wextra -Wpedantic)

include(GNUInstallDirs)
install(TARGETS ControllerUIApp
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
