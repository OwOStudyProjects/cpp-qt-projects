#include "thememanager.h"
#include <QApplication>
#include <QPalette>
#include <QStyleHints>

ThemeManager* ThemeManager::s_instance = nullptr;

ThemeManager* ThemeManager::instance()
{
    if (!s_instance) {
        s_instance = new ThemeManager();
    }
    return s_instance;
}

ThemeManager::ThemeManager(QObject *parent)
    : QObject(parent)
    , m_currentMode(System)
    , m_isDark(false)
    , m_settings("ChatApp", "Theme")
{
    // 加载保存的主题设置
    int savedMode = m_settings.value("themeMode", System).toInt();
    m_currentMode = static_cast<ThemeMode>(savedMode);

    updateTheme();

    // 监听系统主题变化
    connect(QApplication::styleHints(), &QStyleHints::colorSchemeChanged,
            this, [this]() {
        if (m_currentMode == System) {
            updateTheme();
        }
    });
}

void ThemeManager::setThemeMode(ThemeMode mode)
{
    if (m_currentMode != mode) {
        m_currentMode = mode;
        m_settings.setValue("themeMode", static_cast<int>(mode));
        updateTheme();
    }
}

void ThemeManager::updateTheme()
{
    bool wasDark = m_isDark;

    switch (m_currentMode) {
        case System:
            m_isDark = isSystemDarkMode();
            break;
        case Light:
            m_isDark = false;
            break;
        case Dark:
            m_isDark = true;
            break;
    }

    if (wasDark != m_isDark) {
        emit themeChanged();
    }
}

bool ThemeManager::isSystemDarkMode() const
{
    QPalette palette = QApplication::palette();
    QColor backgroundColor = palette.color(QPalette::Window);

    // 如果背景色较暗，则认为是深色模式
    return backgroundColor.lightness() < 128;
}

QColor ThemeManager::backgroundColor() const
{
    // 浅色：更温暖的灰白色；深色：真正的深色
    return m_isDark ? QColor("#0e1621") : QColor("#f0f2f5");
}

QColor ThemeManager::surfaceColor() const
{
    // 浅色：纯白；深色：稍浅的深色
    return m_isDark ? QColor("#1c2533") : QColor("#ffffff");
}

QColor ThemeManager::primaryColor() const
{
    // 使用更现代的绿色
    return m_isDark ? QColor("#00d95f") : QColor("#00c853");
}

QColor ThemeManager::textPrimaryColor() const
{
    // 提高对比度
    return m_isDark ? QColor("#e5e7eb") : QColor("#111827");
}

QColor ThemeManager::textSecondaryColor() const
{
    // 更柔和的次要文字颜色
    return m_isDark ? QColor("#9ca3af") : QColor("#6b7280");
}

QColor ThemeManager::borderColor() const
{
    // 更微妙的边框
    return m_isDark ? QColor("#2d3748") : QColor("#e5e7eb");
}

QColor ThemeManager::hoverColor() const
{
    // 更明显的悬停效果
    return m_isDark ? QColor("#2d3748") : QColor("#f3f4f6");
}

QColor ThemeManager::selectedColor() const
{
    // 更明显的选中状态
    return m_isDark ? QColor("#374151") : QColor("#e0e7ff");
}

QColor ThemeManager::messageSentBgColor() const
{
    // 发送消息使用主题色
    return m_isDark ? QColor("#00d95f") : QColor("#dcf8c6");
}

QColor ThemeManager::messageReceivedBgColor() const
{
    // 接收消息使用对比色
    return m_isDark ? QColor("#2d3748") : QColor("#ffffff");
}

QColor ThemeManager::inputBgColor() const
{
    return m_isDark ? QColor("#1c2533") : QColor("#ffffff");
}

QColor ThemeManager::accentColor() const
{
    // 用于按钮悬停等
    return m_isDark ? QColor("#00b84c") : QColor("#00a844");
}

QColor ThemeManager::dividerColor() const
{
    // 分隔线颜色
    return m_isDark ? QColor("#2d3748") : QColor("#e5e7eb");
}

QColor ThemeManager::searchBgColor() const
{
    return m_isDark ? QColor("#2d3748") : QColor("#f3f4f6");
}

QColor ThemeManager::toolbarBgColor() const
{
    return m_isDark ? QColor("#1c2533") : QColor("#ffffff");
}

QColor ThemeManager::messageReceivedTextColor() const
{
    return m_isDark ? QColor("#e5e7eb") : QColor("#111827");
}




QString ThemeManager::getStyleSheet() const
{
    return QString(R"(
        QMainWindow {
            background-color: %1;
        }
    )").arg(backgroundColor().name());
}
