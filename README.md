# `QmlTui.Markdown`

CommonMark and GitHub-Flavored Markdown parsing, terminal layout, syntax highlighting, and declarative QML views built natively on [QmlTui](https://github.com/qmltui/qmltui) and [md4qt](https://github.com/KDE/md4qt).

For a full-featured interactive document reader built on `QmlTui.Markdown`, see [`markdown_viewer`](https://github.com/qmltui/apps/tree/main/apps/markdown_viewer) in [`qmltui/apps`](https://github.com/qmltui/apps).

## Provided Types (`import QmlTui.Markdown`)

| Type | Kind | Summary |
| :--- | :--- | :--- |
| `MdDoc` | C++ `QObject` | Parses CommonMark/GFM via `md4qt`, lays out Unicode-safe wrapped lines, builds TOC/link/search metadata, and exports `HighlightRange` layers (`documentHighlights()`, `searchHighlights()`) and `Span` lists (`toSpans()`). |
| `MdView` | QML `TextArea` | Scrollable full-document Markdown viewport with optional line numbers, search highlighting, mouse-wheel scrolling, OSC 8 hyperlinks, and `linkActivated(url)` clicks. |
| `MdBlock` | QML `Text` | Content-sized Markdown block backed by `MdDoc.toSpans()` and `Text.spans`, suited for `Terminal.Inline` / `Scrollback` transcripts, chat cards, and detail panes. |
| `MdDocStyle` | C++ `QObject` | Declarative block-level typography and chrome (`h1Format`, `headingFormat`, `codeBlockFormat`, `wrapCodeBlocks`, `tableFormat`, `wrapTableCells`, horizontal rules, bullets, task lists, blockquotes). |
| `ModernDocStyle`, `ClassicDocStyle`, `MinimalDocStyle` | QML `MdDocStyle` | Ready-made document typography presets. |
| `MdViewStyle` | C++ `QObject` | View-level palette and `showLineNumbers` settings for `MdView`. |
| `mdPalette` (`MdPalette`) | C++ `Q_GADGET` | Value-type semantic color palette using `qmltui::Color` tokens with terminal-safe `"default"` and `"ansi:*"` defaults. |
| `SyntaxHighlighter` | Public C++ header | Lightweight 13-language line tokenizer (`Cpp`, `Qml`, `JavaScript`, `Python`, `Bash`, `Rust`, `Json`, `CMake`, `Markdown`, `Haskell`, `Go`, `Yaml`, `Html`). |

## Quick Usage

### Scrollable Document (`MdView`)

```qml
pragma ComponentBehavior: Bound

import QtQml
import QmlTui
import QmlTui.Markdown

Terminal {
    id: root
    focus: true

    MdDoc {
        id: doc
        text: "# Hello **Markdown**\n\n- Supports ~~strikethrough~~ and [**styled** `links`](https://example.com)"
    }

    MdView {
        anchors.fill: parent
        document: doc
    }

    Keys.onPressed: event => {
        if (event.key === Qt.Key_Q || event.key === Qt.Key_Escape) {
            Qt.quit();
            event.accepted = true;
        }
    }
}
```

### Content-Sized Block (`MdBlock` for `Scrollback` / Cards)

```qml
MdBlock {
    width: parent.width
    markdown: "## Summary\n\nRendered with **bold**, `inline code`, and [OSC 8 links](https://example.com)."
    palette {
        link: "ansi:brightcyan"
        inlineCode: "ansi:yellow"
    }
}
```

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

target_link_libraries(my_app PRIVATE QmlTui::Core QmlTui::Controls QmlTui::Markdown)
```

In `qt_add_qml_module`, declare `DEPENDENCIES TARGET QmlTuiMarkdown` for `qmllint` static analysis, then `import QmlTui.Markdown`.

Pass `-DQMLTUI_MARKDOWN_USE_SYSTEM_MD4QT=ON` to consume a system-installed `md4qt` package instead of fetching `md4qt` via `FetchContent`.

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

Downstream CMake projects can then consume the installed package with `find_package(QmlTuiMarkdown 0.6 REQUIRED)` and link `QmlTui::Markdown`.
