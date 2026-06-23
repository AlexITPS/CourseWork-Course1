#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include "goal.h"
#include "note.h"

class Database : public QObject {
  Q_OBJECT
 public:
  explicit Database(QObject* parent = nullptr);
  ~Database();
  bool createTables();
  bool resetDatabase();
  QList<Note> getNotes();
  Note getNote(int id);
  void addNote(const Note& note);
  void updateNote(const Note& note);
  QList<Goal> getGoals();
  Goal getGoal(int id);
  int addGoal(const Goal& goal);
  void updateGoal(const Goal& goal);
  void deleteNote(int id);
  void deleteGoal(int id);
  bool noteExists(const QString& title);
  bool goalExists(const QString& title);
  bool initializeDatabase(const QString& password);
  bool verifyPassword(const QString& password);
  bool isDatabaseInitialized();

 private:
  QSqlDatabase db;
  bool openDatabase(const QString& password);
};

#endif  // DATABASE_H
