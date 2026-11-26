#ifndef CHATWIDGET_H
#define CHATWIDGET_H

#include <QWidget>
#include <QScrollArea>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include "core/chatmanager.h"
#include "core/contact.h"

class ChatWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChatWidget(QWidget *parent = nullptr);
    void setChatManager(ChatManager *manager);
    void setCurrentContact(const Contact& contact);

private slots:
    void onSendClicked();
    void onMessageAdded(const MessageModel& message);

private:
    void setupUI();
    void scrollToBottom();
    void updateHeader();
    void updateStyle();

    ChatManager *m_chatManager;
    Contact m_currentContact;

    QWidget *m_headerWidget;
    QLabel *m_contactNameLabel;
    QLabel *m_contactStatusLabel;

    QScrollArea *m_scrollArea;
    QWidget *m_messageContainer;
    QVBoxLayout *m_messageLayout;

    QTextEdit *m_inputField;
    QPushButton *m_sendButton;

    QWidget *m_emptyStateWidget;
};

#endif
