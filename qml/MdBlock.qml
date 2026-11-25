pragma ComponentBehavior: Bound

import QtQml
import QmlTui
import QmlTui.Markdown

Text {
    id: root

    property string markdown: ""
    property string source: ""
    property MdDocStyle docStyle: null
    property mdPalette palette
    property int maxWidth: 80
    property bool trimTrailingBlank: true
    readonly property MdDoc document: doc

    property bool _syncingSpans: false
    property bool _hasExternalWidth: false

    function effectiveWrapWidth(): int {
        const available = root._hasExternalWidth && root.width > 0 ? (root.width - root.leftPadding - root.rightPadding) : root.maxWidth;
        return Math.max(1, available);
    }

    function applySpans(): void {
        root._syncingSpans = true;
        root.spans = doc.toSpans(root.palette, root.trimTrailingBlank);
        root._syncingSpans = false;
    }

    function syncContent(): void {
        doc.wrapWidth = root.effectiveWrapWidth();
        if (root.source.length > 0) {
            doc.source = root.source;
        } else {
            doc.text = root.markdown;
        }
        root.applySpans();
    }

    wrapMode: Text.NoWrap

    Component.onCompleted: {
        if (root.width > 0 && root.width !== root.implicitWidth) {
            root._hasExternalWidth = true;
        }
        root.syncContent();
    }

    onWidthChanged: {
        if (!root._syncingSpans) {
            root._hasExternalWidth = root.width > 0;
            doc.wrapWidth = root.effectiveWrapWidth();
            root.applySpans();
        }
    }

    onLeftPaddingChanged: {
        if (root._hasExternalWidth) {
            doc.wrapWidth = root.effectiveWrapWidth();
            root.applySpans();
        }
    }

    onRightPaddingChanged: {
        if (root._hasExternalWidth) {
            doc.wrapWidth = root.effectiveWrapWidth();
            root.applySpans();
        }
    }

    onMaxWidthChanged: {
        doc.wrapWidth = root.effectiveWrapWidth();
        root.applySpans();
    }

    onMarkdownChanged: {
        if (root.source.length === 0) {
            doc.text = root.markdown;
            root.applySpans();
        }
    }

    onSourceChanged: {
        if (root.source.length > 0) {
            doc.source = root.source;
        } else {
            doc.text = root.markdown;
        }
        root.applySpans();
    }

    onPaletteChanged: root.applySpans()
    onTrimTrailingBlankChanged: root.applySpans()

    MdDoc {
        id: doc

        style: root.docStyle

        onParsedChanged: root.applySpans()
    }
}
