#include "noteeditor.h"
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>
#include "database.h"

NoteEditor::NoteEditor(const Note& note, QWidget* parent)
    : QDialog(parent), m_note(note) {
  setModal(true);
  QVBoxLayout* layout = new QVBoxLayout(this);
  titleEdit = new QLineEdit(m_note.title(), this);
  descriptionEdit = new QTextEdit(m_note.description(), this);
  descriptionEdit->setAcceptRichText(false);
  descriptionEdit->setWordWrapMode(QTextOption::NoWrap);
  QPushButton* saveButton = new QPushButton("Сохранить", this);
  QPushButton* cancelButton = new QPushButton("Отмена", this);

  layout->addWidget(titleEdit);
  layout->addWidget(descriptionEdit);
  layout->addWidget(saveButton);
  layout->addWidget(cancelButton);

  connect(saveButton, &QPushButton::clicked, this,
          &NoteEditor::onSaveButtonClicked);
  connect(cancelButton, &QPushButton::clicked, this,
          &NoteEditor::onCancelButtonClicked);
}

NoteEditor::~NoteEditor() {}

void NoteEditor::onSaveButtonClicked() {
  m_note.setTitle(titleEdit->text());
  m_note.setDescription(descriptionEdit->toPlainText());
  Database* db = qobject_cast<Database*>(parent()->findChild<Database*>());
  if (!db) {
    qDebug() << "Error: Database not found";
    return;
  }
  if (m_note.id() == 0) {
    db->addNote(m_note);
  } else {
    db->updateNote(m_note);
  }
  emit noteSaved();
  accept();
}

void NoteEditor::onCancelButtonClicked() {
  reject();
}
