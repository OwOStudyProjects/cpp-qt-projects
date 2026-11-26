#ifndef CONTACTITEM_H
#define CONTACTITEM_H

#include <QWidget>
#include <QLabel>
#include "core/contact.h"

class ContactItem : public QWidget
{
    Q_OBJECT

public:
    explicit ContactItem(const Contact& contact, QWidget *parent = nullptr);

    void setSelected(bool selected);
    Contact contact() const { return m_contact; }

signals:
    void clicked();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    void setupUI();
    void updateStyle();

    Contact m_contact;
    QLabel *m_avatarLabel;
    QLabel *m_nameLabel;
    QLabel *m_messageLabel;
    QLabel *m_unreadLabel;

    bool m_selected;
    bool m_hovered;
};

#endif
