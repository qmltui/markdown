cmake_minimum_required(VERSION 3.21)
project(QmlTuiMarkdown VERSION 0.6.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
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
option(QMLTUI_USE_INSTALLED "Consume an installed QmlTui 0.6 package instead of FetchContent" OFF)
option(QMLTUI_MARKDOWN_USE_SYSTEM_MD4QT "Use system md4qt CMake package instead of FetchContent" OFF)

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
    endif()
endif()

if(NOT QT_QML_OUTPUT_DIRECTORY)
    set(QT_QML_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/qml" CACHE PATH
        "Build-tree location for generated QML modules")
endif()

set(_md_module_deps)
get_target_property(_qmltui_is_imported QmlTui::Core IMPORTED)
if(_qmltui_is_imported)
    if(QmlTui_QML_IMPORT_PATH)
        list(APPEND _md_module_deps IMPORT_PATH "${QmlTui_QML_IMPORT_PATH}")
    endif()
else()
    list(APPEND _md_module_deps
        DEPENDENCIES
            TARGET QmlTui::Core
            TARGET QmlTui::Controls
    )
endif()

qt_add_qml_module(QmlTuiMarkdown
    URI QmlTui.Markdown
    STATIC
    OUTPUT_DIRECTORY "${QT_QML_OUTPUT_DIRECTORY}/QmlTui/Markdown"
    SOURCES
        src/MdRole.h
        src/MdPalette.h
        src/MdPalette.cpp
        src/MdDocStyle.h
        src/MdDocStyle.cpp
        src/MdViewStyle.h
        src/MdViewStyle.cpp
        src/SyntaxHighlighter.h
        src/SyntaxHighlighter.cpp
        src/MdDoc.h
        src/MdDoc.cpp
    QML_FILES
        qml/MdView.qml
        qml/MdBlock.qml
        qml/ModernDocStyle.qml
        qml/ClassicDocStyle.qml
        qml/MinimalDocStyle.qml
    ${_md_module_deps}
)

target_include_directories(QmlTuiMarkdown
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src"
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}"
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
    INTERFACE
        QmlTuiMarkdownplugin
)

if(NOT TARGET QmlTui::Markdown)
    add_library(QmlTui::Markdown ALIAS QmlTuiMarkdown)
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
    add_test(NAME tst_markdown COMMAND tst_markdown)
    set_tests_properties(tst_markdown PROPERTIES
        ENVIRONMENT "QML2_IMPORT_PATH=${QT_QML_OUTPUT_DIRECTORY};QML_IMPORT_PATH=${QT_QML_OUTPUT_DIRECTORY}"
        LABELS "Unit"
    )
endif()

if(QMLTUI_MARKDOWN_BUILD_EXAMPLES)
    add_subdirectory(examples/hello_markdown)
endif()

if(_md_is_top_level AND COMMAND qmltui_scenario_editor_support)
    qmltui_scenario_editor_support()
endif()
