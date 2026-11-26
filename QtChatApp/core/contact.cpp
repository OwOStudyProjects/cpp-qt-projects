#include "contact.h"

Contact::Contact()
    : m_isOnline(false)
    , m_unreadCount(0)
{
}

Contact::Contact(const QString& name, const QString& lastMessage)
    : m_name(name)
    , m_lastMessage(lastMessage)
    , m_isOnline(true)
    , m_unreadCount(0)
{
}
