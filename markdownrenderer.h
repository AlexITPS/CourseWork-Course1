#ifndef MARKDOWNRENDERER_H
#define MARKDOWNRENDERER_H

#include <QString>

class MarkdownRenderer {
 public:
  static QString toHtml(const QString& markdown);
  static QString toMarkdown(const QString& html);
};

#endif  // MARKDOWNRENDERER_H
