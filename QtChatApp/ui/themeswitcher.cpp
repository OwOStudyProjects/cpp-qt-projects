#include "themeswitcher.h"
#include "thememanager.h"
#include <QLabel>

ThemeSwitcher::ThemeSwitcher(QWidget *parent)
    : QWidget(parent)
{
    setupUI();

    connect(ThemeManager::instance(), &ThemeManager::themeChanged,
            this, &ThemeSwitcher::updateStyle);
}

void ThemeSwitcher::setupUI()
{
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(8);

    QLabel *label = new QLabel("Theme:");

    m_themeCombo = new QComboBox();
    m_themeCombo->addItem("🌓 Follow System", ThemeManager::System);
    m_themeCombo->addItem("☀️ Light", ThemeManager::Light);
    m_themeCombo->addItem("🌙 Dark", ThemeManager::Dark);

    m_themeCombo->setCurrentIndex(
        static_cast<int>(ThemeManager::instance()->currentMode())
    );

    layout->addWidget(label);
    layout->addWidget(m_themeCombo);

    connect(m_themeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ThemeSwitcher::onThemeChanged);

    updateStyle();
}

void ThemeSwitcher::onThemeChanged(int index)
{
    ThemeManager::ThemeMode mode =
        static_cast<ThemeManager::ThemeMode>(
            m_themeCombo->itemData(index).toInt()
        );

    ThemeManager::instance()->setThemeMode(mode);
}

void ThemeSwitcher::updateStyle()
{
    ThemeManager *tm = ThemeManager::instance();

    QString style = QString(R"(
        QLabel {
            color: %1;
            font-size: 14px;
        }
        QComboBox {
            background-color: %2;
            color: %1;
            border: 1px solid %3;
            border-radius: 4px;
            padding: 6px 12px;
            min-width: 140px;
            font-size: 14px;
        }
        QComboBox:hover {
            border-color: %4;
        }
        QComboBox::drop-down {
            border: none;
            width: 20px;
        }
        QComboBox::down-arrow {
            image: none;
            border-left: 4px solid transparent;
            border-right: 4px solid transparent;
            border-top: 5px solid %1;
            margin-right: 5px;
        }
        QComboBox QAbstractItemView {
            background-color: %2;
            color: %1;
            border: 1px solid %3;
            selection-background-color: %5;
        }
    )")
    .arg(tm->textPrimaryColor().name())
    .arg(tm->inputBgColor().name())
    .arg(tm->borderColor().name())
    .arg(tm->primaryColor().name())
    .arg(tm->hoverColor().name());

    setStyleSheet(style);
}
