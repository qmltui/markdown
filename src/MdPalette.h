#pragma once

#include <QMetaType>
#include <QmlTui/Core/Primitives/Color.h>
#include <QtQml/qqmlregistration.h>

#include "MdRole.h"

namespace qmltui::markdown {

// Value-type semantic color palette for QmlTui.Markdown components.
// Defaults use terminal-native default/ANSI colors so documents remain legible
// on both dark and light terminals; applications may override any token with
// hex strings, CSS names, "ansi:*", "default", "transparent", or QmlTui.rgba().
class MdPalette {
  Q_GADGET
  QML_VALUE_TYPE(mdPalette)
  QML_STRUCTURED_VALUE

  Q_PROPERTY(qmltui::Color text MEMBER m_text)
  Q_PROPERTY(qmltui::Color textMuted MEMBER m_textMuted)
  Q_PROPERTY(qmltui::Color heading MEMBER m_heading)
  Q_PROPERTY(qmltui::Color heading1Bg MEMBER m_heading1Bg)
  Q_PROPERTY(qmltui::Color heading2 MEMBER m_heading2)
  Q_PROPERTY(qmltui::Color heading3 MEMBER m_heading3)
  Q_PROPERTY(qmltui::Color heading4 MEMBER m_heading4)
  Q_PROPERTY(qmltui::Color heading5 MEMBER m_heading5)
  Q_PROPERTY(qmltui::Color code MEMBER m_code)
  Q_PROPERTY(qmltui::Color codeBg MEMBER m_codeBg)
  Q_PROPERTY(qmltui::Color inlineCode MEMBER m_inlineCode)
  Q_PROPERTY(qmltui::Color inlineCodeBg MEMBER m_inlineCodeBg)
  Q_PROPERTY(qmltui::Color quote MEMBER m_quote)
  Q_PROPERTY(qmltui::Color border MEMBER m_border)
  Q_PROPERTY(qmltui::Color link MEMBER m_link)
  Q_PROPERTY(qmltui::Color success MEMBER m_success)
  Q_PROPERTY(qmltui::Color warning MEMBER m_warning)
  Q_PROPERTY(qmltui::Color syntaxKeyword MEMBER m_syntaxKeyword)
  Q_PROPERTY(qmltui::Color syntaxType MEMBER m_syntaxType)
  Q_PROPERTY(qmltui::Color syntaxFunction MEMBER m_syntaxFunction)
  Q_PROPERTY(qmltui::Color syntaxString MEMBER m_syntaxString)
  Q_PROPERTY(qmltui::Color syntaxComment MEMBER m_syntaxComment)
  Q_PROPERTY(qmltui::Color syntaxNumber MEMBER m_syntaxNumber)
  Q_PROPERTY(qmltui::Color syntaxPreprocessor MEMBER m_syntaxPreprocessor)
  Q_PROPERTY(qmltui::Color syntaxSymbol MEMBER m_syntaxSymbol)
  Q_PROPERTY(qmltui::Color searchMatchBg MEMBER m_searchMatchBg)
  Q_PROPERTY(qmltui::Color searchMatchFg MEMBER m_searchMatchFg)
  Q_PROPERTY(qmltui::Color activeMatchBg MEMBER m_activeMatchBg)
  Q_PROPERTY(qmltui::Color activeMatchFg MEMBER m_activeMatchFg)

public:
  MdPalette() = default;
  ~MdPalette() = default;

  bool operator==(const MdPalette &other) const {
    return m_text == other.m_text && m_textMuted == other.m_textMuted &&
           m_heading == other.m_heading && m_heading1Bg == other.m_heading1Bg &&
           m_heading2 == other.m_heading2 && m_heading3 == other.m_heading3 &&
           m_heading4 == other.m_heading4 && m_heading5 == other.m_heading5 &&
           m_code == other.m_code && m_codeBg == other.m_codeBg &&
           m_inlineCode == other.m_inlineCode &&
           m_inlineCodeBg == other.m_inlineCodeBg && m_quote == other.m_quote &&
           m_border == other.m_border && m_link == other.m_link &&
           m_success == other.m_success && m_warning == other.m_warning &&
           m_syntaxKeyword == other.m_syntaxKeyword &&
           m_syntaxType == other.m_syntaxType &&
           m_syntaxFunction == other.m_syntaxFunction &&
           m_syntaxString == other.m_syntaxString &&
           m_syntaxComment == other.m_syntaxComment &&
           m_syntaxNumber == other.m_syntaxNumber &&
           m_syntaxPreprocessor == other.m_syntaxPreprocessor &&
           m_syntaxSymbol == other.m_syntaxSymbol &&
           m_searchMatchBg == other.m_searchMatchBg &&
           m_searchMatchFg == other.m_searchMatchFg &&
           m_activeMatchBg == other.m_activeMatchBg &&
           m_activeMatchFg == other.m_activeMatchFg;
  }
  bool operator!=(const MdPalette &other) const { return !(*this == other); }

  uint32_t resolvedText() const {
    return resolveArgb(m_text, Color::DefaultTag);
  }
  uint32_t resolvedTextMuted() const {
    return resolveArgb(m_textMuted, Color::fromAnsiIndex(8).argb32());
  }
  uint32_t resolvedHeading() const {
    return resolveArgb(m_heading, Color::fromAnsiIndex(14).argb32());
  }
  uint32_t resolvedHeading1Bg() const {
    return resolveArgb(m_heading1Bg, Color::fromAnsiIndex(4).argb32());
  }
  uint32_t resolvedHeading2() const {
    return resolveArgb(m_heading2, Color::fromAnsiIndex(3).argb32());
  }
  uint32_t resolvedHeading3() const {
    return resolveArgb(m_heading3, Color::fromAnsiIndex(5).argb32());
  }
  uint32_t resolvedHeading4() const {
    return resolveArgb(m_heading4, Color::fromAnsiIndex(2).argb32());
  }
  uint32_t resolvedHeading5() const {
    return resolveArgb(m_heading5, Color::fromAnsiIndex(6).argb32());
  }
  uint32_t resolvedCode() const {
    return resolveArgb(m_code, Color::fromAnsiIndex(3).argb32());
  }
  uint32_t resolvedCodeBg() const {
    return resolveArgb(m_codeBg, Color::DefaultTag);
  }
  uint32_t resolvedInlineCode() const {
    return resolveArgb(m_inlineCode, resolvedCode());
  }
  uint32_t resolvedInlineCodeBg() const {
    return resolveArgb(m_inlineCodeBg, Color::DefaultTag);
  }
  uint32_t resolvedQuote() const {
    return resolveArgb(m_quote, Color::fromAnsiIndex(6).argb32());
  }
  uint32_t resolvedBorder() const {
    return resolveArgb(m_border, Color::fromAnsiIndex(8).argb32());
  }
  uint32_t resolvedLink() const {
    return resolveArgb(m_link, Color::fromAnsiIndex(6).argb32());
  }
  uint32_t resolvedSuccess() const {
    return resolveArgb(m_success, Color::fromAnsiIndex(2).argb32());
  }
  uint32_t resolvedWarning() const {
    return resolveArgb(m_warning, Color::fromAnsiIndex(3).argb32());
  }
  uint32_t resolvedSearchMatchBg() const {
    return resolveArgb(m_searchMatchBg, Color::fromAnsiIndex(3).argb32());
  }
  uint32_t resolvedSearchMatchFg() const {
    return resolveArgb(m_searchMatchFg, Color::fromAnsiIndex(0).argb32());
  }
  uint32_t resolvedActiveMatchBg() const {
    return resolveArgb(m_activeMatchBg, Color::fromAnsiIndex(6).argb32());
  }
  uint32_t resolvedActiveMatchFg() const {
    return resolveArgb(m_activeMatchFg, Color::fromAnsiIndex(0).argb32());
  }
  uint32_t resolvedSyntaxFunction() const {
    return resolveArgb(m_syntaxFunction, Color::fromAnsiIndex(2).argb32());
  }

  uint32_t resolve(MdRole role) const {
    switch (role) {
    case MdRole::Transparent:
      return 0u;
    case MdRole::Text:
      return resolvedText();
    case MdRole::TextMuted:
      return resolvedTextMuted();
    case MdRole::Heading1:
      return resolvedHeading();
    case MdRole::Heading1Bg:
      return resolvedHeading1Bg();
    case MdRole::Heading2:
      return resolvedHeading2();
    case MdRole::Heading3:
      return resolvedHeading3();
    case MdRole::Heading4:
      return resolvedHeading4();
    case MdRole::Heading5:
      return resolvedHeading5();
    case MdRole::Heading6:
      return resolvedTextMuted();
    case MdRole::Link:
      return resolvedLink();
    case MdRole::Code:
      return resolvedCode();
    case MdRole::CodeBackground:
      return resolvedCodeBg();
    case MdRole::InlineCode:
      return resolvedInlineCode();
    case MdRole::InlineCodeBackground:
      return resolvedInlineCodeBg();
    case MdRole::Quote:
      return resolvedQuote();
    case MdRole::Border:
      return resolvedBorder();
    case MdRole::Success:
      return resolvedSuccess();
    case MdRole::Warning:
      return resolvedWarning();
    case MdRole::SyntaxKeyword:
      return resolveArgb(m_syntaxKeyword, Color::fromAnsiIndex(5).argb32());
    case MdRole::SyntaxType:
      return resolveArgb(m_syntaxType, Color::fromAnsiIndex(6).argb32());
    case MdRole::SyntaxFunction:
      return resolvedSyntaxFunction();
    case MdRole::SyntaxString:
      return resolveArgb(m_syntaxString, Color::fromAnsiIndex(2).argb32());
    case MdRole::SyntaxComment:
      return resolveArgb(m_syntaxComment, Color::fromAnsiIndex(8).argb32());
    case MdRole::SyntaxNumber:
      return resolveArgb(m_syntaxNumber, Color::fromAnsiIndex(3).argb32());
    case MdRole::SyntaxPreprocessor:
      return resolveArgb(m_syntaxPreprocessor,
                         Color::fromAnsiIndex(5).argb32());
    case MdRole::SyntaxSymbol:
      return resolveArgb(m_syntaxSymbol, Color::fromAnsiIndex(1).argb32());
    }
    return resolvedText();
  }

  Color m_text = Color::defaultColor();
  Color m_textMuted = Color::fromAnsiIndex(8);
  Color m_heading = Color::fromAnsiIndex(14);
  Color m_heading1Bg = Color::fromAnsiIndex(4);
  Color m_heading2 = Color::fromAnsiIndex(3);
  Color m_heading3 = Color::fromAnsiIndex(5);
  Color m_heading4 = Color::fromAnsiIndex(2);
  Color m_heading5 = Color::fromAnsiIndex(6);
  Color m_code = Color::fromAnsiIndex(3);
  Color m_codeBg = Color::transparent();
  Color m_inlineCode = Color::fromAnsiIndex(3);
  Color m_inlineCodeBg = Color::transparent();
  Color m_quote = Color::fromAnsiIndex(6);
  Color m_border = Color::fromAnsiIndex(8);
  Color m_link = Color::fromAnsiIndex(6);
  Color m_success = Color::fromAnsiIndex(2);
  Color m_warning = Color::fromAnsiIndex(3);
  Color m_syntaxKeyword = Color::fromAnsiIndex(5);
  Color m_syntaxType = Color::fromAnsiIndex(6);
  Color m_syntaxFunction = Color::fromAnsiIndex(2);
  Color m_syntaxString = Color::fromAnsiIndex(2);
  Color m_syntaxComment = Color::fromAnsiIndex(8);
  Color m_syntaxNumber = Color::fromAnsiIndex(3);
  Color m_syntaxPreprocessor = Color::fromAnsiIndex(5);
  Color m_syntaxSymbol = Color::fromAnsiIndex(1);
  Color m_searchMatchBg = Color::fromAnsiIndex(3);
  Color m_searchMatchFg = Color::fromAnsiIndex(0);
  Color m_activeMatchBg = Color::fromAnsiIndex(6);
  Color m_activeMatchFg = Color::fromAnsiIndex(0);

private:
  static uint32_t resolveArgb(Color c, uint32_t fallback) {
    if (!c.isValid())
      return fallback;
    if (c.isTransparent())
      return 0u;
    return c.argb32();
  }
};

} // namespace qmltui::markdown

Q_DECLARE_METATYPE(qmltui::markdown::MdPalette)
