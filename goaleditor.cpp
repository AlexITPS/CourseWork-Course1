#include "goaleditor.h"
#include <QDebug>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include "database.h"

GoalEditor::GoalEditor(Database* db, const Goal& goal, QWidget* parent)
    : QDialog(parent), m_goal(goal), m_db(db) {
  setModal(true);
  QVBoxLayout* layout = new QVBoxLayout(this);

  titleEdit = new QLineEdit(m_goal.title(), this);
  descriptionEdit = new QTextEdit(m_goal.description(), this);
  descriptionEdit->setAcceptRichText(false);
  descriptionEdit->setWordWrapMode(QTextOption::NoWrap);

  dateEdit = new QCalendarWidget(this);
  dateEdit->setSelectedDate(m_goal.date().isValid() ? m_goal.date()
                                                    : QDate::currentDate());

  intervalSpinBox = new QSpinBox(this);
  intervalSpinBox->setRange(1, 24);
  intervalSpinBox->setValue(m_goal.intervalHours() > 0 ? m_goal.intervalHours()
                                                       : 4);

  QPushButton* saveButton = new QPushButton("Сохранить", this);
  QPushButton* cancelButton = new QPushButton("Отмена", this);

  layout->addWidget(new QLabel("Название:", this));
  layout->addWidget(titleEdit);
  layout->addWidget(new QLabel("Описание:", this));
  layout->addWidget(descriptionEdit);
  layout->addWidget(new QLabel("Дата:", this));
  layout->addWidget(dateEdit);
  layout->addWidget(new QLabel("Интервал уведомлений (часы):", this));
  layout->addWidget(intervalSpinBox);
  layout->addWidget(saveButton);
  layout->addWidget(cancelButton);

  connect(saveButton, &QPushButton::clicked, this,
          &GoalEditor::onSaveButtonClicked);
  connect(cancelButton, &QPushButton::clicked, this,
          &GoalEditor::onCancelButtonClicked);
}

GoalEditor::~GoalEditor() {}

void GoalEditor::onSaveButtonClicked() {
  QString title = titleEdit->text();
  if (title.isEmpty()) {
    QMessageBox::warning(this, "Ошибка", "Название цели не может быть пустым.");
    return;
  }

  m_goal.setTitle(title);
  m_goal.setDescription(descriptionEdit->toPlainText());
  m_goal.setDate(dateEdit->selectedDate());
  m_goal.setIntervalHours(intervalSpinBox->value());

  if (m_goal.date() < QDate::currentDate()) {
    QMessageBox::warning(
        this, "Ошибка",
        "Выбрана прошедшая дата. Уведомления не будут отправлены.");
    return;
  }

  if (m_goal.id() == 0) {
    int newId = m_db->addGoal(m_goal);
    if (newId >= 0) {
      m_goal.setId(newId);
      qDebug() << "Added new goal with ID:" << newId;
    } else {
      QMessageBox::warning(this, "Ошибка",
                           "Не удалось добавить цель в базу данных.");
      return;
    }
  } else {
    m_db->updateGoal(m_goal);
    qDebug() << "Updated goal with ID:" << m_goal.id();
  }

  emit goalSaved();
  accept();
}

void GoalEditor::onCancelButtonClicked() {
  reject();
}
