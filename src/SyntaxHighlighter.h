#pragma once

#include <QList>
#include <QString>
#include <QmlTui/Core/Primitives/Cell.h>

#include "MdRole.h"

namespace qmltui::markdown {

// Single syntax-highlighted token produced by
// SyntaxHighlighter::highlightLine().
struct StyledSpan {
  QString text;
  MdRole foreground = MdRole::Code;
  MdRole background = MdRole::Transparent;
  TextAttribute attributes = TextAttribute::None;
};

// Lightweight line-oriented syntax tokenizer supporting 13 common languages.
class SyntaxHighlighter {
public:
  enum class Language {
    None,
    Cpp,
    Qml,
    JavaScript,
    Python,
    Bash,
    Rust,
    Json,
    CMake,
    Markdown,
    Haskell,
    Go,
    Yaml,
    Html
  };

  static Language detectLanguage(const QString &langTag);
  static QList<StyledSpan> highlightLine(const QString &line, Language lang);

private:
  static bool isKeyword(const QString &word, Language lang);
  static bool isType(const QString &word, Language lang);
};

} // namespace qmltui::markdown
