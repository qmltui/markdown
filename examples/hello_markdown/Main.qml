pragma ComponentBehavior: Bound

import QtQml
import QmlTui
import QmlTui.Markdown

Terminal {
    id: root

    property int styleIndex: 0
    property bool showLineNumbers: false
    property bool wrapBlocks: false
    property string lastActivatedLink: ""

    readonly property var styleNames: ["Modern", "Classic", "Minimal"]
    readonly property MdDocStyle activeStyle: root.styleIndex === 0 ? modernStyle : (root.styleIndex === 1 ? classicStyle : minimalStyle)

    readonly property string sampleDocument: ["# QmlTui.Markdown", "", "CommonMark and GFM rendered natively with **bold**, *italic*, ~~strikethrough~~, `inline code`, and [**styled** `links`](https://github.com/qmltui/markdown).", "", "## Highlights", "", "- [x] Scrollable full-document `MdView` with OSC 8 hyperlinks", "- [x] Content-sized `MdBlock` backed by `MdDoc.toSpans()`", "- [ ] Optional wrapping for wide code blocks and table cells (`W`)", "", "> Terminal-native `" + "default` and `ansi:*` palette tokens keep output legible on both dark and light themes.", "", "## Syntax Highlighting", "", "```cpp", "// QmlTui.Markdown highlights 13 languages out of the box", "const auto spans = doc.toSpans(palette); // literal Span list for Text / Scrollback", "```", "", "## Feature Matrix", "", "| Component | Backing Item | Typical Use Case |", "| :--- | :---: | :--- |", "| `MdView` | `TextArea` | Full-document interactive reader with search and gutter |", "| `MdBlock` | `Text` | Inline `Scrollback` transcripts, chat cards, and detail panes |"].join("\n")

    focus: true

    ModernDocStyle {
        id: modernStyle

        wrapCodeBlocks: root.wrapBlocks
        wrapTableCells: root.wrapBlocks
    }

    ClassicDocStyle {
        id: classicStyle

        wrapCodeBlocks: root.wrapBlocks
        wrapTableCells: root.wrapBlocks
    }

    MinimalDocStyle {
        id: minimalStyle

        wrapCodeBlocks: root.wrapBlocks
        wrapTableCells: root.wrapBlocks
    }

    MdViewStyle {
        id: viewStyle

        showLineNumbers: root.showLineNumbers
    }

    MdDoc {
        id: doc

        text: root.sampleDocument
        style: root.activeStyle
    }

    Keys.onPressed: event => {
        if (event.key === Qt.Key_Q || event.key === Qt.Key_Escape) {
            Qt.quit();
            event.accepted = true;
            return;
        }
        if (event.key === Qt.Key_S) {
            root.styleIndex = (root.styleIndex + 1) % root.styleNames.length;
            event.accepted = true;
            return;
        }
        if (event.key === Qt.Key_L) {
            root.showLineNumbers = !root.showLineNumbers;
            event.accepted = true;
            return;
        }
        if (event.key === Qt.Key_W) {
            root.wrapBlocks = !root.wrapBlocks;
            event.accepted = true;
            return;
        }
        if (event.key === Qt.Key_Down || event.key === Qt.Key_J) {
            mdView.scrollBy(1);
            event.accepted = true;
            return;
        }
        if (event.key === Qt.Key_Up || event.key === Qt.Key_K) {
            mdView.scrollBy(-1);
            event.accepted = true;
            return;
        }
        if (event.key === Qt.Key_PageDown || event.key === Qt.Key_Space) {
            mdView.pageDown();
            event.accepted = true;
            return;
        }
        if (event.key === Qt.Key_PageUp) {
            mdView.pageUp();
            event.accepted = true;
            return;
        }
    }

    Column {
        anchors.fill: parent
        spacing: 0

        Rectangle {
            id: headerBar

            width: parent.width
            height: 1
            color: "ansi:black"

            Text {
                anchors {
                    fill: parent
                    leftMargin: 1
                    rightMargin: 1
                }
                text: "QmlTui.Markdown  Style: " + root.styleNames[root.styleIndex] + "  Lines: " + (root.showLineNumbers ? "ON" : "OFF") + "  Wrap: " + (root.wrapBlocks ? "ON" : "OFF")
                color: "ansi:brightcyan"
                bold: true
            }
        }

        MdView {
            id: mdView

            objectName: "mdView"
            width: parent.width
            height: Math.max(1, parent.height - headerBar.height - inlineCard.height - footerBar.height)
            document: doc
            style: viewStyle

            onLinkActivated: url => {
                root.lastActivatedLink = url;
            }
        }

        Rectangle {
            id: inlineCard

            width: parent.width
            height: Math.min(5, inlineBlock.implicitHeight + 2)
            border {
                style: Border.Single
                color: "ansi:gray"
            }

            MdBlock {
                id: inlineBlock

                objectName: "inlineBlock"
                anchors {
                    left: parent.left
                    right: parent.right
                    top: parent.top
                    leftMargin: 1
                    rightMargin: 1
                }
                markdown: "**MdBlock**: content-sized `Text.spans` card with ~~strike~~ and [repo](https://github.com/qmltui/markdown)."

                onLinkActivated: url => {
                    root.lastActivatedLink = url;
                }
            }
        }

        Rectangle {
            id: footerBar

            width: parent.width
            height: 1
            color: "ansi:black"

            Text {
                anchors {
                    fill: parent
                    leftMargin: 1
                    rightMargin: 1
                }
                text: root.lastActivatedLink.length > 0 ? ("Link: " + root.lastActivatedLink + "  |  [S] Style  [L] Lines  [W] Wrap  [Q] Quit") : "[J/K] Scroll  [S] Style  [L] Lines  [W] Wrap  [Q/Esc] Quit"
                color: "ansi:brightwhite"
            }
        }
    }
}
