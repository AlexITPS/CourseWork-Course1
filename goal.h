#ifndef GOAL_H
#define GOAL_H

#include <QDate>
#include <QString>

class Goal {
 public:
  Goal();
  int id() const;
  void setId(int id);
  QString title() const;
  void setTitle(const QString& title);
  QString description() const;
  void setDescription(const QString& description);
  QDate date() const;
  void setDate(const QDate& date);
  int intervalHours() const;
  void setIntervalHours(int hours);

 private:
  int m_id;
  QString m_title;
  QString m_description;
  QDate m_date;
  int m_intervalHours;
};

#endif  // GOAL_H
