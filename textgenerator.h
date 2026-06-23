#ifndef TEXTGENERATOR_H
#define TEXTGENERATOR_H

#include <QNetworkAccessManager>
#include <QString>

class TextGenerator : public QObject {
  Q_OBJECT

 public:
  TextGenerator(QObject* parent = nullptr);
  QString generateText(const QString& topic, const QString& type);

 private:
  QNetworkAccessManager* networkManager_;
  QString apiKey;
};

#endif
