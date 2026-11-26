#ifndef CONTACT_H
#define CONTACT_H

#include <QString>
#include <QPixmap>

class Contact
{
public:
    Contact();
    Contact(const QString& name, const QString& lastMessage = "");

    QString name() const { return m_name; }
    QString lastMessage() const { return m_lastMessage; }
    QString avatar() const { return m_avatar; }
    bool isOnline() const { return m_isOnline; }
    int unreadCount() const { return m_unreadCount; }

    void setName(const QString& name) { m_name = name; }
    void setLastMessage(const QString& msg) { m_lastMessage = msg; }
    void setAvatar(const QString& avatar) { m_avatar = avatar; }
    void setOnline(bool online) { m_isOnline = online; }
    void setUnreadCount(int count) { m_unreadCount = count; }

private:
    QString m_name;
    QString m_lastMessage;
    QString m_avatar;
    bool m_isOnline;
    int m_unreadCount;
};

#endif
