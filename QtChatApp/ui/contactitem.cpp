#include "contactitem.h"
#include "thememanager.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMouseEvent>

ContactItem::ContactItem(const Contact& contact, QWidget *parent)
    : QWidget(parent)
    , m_contact(contact)
    , m_selected(false)
    , m_hovered(false)
{
    setupUI();
    setFixedHeight(65);
    setCursor(Qt::PointingHandCursor);

    connect(ThemeManager::instance(), &ThemeManager::themeChanged,
            this, &ContactItem::updateStyle);
}

void ContactItem::setupUI()
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(12, 10, 12, 10);
    mainLayout->setSpacing(12);

    ThemeManager *tm = ThemeManager::instance();

    // 彩色渐变头像
    QStringList gradients = {
        "qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #667eea, stop:1 #764ba2)",
        "qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #f093fb, stop:1 #f5576c)",
        "qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #4facfe, stop:1 #00f2fe)",
        "qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #43e97b, stop:1 #38f9d7)",
        "qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #fa709a, stop:1 #fee140)"
    };

    int index = m_contact.name().length() % gradients.size();

    m_avatarLabel = new QLabel();
    m_avatarLabel->setFixedSize(48, 48);
    m_avatarLabel->setStyleSheet(QString(R"(
        QLabel {
            background: %1;
            border-radius: 12px;
            color: white;
            font-size: 18px;
            font-weight: 600;
        }
    )").arg(gradients[index]));
    m_avatarLabel->setAlignment(Qt::AlignCenter);
    m_avatarLabel->setText(m_contact.name().left(1).toUpper());

    // 信息区域
    QVBoxLayout *infoLayout = new QVBoxLayout();
    infoLayout->setSpacing(4);

    m_nameLabel = new QLabel(m_contact.name());
    m_messageLabel = new QLabel(m_contact.lastMessage());

    QFontMetrics metrics(m_messageLabel->font());
    QString elidedText = metrics.elidedText(m_contact.lastMessage(),
                                            Qt::ElideRight, 180);
    m_messageLabel->setText(elidedText);

    infoLayout->addWidget(m_nameLabel);
    infoLayout->addWidget(m_messageLabel);

    // 未读标记
    m_unreadLabel = new QLabel();
    m_unreadLabel->setFixedSize(20, 20);
    m_unreadLabel->setAlignment(Qt::AlignCenter);

    if (m_contact.unreadCount() > 0) {
        m_unreadLabel->setText(QString::number(m_contact.unreadCount()));
        m_unreadLabel->show();
    } else {
        m_unreadLabel->hide();
    }

    mainLayout->addWidget(m_avatarLabel);
    mainLayout->addLayout(infoLayout);
    mainLayout->addStretch();
    mainLayout->addWidget(m_unreadLabel);

    connect(tm, &ThemeManager::themeChanged,
            this, &ContactItem::updateStyle, Qt::QueuedConnection);

    updateStyle();
}

void ContactItem::updateStyle()
{
    if (!m_nameLabel || !m_messageLabel) return;

    ThemeManager *tm = ThemeManager::instance();
    if (!tm) return;

    QString bgColor;
    if (m_selected) {
        bgColor = tm->selectedColor().name();
    } else if (m_hovered) {
        bgColor = tm->hoverColor().name();
    } else {
        bgColor = "transparent";
    }

    // 使用更大的圆角
    setStyleSheet(QString(R"(
        ContactItem {
            background-color: %1;
            border-radius: 12px;
            margin: 0px 8px;
        }
    )").arg(bgColor));

    m_nameLabel->setStyleSheet(QString(R"(
        QLabel {
            color: %1;
            font-size: 15px;
            font-weight: 600;
        }
    )").arg(tm->textPrimaryColor().name()));

    m_messageLabel->setStyleSheet(QString(R"(
        QLabel {
            color: %1;
            font-size: 13px;
            font-weight: 400;
        }
    )").arg(tm->textSecondaryColor().name()));
}

void ContactItem::setSelected(bool selected)
{
    m_selected = selected;
    updateStyle();
}

void ContactItem::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        emit clicked();
    }
    QWidget::mousePressEvent(event);
}

void ContactItem::enterEvent(QEnterEvent *event)
{
    m_hovered = true;
    updateStyle();
    QWidget::enterEvent(event);
}

void ContactItem::leaveEvent(QEvent *event)
{
    m_hovered = false;
    updateStyle();
    QWidget::leaveEvent(event);
}
