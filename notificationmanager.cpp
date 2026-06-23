#include "notificationmanager.h"
#include <QDate>
#include <QDebug>
#include <QSystemTrayIcon>

NotificationManager::NotificationManager(QObject* parent, Database* db)
    : QObject(parent), db(db) {
  trayIcon = new QSystemTrayIcon(this);
  trayIcon->setIcon(QIcon(":/icons/app_icon.png"));
  trayIcon->show();

  if (db) {
    QList<Goal> goals = db->getGoals();
    qDebug() << "Checking" << goals.size() << "goals at startup";
    for (const Goal& goal : goals) {
      if (goal.date() == QDate::currentDate()) {
        qDebug() << "Scheduling goal at startup:" << goal.title()
                 << "ID:" << goal.id() << "Interval:" << goal.intervalHours();
        scheduleNotifications(goal);
      }
    }
  }
}

void NotificationManager::scheduleNotifications(const Goal& goal) {
  if (QDate::currentDate() != goal.date()) {
    qDebug() << "Goal not scheduled, date mismatch:" << goal.title()
             << "ID:" << goal.id() << "Date:" << goal.date().toString();
    return;
  }

  for (const GoalNotification& notification : notifications) {
    if (notification.goal.id() == goal.id()) {
      qDebug() << "Goal already scheduled, skipping:" << goal.title()
               << "ID:" << goal.id();
      return;
    }
  }

  QTimer* timer = new QTimer(this);
  GoalNotification notification = {goal, timer};
  notifications.append(notification);
  qDebug() << "Added goal:" << goal.title() << "ID:" << goal.id()
           << "Interval:" << goal.intervalHours() << "hours";

  connect(timer, &QTimer::timeout, this, [this, goalId = goal.id()]() {
    qDebug() << "Timer triggered for goal ID:" << goalId;
    showNotification(goalId);
  });

  timer->start(goal.intervalHours() * 3600 * 1000);
  qDebug() << "Started timer for goal ID:" << goal.id()
           << "with interval:" << goal.intervalHours() << "hours";

  showNotification(goal.id());
}

void NotificationManager::showNotification(int goalId) {
  for (const GoalNotification& notification : notifications) {
    if (notification.goal.id() == goalId) {
      if (QDate::currentDate() == notification.goal.date()) {
        qDebug() << "Showing notification for goal:"
                 << notification.goal.title() << "ID:" << goalId;
        trayIcon->showMessage(
            "Напоминание о цели",
            QString("Проверьте вашу цель: %1").arg(notification.goal.title()),
            QSystemTrayIcon::Information, 5000);
      } else {
        qDebug() << "Notification skipped, date mismatch for goal:"
                 << notification.goal.title() << "ID:" << goalId;
      }
      break;
    }
  }
}
