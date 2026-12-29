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
# 이 폴더 아래의 C++와 qml/의 파일을 통째로 수집한다. 새 파일은 다음 빌드에 자동으로 포함된다.
file(GLOB_RECURSE app_sources CONFIGURE_DEPENDS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} *.h *.cpp)
# K-Drone/ 안에 빌드 폴더가 있으면 Qt가 생성한 코드까지 수집되므로 뺀다.
list(FILTER app_sources EXCLUDE REGEX "^build[^/]*/")
file(GLOB_RECURSE app_qml CONFIGURE_DEPENDS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} qml/*.qml qml/*.js)
# 폴더가 나뉘어 있어도 QML 모듈 안에서는 한곳에 있는 것처럼 둔다.
foreach(file IN LISTS app_qml)
    get_filename_component(name ${file} NAME)
    set_source_files_properties(${file} PROPERTIES QT_RESOURCE_ALIAS ${name})
endforeach()

# "ControllerUI" is the design's QML module, so the executable target has a suffix.
qt_add_executable(ControllerUIApp ${app_sources})
set_target_properties(ControllerUIApp PROPERTIES
    OUTPUT_NAME "ControllerUI"
    WIN32_EXECUTABLE $<NOT:$<CONFIG:Debug>>   # Debug에서는 로그를 볼 콘솔을 남긴다
)
target_include_directories(ControllerUIApp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

qt_add_qml_module(ControllerUIApp
    URI KDrone
    VERSION 1.0
    RESOURCE_PREFIX "/qt/qml"
    QML_FILES ${app_qml}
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

# 배포: cmake --install <빌드 폴더>  (결과는 <빌드 폴더>/dist)
# 실행 파일 옆에 Qt 라이브러리, 플러그인, QML 모듈을 모아 Qt가 없는 PC에서도 실행되게 한다.
if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX ${CMAKE_BINARY_DIR}/dist CACHE PATH "Install folder" FORCE)
endif()
install(TARGETS ControllerUIApp RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
# 쓰지 않는 플러그인은 뺀다. 특히 가상 키보드와 Lottie는 GPL 전용이라 함께 배포하면 안 된다.
qt_generate_deploy_qml_app_script(
    TARGET ControllerUIApp
    OUTPUT_SCRIPT deploy_script
    NO_TRANSLATIONS
    DEPLOY_TOOL_OPTIONS
        --no-opengl-sw
        --skip-plugin-types qmltooling
        --exclude-plugins qtvirtualkeyboardplugin,qlottievectorimage,qpdf
)
install(SCRIPT ${deploy_script})
