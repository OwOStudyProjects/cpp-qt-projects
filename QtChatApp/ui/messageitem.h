#ifndef MESSAGEITEM_H
#define MESSAGEITEM_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include "core/messagemodel.h"

class MessageItem : public QWidget
{
    Q_OBJECT

public:
    explicit MessageItem(const MessageModel& message, QWidget *parent = nullptr);

private:
    void setupUI(const MessageModel& message);
    QString getStyleSheet(MessageModel::MessageType type);

    QLabel *m_textLabel;
    QLabel *m_timeLabel;
};

#endif
