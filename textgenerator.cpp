#include "textgenerator.h"
#include <QDebug>
#include <QEventLoop>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>

TextGenerator::TextGenerator(QObject* parent) : QObject(parent) {
  networkManager_ = new QNetworkAccessManager(this);
  apiKey = "yourKey";  // b8cbc34d0bb54d6193f84515442581d9
}

QString TextGenerator::generateText(const QString& topic, const QString& type) {
  QNetworkRequest request(QUrl("https://api.aimlapi.com/chat/completions"));
  request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
  request.setRawHeader("Authorization",
                       QString("Bearer %1").arg(apiKey).toUtf8());

  QJsonObject json;
  json["model"] = "gpt-4o-mini";
  QJsonArray messages;
  QJsonObject message;
  message["role"] = "user";

  QString prompt;
  if (type == "goal") {
    prompt = QString(
                 "Сгенерируй ровно 3 задачи по теме '%1' для To-Do List на "
                 "русском языке. "
                 "Каждая задача с категорией в [квадратных скобках] и временем "
                 "выполнения. "
                 "Формат: 1. [Категория] Задача (время)\n2. [Категория] Задача "
                 "(время)\n3. [Категория] Задача (время). "
                 "Максимум 60 слов.")
                 .arg(topic);
  } else if (type == "note") {
    prompt = QString(
                 "Сгенерируй краткий план действий или описание по теме '%1' "
                 "для заметки на русском языке. "
                 "Без времени и категорий, только текст. Максимум 60 слов.")
                 .arg(topic);
  } else {
    return "Ошибка: Неверный тип (допустимы: goal, note).";
  }

  message["content"] = prompt;
  messages.append(message);
  json["messages"] = messages;
  json["max_tokens"] = 150;

  QJsonDocument doc(json);
  QNetworkReply* reply = networkManager_->post(request, doc.toJson());
  QEventLoop loop;
  connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
  loop.exec();

  if (reply->error() != QNetworkReply::NoError) {
    QString errorMsg = "Ошибка сети: " + reply->errorString();
    reply->deleteLater();
    return errorMsg;
  }

  QByteArray responseData = reply->readAll();
  QJsonDocument responseDoc = QJsonDocument::fromJson(responseData);
  QJsonObject responseObj = responseDoc.object();
  QJsonArray choices = responseObj["choices"].toArray();
  QString content = choices[0]
                        .toObject()["message"]
                        .toObject()["content"]
                        .toString()
                        .trimmed();

  if (content.length() > 400) {
    content = content.left(400);
  }

  reply->deleteLater();
  return content;
}
