#include "chatmanager.h"
#include <QTimer>

ChatManager::ChatManager(QObject *parent)
    : QObject(parent)
{
}

void ChatManager::sendMessage(const QString& text)
{
    if (text.trimmed().isEmpty()) {
        return;
    }

    MessageModel message(text, MessageModel::Sent);
    message.setSender("You");
    m_messages.append(message);

    emit messageAdded(message);

    // MVP: 模拟接收消息
    QTimer::singleShot(1000, this, [this, text]() {
        simulateReceive(text);
    });
}

void ChatManager::simulateReceive(const QString& originalText)
{
    QString response = QString("Echo: %1").arg(originalText);
    MessageModel message(response, MessageModel::Received);
    message.setSender("Bot");
    m_messages.append(message);

    emit messageAdded(message);
}
