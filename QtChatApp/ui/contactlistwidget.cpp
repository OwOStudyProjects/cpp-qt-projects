#include "contactlistwidget.h"
#include "thememanager.h"
#include <QScrollBar>

ContactListWidget::ContactListWidget(QWidget *parent)
    : QWidget(parent)
    , m_selectedItem(nullptr)
{
    setupUI();
}

void ContactListWidget::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    ThemeManager *tm = ThemeManager::instance();

    // 搜索框容器
    QWidget *searchContainer = new QWidget();
    searchContainer->setObjectName("searchContainer"); // 便于查找

    QVBoxLayout *searchLayout = new QVBoxLayout(searchContainer);
    searchLayout->setContentsMargins(12, 12, 12, 12);

    m_searchBox = new QLineEdit();
    m_searchBox->setPlaceholderText("🔍 Search");

    searchLayout->addWidget(m_searchBox);

    // 联系人列表滚动区域
    m_scrollArea = new QScrollArea();
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_scrollArea->setFrameShape(QFrame::NoFrame);

    m_contactContainer = new QWidget();
    m_contactContainer->setObjectName("contactContainer");

    m_contactLayout = new QVBoxLayout(m_contactContainer);
    m_contactLayout->setContentsMargins(0, 8, 0, 8);
    m_contactLayout->setSpacing(2);
    m_contactLayout->addStretch();

    m_scrollArea->setWidget(m_contactContainer);

    mainLayout->addWidget(searchContainer);
    mainLayout->addWidget(m_scrollArea);

    connect(m_searchBox, &QLineEdit::textChanged,
            this, &ContactListWidget::onSearchTextChanged);

    connect(tm, &ThemeManager::themeChanged,
            this, &ContactListWidget::updateStyle, Qt::QueuedConnection);

    // 初始化样式
    updateStyle();
}

void ContactListWidget::updateStyle()
{
    ThemeManager *tm = ThemeManager::instance();
    if (!tm) return;

    // 设置整个 Widget 的背景色
    setStyleSheet(QString(R"(
        ContactListWidget {
            background-color: %1;
        }
    )").arg(tm->surfaceColor().name()));

    if (!layout() || layout()->count() == 0) return;

    // 搜索容器样式
    QWidget *searchContainer = findChild<QWidget*>("searchContainer");
    if (searchContainer) {
        searchContainer->setStyleSheet(QString(R"(
            QWidget#searchContainer {
                background-color: %1;
                border-bottom: 1px solid %2;
            }
        )")
        .arg(tm->surfaceColor().name())
        .arg(tm->dividerColor().name()));
    }

    if (!m_searchBox) return;

    // 搜索框样式
    m_searchBox->setStyleSheet(QString(R"(
        QLineEdit {
            background-color: %1;
            color: %2;
            border: none;
            border-radius: 10px;
            padding: 10px 16px;
            font-size: 14px;
        }
        QLineEdit:focus {
            background-color: %3;
            border: 2px solid %4;
            padding: 8px 14px;
        }
        QLineEdit::placeholder {
            color: %5;
        }
    )")
    .arg(tm->searchBgColor().name())
    .arg(tm->textPrimaryColor().name())
    .arg(tm->surfaceColor().name())
    .arg(tm->primaryColor().name())
    .arg(tm->textSecondaryColor().name()));

    if (!m_scrollArea) return;

    // 滚动区域样式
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
            min-height: 30px;
        }
        QScrollBar::handle:vertical:hover {
            background: %3;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0px;
        }
    )")
    .arg(tm->surfaceColor().name())
    .arg(tm->borderColor().name())
    .arg(tm->textSecondaryColor().name()));

    // 联系人容器背景色
    if (m_contactContainer) {
        m_contactContainer->setStyleSheet(QString(R"(
            QWidget#contactContainer {
                background-color: %1;
            }
        )").arg(tm->surfaceColor().name()));
    }
}

void ContactListWidget::addContact(const Contact& contact)
{
    m_contacts.append(contact);
    updateContactList();
}

void ContactListWidget::clearContacts()
{
    m_contacts.clear();
    updateContactList();
}

void ContactListWidget::updateContactList(const QString& filter)
{
    // 清除现有项目
    while (m_contactLayout->count() > 1) {
        QLayoutItem *item = m_contactLayout->takeAt(0);
        if (item->widget()) {
            item->widget()->deleteLater();
        }
        delete item;
    }

    m_selectedItem = nullptr;

    // 添加联系人
    for (const Contact& contact : m_contacts) {
        if (!filter.isEmpty() &&
            !contact.name().contains(filter, Qt::CaseInsensitive)) {
            continue;
        }

        ContactItem *item = new ContactItem(contact);
        m_contactLayout->insertWidget(m_contactLayout->count() - 1, item);

        connect(item, &ContactItem::clicked,
                this, &ContactListWidget::onContactClicked);
    }
}

void ContactListWidget::onContactClicked()
{
    ContactItem *clickedItem = qobject_cast<ContactItem*>(sender());
    if (!clickedItem) return;

    if (m_selectedItem) {
        m_selectedItem->setSelected(false);
    }

    m_selectedItem = clickedItem;
    m_selectedItem->setSelected(true);

    emit contactSelected(clickedItem->contact());
}

void ContactListWidget::onSearchTextChanged(const QString& text)
{
    updateContactList(text);
}
