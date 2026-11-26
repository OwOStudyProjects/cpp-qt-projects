#ifndef THEMESWITCHER_H
#define THEMESWITCHER_H

#include <QWidget>
#include <QComboBox>
#include <QHBoxLayout>

class ThemeSwitcher : public QWidget
{
    Q_OBJECT

public:
    explicit ThemeSwitcher(QWidget *parent = nullptr);

private slots:
    void onThemeChanged(int index);

private:
    void setupUI();
    void updateStyle();

    QComboBox *m_themeCombo;
};

#endif
