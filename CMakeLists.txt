cmake_minimum_required(VERSION 3.21)
project(QmlTuiMarkdown VERSION 0.6.0 LANGUAGES CXX)

if(NOT CMAKE_CXX_STANDARD)
    set(CMAKE_CXX_STANDARD 17)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(_md_is_top_level ON)
else()
    set(_md_is_top_level OFF)
endif()

set(_md_default_tests ${_md_is_top_level})
if(EMSCRIPTEN)
    set(_md_default_tests OFF)
endif()

option(QMLTUI_MARKDOWN_BUILD_TESTS "Build QmlTui.Markdown unit and scenario tests" ${_md_default_tests})
option(QMLTUI_MARKDOWN_BUILD_EXAMPLES "Build QmlTui.Markdown example apps" ${_md_is_top_level})
option(QMLTUI_MARKDOWN_INSTALL "Generate install rules for QmlTui.Markdown" ${_md_is_top_level})
option(QMLTUI_USE_INSTALLED "Consume an installed QmlTui 0.6 package instead of FetchContent" OFF)
option(QMLTUI_MARKDOWN_USE_SYSTEM_MD4QT "Use system md4qt CMake package instead of FetchContent" OFF)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(QMLTUI_INSTALL_QMLDIR "${CMAKE_INSTALL_LIBDIR}/qml" CACHE STRING
    "Install location for QmlTui QML modules")
set(QMLTUI_MARKDOWN_INSTALL_DOCDIR "${CMAKE_INSTALL_DATADIR}/doc/QmlTuiMarkdown" CACHE STRING
    "Install location for QmlTui.Markdown documentation and license notices")

if(_md_is_top_level)
    if(QMLTUI_MARKDOWN_BUILD_TESTS)
        include(CTest)
    endif()
    if(NOT TARGET QmlTui::Core)
        if(QMLTUI_USE_INSTALLED)
            find_package(Qt6 6.8 REQUIRED COMPONENTS Core Qml)
            qt_standard_project_setup(REQUIRES 6.8)
            find_package(QmlTui 0.6 REQUIRED COMPONENTS Core Controls OPTIONAL_COMPONENTS Runner)
        else()
            include(FetchContent)
            set(QMLTUI_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
            set(QMLTUI_BUILD_TESTS OFF CACHE BOOL "" FORCE)
            set(QMLTUI_BUILD_BENCHMARKS OFF CACHE BOOL "" FORCE)
            FetchContent_Declare(
                qmltui
                GIT_REPOSITORY https://github.com/qmltui/qmltui.git
                GIT_TAG main
                GIT_SHALLOW TRUE
            )
            FetchContent_MakeAvailable(qmltui)
            find_package(Qt6 6.8 REQUIRED COMPONENTS Core Qml)
            qt_standard_project_setup(REQUIRES 6.8)
        endif()
    endif()
    if(QMLTUI_MARKDOWN_BUILD_TESTS)
        find_package(Qt6 6.8 REQUIRED COMPONENTS Test)
    endif()
    set(QMLTUI_RECORD_DIR "${PROJECT_SOURCE_DIR}/docs/assets/casts")
    file(MAKE_DIRECTORY "${QMLTUI_RECORD_DIR}")
    find_program(QMLTUI_AGG_EXECUTABLE NAMES agg HINTS "$ENV{HOME}/.cargo/bin")
    if(QMLTUI_AGG_EXECUTABLE)
        set(QMLTUI_RECORD_POST_COMMAND
            "${QMLTUI_AGG_EXECUTABLE}"
            --theme asciinema
            --text-font-family "JetBrains Mono,Fira Code,SF Mono,Menlo,Consolas,Adwaita Mono,JetBrainsMono Nerd Font,Noto Sans Symbols 2,DejaVu Sans Mono,Liberation Mono"
            --quiet
            "<CAST>"
            "<CAST_STEM>.gif"
        )
    endif()
endif()

if(NOT TARGET md4qt::md4qt)
    if(QMLTUI_MARKDOWN_USE_SYSTEM_MD4QT)
        find_package(md4qt CONFIG REQUIRED)
    else()
        include(FetchContent)
        set(BUILD_MD4QT_TESTS OFF CACHE BOOL "" FORCE)
        set(BUILD_MD4QT_BENCHMARK OFF CACHE BOOL "" FORCE)
        set(BUILD_MD2HTML_APP OFF CACHE BOOL "" FORCE)
        set(BUILD_MD2QDOC_APP OFF CACHE BOOL "" FORCE)
        set(INSTALL_MD4QT OFF CACHE BOOL "" FORCE)
        FetchContent_Declare(
            md4qt
            GIT_REPOSITORY https://github.com/KDE/md4qt.git
            GIT_TAG 1a878810adeeb534de4de395f4951edd54ab6072
        )
        FetchContent_MakeAvailable(md4qt)
        if(TARGET md4qt)
            set_target_properties(md4qt PROPERTIES
                OUTPUT_NAME qmltui_md4qt
                POSITION_INDEPENDENT_CODE ON
            )
        endif()
    endif()
endif()

if(NOT QT_QML_OUTPUT_DIRECTORY)
    set(QT_QML_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/qml" CACHE PATH
        "Build-tree location for generated QML modules")
endif()

if(WIN32 OR NOT QT6_IS_SHARED_LIBS_BUILD OR (DEFINED BUILD_SHARED_LIBS AND NOT BUILD_SHARED_LIBS))
    set(_md_static_qml_module STATIC)
else()
    set(_md_static_qml_module)
endif()

set(_md_rpath_origin "")
if(APPLE)
    set(_md_rpath_origin "@loader_path")
elseif(UNIX AND NOT EMSCRIPTEN)
    set(_md_rpath_origin "$ORIGIN")
endif()

function(_qmltui_markdown_set_install_rpath target install_dir)
    if(NOT _md_rpath_origin OR CMAKE_SKIP_INSTALL_RPATH OR CMAKE_SKIP_RPATH)
        return()
    endif()
    if(IS_ABSOLUTE "${install_dir}")
        set(_full_install_dir "${install_dir}")
    else()
        set(_full_install_dir "${CMAKE_INSTALL_PREFIX}/${install_dir}")
    endif()
    set(_full_libdir "${CMAKE_INSTALL_FULL_LIBDIR}")
    cmake_path(NORMAL_PATH _full_install_dir)
    cmake_path(NORMAL_PATH _full_libdir)
    file(RELATIVE_PATH _rel_libdir "${_full_install_dir}" "${_full_libdir}")
    if(_rel_libdir STREQUAL "" OR _rel_libdir STREQUAL ".")
        set(_rpath "${_md_rpath_origin}")
    else()
        string(REGEX REPLACE "/+$" "" _rel_libdir "${_rel_libdir}")
        set(_rpath "${_md_rpath_origin};${_md_rpath_origin}/${_rel_libdir}")
    endif()
    set_target_properties(${target} PROPERTIES INSTALL_RPATH "${_rpath}")
endfunction()

set(_md_module_deps
    DEPENDENCIES
        QtQml
)
get_target_property(_qmltui_is_imported QmlTui::Core IMPORTED)
if(_qmltui_is_imported)
    list(APPEND _md_module_deps
        QmlTui
        QmlTui.Controls
    )
    if(QmlTui_QML_IMPORT_PATH)
        list(APPEND _md_module_deps IMPORT_PATH "${QmlTui_QML_IMPORT_PATH}")
    endif()
else()
    list(APPEND _md_module_deps
        TARGET QmlTui::Core
        TARGET QmlTui::Controls
    )
endif()

set(_md_public_headers
    src/MdRole.h
    src/MdPalette.h
    src/MdDocStyle.h
    src/MdViewStyle.h
    src/SyntaxHighlighter.h
    src/MdDoc.h
)

set(_md_qml_files
    qml/MdView.qml
    qml/MdBlock.qml
    qml/ModernDocStyle.qml
    qml/ClassicDocStyle.qml
    qml/MinimalDocStyle.qml
)

qt_add_qml_module(QmlTuiMarkdown
    URI QmlTui.Markdown
    ${_md_static_qml_module}
    OUTPUT_TARGETS _md_output_targets
    OUTPUT_DIRECTORY "${QT_QML_OUTPUT_DIRECTORY}/QmlTui/Markdown"
    SOURCES
        ${_md_public_headers}
        src/MdPalette.cpp
        src/MdDocStyle.cpp
        src/MdViewStyle.cpp
        src/SyntaxHighlighter.cpp
        src/MdDoc.cpp
    QML_FILES
        ${_md_qml_files}
    ${_md_module_deps}
)

target_include_directories(QmlTuiMarkdown
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/QmlTui/Markdown>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)
if(DEFINED md4qt_SOURCE_DIR)
    target_include_directories(QmlTuiMarkdown PRIVATE
        "${md4qt_SOURCE_DIR}/src"
        "${md4qt_SOURCE_DIR}"
    )
endif()

target_compile_definitions(QmlTuiMarkdown PRIVATE MD4QT_QT_SUPPORT)

target_link_libraries(QmlTuiMarkdown
    PUBLIC
        Qt6::Core
        Qt6::Qml
        QmlTui::Core
        QmlTui::Controls
    PRIVATE
        md4qt::md4qt
)

get_target_property(_md_library_type QmlTuiMarkdown TYPE)
if(_md_library_type STREQUAL "STATIC_LIBRARY")
    target_link_libraries(QmlTuiMarkdown INTERFACE QmlTuiMarkdownplugin)
    if(QMLTUI_MARKDOWN_INSTALL AND NOT QMLTUI_MARKDOWN_USE_SYSTEM_MD4QT AND TARGET md4qt)
        get_target_property(_md4qt_imported md4qt IMPORTED)
        if(NOT _md4qt_imported)
            install(TARGETS md4qt
                EXPORT QmlTuiMarkdownTargets
                ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
            )
        endif()
    endif()
elseif(_md_library_type STREQUAL "SHARED_LIBRARY")
    if(PROJECT_VERSION_MAJOR EQUAL 0)
        set(_md_soversion "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}")
    else()
        set(_md_soversion "${PROJECT_VERSION_MAJOR}")
    endif()
    set_target_properties(QmlTuiMarkdown PROPERTIES
        VERSION "${PROJECT_VERSION}"
        SOVERSION "${_md_soversion}"
    )
    unset(_md_soversion)
endif()

set_target_properties(QmlTuiMarkdown PROPERTIES EXPORT_NAME Markdown)
set_target_properties(QmlTuiMarkdownplugin PROPERTIES EXPORT_NAME MarkdownPlugin)
_qmltui_markdown_set_install_rpath(QmlTuiMarkdown "${CMAKE_INSTALL_LIBDIR}")
_qmltui_markdown_set_install_rpath(QmlTuiMarkdownplugin "${QMLTUI_INSTALL_QMLDIR}/QmlTui/Markdown")

if(NOT TARGET QmlTui::Markdown)
    add_library(QmlTui::Markdown ALIAS QmlTuiMarkdown)
endif()

set(QmlTuiMarkdown_QML_IMPORT_PATH "${QT_QML_OUTPUT_DIRECTORY}")
set(QmlTuiMarkdown_DOC_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
set(QmlTuiMarkdown_LICENSE_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE.md"
    "${CMAKE_CURRENT_SOURCE_DIR}/THIRD-PARTY.md"
    "${CMAKE_CURRENT_SOURCE_DIR}/LICENSES/BSD-3-Clause.txt"
    "${CMAKE_CURRENT_SOURCE_DIR}/LICENSES/MIT.txt"
)
if(NOT _md_is_top_level)
    set(QmlTuiMarkdown_QML_IMPORT_PATH "${QmlTuiMarkdown_QML_IMPORT_PATH}" PARENT_SCOPE)
    set(QmlTuiMarkdown_DOC_DIR "${QmlTuiMarkdown_DOC_DIR}" PARENT_SCOPE)
    set(QmlTuiMarkdown_LICENSE_FILES "${QmlTuiMarkdown_LICENSE_FILES}" PARENT_SCOPE)
endif()

if(QMLTUI_MARKDOWN_INSTALL)
    install(TARGETS QmlTuiMarkdown
        EXPORT QmlTuiMarkdownTargets
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    )
    install(TARGETS QmlTuiMarkdownplugin
        EXPORT QmlTuiMarkdownTargets
        LIBRARY DESTINATION "${QMLTUI_INSTALL_QMLDIR}/QmlTui/Markdown"
        RUNTIME DESTINATION "${QMLTUI_INSTALL_QMLDIR}/QmlTui/Markdown"
        ARCHIVE DESTINATION "${QMLTUI_INSTALL_QMLDIR}/QmlTui/Markdown"
    )
    if(_md_output_targets)
        install(TARGETS ${_md_output_targets}
            EXPORT QmlTuiMarkdownTargets
            LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
            ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
            OBJECTS DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        )
    endif()
    install(FILES
        "${QT_QML_OUTPUT_DIRECTORY}/QmlTui/Markdown/qmldir"
        "${QT_QML_OUTPUT_DIRECTORY}/QmlTui/Markdown/QmlTuiMarkdown.qmltypes"
        DESTINATION "${QMLTUI_INSTALL_QMLDIR}/QmlTui/Markdown"
    )
    install(FILES ${_md_qml_files}
        DESTINATION "${QMLTUI_INSTALL_QMLDIR}/QmlTui/Markdown/qml"
    )
    install(FILES "${QT_QML_OUTPUT_DIRECTORY}/QmlTui/Markdown/qml/qmldir"
        DESTINATION "${QMLTUI_INSTALL_QMLDIR}/QmlTui/Markdown/qml"
        OPTIONAL
    )
    install(FILES ${_md_public_headers}
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/QmlTui/Markdown"
    )

    configure_package_config_file(
        cmake/QmlTuiMarkdownConfig.cmake.in
        "${CMAKE_CURRENT_BINARY_DIR}/QmlTuiMarkdownConfig.cmake"
        INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/QmlTuiMarkdown"
        PATH_VARS QMLTUI_INSTALL_QMLDIR QMLTUI_MARKDOWN_INSTALL_DOCDIR
    )
    if(PROJECT_VERSION_MAJOR EQUAL 0)
        set(_md_version_compat SameMinorVersion)
    else()
        set(_md_version_compat SameMajorVersion)
    endif()
    write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/QmlTuiMarkdownConfigVersion.cmake"
        VERSION "${PROJECT_VERSION}"
        COMPATIBILITY ${_md_version_compat}
    )
    unset(_md_version_compat)
    install(EXPORT QmlTuiMarkdownTargets
        FILE QmlTuiMarkdownTargets.cmake
        NAMESPACE QmlTui::
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/QmlTuiMarkdown"
    )
    install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/QmlTuiMarkdownConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/QmlTuiMarkdownConfigVersion.cmake"
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/QmlTuiMarkdown"
    )
    install(FILES
        LICENSE.md
        THIRD-PARTY.md
        LICENSES/BSD-3-Clause.txt
        LICENSES/MIT.txt
        DESTINATION "${QMLTUI_MARKDOWN_INSTALL_DOCDIR}"
    )
endif()

if(QMLTUI_MARKDOWN_BUILD_TESTS)
    qt_add_executable(tst_markdown
        tests/tst_markdown.cpp
    )
    target_link_libraries(tst_markdown PRIVATE
        Qt6::Core
        Qt6::Qml
        Qt6::Test
        QmlTui::Core
        QmlTui::Controls
        QmlTui::Markdown
    )
    if(TARGET QmlTuiMarkdownplugin)
        add_dependencies(tst_markdown QmlTuiMarkdownplugin)
    endif()
    add_test(NAME tst_markdown COMMAND tst_markdown)
    set(_md_test_import_dirs "${QT_QML_OUTPUT_DIRECTORY}")
    if(QmlTui_QML_IMPORT_PATH)
        list(APPEND _md_test_import_dirs "${QmlTui_QML_IMPORT_PATH}")
    endif()
    list(REMOVE_DUPLICATES _md_test_import_dirs)
    if(WIN32)
        string(REPLACE ";" "\\;" _md_test_import_path "${_md_test_import_dirs}")
    else()
        string(JOIN ":" _md_test_import_path ${_md_test_import_dirs})
    endif()
    set_tests_properties(tst_markdown PROPERTIES
        ENVIRONMENT "QML2_IMPORT_PATH=${_md_test_import_path};QML_IMPORT_PATH=${_md_test_import_path}"
        LABELS "Unit"
    )
endif()

if(QMLTUI_MARKDOWN_BUILD_EXAMPLES)
    add_subdirectory(examples/hello_markdown)
endif()

if(_md_is_top_level AND COMMAND qmltui_scenario_editor_support)
    qmltui_scenario_editor_support()
endif()
