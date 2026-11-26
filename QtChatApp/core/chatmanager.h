#ifndef CHATMANAGER_H
#define CHATMANAGER_H

#include <QObject>
#include <QVector>
#include "messagemodel.h"

class ChatManager : public QObject
{
    Q_OBJECT

public:
    explicit ChatManager(QObject *parent = nullptr);

    void sendMessage(const QString& text);
    const QVector<MessageModel>& messages() const { return m_messages; }

signals:
    void messageAdded(const MessageModel& message);

private:
    QVector<MessageModel> m_messages;

    void simulateReceive(const QString& originalText);
};

#endif
