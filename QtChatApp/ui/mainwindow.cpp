#include "mainwindow.h"
#include "thememanager.h"
#include "themeswitcher.h"
#include <QHBoxLayout>
#include <QSplitter>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
    loadSampleContacts();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget();
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    ThemeManager *tm = ThemeManager::instance();

    // 顶部工具栏
    QWidget *toolbar = new QWidget();
    toolbar->setFixedHeight(50);

    QHBoxLayout *toolbarLayout = new QHBoxLayout(toolbar);
    toolbarLayout->setContentsMargins(15, 0, 15, 0);

    QLabel *titleLabel = new QLabel("ChatApp");
    titleLabel->setStyleSheet(QString(R"(
        QLabel {
            color: %1;
            font-size: 18px;
            font-weight: bold;
        }
    )").arg(tm->textPrimaryColor().name()));

    ThemeSwitcher *themeSwitcher = new ThemeSwitcher();

    toolbarLayout->addWidget(titleLabel);
    toolbarLayout->addStretch();
    toolbarLayout->addWidget(themeSwitcher);

    // 分隔器
    QSplitter *splitter = new QSplitter(Qt::Horizontal);
    splitter->setHandleWidth(1);

    m_contactList = new ContactListWidget();
    m_contactList->setMinimumWidth(280);
    m_contactList->setMaximumWidth(400);

    m_chatManager = new ChatManager(this);
    m_chatWidget = new ChatWidget();
    m_chatWidget->setChatManager(m_chatManager);

    splitter->addWidget(m_contactList);
    splitter->addWidget(m_chatWidget);
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);

    mainLayout->addWidget(toolbar);
    mainLayout->addWidget(splitter);

    connect(m_contactList, &ContactListWidget::contactSelected,
            this, &MainWindow::onContactSelected);

    connect(tm, &ThemeManager::themeChanged,
            this, &MainWindow::updateStyle);

    updateStyle();
}

void MainWindow::updateStyle()
{
    ThemeManager *tm = ThemeManager::instance();

    setStyleSheet(QString(R"(
        QMainWindow {
            background-color: %1;
        }
    )").arg(tm->backgroundColor().name()));

    QWidget *toolbar = qobject_cast<QWidget*>(
        centralWidget()->layout()->itemAt(0)->widget()
    );

    if (toolbar) {
        toolbar->setStyleSheet(QString(R"(
            QWidget {
                background-color: %1;
                border-bottom: 1px solid %2;
            }
        )")
        .arg(tm->toolbarBgColor().name())
        .arg(tm->dividerColor().name()));

        QLabel *titleLabel = toolbar->findChild<QLabel*>();
        if (titleLabel) {
            titleLabel->setStyleSheet(QString(R"(
                QLabel {
                    color: %1;
                    font-size: 20px;
                    font-weight: 700;
                    letter-spacing: -0.5px;
                }
            )").arg(tm->textPrimaryColor().name()));
        }
    }

    QSplitter *splitter = centralWidget()->findChild<QSplitter*>();
    if (splitter) {
        splitter->setStyleSheet(QString(R"(
            QSplitter::handle {
                background-color: %1;
                width: 1px;
            }
            QSplitter::handle:hover {
                background-color: %2;
            }
        )")
        .arg(tm->dividerColor().name())
        .arg(tm->primaryColor().name()));
    }
}

void MainWindow::loadSampleContacts()
{
    // 添加示例联系人
    Contact contact1("Alice Chen", "See you tomorrow!");
    contact1.setOnline(true);
    contact1.setUnreadCount(2);
    m_contactList->addContact(contact1);

    Contact contact2("Bob Zhang", "Thanks for the help");
    contact2.setOnline(true);
    m_contactList->addContact(contact2);

    Contact contact3("Carol Wang", "Meeting at 3pm");
    contact3.setOnline(false);
    m_contactList->addContact(contact3);

    Contact contact4("David Liu", "👍");
    contact4.setOnline(true);
    contact4.setUnreadCount(1);
    m_contactList->addContact(contact4);

    Contact contact5("Emma Wu", "Great idea!");
    contact5.setOnline(false);
    m_contactList->addContact(contact5);
}

void MainWindow::onContactSelected(const Contact& contact)
{
    m_chatWidget->setCurrentContact(contact);
}
