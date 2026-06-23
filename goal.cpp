#include "goal.h"

Goal::Goal() : m_id(0), m_intervalHours(4) {}

int Goal::id() const {
  return m_id;
}

void Goal::setId(int id) {
  m_id = id;
}

QString Goal::title() const {
  return m_title;
}

void Goal::setTitle(const QString& title) {
  m_title = title;
}

QString Goal::description() const {
  return m_description;
}

void Goal::setDescription(const QString& description) {
  m_description = description;
}

QDate Goal::date() const {
  return m_date;
}

void Goal::setDate(const QDate& date) {
  m_date = date;
}

int Goal::intervalHours() const {
  return m_intervalHours;
}

void Goal::setIntervalHours(int hours) {
  m_intervalHours = hours;
}
