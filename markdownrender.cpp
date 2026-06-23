#include <QTextDocument>
#include "markdownrenderer.h"

QString MarkdownRenderer::toHtml(const QString& markdown) {
  QTextDocument doc;
  doc.setMarkdown(markdown);
  return doc.toHtml();
}

QString MarkdownRenderer::toMarkdown(const QString& html) {
  QTextDocument doc;
  doc.setHtml(html);
  return doc.toMarkdown();
}
