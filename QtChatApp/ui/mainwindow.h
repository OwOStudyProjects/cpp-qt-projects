#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "contactlistwidget.h"
#include "chatwidget.h"
#include "core/chatmanager.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onContactSelected(const Contact& contact);

private:
    void setupUI();
    void loadSampleContacts();
    void updateStyle();

    ContactListWidget *m_contactList;
    ChatWidget *m_chatWidget;
    ChatManager *m_chatManager;
};

#endif
