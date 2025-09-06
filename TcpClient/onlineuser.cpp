#include "onlineuser.h"
#include "ui_onlineuser.h"

#include <QMessageBox>
#include <QDebug>

#include "tcpclient.h"

OnlineUser::OnlineUser(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::OnlineUser)
{
    ui->setupUi(this);
}

OnlineUser::~OnlineUser()
{
    delete ui;
}

void OnlineUser::setOnlineUsers(PDU *pdu)
{
    if(NULL == pdu)
    {
        return ;
    }
    // 处理pdu的Msg部分，将所有在线用户显示出来
    uint uiSize = pdu -> uiMsgLen / 32; // 消息Msg部分包含的用户数
    char caTmp[32];

    ui -> online_lw -> clear();// 清除之前在线用户列表的旧数据
    for(uint i = 0; i < uiSize; ++ i)
    {
        memcpy(caTmp, (char*)(pdu -> caMsg) + 32 * i, 32);
        // qDebug() << "在线用户：" << caTmp;
        // qDebug() << "当前登录用户：" << TcpClient::getInstance().getStrName();

        // 补充：不显示自己信息，防止之后添加自己为好友等操作错误
        if(strcmp(caTmp, TcpClient::getInstance().getStrName().toStdString().c_str()) == 0)
        {
            continue;
        }

        ui -> online_lw -> addItem(caTmp);
    }
}

void OnlineUser::on_addFriend_pb_clicked()
{
    QListWidgetItem *pItem = ui -> online_lw -> currentItem();
    if(NULL == pItem)
    {
        QMessageBox::warning(this, "添加好友", "请选择要添加的好友！");
        return ;
    }

    QString strAddName = pItem->text(); // 获得要添加好友用户名
    QString strLoginName = TcpClient::getInstance().getStrName();           // 该用户自己用户名
    PDU* pdu = mkPDU(0);

    qDebug() << "on_addfriend_pb_clicked  " << strAddName << " " << strLoginName;
    pdu -> uiMsgType = ENUM_MSG_TYPE_ADD_FRIEND_REQUEST;
    // 第一个参数为需要添加的好友名称，第二个参数为用户自己的名称
    memcpy(pdu->caData, strAddName.toStdString().c_str(), strAddName.size());
    memcpy(pdu->caData + 32, strLoginName.toStdString().c_str(), strLoginName.size());
    TcpClient::getInstance().getTcpSocket().write((char*)pdu, pdu -> uiPDULen);
    free(pdu);
    pdu = NULL;
}

