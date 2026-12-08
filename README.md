# `QmlTui.Markdown`

CommonMark and GitHub-Flavored Markdown parsing, terminal layout, syntax highlighting, and declarative QML views built natively on [QmlTui](https://github.com/qmltui/qmltui) and [md4qt](https://github.com/KDE/md4qt).

![QmlTui.Markdown Example](docs/assets/casts/hello_markdown.gif)

For full-featured applications built on `QmlTui.Markdown`, see [`markdown_viewer`](https://github.com/qmltui/apps/tree/main/apps/markdown_viewer), [`agent_stream`](https://github.com/qmltui/apps/tree/main/apps/agent_stream), and [`file_manager`](https://github.com/qmltui/apps/tree/main/apps/file_manager) in [`qmltui/apps`](https://github.com/qmltui/apps).

## Documentation

- **[Overview & Quickstart](docs/index.md)** ([Online Portal](https://qmltui.github.io/addons/markdown/))
- **[Styling & Syntax Highlighting](docs/styling.md)**: Typography presets (`ModernDocStyle`, `ClassicDocStyle`, `MinimalDocStyle`), `MdDocStyle`, `mdPalette`, and the 13-language C++ `SyntaxHighlighter`.
- **[API Reference](docs/reference.md)**: Properties, signals, and methods for `MdDoc`, `MdView`, `MdBlock`, `MdDocStyle`, `MdViewStyle`, `mdPalette`, and `SyntaxHighlighter`.

## Consuming via CMake `FetchContent`

```cmake
include(FetchContent)
FetchContent_Declare(
    qmltui_markdown
    GIT_REPOSITORY https://github.com/qmltui/markdown.git
    GIT_TAG main
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(qmltui_markdown)

qt_add_qml_module(my_app
    URI MyApp
    QML_FILES Main.qml
    DEPENDENCIES TARGET QmlTui::Core TARGET QmlTui::Controls TARGET QmlTuiMarkdown
)
target_link_libraries(my_app PRIVATE QmlTui::Core QmlTui::Controls QmlTui::Markdown)
```

Pass `-DQMLTUI_MARKDOWN_USE_SYSTEM_MD4QT=ON` to consume a system-installed `md4qt` package instead of fetching `md4qt` via `FetchContent`, or link an installed package with `find_package(QmlTuiMarkdown 0.6 REQUIRED)`.

## Standalone Build & Tests

```sh
cmake -S . -B build -DFETCHCONTENT_SOURCE_DIR_QMLTUI=/path/to/qmltui
cmake --build build
ctest --test-dir build --output-on-failure
./build/examples/hello_markdown/markdown_hello
```

To build against an installed `QmlTui` prefix and optionally install `QmlTui.Markdown` (`QmlTuiMarkdownConfig.cmake`):

```sh
cmake -S . -B build -DQMLTUI_USE_INSTALLED=ON -DCMAKE_PREFIX_PATH=/path/to/qmltui-prefix
cmake --build build
ctest --test-dir build --output-on-failure
cmake --install build --prefix /path/to/qmltui-prefix
```

## License

Source and build files are **BSD-3-Clause**; documentation is **CC-BY-4.0**. See [`LICENSE.md`](LICENSE.md).
