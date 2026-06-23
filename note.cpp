#include "note.h"

Note::Note() : m_id(0) {}

int Note::id() const {
  return m_id;
}

void Note::setId(int id) {
  m_id = id;
}

QString Note::title() const {
  return m_title;
}

void Note::setTitle(const QString& title) {
  m_title = title;
}

QString Note::description() const {
  return m_description;
}

void Note::setDescription(const QString& description) {
  m_description = description;
}
