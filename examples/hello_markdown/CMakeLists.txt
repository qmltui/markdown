if(TARGET QmlTui::Core)
    set(_ex_core QmlTui::Core)
    set(_ex_controls QmlTui::Controls)
else()
    set(_ex_core qmltui::core)
    set(_ex_controls qmltui::controls)
endif()

if(TARGET QmlTui::Runner)
    set(_ex_runner QmlTui::Runner)
elseif(TARGET qmltui::runner)
    set(_ex_runner qmltui::runner)
else()
    set(_ex_runner "")
endif()

set(_hello_deps
    DEPENDENCIES
        TARGET QmlTuiMarkdown
)
get_target_property(_core_imported ${_ex_core} IMPORTED)
if(_core_imported)
    if(QmlTui_QML_IMPORT_PATH)
        list(APPEND _hello_deps IMPORT_PATH "${QmlTui_QML_IMPORT_PATH}")
    endif()
else()
    list(APPEND _hello_deps
        TARGET ${_ex_core}
        TARGET ${_ex_controls}
    )
endif()

qt_add_executable(markdown_hello
    main.cpp
)

qt_add_qml_module(markdown_hello
    URI MarkdownHelloExample
    QML_FILES
        Main.qml
    ${_hello_deps}
)

target_link_libraries(markdown_hello PRIVATE
    Qt6::Core
    Qt6::Qml
    ${_ex_core}
    ${_ex_controls}
    QmlTui::Markdown
)
if(TARGET QmlTuiMarkdownplugin)
    add_dependencies(markdown_hello QmlTuiMarkdownplugin)
endif()

if(QMLTUI_MARKDOWN_INSTALL AND NOT EMSCRIPTEN)
    _qmltui_markdown_set_install_rpath(markdown_hello "${CMAKE_INSTALL_BINDIR}")
    install(TARGETS markdown_hello
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        COMPONENT examples
    )
endif()

if(QMLTUI_MARKDOWN_BUILD_TESTS AND _ex_runner)
    target_link_libraries(markdown_hello PRIVATE ${_ex_runner})
    qmltui_add_scenario(
        NAME test_runner_markdown_hello
        TARGET markdown_hello
        SCRIPT "${CMAKE_CURRENT_SOURCE_DIR}/smoke.js"
        COLUMNS 90
        ROWS 26
        CLOCK VIRTUAL
    )
    if(QMLTUI_RECORD_DIR)
        qmltui_add_scenario(
            NAME markdown_hello_demo
            TARGET markdown_hello
            SCRIPT "${CMAKE_CURRENT_SOURCE_DIR}/demo.js"
            COLUMNS 92
            ROWS 26
            CLOCK VIRTUAL
            RECORD hello_markdown.cast
            LABELS Demo
        )
    endif()
endif()
