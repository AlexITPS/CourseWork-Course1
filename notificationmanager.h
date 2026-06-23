#ifndef NOTIFICATIONMANAGER_H
#define NOTIFICATIONMANAGER_H

#include <QObject>
#include <QSystemTrayIcon>
#include <QTimer>
#include "database.h"
#include "goal.h"

class NotificationManager : public QObject {
  Q_OBJECT
 public:
  explicit NotificationManager(QObject* parent = nullptr,
                               Database* db = nullptr);
  void scheduleNotifications(const Goal& goal);

 private slots:
  void showNotification(int goalId);

 private:
  QSystemTrayIcon* trayIcon;
  Database* db;

  struct GoalNotification {
    Goal goal;
    QTimer* timer;
  };

  QList<GoalNotification> notifications;
};

#endif  // NOTIFICATIONMANAGER_H
