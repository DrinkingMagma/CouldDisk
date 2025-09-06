#ifndef PRIVATECHAT_H
#define PRIVATECHAT_H

#include <QWidget>
#include "protocol.h"

namespace Ui {
class PrivateChat;
}

class PrivateChat : public QWidget
{
    Q_OBJECT

public:
    explicit PrivateChat(QWidget *parent = nullptr);
    ~PrivateChat();

    QString strChatName() const;
    void setStrChatName(const QString &strChatName);

    QString strLoginName() const;
    void setStrLoginName(const QString &strLoginName);

    void updateShowMsgTE(PDU* pdu); // 更新showMsgTE聊天消息窗口的消息
    void setPriChatTitle(const char* caTitle); // 设置私聊聊天框的title label

private slots:
    void on_sendMsg_pb_clicked();

private:
    Ui::PrivateChat *ui;
    QString m_strChatName;  // 聊天对象用户名
    QString m_strLoginName; // 请求用户名
};

#endif // PRIVATECHAT_H
