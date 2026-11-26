#ifndef MESSAGEMODEL_H
#define MESSAGEMODEL_H

#include <QString>
#include <QDateTime>

class MessageModel
{
public:
    enum MessageType {
        Sent,
        Received
    };

    MessageModel();
    MessageModel(const QString& text, MessageType type);

    QString text() const { return m_text; }
    MessageType type() const { return m_type; }
    QDateTime timestamp() const { return m_timestamp; }
    QString sender() const { return m_sender; }

    void setText(const QString& text) { m_text = text; }
    void setType(MessageType type) { m_type = type; }
    void setSender(const QString& sender) { m_sender = sender; }

private:
    QString m_text;
    MessageType m_type;
    QDateTime m_timestamp;
    QString m_sender;
};

#endif
