#include "database.h"
#include <QCryptographicHash>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QSettings>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QUuid>

Database::Database(QObject* parent) : QObject(parent) {
  QString dbPath =
      QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) +
      "/myapp/notes.db";
  QDir().mkpath(QFileInfo(dbPath).absolutePath());
  db = QSqlDatabase::addDatabase("QSQLITE");
  db.setDatabaseName(dbPath);
}

Database::~Database() {
  if (db.isOpen()) {
    db.close();
  }
}

bool Database::openDatabase(const QString& password) {
  if (db.isOpen()) {
    db.close();
  }
  db.open();
  QSqlQuery query;
  QString escapedPassword = password;
  escapedPassword.replace("'", "''");
  if (!query.exec(QString("PRAGMA key = '%1';").arg(escapedPassword))) {
    qDebug() << "Failed to set PRAGMA key:" << query.lastError().text();
    db.close();
    return false;
  } else {
    query.next();
    qDebug() << "SQLCipher version:" << query.value(0).toString();
  }
  if (!query.exec("PRAGMA cipher_version;")) {
    qDebug() << "SQLCipher not available:" << query.lastError().text();
    db.close();
    return false;
  }
  if (!query.exec("SELECT count(*) FROM sqlite_master;")) {
    qDebug() << "Failed to access database:" << query.lastError().text();
    db.close();
    return false;
  }
  return true;
}

bool Database::initializeDatabase(const QString& password) {
  if (!openDatabase(password)) {
    return false;
  }
  QString salt = QUuid::createUuid().toString();
  QCryptographicHash hash(QCryptographicHash::Sha256);
  hash.addData((password + salt).toUtf8());
  QString hashedPassword = hash.result().toHex();
  QSettings settings(
      QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) +
          "/myapp/config.ini",
      QSettings::IniFormat);
  settings.setValue("security/hashed_password", hashedPassword);
  settings.setValue("security/salt", salt);
  return createTables();
}

bool Database::verifyPassword(const QString& password) {
  QSettings settings(
      QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) +
          "/myapp/config.ini",
      QSettings::IniFormat);
  QString storedHash = settings.value("security/hashed_password").toString();
  QString salt = settings.value("security/salt").toString();
  if (storedHash.isEmpty() || salt.isEmpty()) {
    return false;
  }
  QCryptographicHash hash(QCryptographicHash::Sha256);
  hash.addData((password + salt).toUtf8());
  QString inputHash = hash.result().toHex();
  if (inputHash != storedHash) {
    return false;
  }
  return openDatabase(password);
}

bool Database::isDatabaseInitialized() {
  QSettings settings(
      QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) +
          "/myapp/config.ini",
      QSettings::IniFormat);
  return settings.contains("security/hashed_password") &&
         QFile::exists(db.databaseName());
}

bool Database::createTables() {
  QSqlQuery query;
  if (!query.exec("CREATE TABLE IF NOT EXISTS notes (id INTEGER PRIMARY KEY "
                  "AUTOINCREMENT, title TEXT CHECK(LENGTH(title) <= 255), "
                  "description TEXT)")) {
    qDebug() << "Не удалось создать таблицу заметок:"
             << query.lastError().text();
    return false;
  }
  if (!query.exec("CREATE TABLE IF NOT EXISTS goals (id INTEGER PRIMARY KEY "
                  "AUTOINCREMENT, title TEXT CHECK(LENGTH(title) <= 255), "
                  "description TEXT, date TEXT, interval_hours INTEGER)")) {
    qDebug() << "Не удалось создать таблицу целей:" << query.lastError().text();
    return false;
  }
  if (!query.exec(
          "CREATE INDEX IF NOT EXISTS idx_notes_title ON notes(title)")) {
    qDebug() << "Не удалось создать индекс для заметок:"
             << query.lastError().text();
  }
  if (!query.exec(
          "CREATE INDEX IF NOT EXISTS idx_goals_title ON goals(title)")) {
    qDebug() << "Не удалось создать индекс для целей:"
             << query.lastError().text();
  }
  return true;
}

bool Database::resetDatabase() {
  if (db.isOpen()) {
    db.close();
  }
  QString dbPath = db.databaseName();
  QString configPath =
      QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) +
      "/myapp/config.ini";
  if (QFile::exists(dbPath)) {
    if (!QFile::remove(dbPath)) {
      qDebug() << "Не удалось удалить notes.db";
      return false;
    }
  }
  if (QFile::exists(configPath)) {
    if (!QFile::remove(configPath)) {
      qDebug() << "Не удалось удалить config.ini";
      return false;
    }
  }
  return true;
}

QList<Note> Database::getNotes() {
  QList<Note> notes;
  QSqlQuery query("SELECT id, title, description FROM notes");
  if (!query.exec()) {
    qDebug() << "Не удалось получить заметки:" << query.lastError().text();
    return notes;
  }
  while (query.next()) {
    Note note;
    note.setId(query.value(0).toInt());
    note.setTitle(query.value(1).toString());
    note.setDescription(query.value(2).toString());
    notes.append(note);
  }
  return notes;
}

Note Database::getNote(int id) {
  Note note;
  QSqlQuery query;
  query.prepare("SELECT id, title, description FROM notes WHERE id = ?");
  query.addBindValue(id);
  if (query.exec() && query.next()) {
    note.setId(query.value(0).toInt());
    note.setTitle(query.value(1).toString());
    note.setDescription(query.value(2).toString());
  } else if (!query.exec()) {
    qDebug() << "Не удалось получить заметку:" << query.lastError().text();
  }
  return note;
}

void Database::addNote(const Note& note) {
  QSqlQuery query;
  query.prepare("INSERT INTO notes (title, description) VALUES (?, ?)");
  query.addBindValue(note.title());
  query.addBindValue(note.description());
  if (!query.exec()) {
    qDebug() << "Не удалось добавить заметку:" << query.lastError().text();
  }
}

void Database::updateNote(const Note& note) {
  QSqlQuery query;
  query.prepare("UPDATE notes SET title = ?, description = ? WHERE id = ?");
  query.addBindValue(note.title());
  query.addBindValue(note.description());
  query.addBindValue(note.id());
  if (!query.exec()) {
    qDebug() << "Не удалось обновить заметку:" << query.lastError().text();
  }
}

QList<Goal> Database::getGoals() {
  QList<Goal> goals;
  QSqlQuery query(
      "SELECT id, title, description, date, interval_hours FROM goals");
  if (!query.exec()) {
    qDebug() << "Не удалось получить цели:" << query.lastError().text();
    return goals;
  }
  while (query.next()) {
    Goal goal;
    goal.setId(query.value(0).toInt());
    goal.setTitle(query.value(1).toString());
    goal.setDescription(query.value(2).toString());
    goal.setDate(QDate::fromString(query.value(3).toString(), "dd.MM.yyyy"));
    goal.setIntervalHours(query.value(4).toInt());
    goals.append(goal);
  }
  return goals;
}

Goal Database::getGoal(int id) {
  Goal goal;
  QSqlQuery query;
  query.prepare(
      "SELECT id, title, description, date, interval_hours FROM goals WHERE id "
      "= ?");
  query.addBindValue(id);
  if (query.exec() && query.next()) {
    goal.setId(query.value(0).toInt());
    goal.setTitle(query.value(1).toString());
    goal.setDescription(query.value(2).toString());
    goal.setDate(QDate::fromString(query.value(3).toString(), "dd.MM.yyyy"));
    goal.setIntervalHours(query.value(4).toInt());
  } else if (!query.exec()) {
    qDebug() << "Не удалось получить цель:" << query.lastError().text();
  }
  return goal;
}

int Database::addGoal(const Goal& goal) {
  QSqlQuery query;
  query.prepare(
      "INSERT INTO goals (title, description, date, interval_hours) VALUES (?, "
      "?, ?, ?)");
  query.addBindValue(goal.title());
  query.addBindValue(goal.description());
  query.addBindValue(goal.date().toString("dd.MM.yyyy"));
  query.addBindValue(goal.intervalHours());
  if (!query.exec()) {
    qDebug() << "Failed to add goal:" << query.lastError().text();
    return -1;
  }
  return query.lastInsertId().toInt();
}

void Database::updateGoal(const Goal& goal) {
  QSqlQuery query;
  query.prepare(
      "UPDATE goals SET title = ?, description = ?, date = ?, interval_hours = "
      "? WHERE id = ?");
  query.addBindValue(goal.title());
  query.addBindValue(goal.description());
  query.addBindValue(goal.date().toString("dd.MM.yyyy"));
  query.addBindValue(goal.intervalHours());
  query.addBindValue(goal.id());
  if (!query.exec()) {
    qDebug() << "Failed to update goal:" << query.lastError().text();
  }
}

void Database::deleteNote(int id) {
  QSqlQuery query;
  query.prepare("DELETE FROM notes WHERE id = ?");
  query.addBindValue(id);
  if (!query.exec()) {
    qDebug() << "Не удалось удалить заметку:" << query.lastError().text();
  }
}

void Database::deleteGoal(int id) {
  QSqlQuery query;
  query.prepare("DELETE FROM goals WHERE id = ?");
  query.addBindValue(id);
  if (!query.exec()) {
    qDebug() << "Не удалось удалить цель:" << query.lastError().text();
  }
}

bool Database::noteExists(const QString& title) {
  QSqlQuery query;
  query.prepare(
      "SELECT COUNT(*) FROM notes WHERE LOWER(TRIM(title)) = LOWER(?)");
  query.addBindValue(title.trimmed());
  if (query.exec() && query.next()) {
    return query.value(0).toInt() > 0;
  }
  qDebug() << "Check note exists failed:" << query.lastError().text();
  return false;
}

bool Database::goalExists(const QString& title) {
  QSqlQuery query;
  query.prepare(
      "SELECT COUNT(*) FROM goals WHERE LOWER(TRIM(title)) = LOWER(?)");
  query.addBindValue(title.trimmed());
  if (query.exec() && query.next()) {
    return query.value(0).toInt() > 0;
  }
  qDebug() << "Check goal exists failed:" << query.lastError().text();
  return false;
}
