#include "chatwidget.h"
#include "messageitem.h"
#include "thememanager.h"
#include <QTimer>
#include <QScrollBar>
#include <QHBoxLayout>

ChatWidget::ChatWidget(QWidget *parent)
    : QWidget(parent)
    , m_chatManager(nullptr)
{
    setupUI();

    connect(ThemeManager::instance(), &ThemeManager::themeChanged,
            this, &ChatWidget::updateStyle);
}


void ChatWidget::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    ThemeManager *tm = ThemeManager::instance();

    // 顶部联系人信息栏
    m_headerWidget = new QWidget();
    m_headerWidget->setFixedHeight(60);

    QHBoxLayout *headerLayout = new QHBoxLayout(m_headerWidget);
    headerLayout->setContentsMargins(20, 0, 20, 0);

    QVBoxLayout *contactInfoLayout = new QVBoxLayout();
    contactInfoLayout->setSpacing(2);

    m_contactNameLabel = new QLabel();
    m_contactStatusLabel = new QLabel();

    contactInfoLayout->addWidget(m_contactNameLabel);
    contactInfoLayout->addWidget(m_contactStatusLabel);

    headerLayout->addLayout(contactInfoLayout);
    headerLayout->addStretch();

    m_headerWidget->hide();

    // 空状态提示
    m_emptyStateWidget = new QWidget();
    QVBoxLayout *emptyLayout = new QVBoxLayout(m_emptyStateWidget);
    emptyLayout->setAlignment(Qt::AlignCenter);

    QLabel *emptyIcon = new QLabel("💬");
    emptyIcon->setStyleSheet("font-size: 64px; background: transparent;");
    emptyIcon->setAlignment(Qt::AlignCenter);

    QLabel *emptyText = new QLabel("Select a contact to start chatting");
    emptyText->setAlignment(Qt::AlignCenter);

    emptyLayout->addWidget(emptyIcon);
    emptyLayout->addWidget(emptyText);

    // 消息显示区域
    m_scrollArea = new QScrollArea();
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_messageContainer = new QWidget();
    m_messageLayout = new QVBoxLayout(m_messageContainer);
    m_messageLayout->addStretch();
    m_messageLayout->setSpacing(2);
    m_messageLayout->setContentsMargins(10, 10, 10, 10);

    m_scrollArea->setWidget(m_messageContainer);
    m_scrollArea->hide();

    // 输入区域
    QWidget *inputContainer = new QWidget();

    QVBoxLayout *inputMainLayout = new QVBoxLayout(inputContainer);
    inputMainLayout->setContentsMargins(15, 10, 15, 10);
    inputMainLayout->setSpacing(10);

    m_inputField = new QTextEdit();
    m_inputField->setPlaceholderText("Type a message...");
    m_inputField->setMaximumHeight(100);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();

    m_sendButton = new QPushButton("Send");
    m_sendButton->setFixedSize(80, 36);

    buttonLayout->addWidget(m_sendButton);

    inputMainLayout->addWidget(m_inputField);
    inputMainLayout->addLayout(buttonLayout);

    inputContainer->hide();

    mainLayout->addWidget(m_headerWidget);
    mainLayout->addWidget(m_emptyStateWidget);
    mainLayout->addWidget(m_scrollArea);
    mainLayout->addWidget(inputContainer);

    connect(m_sendButton, &QPushButton::clicked, this, &ChatWidget::onSendClicked);

    // 连接主题变化信号
    connect(tm, &ThemeManager::themeChanged,
            this, &ChatWidget::updateStyle, Qt::QueuedConnection);

    // 初始化样式
    updateStyle();
}


void ChatWidget::updateStyle()
{
    ThemeManager *tm = ThemeManager::instance();
    if (!tm) return;

    if (!m_headerWidget || !m_contactNameLabel || !m_contactStatusLabel) return;
    if (!m_scrollArea || !m_inputField || !m_sendButton) return;

    // 头部样式
    m_headerWidget->setStyleSheet(QString(R"(
        QWidget {
            background-color: %1;
            border-bottom: 1px solid %2;
        }
    )")
    .arg(tm->toolbarBgColor().name())
    .arg(tm->dividerColor().name()));

    m_contactNameLabel->setStyleSheet(QString(R"(
        QLabel {
            color: %1;
            font-size: 17px;
            font-weight: 600;
        }
    )").arg(tm->textPrimaryColor().name()));

    m_contactStatusLabel->setStyleSheet(QString(R"(
        QLabel {
            color: %1;
            font-size: 12px;
            font-weight: 400;
        }
    )").arg(tm->textSecondaryColor().name()));

    // 空状态提示
    if (m_emptyStateWidget) {
        m_emptyStateWidget->setStyleSheet(QString(R"(
            QWidget {
                background-color: %1;
            }
        )").arg(tm->backgroundColor().name()));

        QList<QLabel*> labels = m_emptyStateWidget->findChildren<QLabel*>();
        for (QLabel *label : labels) {
            if (label->text() != "💬") {
                label->setStyleSheet(QString(R"(
                    QLabel {
                        color: %1;
                        font-size: 16px;
                        font-weight: 500;
                        background: transparent;
                    }
                )").arg(tm->textSecondaryColor().name()));
            }
        }
    }

    // 消息区域样式 - 关键修正：使用 backgroundColor() 而不是深色
    m_scrollArea->setStyleSheet(QString(R"(
        QScrollArea {
            border: none;
            background-color: %1;
        }
        QScrollBar:vertical {
            background: transparent;
            width: 8px;
            margin: 4px 4px 4px 0px;
        }
        QScrollBar::handle:vertical {
            background: %2;
            border-radius: 4px;
        }
        QScrollBar::handle:vertical:hover {
            background: %3;
        }
    )")
    .arg(tm->backgroundColor().name())  // 使用背景色
    .arg(tm->borderColor().name())
    .arg(tm->textSecondaryColor().name()));

    // 消息容器也需要设置背景色
    if (m_messageContainer) {
        m_messageContainer->setStyleSheet(QString(R"(
            QWidget {
                background-color: %1;
            }
        )").arg(tm->backgroundColor().name()));
    }

    // 输入区域样式
    QWidget *inputContainer = m_inputField->parentWidget();
    if (inputContainer) {
        inputContainer->setStyleSheet(QString(R"(
            QWidget {
                background-color: %1;
                border-top: 1px solid %2;
            }
        )")
        .arg(tm->surfaceColor().name())
        .arg(tm->dividerColor().name()));
    }

    m_inputField->setStyleSheet(QString(R"(
        QTextEdit {
            border: 1px solid %1;
            border-radius: 12px;
            padding: 12px 14px;
            font-size: 14px;
            background-color: %2;
            color: %3;
            line-height: 1.5;
        }
        QTextEdit:focus {
            border: 2px solid %4;
            padding: 11px 13px;
        }
    )")
    .arg(tm->borderColor().name())
    .arg(tm->inputBgColor().name())
    .arg(tm->textPrimaryColor().name())
    .arg(tm->primaryColor().name()));

    // 发送按钮样式
    m_sendButton->setStyleSheet(QString(R"(
        QPushButton {
            background-color: %1;
            color: white;
            border: none;
            border-radius: 8px;
            font-size: 14px;
            font-weight: 600;
            padding: 0px 28px;
            min-height: 40px;
        }
        QPushButton:hover {
            background-color: %2;
        }
        QPushButton:pressed {
            background-color: %3;
        }
        QPushButton:disabled {
            background-color: %4;
            color: %5;
        }
    )")
    .arg(tm->primaryColor().name())
    .arg(tm->accentColor().name())
    .arg("#00963d")
    .arg(tm->borderColor().name())
    .arg(tm->textSecondaryColor().name()));
}


void ChatWidget::setChatManager(ChatManager *manager)
{
    m_chatManager = manager;

    if (m_chatManager) {
        connect(m_chatManager, &ChatManager::messageAdded,
                this, &ChatWidget::onMessageAdded);
    }
}

void ChatWidget::setCurrentContact(const Contact& contact)
{
    m_currentContact = contact;

    // 清除旧消息
    while (m_messageLayout->count() > 1) {
        QLayoutItem *item = m_messageLayout->takeAt(0);
        if (item->widget()) {
            item->widget()->deleteLater();
        }
        delete item;
    }

    // 显示聊天界面
    m_emptyStateWidget->hide();
    m_headerWidget->show();
    m_scrollArea->show();
    m_inputField->parentWidget()->show();

    updateHeader();
    m_inputField->setFocus();
}

void ChatWidget::updateHeader()
{
    m_contactNameLabel->setText(m_currentContact.name());
    m_contactStatusLabel->setText(m_currentContact.isOnline() ? "Online" : "Offline");
}

void ChatWidget::onSendClicked()
{
    QString text = m_inputField->toPlainText().trimmed();

    if (!text.isEmpty() && m_chatManager) {
        m_chatManager->sendMessage(text);
        m_inputField->clear();
        m_inputField->setFocus();
    }
}

void ChatWidget::onMessageAdded(const MessageModel& message)
{
    MessageItem *item = new MessageItem(message);
    m_messageLayout->insertWidget(m_messageLayout->count() - 1, item);

    scrollToBottom();
}

void ChatWidget::scrollToBottom()
{
    QScrollBar *scrollBar = m_scrollArea->verticalScrollBar();
    QTimer::singleShot(100, [scrollBar]() {
        scrollBar->setValue(scrollBar->maximum());
    });
}
