#ifndef STYLES_H
#define STYLES_H

#include <QString>

class Styles {
 public:
  static QString mainWindowStyle() {
    return QString(
        "QMainWindow {"
        "    background-color: #1a1a1a;"
        "}");
  }

  static QString toolButtonStyle() {
    return QString(
        "QToolButton {"
        "    background-color: #252525;"
        "    border: none;"
        "    border-radius: 4px;"
        "    padding: 6px;"
        "    margin: 4px;"
        "}"
        "QToolButton:hover {"
        "    background-color: #7f6df2;"
        "}"
        "QToolButton:pressed {"
        "    background-color: #5b4db8;"
        "}");
  }

  static QString treeWidgetStyle() {
    return QString(
        "QTreeWidget {"
        "    background-color: #1a1a1a;"
        "    color: #ffffff;"
        "    border: none;"
        "    border-radius: 4px;"
        "}"
        "QTreeWidget::item {"
        "    padding: 4px;"
        "}"
        "QTreeWidget::item:selected {"
        "    background-color: #7f6df2;"
        "    color: #ffffff;"
        "}"
        "QHeaderView::section {"
        "    background-color: #252525;"
        "    color: #ffffff;"
        "    padding: 4px;"
        "    border: none;"
        "}");
  }

  static QString lineEditStyle() {
    return QString(
        "QLineEdit {"
        "    background-color: #252525;"
        "    color: #ffffff;"
        "    border: 1px solid #7f6df2;"
        "    border-radius: 4px;"
        "    padding: 6px;"
        "}"
        "QLineEdit:focus {"
        "    border: 1px solid #7f6df2;"
        "}");
  }

  static QString textEditStyle() {
    return QString(
        "QTextEdit {"
        "    background-color: #202020;"
        "    color: #ffffff;"
        "    font-family: 'Arial';"
        "    font-size: 14px;"
        "    padding: 10px;"
        "    border: none;"
        "    border-radius: 4px;"
        "}"
        "h1 { color: #569CD6; }"
        "h2 { color: #4EC9B0; }"
        "strong { color: #DCDCAA; }"
        "em { color: #CE9178; }"
        "code { background: #1E1E1E; }");
  }

  static QString dialogStyle() {
    return QString(
        "QDialog {"
        "    background-color: #1a1a1a;"
        "    color: #ffffff;"
        "}"
        "QLabel {"
        "    color: #ffffff;"
        "}"
        "QComboBox {"
        "    background-color: #252525;"
        "    color: #ffffff;"
        "    border: 1px solid #7f6df2;"
        "    border-radius: 4px;"
        "    padding: 6px;"
        "}"
        "QComboBox::drop-down {"
        "    border: none;"
        "}"
        "QComboBox QAbstractItemView {"
        "    background-color: #252525;"
        "    color: #ffffff;"
        "    selection-background-color: #7f6df2;"
        "}"
        "QPushButton {"
        "    background-color: #7f6df2;"
        "    color: #ffffff;"
        "    border: none;"
        "    border-radius: 4px;"
        "    padding: 6px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #5b4db8;"
        "}"
        "QSpinBox {"
        "    background-color: #252525;"
        "    color: #ffffff;"
        "    border: 1px solid #7f6df2;"
        "    border-radius: 4px;"
        "    padding: 6px;"
        "}"
        "QSpinBox::up-button, QSpinBox::down-button {"
        "    background-color: #252525;"
        "    border: none;"
        "    width: 16px;"
        "}"
        "QSpinBox::up-arrow, QSpinBox::down-arrow {"
        "    image: none;"
        "    width: 8px;"
        "    height: 8px;"
        "}"
        "QSpinBox::up-button:hover, QSpinBox::down-button:hover {"
        "    background-color: #7f6df2;"
        "}");
  }

  static QString splitterStyle() {
    return QString(
        "QSplitter::handle {"
        "    background-color: #252525;"
        "    width: 4px;"
        "}"
        "QSplitter::handle:hover {"
        "    background-color: #7f6df2;"
        "}");
  }
};

#endif  // STYLES_H
