#include "messageitem.h"
#include "thememanager.h"
#include <QHBoxLayout>

MessageItem::MessageItem(const MessageModel& message, QWidget *parent)
    : QWidget(parent)
{
    setupUI(message);
}

void MessageItem::setupUI(const MessageModel& message)
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 5, 10, 5);

    QHBoxLayout *messageLayout = new QHBoxLayout();

    // 消息容器
    QWidget *messageContainer = new QWidget();
    messageContainer->setMaximumWidth(500);

    QVBoxLayout *containerLayout = new QVBoxLayout(messageContainer);
    containerLayout->setContentsMargins(12, 8, 12, 8);
    containerLayout->setSpacing(4);

    // 消息文本
    m_textLabel = new QLabel(message.text());
    m_textLabel->setWordWrap(true);
    m_textLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);

    // 时间戳
    m_timeLabel = new QLabel(message.timestamp().toString("hh:mm"));
    m_timeLabel->setStyleSheet("color: rgba(255, 255, 255, 0.7); font-size: 11px;");

    containerLayout->addWidget(m_textLabel);
    containerLayout->addWidget(m_timeLabel, 0, Qt::AlignRight);

    // 应用样式
    messageContainer->setStyleSheet(getStyleSheet(message.type()));

    // 布局对齐
    if (message.type() == MessageModel::Sent) {
        messageLayout->addStretch();
        messageLayout->addWidget(messageContainer);
    } else {
        messageLayout->addWidget(messageContainer);
        messageLayout->addStretch();
    }

    mainLayout->addLayout(messageLayout);
}

QString MessageItem::getStyleSheet(MessageModel::MessageType type)
{
    ThemeManager *tm = ThemeManager::instance();

    if (type == MessageModel::Sent) {
        return QString(R"(
            QWidget {
                background-color: %1;
                color: %2;
                border-radius: 18px;
                font-size: 14px;
                padding: 2px;
            }
            QLabel {
                background: transparent;
            }
        )")
        .arg(tm->messageSentBgColor().name())
        .arg(tm->isDarkTheme() ? "#ffffff" : "#1a472a");
    } else {
        return QString(R"(
            QWidget {
                background-color: %1;
                color: %2;
                border-radius: 18px;
                font-size: 14px;
                padding: 2px;
                %3
            }
            QLabel {
                background: transparent;
            }
        )")
        .arg(tm->messageReceivedBgColor().name())
        .arg(tm->messageReceivedTextColor().name())
        .arg(tm->isDarkTheme() ? "" : "border: 1px solid " + tm->borderColor().name() + ";");
    }
}
