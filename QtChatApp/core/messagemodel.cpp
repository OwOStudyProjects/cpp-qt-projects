#include "messagemodel.h"

MessageModel::MessageModel()
    : m_type(Sent)
    , m_timestamp(QDateTime::currentDateTime())
{
}

MessageModel::MessageModel(const QString& text, MessageType type)
    : m_text(text)
    , m_type(type)
    , m_timestamp(QDateTime::currentDateTime())
{
}
