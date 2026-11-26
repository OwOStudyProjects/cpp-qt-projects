#ifndef THEMEMANAGER_H
#define THEMEMANAGER_H

#include <QObject>
#include <QColor>
#include <QSettings>

class ThemeManager : public QObject
{
    Q_OBJECT

public:
    enum ThemeMode {
        System,
        Light,
        Dark
    };

    static ThemeManager* instance();

    ThemeMode currentMode() const { return m_currentMode; }
    bool isDarkTheme() const { return m_isDark; }

    void setThemeMode(ThemeMode mode);

    // 颜色获取方法
    QColor backgroundColor() const;
    QColor surfaceColor() const;
    QColor primaryColor() const;
    QColor textPrimaryColor() const;
    QColor textSecondaryColor() const;
    QColor borderColor() const;
    QColor hoverColor() const;
    QColor selectedColor() const;
    QColor messageSentBgColor() const;
    QColor messageReceivedBgColor() const;
    QColor inputBgColor() const;
    QColor accentColor() const;
    QColor dividerColor() const;
    QColor searchBgColor() const;
    QColor toolbarBgColor() const;
    QColor messageReceivedTextColor() const;

    QString getStyleSheet() const;

signals:
    void themeChanged();

private:
    explicit ThemeManager(QObject *parent = nullptr);
    void updateTheme();
    bool isSystemDarkMode() const;

    ThemeMode m_currentMode;
    bool m_isDark;
    QSettings m_settings;

    static ThemeManager* s_instance;
};

#endif
