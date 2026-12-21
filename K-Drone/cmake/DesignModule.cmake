# add_design_module(<name>)
#
# Builds ${DESIGN_DIR}/<name> as the QML module <name>. Files are collected
# automatically, so screens, images and fonts added in Qt Design Studio need no
# change here.
function(add_design_module name)
    set(root "${DESIGN_DIR}/${name}")

    file(GLOB_RECURSE qml_files CONFIGURE_DEPENDS "${root}/*.qml" "${root}/*.js" "${root}/*.mjs")
    file(GLOB_RECURSE assets CONFIGURE_DEPENDS
        "${root}/*.png" "${root}/*.jpg" "${root}/*.jpeg" "${root}/*.svg"
        "${root}/*.gif" "${root}/*.webp" "${root}/*.ttf" "${root}/*.otf"
        "${root}/*.wav" "${root}/*.mp3" "${root}/*.mp4" "${root}/*.json"
        "${root}/*.qsb" "${root}/*.mesh"
    )

    foreach(file IN LISTS qml_files assets)
        file(RELATIVE_PATH alias "${root}" "${file}")
        set_source_files_properties("${file}" PROPERTIES QT_RESOURCE_ALIAS "${alias}")
    endforeach()

    foreach(file IN LISTS qml_files)
        file(STRINGS "${file}" singleton REGEX "^[ \t]*pragma[ \t]+Singleton" LIMIT_COUNT 1)
        if(singleton)
            set_source_files_properties("${file}" PROPERTIES QT_QML_SINGLETON_TYPE TRUE)
        endif()
    endforeach()

    qt_add_library(${name} STATIC)
    qt_add_qml_module(${name}
        URI ${name}
        VERSION 1.0
        RESOURCE_PREFIX "/qt/qml"
        QML_FILES ${qml_files}
        RESOURCES ${assets}
    )
endfunction()
