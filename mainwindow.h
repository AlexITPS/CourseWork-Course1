#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QCalendarWidget>
#include <QLineEdit>
#include <QMainWindow>
#include <QTextEdit>
#include <QToolButton>
#include <QTreeWidget>
#include "database.h"
#include "notificationmanager.h"
#include "textgenerator.h"

class MainWindow : public QMainWindow {
  Q_OBJECT
 public:
  MainWindow(QWidget* parent = nullptr);
  ~MainWindow();

 private slots:
  void onAddNoteButtonClicked();
  void onAddGoalButtonClicked();
  void onGenerateTextButtonClicked();
  void onTreeItemClicked(QTreeWidgetItem* item, int column);
  void onContentChanged();
  void onDeleteItem();
  void onSearchTextChanged(const QString& text);
  void onSearchButtonClicked();

 private:
  bool requestPassword();
  int passwordAttempts = 3;
  void updateTreeWidget(const QString& searchText = "");
  void keyPressEvent(QKeyEvent* event) override;

  QTreeWidget* treeWidget;
  QToolButton* addNoteButton;
  QToolButton* addGoalButton;
  QToolButton* generateTextButton;
  QToolButton* searchButton;
  QLineEdit* searchEdit;
  QTextEdit* contentEditor;
  Database* db;
  TextGenerator* textGenerator;
  int currentItemId;
  bool m_isRendered = true;
  QString currentItemType;
  NotificationManager* notificationManager;
};

#endif  // MAINWINDOW_H
