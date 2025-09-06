#include "privatechat.h"
#include "ui_privatechat.h"
#include "tcpclient.h"

#include <QMessageBox>

PrivateChat::PrivateChat(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PrivateChat)
{
    ui->setupUi(this);
}

PrivateChat::~PrivateChat()
{
    delete ui;
}

QString PrivateChat::strChatName() const
{
    return m_strChatName;
}

void PrivateChat::setStrChatName(const QString &strChatName)
{
    m_strChatName = strChatName;
}

QString PrivateChat::strLoginName() const
{
    return m_strLoginName;
}

void PrivateChat::setStrLoginName(const QString &strLoginName)
{
    m_strLoginName = strLoginName;
}

void PrivateChat::updateShowMsgTE(PDU *pdu)
{
    if(NULL == pdu)
    {
        return ;
    }
    char caSendName[32] = {'\0'};
    strncpy(caSendName, pdu -> caData + 32, 32);
    QString strMsg = QString("%1 : %2").arg(caSendName).arg((char*)pdu -> caMsg);
    ui -> showMsg_te -> append(strMsg);
}

void PrivateChat::setPriChatTitle(const char *caTitle)
{
    ui -> priChatName_l -> setText(caTitle);
}

void PrivateChat::on_sendMsg_pb_clicked()
{
    // 获取聊天框中的信息内容
    QString strSendMsg = ui -> inputMsg_le -> text();
    QByteArray baSenfMsg = strSendMsg.toUtf8();
    if(baSenfMsg.isEmpty())
    {
        QMessageBox::warning(this, "私聊", "发送消息不能为空！");
        return ;
    }

    // 显示在自己showMsgTE窗口上
    ui -> inputMsg_le -> clear(); // 清空输入框内容
    ui -> showMsg_te -> append(QString("%1 : %2").arg(m_strLoginName).arg(baSenfMsg));

    // 发送消息给服务器来转发给对方
    PDU *pdu = mkPDU(baSenfMsg.size() + 1);
    pdu -> uiMsgType = ENUM_MSG_TYPE_PRIVATE_CHAT_REQUEST;
    strncpy(pdu -> caData, m_strChatName.toStdString().c_str(), 32); // 目标用户名
    strncpy(pdu -> caData + 32, m_strLoginName.toStdString().c_str(), 32); // 请求方用户名
    strncpy((char*)pdu -> caMsg, baSenfMsg.constData(), baSenfMsg.size()); // 发送内容

    TcpClient::getInstance().getTcpSocket().write((char*)pdu, pdu -> uiPDULen);
    free(pdu);
    pdu = NULL;
}

