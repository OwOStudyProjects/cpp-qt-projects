#ifndef CONTACTLISTWIDGET_H
#define CONTACTLISTWIDGET_H

#include <QWidget>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QVector>
#include "contactitem.h"
#include "core/contact.h"

class ContactListWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ContactListWidget(QWidget *parent = nullptr);

    void addContact(const Contact& contact);
    void clearContacts();

signals:
    void contactSelected(const Contact& contact);

private slots:
    void onContactClicked();
    void onSearchTextChanged(const QString& text);

private:
    void setupUI();
    void updateContactList(const QString& filter = "");
    void updateStyle();

    QLineEdit *m_searchBox;
    QScrollArea *m_scrollArea;
    QWidget *m_contactContainer;
    QVBoxLayout *m_contactLayout;
    QVector<Contact> m_contacts;
    ContactItem *m_selectedItem;
};

#endif
