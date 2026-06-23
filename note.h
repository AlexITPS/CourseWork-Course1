#ifndef NOTE_H
#define NOTE_H

#include <QString>

class Note {
 public:
  Note();
  int id() const;
  void setId(int id);
  QString title() const;
  void setTitle(const QString& title);
  QString description() const;
  void setDescription(const QString& description);

 private:
  int m_id;
  QString m_title;
  QString m_description;
};

#endif  // NOTE_H
