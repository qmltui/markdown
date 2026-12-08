# Styling & Syntax Highlighting

`QmlTui.Markdown` separates **document layout typography** (`MdDocStyle`, attached to `MdDoc` or `MdBlock`) from **view colors and gutter chrome** (`MdViewStyle` and `mdPalette`), keeping documents readable across dark and light terminal themes with terminal-safe `"default"` and `"ansi:*"` defaults.

## Document Typography Presets

Three ready-made `MdDocStyle` presets are exported in `import QmlTui.Markdown`:

| Preset | Heading 1 | Headings | Code Blocks | Tables |
| :--- | :--- | :--- | :--- | :--- |
| `ModernDocStyle` | Badge pill (`MdDocStyle.Badge`) | Bullet markers (`MdDocStyle.Bullets`) | Boxed (`MdDocStyle.Boxed`) | Boxed (`MdDocStyle.Boxed`) |
| `ClassicDocStyle` | Underline banner (`MdDocStyle.Banner`) | Hash prefixes (`MdDocStyle.Hashes`) | Indented (`MdDocStyle.Indented`) | Open (`MdDocStyle.Open`) |
| `MinimalDocStyle` | Plain (`MdDocStyle.Plain`) | Plain (`MdDocStyle.Plain`) | Borderless (`MdDocStyle.Borderless`) | Minimal (`MdDocStyle.Minimal`) |

Assign a preset or subclass `MdDocStyle` directly on `MdDoc` or `MdBlock`:

```qml
MdDoc {
    id: doc
    source: "README.md"
    style: ModernDocStyle {
        wrapCodeBlocks: true
        wrapTableCells: true
        blockquotePrefix: "│ "
    }
}
```

### `MdDocStyle` Formatting Enums

- **`MdDocStyle.Heading1Format`**: `Badge` (inverted pill), `Banner` (underline banner), `Plain`.
- **`MdDocStyle.HeadingFormat`**: `Hashes` (`## Heading`), `Bullets` (`■`/`●`/`◆` markers), `Plain`.
- **`MdDocStyle.CodeBlockFormat`**: `Indented`, `Boxed` (`┌─ [ lang ] ─┐`), `Borderless`.
- **`MdDocStyle.TableFormat`**: `Open` (`Col | Col` with separator row), `Boxed` (`┌┬┐` box-drawing), `Minimal`.
- **`MdDocStyle.HorizontalRuleFormat`**: `Dashed` (uses `horizontalRuleText`), `FullWidth` (`──────` across viewport width).

## Semantic Color Palettes (`mdPalette` & `MdViewStyle`)

`mdPalette` is a QML value type (`qmltui::markdown::MdPalette`) defining semantic colors for prose, headings, code blocks, links, syntax tokens, and search highlights. Customize it inline on `MdViewStyle` (for `MdView`) or directly on `MdBlock.palette`:

```qml
MdView {
    anchors.fill: parent
    document: doc
    style: MdViewStyle {
        showLineNumbers: true
        palette {
            heading: "ansi:brightcyan"
            link: "ansi:brightblue"
            inlineCode: "ansi:yellow"
            syntaxKeyword: "ansi:magenta"
            syntaxString: "ansi:green"
            syntaxComment: "ansi:brightblack"
        }
    }
}
```

## C++ `SyntaxHighlighter`

Fenced code blocks are tokenized automatically by `qmltui::markdown::SyntaxHighlighter`, which is also exposed as a public C++ header (`#include "SyntaxHighlighter.h"` or via `QmlTui::Markdown` include paths) for reuse in editors, diff viewers, or log panes.

### Supported Languages (`SyntaxHighlighter::Language`)

`None`, `Cpp`, `Qml`, `JavaScript`, `Python`, `Bash`, `Rust`, `Json`, `CMake`, `Markdown`, `Haskell`, `Go`, `Yaml`, `Html`.

### C++ Usage

```cpp
#include "SyntaxHighlighter.h"

using qmltui::markdown::SyntaxHighlighter;

auto lang = SyntaxHighlighter::detectLanguage(QStringLiteral("qml"));
const auto spans = SyntaxHighlighter::highlightLine(
    QStringLiteral("property int count: 42 // items"), lang);
for (const auto &span : spans) {
    // span.text, span.foreground (MdRole), span.background (MdRole), span.attributes
}
```
