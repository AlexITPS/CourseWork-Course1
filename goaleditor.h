#ifndef GOALEDITOR_H
#define GOALEDITOR_H

#include <QCalendarWidget>
#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QTextEdit>
#include "database.h"
#include "goal.h"

class GoalEditor : public QDialog {
  Q_OBJECT
 public:
  explicit GoalEditor(Database* db, const Goal& goal = Goal(),
                      QWidget* parent = nullptr);
  ~GoalEditor();

 signals:
  void goalSaved();

 private slots:
  void onSaveButtonClicked();
  void onCancelButtonClicked();

 private:
  Goal m_goal;
  QLineEdit* titleEdit;
  QTextEdit* descriptionEdit;
  QCalendarWidget* dateEdit;
  QSpinBox* intervalSpinBox;
  Database* m_db;
};

#endif  // GOALEDITOR_H
