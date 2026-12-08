# `QmlTui.Markdown` API Reference

- **QML Import**: `import QmlTui.Markdown`
- **CMake Target**: `QmlTui::Markdown` (`find_package(QmlTuiMarkdown)`)
- **Dependencies**: `QmlTui::Core`, `QmlTui::Controls`, KDE `md4qt`

## `MdDoc`

C++ `QObject` (`#include "MdDoc.h"`) parsing CommonMark and GitHub-Flavored Markdown via `md4qt`, laying out Unicode-safe wrapped lines, and exporting `HighlightRange` and `Span` layers.

### Properties

| Property | Type | Access | Description |
| :--- | :--- | :--- | :--- |
| `source` | `string` | read/write | File path or resource path to load Markdown from. |
| `text` | `string` | read/write | Raw Markdown string (alternative to `source`). |
| `wrapWidth` | `int` | read/write | Target column width for line wrapping. |
| `showLineNumbers` | `bool` | read/write | Reserves gutter digits when computing wrap width. |
| `style` | `MdDocStyle` | read/write | Declarative typography configuration (defaults to built-in style). |
| `renderStyle` | `string` | read/write | Named preset shortcut (`"modern"`, `"classic"`, `"minimal"`). |
| `codeBlockStyle` | `string` | read/write | Code block style shortcut (`"indented"`, `"boxed"`, `"borderless"`). |
| `tableStyle` | `string` | read/write | Table style shortcut (`"open"`, `"boxed"`, `"minimal"`). |
| `documentTitle` | `string` | read-only | First H1 heading text if present. |
| `renderedText` | `string` | read-only | Plain laid-out text across all rendered rows. |
| `lineCount`, `wordCount`, `headingCount`, `codeBlockCount`, `tableCount`, `linkCount` | `int` | read-only | Document statistics. |
| `tableOfContents` | `var` (list) | read-only | Heading entries (`level`, `title`, `lineIndex`) for outline navigation. |
| `links` | `var` (list) | read-only | Extracted hyperlinks (`text`, `url`, `lineIndex`). |

### Methods & Signals

- **Methods (`Q_INVOKABLE`)**:
  - `reload()`: Re-reads `source` from disk and re-parses.
  - `search(string query)`: Returns case-insensitive matches (`line`, `utf16Column`, `utf16Length`).
  - `rawContent()`: Returns raw Markdown text.
  - `updateViewport(int viewportWidth, bool showLineNumbers)`: Atomically updates viewport width and line-number gutter state.
  - `documentHighlights(mdPalette palette)`: Exports `QList<qmltui::HighlightRange>` for `TextArea.highlightRanges`.
  - `searchHighlights(string query, int activeMatchIndex, mdPalette palette, bool activeOnly)`: Exports search match highlight ranges.
  - `toSpans(mdPalette palette, bool trimTrailingBlank = true)`: Exports `QList<qmltui::Span>` (including strikethrough and OSC 8 hyperlinks) for `Text.spans` and `MdBlock`.
  - `linkAt(int x, int lineIndex)`: Returns the URL under cell `(x, lineIndex)` or `""`.
- **Signals**: `parsedChanged()`, plus change signals for all writable properties.

## `MdView`

Scrollable full-document Markdown viewport inheriting `TextArea`.

- **Properties**: `document` (`MdDoc`), `style` (`MdViewStyle`), `showLineNumbers` (`bool`), `searchQuery` (`string`), `activeMatchIndex` (`int`), `requestedScrollY` (`int`), `scrollY` (`int`), `contentHeight` (`int`, read-only).
- **Signals**: `linkActivated(string url)`.
- **Methods**: `scrollToLine(int lineIndex)`, `scrollBy(int delta)`, `pageUp()`, `pageDown()`.

## `MdBlock`

Content-sized Markdown block inheriting `Text`, suited for `Terminal.Inline` / `Scrollback` transcripts, chat cards, and detail panes.

- **Properties**: `markdown` (`string`), `source` (`string`), `docStyle` (`MdDocStyle`), `palette` (`mdPalette`), `maxWidth` (`int`), `trimTrailingBlank` (`bool`), `document` (`MdDoc`, read-only).

## `MdDocStyle`

Declarative block-level typography configuration (`#include "MdDocStyle.h"`).

- **Properties**: `h1Format` (`Heading1Format`), `h1BadgePadding` (`int`), `headingFormat` (`HeadingFormat`), `headingBanners` (`bool`), `codeBlockFormat` (`CodeBlockFormat`), `codeBlockIndent` (`int`), `wrapCodeBlocks` (`bool`), `tableFormat` (`TableFormat`), `wrapTableCells` (`bool`), `horizontalRuleFormat` (`HorizontalRuleFormat`), `horizontalRuleText` (`string`), `blockquotePrefix` (`string`), `listBulletLevel1` (`string`), `listBulletLevel2` (`string`), `taskListChecked` (`string`), `taskListUnchecked` (`string`).
- **Presets**: `ModernDocStyle`, `ClassicDocStyle`, `MinimalDocStyle`.

## `MdViewStyle` & `mdPalette`

- **`MdViewStyle`**: `palette` (`mdPalette`), `showLineNumbers` (`bool`).
- **`mdPalette` (`qmltui::markdown::MdPalette`)** color tokens:
  - **Document**: `text`, `textMuted`, `heading`, `heading1Bg`, `heading2`, `heading3`, `heading4`, `heading5`, `code`, `codeBg`, `inlineCode`, `inlineCodeBg`, `quote`, `border`, `link`, `success`, `warning`.
  - **Syntax highlighting**: `syntaxKeyword`, `syntaxType`, `syntaxFunction`, `syntaxString`, `syntaxComment`, `syntaxNumber`, `syntaxPreprocessor`, `syntaxSymbol`.
  - **Search**: `searchMatchBg`, `searchMatchFg`, `activeMatchBg`, `activeMatchFg`.

## `SyntaxHighlighter` (C++)

- **Header**: `"SyntaxHighlighter.h"` (`qmltui::markdown::SyntaxHighlighter`)
- **Enum `Language`**: `None`, `Cpp`, `Qml`, `JavaScript`, `Python`, `Bash`, `Rust`, `Json`, `CMake`, `Markdown`, `Haskell`, `Go`, `Yaml`, `Html`.
- **Static Functions**:
  - `Language detectLanguage(const QString &langTag)`
  - `QList<StyledSpan> highlightLine(const QString &line, Language lang)`
