#ifndef NOTEEDITOR_H
#define NOTEEDITOR_H

#include <QDialog>
#include "note.h"

class QLineEdit;
class QTextEdit;

class NoteEditor : public QDialog {
  Q_OBJECT
 public:
  explicit NoteEditor(const Note& note, QWidget* parent = nullptr);
  ~NoteEditor();

 signals:
  void noteSaved();

 private slots:
  void onSaveButtonClicked();
  void onCancelButtonClicked();

 private:
  Note m_note;
  QLineEdit* titleEdit;
  QTextEdit* descriptionEdit;
};

#endif  // NOTEEDITOR_H
