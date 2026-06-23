#include "mainwindow.h"
#include <QApplication>
#include <QComboBox>
#include <QCoreApplication>
#include <QDebug>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QKeyEvent>
#include <QLabel>
#include <QMessageBox>
#include <QSpinBox>
#include <QSplitter>
#include <QSqlError>
#include <QSqlQuery>
#include <QVBoxLayout>
#include "database.h"
#include "goal.h"
#include "note.h"
#include "styles.h"
#include "textgenerator.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
  db = new Database(this);
  textGenerator = new TextGenerator(this);
  if (!requestPassword()) {
    this->hide();
    QCoreApplication::quit();
    std::exit(0);
    return;
  }

  setStyleSheet(Styles::mainWindowStyle());

  QWidget* centralWidget = new QWidget(this);
  setCentralWidget(centralWidget);
  QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);

  QWidget* leftPanel = new QWidget(this);
  QVBoxLayout* leftLayout = new QVBoxLayout(leftPanel);

  QHBoxLayout* buttonLayout = new QHBoxLayout();
  buttonLayout->setAlignment(Qt::AlignHCenter);
  addNoteButton = new QToolButton(leftPanel);
  addNoteButton->setIcon(QIcon(":/icons/plus-square.svg"));
  addNoteButton->setToolTip("Добавить новую заметку");
  addNoteButton->setStyleSheet(Styles::toolButtonStyle());
  addNoteButton->setIconSize(QSize(24, 24));

  addGoalButton = new QToolButton(leftPanel);
  addGoalButton->setIcon(QIcon(":/icons/target.svg"));
  addGoalButton->setToolTip("Добавить новую цель");
  addGoalButton->setStyleSheet(Styles::toolButtonStyle());
  addGoalButton->setIconSize(QSize(24, 24));

  generateTextButton = new QToolButton(leftPanel);
  generateTextButton->setIcon(QIcon(":/icons/sparkles.svg"));
  generateTextButton->setToolTip("Сгенерировать текст для заметки или цели");
  generateTextButton->setStyleSheet(Styles::toolButtonStyle());
  generateTextButton->setIconSize(QSize(24, 24));

  searchButton = new QToolButton(leftPanel);
  searchButton->setIcon(QIcon(":/icons/search.svg"));
  searchButton->setToolTip("Показать/скрыть поле поиска");
  searchButton->setStyleSheet(Styles::toolButtonStyle());
  searchButton->setIconSize(QSize(24, 24));

  buttonLayout->addWidget(addNoteButton);
  buttonLayout->addWidget(addGoalButton);
  buttonLayout->addWidget(generateTextButton);
  buttonLayout->addWidget(searchButton);
  buttonLayout->setSpacing(8);

  treeWidget = new QTreeWidget(leftPanel);
  treeWidget->setHeaderLabels(QStringList() << "Название" << "Дата");
  treeWidget->setColumnWidth(0, 200);
  treeWidget->setColumnWidth(1, 100);
  treeWidget->setStyleSheet(Styles::treeWidgetStyle());

  searchEdit = new QLineEdit(leftPanel);
  searchEdit->setPlaceholderText("Поиск по названию...");
  searchEdit->setStyleSheet(Styles::lineEditStyle());
  searchEdit->setVisible(false);

  leftLayout->addLayout(buttonLayout);
  leftLayout->addWidget(searchEdit);
  leftLayout->addWidget(treeWidget);
  leftLayout->addStretch();

  contentEditor = new QTextEdit(this);
  contentEditor->setReadOnly(false);
  contentEditor->setAcceptRichText(false);
  contentEditor->setStyleSheet(Styles::textEditStyle());

  QSplitter* splitter = new QSplitter(Qt::Horizontal, this);
  splitter->addWidget(leftPanel);
  splitter->addWidget(contentEditor);
  splitter->setStyleSheet(Styles::splitterStyle());
  int totalWidth = width();
  splitter->setSizes(
      QList<int>{qRound(totalWidth * 0.2), qRound(totalWidth * 0.8)});
  splitter->setStretchFactor(0, 0);
  splitter->setStretchFactor(1, 1);
  mainLayout->addWidget(splitter);

  notificationManager = new NotificationManager(this, db);

  connect(addNoteButton, &QToolButton::clicked, this,
          &MainWindow::onAddNoteButtonClicked);
  connect(addGoalButton, &QToolButton::clicked, this,
          &MainWindow::onAddGoalButtonClicked);
  connect(generateTextButton, &QToolButton::clicked, this,
          &MainWindow::onGenerateTextButtonClicked);
  connect(searchButton, &QToolButton::clicked, this,
          &MainWindow::onSearchButtonClicked);
  connect(treeWidget, &QTreeWidget::itemClicked, this,
          &MainWindow::onTreeItemClicked);
  connect(contentEditor, &QTextEdit::textChanged, this,
          &MainWindow::onContentChanged);
  connect(searchEdit, &QLineEdit::textChanged, this,
          &MainWindow::onSearchTextChanged);

  currentItemId = 0;
  currentItemType = "";
  updateTreeWidget();
}

MainWindow::~MainWindow() {}

void MainWindow::updateTreeWidget(const QString& searchText) {
  treeWidget->clear();

  QList<Note> notes;
  if (searchText.length() >= 1) {
    QSqlQuery query;
    query.prepare(
        "SELECT id, title, description FROM notes WHERE LOWER(title) LIKE "
        "LOWER(?)");
    query.addBindValue("%" + searchText + "%");
    if (query.exec()) {
      while (query.next()) {
        Note note;
        note.setId(query.value(0).toInt());
        note.setTitle(query.value(1).toString());
        note.setDescription(query.value(2).toString());
        notes.append(note);
      }
    } else {
      qDebug() << "Search notes failed:" << query.lastError().text();
    }
  } else {
    notes = db->getNotes();
  }

  QList<Goal> goals;
  if (searchText.length() >= 1) {
    QSqlQuery query;
    query.prepare(
        "SELECT id, title, description, date, interval_hours FROM goals WHERE "
        "LOWER(title) LIKE LOWER(?)");
    query.addBindValue("%" + searchText + "%");
    if (query.exec()) {
      while (query.next()) {
        Goal goal;
        goal.setId(query.value(0).toInt());
        goal.setTitle(query.value(1).toString());
        goal.setDescription(query.value(2).toString());
        goal.setDate(
            QDate::fromString(query.value(3).toString(), "dd.MM.yyyy"));
        goal.setIntervalHours(query.value(4).toInt());
        goals.append(goal);
      }
    } else {
      qDebug() << "Search goals failed:" << query.lastError().text();
    }
  } else {
    goals = db->getGoals();
  }

  QTreeWidgetItem* notesFolder =
      new QTreeWidgetItem(treeWidget, QStringList() << "Заметки" << "");
  for (const Note& note : notes) {
    QTreeWidgetItem* item =
        new QTreeWidgetItem(notesFolder, QStringList() << note.title() << "");
    item->setData(0, Qt::UserRole, note.id());
    item->setData(0, Qt::UserRole + 1, "note");
  }

  QTreeWidgetItem* goalsFolder =
      new QTreeWidgetItem(treeWidget, QStringList() << "Цели" << "");
  for (const Goal& goal : goals) {
    QTreeWidgetItem* item = new QTreeWidgetItem(
        goalsFolder, QStringList()
                         << goal.title() << goal.date().toString("dd.MM.yyyy"));
    item->setData(0, Qt::UserRole, goal.id());
    item->setData(0, Qt::UserRole + 1, "goal");
  }

  treeWidget->expandAll();
  if (notes.isEmpty()) {
    notesFolder->setHidden(true);
  }
  if (goals.isEmpty()) {
    goalsFolder->setHidden(true);
  }
}

void MainWindow::onAddNoteButtonClicked() {
  bool ok;
  QString title = QInputDialog::getText(this, tr("Новая заметка"),
                                        tr("Введите название заметки:"),
                                        QLineEdit::Normal, "", &ok);
  if (ok) {
    if (title.isEmpty()) {
      QMessageBox::warning(this, "Ошибка",
                           "Название заметки не может быть пустым.");
      return;
    }
    if (db->noteExists(title)) {
      QMessageBox::warning(
          this, "Ошибка",
          QString("Заметка с названием '%1' уже существует.").arg(title));
      return;
    }
    Note note;
    note.setTitle(title);
    note.setDescription("");
    db->addNote(note);
    updateTreeWidget(searchEdit->text());
    QList<QTreeWidgetItem*> items =
        treeWidget->findItems(title, Qt::MatchExactly | Qt::MatchRecursive);
    if (!items.isEmpty()) {
      treeWidget->setCurrentItem(items.first());
      onTreeItemClicked(items.first(), 0);
    }
  }
}

void MainWindow::onAddGoalButtonClicked() {
  QDialog dialog(this);
  dialog.setWindowTitle("Новая цель");
  dialog.setStyleSheet(Styles::dialogStyle());
  QFormLayout form(&dialog);

  QLineEdit* titleEdit = new QLineEdit(&dialog);
  QCalendarWidget* calendar = new QCalendarWidget(&dialog);
  QSpinBox* intervalSpinBox = new QSpinBox(&dialog);
  intervalSpinBox->setRange(1, 24);
  intervalSpinBox->setValue(4);

  form.addRow("Название:", titleEdit);
  form.addRow("Дата:", calendar);
  form.addRow("Интервал уведомлений (часы):", intervalSpinBox);

  QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
                             Qt::Horizontal, &dialog);
  form.addRow(&buttonBox);
  connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
  connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

  if (dialog.exec() == QDialog::Accepted) {
    QString title = titleEdit->text().trimmed();
    QDate selectedDate = calendar->selectedDate();
    if (title.isEmpty()) {
      QMessageBox::warning(this, "Ошибка",
                           "Название цели не может быть пустым.");
      return;
    }
    if (db->goalExists(title)) {
      QMessageBox::warning(
          this, "Ошибка",
          QString("Цель с названием '%1' уже существует.").arg(title));
      return;
    }
    if (selectedDate < QDate::currentDate()) {
      QMessageBox::warning(
          this, "Ошибка",
          "Выбрана прошедшая дата. Уведомления не будут отправлены.");
      return;
    }
    Goal goal;
    goal.setTitle(title);
    goal.setDescription("");
    goal.setDate(selectedDate);
    goal.setIntervalHours(intervalSpinBox->value());
    int goalId = db->addGoal(goal);
    if (goalId >= 0) {
      goal.setId(goalId);
      notificationManager->scheduleNotifications(goal);
      updateTreeWidget(searchEdit->text());
      QList<QTreeWidgetItem*> items =
          treeWidget->findItems(title, Qt::MatchExactly | Qt::MatchRecursive);
      if (!items.isEmpty()) {
        treeWidget->setCurrentItem(items.first());
        onTreeItemClicked(items.first(), 0);
      }
    } else {
      QMessageBox::warning(this, "Ошибка",
                           "Не удалось добавить цель в базу данных.");
    }
  }
}

void MainWindow::onGenerateTextButtonClicked() {
  QDialog dialog(this);
  dialog.setWindowTitle("Генерация текста");
  dialog.setStyleSheet(Styles::dialogStyle());
  QFormLayout form(&dialog);

  QComboBox* typeCombo = new QComboBox(&dialog);
  typeCombo->addItems({"Цель", "Заметка"});
  QLineEdit* titleEdit = new QLineEdit(&dialog);
  QLineEdit* topicEdit = new QLineEdit(&dialog);
  QCalendarWidget* calendar = new QCalendarWidget(&dialog);
  QSpinBox* intervalSpinBox = new QSpinBox(&dialog);
  intervalSpinBox->setRange(1, 24);
  intervalSpinBox->setValue(4);
  QLabel* infoLabel = new QLabel(&dialog);
  QLabel* dateLabel = new QLabel("Дата:", &dialog);
  QLabel* intervalLabel = new QLabel("Интервал уведомлений (часы):", &dialog);

  infoLabel->setText(
      typeCombo->currentText() == "Цель"
          ? "Для целей: ровно 3 задачи с категориями и временем (до 60 слов)."
          : "Для заметок: краткий текст или план действий (до 60 слов).");

  form.addRow("Тип:", typeCombo);
  form.addRow("Название:", titleEdit);
  form.addRow("Тема для генерации:", topicEdit);
  form.addRow(dateLabel, calendar);
  form.addRow(intervalLabel, intervalSpinBox);
  form.addRow(infoLabel);

  connect(
      typeCombo, &QComboBox::currentTextChanged,
      [infoLabel, calendar, intervalSpinBox, dateLabel,
       intervalLabel](const QString& text) {
        bool isGoal = (text == "Цель");
        infoLabel->setText(
            isGoal
                ? "Для целей: ровно 3 задачи с категориями и временем (до 60 "
                  "слов)."
                : "Для заметок: краткий текст или план действий (до 60 слов).");
        calendar->setVisible(isGoal);
        intervalSpinBox->setVisible(isGoal);
        dateLabel->setVisible(isGoal);
        intervalLabel->setVisible(isGoal);
      });

  bool isGoal = (typeCombo->currentText() == "Цель");
  calendar->setVisible(isGoal);
  intervalSpinBox->setVisible(isGoal);
  dateLabel->setVisible(isGoal);
  intervalLabel->setVisible(isGoal);

  QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
                             Qt::Horizontal, &dialog);
  form.addRow(&buttonBox);
  connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
  connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

  if (dialog.exec() == QDialog::Accepted) {
    QString type = typeCombo->currentText() == "Цель" ? "goal" : "note";
    QString title = titleEdit->text().trimmed();
    QString topic = topicEdit->text().trimmed();

    if (title.isEmpty()) {
      QMessageBox::warning(this, "Ошибка", "Название не может быть пустым.");
      return;
    }
    if (topic.isEmpty()) {
      QMessageBox::warning(this, "Ошибка", "Тема не может быть пустой.");
      return;
    }

    if ((type == "goal" && db->goalExists(title)) ||
        (type == "note" && db->noteExists(title))) {
      QMessageBox::warning(
          this, "Ошибка",
          QString("%1 с названием '%2' уже существует.")
              .arg(type == "goal" ? "Цель" : "Заметка", title));
      return;
    }

    QString generatedText = textGenerator->generateText(topic, type);
    if (!generatedText.startsWith("Ошибка:")) {
      disconnect(contentEditor, &QTextEdit::textChanged, this,
                 &MainWindow::onContentChanged);
      contentEditor->setPlainText(generatedText);
      connect(contentEditor, &QTextEdit::textChanged, this,
              &MainWindow::onContentChanged);

      currentItemId = 0;
      currentItemType = "";

      if (type == "goal") {
        QDate selectedDate = calendar->selectedDate();
        int intervalHours = intervalSpinBox->value();
        if (selectedDate < QDate::currentDate()) {
          QMessageBox::warning(this, "Ошибка", "Дата в прошлом!");
          return;
        }
        Goal goal;
        goal.setTitle(title);
        goal.setDescription(generatedText);
        goal.setDate(selectedDate);
        goal.setIntervalHours(intervalHours);
        int goalId = db->addGoal(goal);
        if (goalId >= 0) {
          goal.setId(goalId);
          notificationManager->scheduleNotifications(goal);
          updateTreeWidget(searchEdit->text());
          QList<QTreeWidgetItem*> items = treeWidget->findItems(
              title, Qt::MatchExactly | Qt::MatchRecursive);
          if (!items.isEmpty()) {
            treeWidget->setCurrentItem(items.first());
            onTreeItemClicked(items.first(), 0);
          }
        } else {
          QMessageBox::warning(this, "Ошибка", "Не удалось добавить цель.");
        }
      } else {
        Note note;
        note.setTitle(title);
        note.setDescription(generatedText);
        db->addNote(note);
        updateTreeWidget(searchEdit->text());
        QList<QTreeWidgetItem*> items =
            treeWidget->findItems(title, Qt::MatchExactly | Qt::MatchRecursive);
        if (!items.isEmpty()) {
          treeWidget->setCurrentItem(items.first());
          onTreeItemClicked(items.first(), 0);
        }
      }
    } else {
      QMessageBox::warning(this, "Ошибка", generatedText);
    }
  }
}

void MainWindow::onTreeItemClicked(QTreeWidgetItem* item, int column) {
  Q_UNUSED(column);
  static QTreeWidgetItem* lastClickedItem = nullptr;

  QString type = item->data(0, Qt::UserRole + 1).toString();
  int id = item->data(0, Qt::UserRole).toInt();
  currentItemId = id;
  currentItemType = type;

  if (item == lastClickedItem) {
    m_isRendered = !m_isRendered;
  } else {
    m_isRendered = true;
  }
  lastClickedItem = item;

  if (type == "note") {
    Note note = db->getNote(id);
    if (note.id() == 0) {
      contentEditor->setPlainText("Note not found");
      return;
    }
    QString text = note.title() + "\n\n" + note.description();
    if (m_isRendered) {
      contentEditor->setMarkdown(text);
    } else {
      contentEditor->setPlainText(text);
    }
  } else if (type == "goal") {
    Goal goal = db->getGoal(id);
    if (goal.id() == 0) {
      contentEditor->setPlainText("Goal not found");
      return;
    }
    QString text = goal.title() + "\n\n" + goal.description();
    if (m_isRendered) {
      contentEditor->setMarkdown(text);
    } else {
      contentEditor->setPlainText(text);
    }
  } else {
    contentEditor->clear();
    currentItemId = 0;
    currentItemType = "";
  }
}

void MainWindow::onContentChanged() {
  if (currentItemId == 0 || currentItemType.isEmpty()) {
    return;
  }

  QString content;
  if (m_isRendered) {
    content = contentEditor->toMarkdown();
  } else {
    content = contentEditor->toPlainText();
  }

  QStringList lines = content.split('\n', Qt::KeepEmptyParts);
  QString newTitle = lines.isEmpty() ? "" : lines[0];
  QString newDescription = lines.size() > 1 ? lines.mid(2).join("\n") : "";

  QSqlQuery query;
  if (currentItemType == "note") {
    query.prepare(
        "UPDATE notes SET title = :title, description = :desc WHERE id = :id");
  } else if (currentItemType == "goal") {
    query.prepare(
        "UPDATE goals SET title = :title, description = :desc WHERE id = :id");
  }

  query.bindValue(":title", newTitle);
  query.bindValue(":desc", newDescription);
  query.bindValue(":id", currentItemId);

  if (!query.exec()) {
    qDebug() << "Error updating content:" << query.lastError().text();
  } else {
    QTreeWidgetItem* item = treeWidget->currentItem();
    if (item) {
      item->setText(0, newTitle);
    }
  }
}

void MainWindow::onDeleteItem() {
  QTreeWidgetItem* item = treeWidget->currentItem();
  if (!item) {
    return;
  }
  QString type = item->data(0, Qt::UserRole + 1).toString();
  int id = item->data(0, Qt::UserRole).toInt();
  QString title = item->text(0);

  if (type != "note" && type != "goal") {
    return;
  }

  QMessageBox::StandardButton reply = QMessageBox::question(
      this, "Удаление",
      QString("Удалить %1 '%2'?")
          .arg(type == "note" ? "заметку" : "цель", title),
      QMessageBox::Yes | QMessageBox::No);
  if (reply == QMessageBox::Yes) {
    if (type == "note") {
      db->deleteNote(id);
    } else {
      db->deleteGoal(id);
    }
    updateTreeWidget(searchEdit->text());
    contentEditor->clear();
    currentItemId = 0;
    currentItemType = "";
  }
}

bool MainWindow::requestPassword() {
  while (passwordAttempts > 0) {
    bool ok;
    QString password;
    if (!db->isDatabaseInitialized()) {
      password =
          QInputDialog::getText(this, tr("Создание базы данных"),
                                tr("Введите новый пароль (8–50 символов):"),
                                QLineEdit::EchoMode::Password, "", &ok);
      if (!ok) {
        passwordAttempts--;
        if (passwordAttempts > 0) {
          QMessageBox::warning(this, "Ошибка",
                               QString("Ввод отменён. Осталось попыток: %1.")
                                   .arg(passwordAttempts));
        } else {
          QMessageBox::critical(
              this, "Ошибка",
              "Слишком много неудачных попыток. Приложение будет закрыто.",
              QMessageBox::Ok);
          return false;
        }
        continue;
      }
      if (password.length() < 8 || password.length() > 50) {
        passwordAttempts--;
        if (passwordAttempts > 0) {
          QMessageBox::warning(this, "Ошибка",
                               QString("Пароль должен быть от 8 до 50 "
                                       "символов. Осталось попыток: %1.")
                                   .arg(passwordAttempts));
        } else {
          QMessageBox::critical(
              this, "Ошибка",
              "Слишком много неудачных попыток. Приложение будет закрыто.",
              QMessageBox::Ok);
          return false;
        }
        continue;
      }
      QString confirmPassword = QInputDialog::getText(
          this, tr("Подтверждение пароля"), tr("Повторите пароль:"),
          QLineEdit::EchoMode::Password, "", &ok);
      if (!ok || password != confirmPassword) {
        passwordAttempts--;
        if (passwordAttempts > 0) {
          QMessageBox::warning(
              this, "Ошибка",
              QString("Пароли не совпадают. Осталось попыток: %1.")
                  .arg(passwordAttempts));
        } else {
          QMessageBox::critical(
              this, "Ошибка",
              "Слишком много неудачных попыток. Приложение будет закрыто.",
              QMessageBox::Ok);
          return false;
        }
        continue;
      }
      if (db->initializeDatabase(password)) {
        return true;
      } else {
        passwordAttempts--;
        if (passwordAttempts > 0) {
          QMessageBox::warning(this, "Ошибка",
                               QString("Не удалось инициализировать базу "
                                       "данных. Осталось попыток: %1.")
                                   .arg(passwordAttempts));
        } else {
          QMessageBox::critical(
              this, "Ошибка",
              "Слишком много неудачных попыток. Приложение будет закрыто.",
              QMessageBox::Ok);
          return false;
        }
      }
    } else {
      password = QInputDialog::getText(
          this, tr("Вход"), tr("Введите пароль для входа в приложение:"),
          QLineEdit::EchoMode::Password, "", &ok);
      if (!ok) {
        passwordAttempts--;
        if (passwordAttempts > 0) {
          QMessageBox::warning(this, "Ошибка",
                               QString("Ввод отменён. Осталось попыток: %1.")
                                   .arg(passwordAttempts));
        } else {
          QMessageBox::critical(
              this, "Ошибка",
              "Слишком много неудачных попыток. Приложение будет закрыто.",
              QMessageBox::Ok);
          return false;
        }
        continue;
      }
      if (db->verifyPassword(password)) {
        return true;
      } else {
        passwordAttempts--;
        if (passwordAttempts > 0) {
          QMessageBox::warning(this, "Ошибка",
                               QString("Неверный пароль. Осталось попыток: %1.")
                                   .arg(passwordAttempts));
        } else {
          QMessageBox::critical(
              this, "Ошибка",
              "Слишком много неудачных попыток. Приложение будет закрыто.",
              QMessageBox::Ok);
          return false;
        }
      }
    }
  }
  return false;
}

void MainWindow::keyPressEvent(QKeyEvent* event) {
  if (event->key() == Qt::Key_Delete) {
    onDeleteItem();
  }
  QMainWindow::keyPressEvent(event);
}

void MainWindow::onSearchTextChanged(const QString& text) {
  updateTreeWidget(text);
}

void MainWindow::onSearchButtonClicked() {
  searchEdit->setVisible(!searchEdit->isVisible());
  if (searchEdit->isVisible()) {
    searchEdit->setFocus();
  } else {
    searchEdit->clear();
    updateTreeWidget();
  }
}
