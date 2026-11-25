#include <QtTest>

#include <QFile>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QTemporaryFile>
#include <QTextStream>
#include <QUrl>
#include <algorithm>
#include <memory>

#include <QmlTui/Core/Items/Text.h>
#include <QmlTui/Core/Items/TextArea.h>
#include <QmlTui/Core/Primitives/TextGridBuffer.h>
#include <QmlTui/Core/Primitives/UnicodeText.h>

#include "MdDoc.h"
#include "MdDocStyle.h"
#include "MdPalette.h"
#include "MdRole.h"
#include "MdViewStyle.h"
#include "SyntaxHighlighter.h"

using namespace qmltui;
using namespace qmltui::markdown;

namespace {
QString renderedText(const MdDoc &document) {
  QStringList lines;
  for (const DocumentLine &line : document.renderedLines()) {
    QString text;
    for (const FormattedSegment &segment : line.segments)
      text += segment.text;
    lines.append(text);
  }
  return lines.join(QLatin1Char('\n'));
}

int renderedWidth(const DocumentLine &line) {
  int width = line.indent + line.quoteDepth * 2;
  for (const FormattedSegment &segment : line.segments)
    width += UnicodeText::displayWidth(segment.text);
  return width;
}

QString rowText(const TextGridBuffer &buffer, int y) {
  QString out;
  for (int x = 0; x < buffer.width(); ++x) {
    const Cell &cell = buffer.cellAt(x, y);
    if (cell.continuation)
      continue;
    out += QString::fromUtf8(cell.character().toByteArray());
  }
  return out;
}
} // namespace

class MarkdownTest : public QObject {
  Q_OBJECT

private slots:
  void whitespaceSearchIsEmpty();
  void linkedHeadingBuildsMetadata();
  void nestedBlocksArePreserved();
  void wrappingIsUnicodeSafe();
  void relayoutPreservesMetadata();
  void reloadReadsTheSourceAgain();
  void viewTracksDocumentLifetimeAndClampsScroll();
  void renderingHonorsClipAndSearchStyle();
  void paletteResolvesSemanticRoles();
  void terminalDefaultColorsPalette();
  void codeBlockBackgroundIsConsistent();
  void docStylePropertiesAndOverrides();
  void modernH1BadgeAndHeadings();
  void haskellSyntaxHighlighting();
  void modernTableRendering();
  void minimalTableFormatOmitsHeaderSeparator();
  void showLineNumbersToggle();
  void tightListRendering();
  void looseListRendering();
  void strikethroughRendersInTextAreaAndSpans();
  void linksEmitOsc8InTextAreaAndSpans();
  void nestedFormattingInsideLinksPreservesStyles();
  void wrapCodeBlocksIndentedAndBoxed();
  void wrapTableCellsOpenAndBoxed();
  void viewportReconvergesWhenLineCountCrossesDigitBoundary();
  void softLineBreakInsertsSpaceInParagraph();
  void mdBlockAndMdViewQmlRender();
};

void MarkdownTest::whitespaceSearchIsEmpty() {
  MdDoc document;
  document.setText(QStringLiteral("alpha beta alpha"));

  QVERIFY(document.searchMatches(QStringLiteral("   \t\n")).isEmpty());
  QCOMPARE(document.search(QStringLiteral("   ")).size(), 0);
  QCOMPARE(document.searchMatches(QStringLiteral("alpha")).size(), 2);
}

void MarkdownTest::linkedHeadingBuildsMetadata() {
  MdDoc document;
  document.setText(
      QStringLiteral("# Linked *title* [site](https://example.com)\n"));

  QCOMPARE(document.documentTitle(), QStringLiteral("Linked title site"));
  QCOMPARE(document.headingCount(), 1);
  QCOMPARE(document.linkCount(), 1);
  QCOMPARE(document.tableOfContents().size(), 1);
  QCOMPARE(document.tableOfContents()
               .first()
               .toMap()
               .value(QStringLiteral("title"))
               .toString(),
           QStringLiteral("Linked title site"));
  QCOMPARE(
      document.links().first().toMap().value(QStringLiteral("url")).toString(),
      QStringLiteral("https://example.com"));
}

void MarkdownTest::nestedBlocksArePreserved() {
  MdDoc document;
  document.setWrapWidth(40);
  document.setText(QStringLiteral("> quoted\n>\n> - nested item\n>\n> "
                                  "```cpp\n> const int value = 42;\n> ```\n"));

  const QString text = renderedText(document);
  QVERIFY2(text.contains(QStringLiteral("quoted")), qPrintable(text));
  QVERIFY2(text.contains(QStringLiteral("nested item")), qPrintable(text));
  QVERIFY2(text.contains(QStringLiteral("const int value = 42;")),
           qPrintable(text));
  QVERIFY(std::any_of(
      document.renderedLines().cbegin(), document.renderedLines().cend(),
      [](const DocumentLine &line) { return line.quoteDepth > 0; }));
  QCOMPARE(document.codeBlockCount(), 1);
}

void MarkdownTest::wrappingIsUnicodeSafe() {
  MdDoc document;
  document.setWrapWidth(18);
  document.setText(QString::fromUtf8(
      "# 東京 👩‍💻\n\n"
      "supercalifragilisticexpialidocious 東京 👩‍💻 end\n\n"
      "```cpp\nconst auto emoji = \"👩‍💻\";\n```\n"));

  for (const DocumentLine &line : document.renderedLines()) {
    QVERIFY2(renderedWidth(line) <= document.wrapWidth(),
             qPrintable(QStringLiteral("line width %1: %2")
                            .arg(renderedWidth(line))
                            .arg(renderedText(document))));
  }
  const QString text = renderedText(document);
  QVERIFY(text.contains(QString::fromUtf8("東京")));
  QVERIFY(text.contains(QString::fromUtf8("👩‍💻")));

  document.setWrapWidth(1);
  document.setText(QString::fromUtf8("👩‍💻東京"));
  QVERIFY(!document.renderedLines().isEmpty());
  for (const DocumentLine &line : document.renderedLines())
    QVERIFY(renderedWidth(line) <= 1);
}

void MarkdownTest::relayoutPreservesMetadata() {
  MdDoc document;
  document.setText(QStringLiteral(
      "# Title\n\nA paragraph with enough words to wrap at a narrow width.\n\n"
      "[link](https://example.com)\n"));
  const int headings = document.headingCount();
  const int links = document.linkCount();
  const QString title = document.documentTitle();
  const int wideLines = document.lineCount();

  document.setWrapWidth(12);
  QVERIFY(document.lineCount() > wideLines);
  QCOMPARE(document.headingCount(), headings);
  QCOMPARE(document.linkCount(), links);
  QCOMPARE(document.documentTitle(), title);
}

void MarkdownTest::reloadReadsTheSourceAgain() {
  QTemporaryFile file;
  QVERIFY(file.open());
  QCOMPARE(file.write("# First\n"), qint64(8));
  QVERIFY(file.flush());

  MdDoc document;
  document.setSource(QUrl::fromLocalFile(file.fileName()).toString());
  QCOMPARE(document.documentTitle(), QStringLiteral("First"));

  QVERIFY(file.resize(0));
  QCOMPARE(file.write("# Second\n"), qint64(9));
  QVERIFY(file.flush());
  document.reload();
  QCOMPARE(document.documentTitle(), QStringLiteral("Second"));
}

void MarkdownTest::viewTracksDocumentLifetimeAndClampsScroll() {
  TextArea view;
  view.setReadOnly(true);
  view.setCursorVisible(false);
  view.setWidth(30);
  view.setHeight(5);

  MdDoc document;
  document.setText(QString(100, QLatin1Char('x'))
                       .replace(QLatin1Char('x'), QStringLiteral("line\n")));
  document.updateViewport(view.width(), true);
  const int gutterWidth = QString::number(document.lineCount()).size() + 3;
  QCOMPARE(document.wrapWidth(), view.width() - gutterWidth);

  view.setText(document.renderedText());
  view.setContentY(10000);
  QVERIFY(view.contentY() > 0);
  document.setText(QStringLiteral("short"));
  view.setText(document.renderedText());
  QCOMPARE(view.contentY(), 0);
}

void MarkdownTest::renderingHonorsClipAndSearchStyle() {
  MdDoc document;
  document.setText(QStringLiteral("prefix match suffix"));
  document.updateViewport(24, true);

  MdPalette palette;
  TextArea view;
  view.setReadOnly(true);
  view.setCursorVisible(false);
  view.setWidth(24);
  view.setHeight(5);
  view.setText(document.renderedText());
  QVERIFY(view.setHighlightLayer(QStringLiteral("document"),
                                 document.documentHighlights(palette),
                                 view.textRevision(), 0));
  QVERIFY(view.setHighlightLayer(
      QStringLiteral("search"),
      document.searchHighlights(QStringLiteral("match"), 0, palette, false),
      view.textRevision(), 10));
  QVERIFY(view.setHighlightLayer(
      QStringLiteral("active_search"),
      document.searchHighlights(QStringLiteral("match"), 0, palette, true),
      view.textRevision(), 20));

  TextGridBuffer buffer;
  QVERIFY(buffer.resize(24, 5));
  buffer.fillRect(0, 0, 24, 5, ".");
  const ClipRect clip{4, 0, 10, 3};
  view.paint(buffer, 0, 0, clip);

  bool changedInside = false;
  bool highlighted = false;
  const uint32_t activeBackground = palette.resolvedActiveMatchBg();
  for (int y = 0; y < buffer.height(); ++y) {
    for (int x = 0; x < buffer.width(); ++x) {
      const Cell &cell = buffer.cellAt(x, y);
      if (clip.contains(x, y)) {
        changedInside |= cell.character().toByteArray() != QByteArray(".");
        highlighted |= cell.bgColor == activeBackground;
      } else {
        QCOMPARE(cell.character().toByteArray(), QByteArray("."));
      }
    }
  }
  QVERIFY(changedInside);
  QVERIFY(highlighted);

  TextGridBuffer fullBuffer;
  QVERIFY(fullBuffer.resize(24, 5));
  view.paint(fullBuffer, 0, 0);
  QCOMPARE(fullBuffer.cellAt(0, 0).character().toByteArray(), QByteArray("1"));
  QCOMPARE(fullBuffer.cellAt(2, 0).character().toByteArray(),
           QStringLiteral("│").toUtf8());
  QCOMPARE(view.metaObject()->indexOfProperty("borderStyle"), -1);
}

void MarkdownTest::paletteResolvesSemanticRoles() {
  MdPalette palette;
  palette.m_link = Color(QStringLiteral("#010203"));
  palette.m_syntaxString = Color(QStringLiteral("#a0b0c0"));
  palette.m_heading1Bg = Color(QStringLiteral("#5856d6"));
  palette.m_inlineCode = Color(QStringLiteral("#f43f5e"));
  palette.m_inlineCodeBg = Color(QStringLiteral("#4c1d24"));
  palette.m_syntaxFunction = Color(QStringLiteral("#50fa7b"));

  QCOMPARE(palette.resolve(MdRole::Link), 0xff010203u);
  QCOMPARE(palette.resolve(MdRole::SyntaxString), 0xffa0b0c0u);
  QCOMPARE(palette.resolve(MdRole::Heading1Bg), 0xff5856d6u);
  QCOMPARE(palette.resolve(MdRole::InlineCode), 0xfff43f5eu);
  QCOMPARE(palette.resolve(MdRole::InlineCodeBackground), 0xff4c1d24u);
  QCOMPARE(palette.resolve(MdRole::SyntaxFunction), 0xff50fa7bu);
  QCOMPARE(palette.resolve(MdRole::Transparent), 0u);
}

void MarkdownTest::terminalDefaultColorsPalette() {
  MdPalette palette;

  // Default construction uses terminal-safe default/ANSI inks.
  QCOMPARE(palette.resolve(MdRole::Text), 0u);
  QCOMPARE(palette.resolve(MdRole::CodeBackground), 0u);
  QCOMPARE(palette.resolve(MdRole::InlineCodeBackground), 0u);
  QCOMPARE(palette.resolve(MdRole::Transparent), 0u);

  QVERIFY(Color::isAnsiIndex(palette.resolve(MdRole::Heading1)));
  QVERIFY(Color::isAnsiIndex(palette.resolve(MdRole::Heading1Bg)));
  QVERIFY(Color::isAnsiIndex(palette.resolve(MdRole::Link)));
  QVERIFY(Color::isAnsiIndex(palette.resolve(MdRole::Success)));
  QVERIFY(Color::isAnsiIndex(palette.resolve(MdRole::Warning)));
  QVERIFY(Color::isAnsiIndex(palette.resolve(MdRole::TextMuted)));
}

void MarkdownTest::codeBlockBackgroundIsConsistent() {
  MdDoc document;
  document.setWrapWidth(40);
  document.setText(QStringLiteral(
      "```cpp\nint x = 42;\n```\n\nInline `code_badge` here.\n"));

  bool foundCodeBlockLine = false;
  for (const DocumentLine &line : document.renderedLines()) {
    if (line.isCodeBlock) {
      foundCodeBlockLine = true;
      for (const FormattedSegment &segment : line.segments)
        QCOMPARE(segment.background, MdRole::Transparent);
    }
  }
  QVERIFY(foundCodeBlockLine);

  bool foundInlineCode = false;
  for (const DocumentLine &line : document.renderedLines()) {
    if (!line.isCodeBlock) {
      for (const FormattedSegment &segment : line.segments) {
        if (segment.text.contains(QStringLiteral("code_badge"))) {
          foundInlineCode = true;
          QCOMPARE(segment.background, MdRole::InlineCodeBackground);
        }
      }
    }
  }
  QVERIFY(foundInlineCode);
}

void MarkdownTest::docStylePropertiesAndOverrides() {
  MdDocStyle style;
  QCOMPARE(style.h1Format(), MdDocStyle::Heading1Format::Badge);
  QCOMPARE(style.tableFormat(), MdDocStyle::TableFormat::Open);
  QCOMPARE(style.codeBlockFormat(), MdDocStyle::CodeBlockFormat::Indented);
  QCOMPARE(style.wrapCodeBlocks(), false);
  QCOMPARE(style.wrapTableCells(), false);

  style.setH1Format(MdDocStyle::Heading1Format::Banner);
  style.setTableFormat(MdDocStyle::TableFormat::Boxed);
  style.setCodeBlockFormat(MdDocStyle::CodeBlockFormat::Boxed);
  QCOMPARE(style.h1Format(), MdDocStyle::Heading1Format::Banner);
  QCOMPARE(style.tableFormat(), MdDocStyle::TableFormat::Boxed);
  QCOMPARE(style.codeBlockFormat(), MdDocStyle::CodeBlockFormat::Boxed);

  style.setH1Format(MdDocStyle::Heading1Format::Badge);
  QCOMPARE(style.h1Format(), MdDocStyle::Heading1Format::Badge);
  QCOMPARE(style.tableFormat(), MdDocStyle::TableFormat::Boxed);

  MdDoc document;
  document.setStyle(&style);
  document.setText(QStringLiteral("# Title\n"));
  QVERIFY(!document.renderedLines().isEmpty());
  QCOMPARE(document.renderedLines().first().segments.first().background,
           MdRole::Heading1Bg);
}

void MarkdownTest::modernH1BadgeAndHeadings() {
  MdDoc document;
  MdDocStyle style;
  style.setHeadingFormat(MdDocStyle::HeadingFormat::Hashes);
  document.setStyle(&style);
  document.setText(
      QStringLiteral("# Showcase\n\n## Section 2\n\n### Section 3\n"));

  QVERIFY(!document.renderedLines().isEmpty());
  const DocumentLine &h1Line = document.renderedLines().first();
  QVERIFY(h1Line.isHeading);
  QCOMPARE(h1Line.headingLevel, 1);

  bool hasH1Bg = false;
  for (const FormattedSegment &seg : h1Line.segments) {
    if (seg.background == MdRole::Heading1Bg)
      hasH1Bg = true;
  }
  QVERIFY(hasH1Bg);

  const QString text = renderedText(document);
  QVERIFY(text.contains(QStringLiteral("## Section 2")));
  QVERIFY(text.contains(QStringLiteral("### Section 3")));
}

void MarkdownTest::haskellSyntaxHighlighting() {
  const QString haskellCode = QStringLiteral(
      "module Main where\nimport Data.List (intercalate)\nhello :: String -> "
      "String\nmain = putStrLn $ intercalate \"\\n\" [ \"a\" ]\n");
  const auto lang =
      SyntaxHighlighter::detectLanguage(QStringLiteral("haskell"));
  QCOMPARE(lang, SyntaxHighlighter::Language::Haskell);

  const auto lines = haskellCode.split(QLatin1Char('\n'), Qt::SkipEmptyParts);
  QVERIFY(lines.size() >= 3);

  const auto line1Spans = SyntaxHighlighter::highlightLine(lines[0], lang);
  bool foundModule = false;
  bool foundMain = false;
  for (const StyledSpan &span : line1Spans) {
    if (span.text == QStringLiteral("module") &&
        span.foreground == MdRole::SyntaxKeyword)
      foundModule = true;
    if (span.text == QStringLiteral("Main") &&
        span.foreground == MdRole::SyntaxType)
      foundMain = true;
  }
  QVERIFY(foundModule);
  QVERIFY(foundMain);

  const auto line3Spans = SyntaxHighlighter::highlightLine(lines[2], lang);
  bool foundDoubleColon = false;
  bool foundString = false;
  bool foundArrow = false;
  for (const StyledSpan &span : line3Spans) {
    if (span.text == QStringLiteral("::") &&
        span.foreground == MdRole::SyntaxSymbol)
      foundDoubleColon = true;
    if (span.text == QStringLiteral("String") &&
        span.foreground == MdRole::SyntaxType)
      foundString = true;
    if (span.text == QStringLiteral("->") &&
        span.foreground == MdRole::SyntaxSymbol)
      foundArrow = true;
  }
  QVERIFY(foundDoubleColon);
  QVERIFY(foundString);
  QVERIFY(foundArrow);
}

void MarkdownTest::modernTableRendering() {
  MdDoc document;
  MdDocStyle style;
  style.setTableFormat(MdDocStyle::TableFormat::Open);
  document.setStyle(&style);
  document.setWrapWidth(80);
  document.setText(QStringLiteral("| Name | Power | Comment |\n"
                                  "| :--- | :--- | :--- |\n"
                                  "| Carrots | 9001 | It's over 9000?! |\n"
                                  "| Ramen | 9002 | Also over 9000?! |\n"));

  const QString text = renderedText(document);
  QVERIFY(text.contains(QStringLiteral("Name")));
  QVERIFY(text.contains(QStringLiteral("Power")));
  QVERIFY(text.contains(QStringLiteral("Carrots")));
  QVERIFY(text.contains(QStringLiteral("9001")));
  QVERIFY(text.contains(QStringLiteral("+")));
}

void MarkdownTest::minimalTableFormatOmitsHeaderSeparator() {
  MdDoc document;
  MdDocStyle style;
  style.setTableFormat(MdDocStyle::TableFormat::Minimal);
  document.setStyle(&style);
  document.setWrapWidth(80);
  document.setText(QStringLiteral("| Key | Value |\n"
                                  "| :--- | :--- |\n"
                                  "| A | 1 |\n"));

  const QString text = renderedText(document);
  QVERIFY(text.contains(QStringLiteral("Key")));
  QVERIFY(text.contains(QStringLiteral("Value")));
  QVERIFY(!text.contains(QStringLiteral("+")));
  QVERIFY(!text.contains(QStringLiteral("┌")));
}

void MarkdownTest::showLineNumbersToggle() {
  MdDoc document;
  document.setText(QStringLiteral("Line 1\nLine 2\nLine 3\n"));

  document.updateViewport(80, false);
  QCOMPARE(document.showLineNumbers(), false);
  QCOMPARE(document.wrapWidth(), 80);

  document.updateViewport(80, true);
  QCOMPARE(document.showLineNumbers(), true);
  QVERIFY(document.wrapWidth() < 80);
}

void MarkdownTest::tightListRendering() {
  MdDoc document;
  document.setText(QStringLiteral("1. Carrots\n"
                                  "2. Celery\n"
                                  "3. Tacos\n"
                                  "   * Soft\n"
                                  "   * Hard\n"
                                  "4. Cucumber\n"));

  const auto &lines = document.renderedLines();
  QStringList lineTexts;
  for (const DocumentLine &line : lines) {
    QString text;
    for (const FormattedSegment &seg : line.segments)
      text += seg.text;
    lineTexts.append(text);
  }

  QCOMPARE(lineTexts.size(), 7);
  QCOMPARE(lineTexts.at(0), QStringLiteral("1. Carrots"));
  QCOMPARE(lineTexts.at(1), QStringLiteral("2. Celery"));
  QCOMPARE(lineTexts.at(2), QStringLiteral("3. Tacos"));
  QCOMPARE(lineTexts.at(3), QStringLiteral("▫ Soft"));
  QCOMPARE(lines.at(3).indent, 3);
  QCOMPARE(lineTexts.at(4), QStringLiteral("▫ Hard"));
  QCOMPARE(lines.at(4).indent, 3);
  QCOMPARE(lineTexts.at(5), QStringLiteral("4. Cucumber"));
  QCOMPARE(lineTexts.at(6), QStringLiteral(""));
}

void MarkdownTest::looseListRendering() {
  MdDoc document;
  document.setText(QStringLiteral("1. Carrots\n\n"
                                  "2. Celery\n"));

  const auto &lines = document.renderedLines();
  QStringList lineTexts;
  for (const DocumentLine &line : lines) {
    QString text;
    for (const FormattedSegment &seg : line.segments)
      text += seg.text;
    lineTexts.append(text);
  }
  QCOMPARE(lineTexts.size(), 4);
  QCOMPARE(lineTexts.at(0), QStringLiteral("1. Carrots"));
  QCOMPARE(lineTexts.at(1), QStringLiteral(""));
  QCOMPARE(lineTexts.at(2), QStringLiteral("2. Celery"));
  QCOMPARE(lineTexts.at(3), QStringLiteral(""));
}

void MarkdownTest::strikethroughRendersInTextAreaAndSpans() {
  MdDoc document;
  document.setWrapWidth(40);
  document.setText(QStringLiteral("Keep ~~removed~~ text"));

  MdPalette palette;

  // TextArea via documentHighlights()
  TextArea view;
  view.setReadOnly(true);
  view.setCursorVisible(false);
  view.setWidth(40);
  view.setHeight(3);
  view.setText(document.renderedText());
  QVERIFY(view.setHighlightLayer(QStringLiteral("document"),
                                 document.documentHighlights(palette),
                                 view.textRevision(), 0));

  TextGridBuffer areaBuf;
  QVERIFY(areaBuf.resize(40, 3));
  view.paint(areaBuf, 0, 0);
  QVERIFY2(rowText(areaBuf, 0).startsWith(QStringLiteral("Keep removed text")),
           qPrintable(rowText(areaBuf, 0)));
  QVERIFY((areaBuf.cellAt(0, 0).attributes & TextAttribute::Strikethrough) ==
          TextAttribute::None);
  for (int x = 5; x < 12; ++x) {
    QVERIFY2(
        (areaBuf.cellAt(x, 0).attributes & TextAttribute::Strikethrough) !=
            TextAttribute::None,
        qPrintable(QStringLiteral("missing strikethrough at x=%1").arg(x)));
  }
  QVERIFY((areaBuf.cellAt(13, 0).attributes & TextAttribute::Strikethrough) ==
          TextAttribute::None);

  // Text via toSpans()
  Text block;
  block.setWidth(40);
  block.setHeight(3);
  block.setWrapMode(Text::NoWrap);
  block.setSpans(document.toSpans(palette));

  TextGridBuffer spanBuf;
  QVERIFY(spanBuf.resize(40, 3));
  block.paint(spanBuf, 0, 0);
  QVERIFY2(rowText(spanBuf, 0).startsWith(QStringLiteral("Keep removed text")),
           qPrintable(rowText(spanBuf, 0)));
  for (int x = 5; x < 12; ++x) {
    QVERIFY((spanBuf.cellAt(x, 0).attributes & TextAttribute::Strikethrough) !=
            TextAttribute::None);
  }
  QVERIFY((spanBuf.cellAt(0, 0).attributes & TextAttribute::Strikethrough) ==
          TextAttribute::None);
}

void MarkdownTest::linksEmitOsc8InTextAreaAndSpans() {
  MdDoc document;
  document.setWrapWidth(40);
  document.setText(QStringLiteral("Visit [QmlTui](https://qmltui.dev) now"));

  MdPalette palette;

  // TextArea OSC 8 link emission
  TextArea view;
  view.setReadOnly(true);
  view.setCursorVisible(false);
  view.setWidth(40);
  view.setHeight(3);
  view.setText(document.renderedText());
  QVERIFY(view.setHighlightLayer(QStringLiteral("document"),
                                 document.documentHighlights(palette),
                                 view.textRevision(), 0));

  TextGridBuffer areaBuf;
  QVERIFY(areaBuf.resize(40, 3));
  view.paint(areaBuf, 0, 0);
  QCOMPARE(areaBuf.cellAt(0, 0).linkId, uint32_t(0));
  for (int x = 6; x < 12; ++x) {
    const uint32_t linkId = areaBuf.cellAt(x, 0).linkId;
    QVERIFY(linkId != 0);
    QCOMPARE(areaBuf.linkUrl(linkId), QStringLiteral("https://qmltui.dev"));
    QVERIFY((areaBuf.cellAt(x, 0).attributes & TextAttribute::Underline) !=
            TextAttribute::None);
  }
  QCOMPARE(areaBuf.cellAt(13, 0).linkId, uint32_t(0));

  // Text via toSpans() OSC 8 link emission
  Text block;
  block.setWidth(40);
  block.setHeight(3);
  block.setWrapMode(Text::NoWrap);
  block.setSpans(document.toSpans(palette));

  TextGridBuffer spanBuf;
  QVERIFY(spanBuf.resize(40, 3));
  block.paint(spanBuf, 0, 0);
  QCOMPARE(spanBuf.cellAt(0, 0).linkId, uint32_t(0));
  for (int x = 6; x < 12; ++x) {
    const uint32_t linkId = spanBuf.cellAt(x, 0).linkId;
    QVERIFY(linkId != 0);
    QCOMPARE(spanBuf.linkUrl(linkId), QStringLiteral("https://qmltui.dev"));
  }
  QCOMPARE(spanBuf.cellAt(13, 0).linkId, uint32_t(0));
}

void MarkdownTest::nestedFormattingInsideLinksPreservesStyles() {
  MdDoc document;
  document.setWrapWidth(60);
  document.setText(QStringLiteral(
      "See [**bold** and `code`](https://example.org/docs) here"));

  QCOMPARE(document.linkCount(), 1);
  QCOMPARE(
      document.links().first().toMap().value(QStringLiteral("url")).toString(),
      QStringLiteral("https://example.org/docs"));
  QCOMPARE(
      document.links().first().toMap().value(QStringLiteral("text")).toString(),
      QStringLiteral("bold and code"));

  // Hit-testing succeeds across both nested bold and nested code segments.
  QCOMPARE(document.linkAt(4, 0), QStringLiteral("https://example.org/docs"));
  QCOMPARE(document.linkAt(14, 0), QStringLiteral("https://example.org/docs"));
  QCOMPARE(document.linkAt(0, 0), QString());

  MdPalette palette;
  palette.m_inlineCode = Color(QStringLiteral("#f43f5e"));
  palette.m_inlineCodeBg = Color(QStringLiteral("#4c1d24"));

  TextArea view;
  view.setReadOnly(true);
  view.setCursorVisible(false);
  view.setWidth(60);
  view.setHeight(3);
  view.setText(document.renderedText());
  QVERIFY(view.setHighlightLayer(QStringLiteral("document"),
                                 document.documentHighlights(palette),
                                 view.textRevision(), 0));

  TextGridBuffer buffer;
  QVERIFY(buffer.resize(60, 3));
  view.paint(buffer, 0, 0);
  QVERIFY2(
      rowText(buffer, 0).startsWith(QStringLiteral("See bold and code here")),
      qPrintable(rowText(buffer, 0)));

  // "bold" at x=4..7: bold + underline + link URL
  for (int x = 4; x < 8; ++x) {
    const Cell &cell = buffer.cellAt(x, 0);
    QVERIFY((cell.attributes & TextAttribute::Bold) != TextAttribute::None);
    QVERIFY((cell.attributes & TextAttribute::Underline) !=
            TextAttribute::None);
    QCOMPARE(buffer.linkUrl(cell.linkId),
             QStringLiteral("https://example.org/docs"));
  }

  // "code" at x=13..16: inline code fg/bg + bold + underline + link URL
  for (int x = 13; x < 17; ++x) {
    const Cell &cell = buffer.cellAt(x, 0);
    QCOMPARE(cell.fgColor, 0xfff43f5eu);
    QCOMPARE(cell.bgColor, 0xff4c1d24u);
    QVERIFY((cell.attributes & TextAttribute::Underline) !=
            TextAttribute::None);
    QCOMPARE(buffer.linkUrl(cell.linkId),
             QStringLiteral("https://example.org/docs"));
  }
}

void MarkdownTest::wrapCodeBlocksIndentedAndBoxed() {
  const QString md = QStringLiteral(
      "```cpp\nconst int veryLongIdentifierName = 123456789;\n```\n");

  // Indented mode: wrapCodeBlocks=false truncates to 1 code line; true wraps
  // all characters.
  MdDoc doc;
  MdDocStyle style;
  style.setCodeBlockFormat(MdDocStyle::CodeBlockFormat::Indented);
  style.setCodeBlockIndent(2);
  doc.setStyle(&style);
  doc.setWrapWidth(20);
  doc.setText(md);

  int truncatedCodeLines = 0;
  for (const DocumentLine &line : doc.renderedLines()) {
    if (line.isCodeBlock)
      ++truncatedCodeLines;
  }
  QCOMPARE(truncatedCodeLines, 1);
  QVERIFY(!renderedText(doc).contains(QStringLiteral("123456789;")));

  style.setWrapCodeBlocks(true);
  int wrappedCodeLines = 0;
  for (const DocumentLine &line : doc.renderedLines()) {
    QVERIFY2(renderedWidth(line) <= doc.wrapWidth(),
             qPrintable(QStringLiteral("width %1 > %2")
                            .arg(renderedWidth(line))
                            .arg(doc.wrapWidth())));
    if (line.isCodeBlock)
      ++wrappedCodeLines;
  }
  QVERIFY(wrappedCodeLines >= 3);
  QString collapsedIndented = renderedText(doc);
  collapsedIndented.remove(QLatin1Char('\n'));
  QVERIFY(collapsedIndented.contains(QStringLiteral("veryLongIdentifierName")));
  QVERIFY(collapsedIndented.contains(QStringLiteral("123456789;")));

  // Boxed mode: wrapped rows keep vertical box borders aligned to wrapWidth.
  style.setCodeBlockFormat(MdDocStyle::CodeBlockFormat::Boxed);
  int boxedLines = 0;
  for (const DocumentLine &line : doc.renderedLines()) {
    if (!line.isCodeBlock)
      continue;
    ++boxedLines;
    QCOMPARE(renderedWidth(line), doc.wrapWidth());
  }
  QVERIFY(boxedLines >= 5); // top + >=3 content rows + bottom
}

void MarkdownTest::wrapTableCellsOpenAndBoxed() {
  const QString md = QStringLiteral(
      "| Name | Description |\n"
      "| :--- | :--- |\n"
      "| Alpha | This description wraps cleanly across rows |\n");

  // Open table
  MdDoc doc;
  MdDocStyle style;
  style.setTableFormat(MdDocStyle::TableFormat::Open);
  doc.setStyle(&style);
  doc.setWrapWidth(28);
  doc.setText(md);

  int openTruncatedRows = 0;
  for (const DocumentLine &line : doc.renderedLines()) {
    if (line.isTable)
      ++openTruncatedRows;
  }
  QCOMPARE(openTruncatedRows, 3); // header + sep + 1 truncated data row
  QVERIFY(!renderedText(doc).contains(QStringLiteral("rows")));

  style.setWrapTableCells(true);
  int openWrappedRows = 0;
  for (const DocumentLine &line : doc.renderedLines()) {
    QVERIFY2(renderedWidth(line) <= doc.wrapWidth(),
             qPrintable(QStringLiteral("open table width %1 > %2")
                            .arg(renderedWidth(line))
                            .arg(doc.wrapWidth())));
    if (line.isTable)
      ++openWrappedRows;
  }
  QVERIFY(openWrappedRows > openTruncatedRows);
  const QString openText = renderedText(doc);
  QVERIFY(openText.contains(QStringLiteral("cleanly")));
  QVERIFY(openText.contains(QStringLiteral("rows")));

  // Boxed table
  style.setTableFormat(MdDocStyle::TableFormat::Boxed);
  int boxedWrappedRows = 0;
  for (const DocumentLine &line : doc.renderedLines()) {
    if (!line.isTable)
      continue;
    ++boxedWrappedRows;
    QVERIFY2(renderedWidth(line) <= doc.wrapWidth(),
             qPrintable(QStringLiteral("boxed table width %1 > %2")
                            .arg(renderedWidth(line))
                            .arg(doc.wrapWidth())));
  }
  QVERIFY(boxedWrappedRows >=
          6); // top + header + mid + >=2 data sub-rows + bottom
  const QString boxedText = renderedText(doc);
  QVERIFY(boxedText.contains(QStringLiteral("cleanly")));
  QVERIFY(boxedText.contains(QStringLiteral("rows")));
}

void MarkdownTest::viewportReconvergesWhenLineCountCrossesDigitBoundary() {
  MdDoc document;
  document.updateViewport(34, true);
  QCOMPARE(document.wrapWidth(), 30); // 1-digit gutter ("1 │ " = 4 cols)

  // Populating a 15+ line document must automatically tighten wrapWidth for the
  // 2-digit gutter ("10 │ " = 5 cols) so no line clips past viewportWidth (34)
  // and wrapped lines have no leading space carry-over.
  document.setText(QStringLiteral(
      "# Terminal File Manager\n\n"
      "A fast, asynchronous, 3-column Miller column file manager.\n\n"
      "- Item one\n- Item two\n- Item three\n- Item four\n"
      "- Item five\n- Item six\n- Item seven\n- Item eight\n"));

  QVERIFY(document.lineCount() >= 10);
  QCOMPARE(document.lineNumberGutterWidth(), 5);
  QCOMPARE(document.wrapWidth(), 29);
  for (const DocumentLine &line : document.renderedLines()) {
    QVERIFY2(renderedWidth(line) + document.lineNumberGutterWidth() <= 34,
             qPrintable(QStringLiteral("overflowed viewport width: %1 + %2")
                            .arg(renderedWidth(line))
                            .arg(document.lineNumberGutterWidth())));
  }
  QVERIFY(!renderedText(document).contains(QStringLiteral("\n Miller")));
}

void MarkdownTest::softLineBreakInsertsSpaceInParagraph() {
  MdDoc document;
  document.setWrapWidth(80);
  document.setText(QStringLiteral("A fast file manager\nbuilt with QmlTui.\n"));

  const QString text = renderedText(document);
  QVERIFY2(text.contains(QStringLiteral("file manager built with QmlTui.")),
           qPrintable(text));
  QVERIFY(!text.contains(QStringLiteral("managerbuilt")));
}

void MarkdownTest::mdBlockAndMdViewQmlRender() {
  QQmlEngine engine;
  QQmlComponent blockComp(&engine);
  blockComp.setData(
      R"QML(
        import QtQml
        import QmlTui
        import QmlTui.Markdown

        MdBlock {
            width: 36
            markdown: "Hello ~~old~~ [site](https://qmltui.dev)\n\nSecond paragraph."
            palette {
                link: "#38bdf8"
            }
        }
        )QML",
      QUrl(QStringLiteral("qrc:/MdBlockTest.qml")));

  QVERIFY2(blockComp.isReady(), qPrintable(blockComp.errorString()));
  std::unique_ptr<QObject> blockObj(blockComp.create());
  QVERIFY(blockObj != nullptr);
  auto *blockText = qobject_cast<Text *>(blockObj.get());
  QVERIFY(blockText != nullptr);
  QCOMPARE(blockText->implicitHeight(),
           3); // line 1, blank line, line 3 (trailing blank trimmed)

  TextGridBuffer buffer;
  QVERIFY(buffer.resize(36, 4));
  blockText->setHeight(blockText->implicitHeight());
  blockText->paint(buffer, 0, 0);
  QVERIFY2(rowText(buffer, 0).startsWith(QStringLiteral("Hello old site")),
           qPrintable(rowText(buffer, 0)));
  QVERIFY((buffer.cellAt(6, 0).attributes & TextAttribute::Strikethrough) !=
          TextAttribute::None);
  QCOMPARE(buffer.cellAt(10, 0).fgColor, 0xff38bdf8u);
  QCOMPARE(buffer.linkUrl(buffer.cellAt(10, 0).linkId),
           QStringLiteral("https://qmltui.dev"));
  QVERIFY2(rowText(buffer, 2).startsWith(QStringLiteral("Second paragraph.")),
           qPrintable(rowText(buffer, 2)));

  // Verify MdView works even without an explicit MdViewStyle (uses internal
  // terminal-safe fallback).
  QQmlComponent viewComp(&engine);
  viewComp.setData(
      R"QML(
        import QtQml
        import QmlTui
        import QmlTui.Markdown

        MdView {
            width: 40
            height: 6
            document: MdDoc {
                text: "# Title\n\nBody with [link](https://example.com)"
            }
        }
        )QML",
      QUrl(QStringLiteral("qrc:/MdViewTest.qml")));

  QVERIFY2(viewComp.isReady(), qPrintable(viewComp.errorString()));
  std::unique_ptr<QObject> viewObj(viewComp.create());
  QVERIFY(viewObj != nullptr);
  auto *viewArea = qobject_cast<TextArea *>(viewObj.get());
  QVERIFY(viewArea != nullptr);

  TextGridBuffer viewBuf;
  QVERIFY(viewBuf.resize(40, 6));
  viewArea->paint(viewBuf, 0, 0);
  QVERIFY2(rowText(viewBuf, 0).contains(QStringLiteral("Title")),
           qPrintable(rowText(viewBuf, 0)));
  bool foundOsc8Link = false;
  for (int y = 0; y < viewBuf.height(); ++y) {
    for (int x = 0; x < viewBuf.width(); ++x) {
      const uint32_t linkId = viewBuf.cellAt(x, y).linkId;
      if (linkId != 0 &&
          viewBuf.linkUrl(linkId) == QStringLiteral("https://example.com"))
        foundOsc8Link = true;
    }
  }
  QVERIFY(foundOsc8Link);
}

QTEST_MAIN(MarkdownTest)
#include "tst_markdown.moc"
