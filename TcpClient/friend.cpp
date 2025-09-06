#include "friend.h"

// 内容输入框窗口
#include <OperateWidget.h>
#include <QInputDialog>
#include <QMessageBox>

#include "protocol.h"
#include "tcpclient.h"

Friend::Friend(QWidget *parent)
    : QWidget{parent}
{
    m_pFriendLW = new QListWidget;
    m_pGroupInputLE = new QLineEdit;
    m_pGroupShowMsgTE = new QTextEdit;
    m_pDelFriendPB = new QPushButton("删除好友");
    m_pFlushFriendPB = new QPushButton("刷新好友");
    m_pShowOnlineUserPB = new QPushButton("在线用户");
    m_pSearchUserPB = new QPushButton("查找用户");
    m_pGroupSendMsgPB = new QPushButton("发送");
    m_pPrivateChatPB = new QPushButton("私聊");

    QVBoxLayout *pLeftRightVBL = new QVBoxLayout; // 左侧右部分好友操作按钮布局
    pLeftRightVBL -> addWidget(m_pPrivateChatPB);
    pLeftRightVBL -> addWidget(m_pDelFriendPB);
    pLeftRightVBL -> addWidget(m_pFlushFriendPB);
    pLeftRightVBL -> addWidget(m_pShowOnlineUserPB);
    pLeftRightVBL -> addWidget(m_pSearchUserPB);
    QHBoxLayout *pRightDownHBL = new QHBoxLayout; // 右侧下方发送消息布局
    pRightDownHBL -> addWidget(m_pGroupInputLE);
    pRightDownHBL -> addWidget(m_pGroupSendMsgPB);
    QVBoxLayout *pRightVBL = new QVBoxLayout; // 右侧聊天布局
    pRightVBL -> addWidget(m_pGroupShowMsgTE);
    pRightVBL -> addLayout(pRightDownHBL);
    QHBoxLayout *pMainHBL = new QHBoxLayout; // 整体水平布局
    pMainHBL -> addWidget(m_pFriendLW);      // 左侧左部分好友列表
    pMainHBL -> addLayout(pLeftRightVBL);    // 左侧右部分好友操作
    pMainHBL -> addLayout(pRightVBL);        // 右侧聊天布局

    setLayout(pMainHBL); // 将整体布局pAllHBL设置为页面布局

    m_pOnlineUserW = new OnlineUser;
    m_pOnlineUserW -> hide(); // 默认所有在线用户页面隐藏
    // 绑定打开所有在线用户按钮与对应事件
    connect(m_pShowOnlineUserPB, SIGNAL(clicked(bool)), this, SLOT(showOrHideonlineUserW()));
    // 绑定查找用户按钮与对应事件
    connect(m_pSearchUserPB, SIGNAL(clicked(bool)), this, SLOT(searchUser()));
    // 构造函数中绑定刷新好友列表按钮与对应事件
    connect(m_pFlushFriendPB, SIGNAL(clicked(bool)), this, SLOT(flushFriendList()));
    // 绑定删除好友按钮与对应事件
    connect(m_pDelFriendPB, SIGNAL(clicked(bool)), this, SLOT(deleteFriend()));
    // 绑定私聊按钮与对应事件
    connect(m_pPrivateChatPB, SIGNAL(clicked(bool)), this, SLOT(privateChat()));
    // 群聊发送按钮
    connect(m_pGroupSendMsgPB, SIGNAL(clicked(bool)), this, SLOT(groupChatSendMsg()));
}

QString Friend::getStrSearchName() const
{
    return m_strSearchName;
}

void Friend::setStrSearchName(const QString &strSearchName)
{
    m_strSearchName = strSearchName;
}

void Friend::setOnlineUsers(PDU* pdu)
{
    if(NULL == pdu)
    {
        return ;
    }
    m_pOnlineUserW->setOnlineUsers(pdu);
}

void Friend::updateFriendList(PDU *pdu)
{
    if(NULL == pdu)
    {
        return ;
    }
    uint uiSize = pdu -> uiMsgLen / 36; // 注意是36，32 name + 4 online
    char caName[32] = {'\0'};
    char caOnline[4] = {'\0'};

    // qDebug() << "展示好友信息";
    m_pFriendLW -> clear(); // 清除好友列表原有数据
    for(uint i = 0; i < uiSize; ++ i)
    {
        memcpy(caName, (char*)(pdu -> caMsg) + i * 36, 32);
        memcpy(caOnline, (char*)(pdu -> caMsg) + 32 + i * 36, 4);
        // qDebug() << "客户端好友" << caName << " " << caOnline;
        m_pFriendLW -> addItem(QString("%1\t%2").arg(caName)
                                 .arg(strcmp(caOnline, "1") == 0?"在线":"离线"));
    }
}

QListWidget *Friend::getPFriendLW() const
{
    return m_pFriendLW;
}

void Friend::showOrHideonlineUserW()
{
    if(m_pOnlineUserW->isHidden())
    {
        // 展示页面
        m_pOnlineUserW->show();
        // 发送请求查询数据库获取在线用户
        PDU *pdu = mkPDU(0);
        pdu->uiMsgType = ENUM_MSG_TYPE_ONLINE_USERS_REQUEST;
        TcpClient::getInstance().getTcpSocket().write((char*)pdu, pdu -> uiPDULen);

        free(pdu);
        pdu = NULL;
    }
    else
    {
        m_pOnlineUserW->hide();
    }
}

void Friend::searchUser()
{
    bool ok;
    QString name = QInputDialog::getText(this, "搜索", "用户名：", QLineEdit::Normal, "", &ok);

    if (ok) { // 检查 ok 的值
        if (!name.isEmpty()) {
            qDebug() << "查找：" << name;
            OperateWidget::getInstance().getPFriend()->setStrSearchName(name);
            PDU *pdu = mkPDU(0);
            pdu->uiMsgType = ENUM_MSG_TYPE_SEARCH_USER_REQUEST;
            //安全复制，防止越界
            strncpy((char*)pdu->caData, name.toStdString().c_str(), 32);
            ((char*)pdu->caData)[31] = '\0'; // 确保字符串以 null 结尾
            TcpClient::getInstance().getTcpSocket().write((char*)pdu, pdu->uiPDULen);

            free(pdu);
            pdu = NULL;
        } else {
            QMessageBox::warning(this, "搜索用户", "用户名不能为空！");
        }
    } else {
        // 用户取消了输入，不做任何操作
        // qDebug() << "用户取消了搜索";
    }
}

// 刷新好友按钮的槽函数
void Friend::flushFriendList()
{
    // qDebug() << "点击刷新好友按钮";
    QString strName = TcpClient::getInstance().getStrName(); // 获取自己用户名

    PDU* pdu = mkPDU(0);
    pdu -> uiMsgType = ENUM_MSG_TYPE_FLSUH_FRIEND_REQUEST;
    strncpy(pdu -> caData, strName.toStdString().c_str(), strName.size());
    TcpClient::getInstance().getTcpSocket().write((char*)pdu, pdu -> uiPDULen);
    free(pdu);
    pdu = NULL;
}

void Friend::deleteFriend()
{
    if(NULL == m_pFriendLW -> currentItem()) // 如果没有选中好友
    {
        // 提示用户选择一个好友
        QMessageBox::warning(this, "删除好友", "请先选择一个好友！");
        return ;
    }
    QString friName = m_pFriendLW -> currentItem() -> text(); // 获得选中的好友用户名
    friName = friName.split("\t")[0];
    QString loginName = TcpClient::getInstance().getStrName(); // 登录用户用户名

    qDebug() << "用户： " << loginName << "想要删除好友：" << friName;

    // 弹出二次确认对话框
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "删除好友",
                                  QString("你确定要删除好友 '%1' 吗?").arg(friName),
                                  QMessageBox::Yes | QMessageBox::No,
                                  QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        // 创建数据包并发送删除好友请求
        PDU* pdu = mkPDU(0);
        pdu->uiMsgType = ENUM_MSG_TYPE_DELETE_FRIEND_REQUEST;
        // 复制好友名和登录名
        strncpy(pdu->caData, friName.toStdString().c_str(), 32);
        strncpy(pdu->caData + 32, loginName.toStdString().c_str(), 32);

        // 发送请求
        TcpClient::getInstance().getTcpSocket().write((char*)pdu, pdu->uiPDULen);

        // 释放内存
        free(pdu);
        pdu = NULL;
    } else {
        qDebug() << "用户取消了删除好友操作";
    }
}

void Friend::privateChat()
{
    if(NULL == m_pFriendLW -> currentItem()) // 如果没有选中好友
    {
        // 提示用户选择一个好友
        QMessageBox::warning(this, "私聊", "请先选择一个好友进行私聊！");
        return;  // 终止函数的执行
    }
    QString friName = m_pFriendLW -> currentItem() -> text(); // 获得选中的好友用户名
    friName = friName.split("\t")[0];
    QString loginName = TcpClient::getInstance().getStrName(); // 登录用户用户名

    // 查询私聊窗口是否已经创建
    PrivateChat *priChat = searchPriChat(friName.toStdString().c_str());

    if(priChat == NULL) // 没找到该窗口，说明之前没有创建私聊窗口
    {
        priChat = new PrivateChat;
        priChat -> setStrChatName(friName);
        priChat -> setStrLoginName(loginName);
        priChat -> setPriChatTitle(friName.toStdString().c_str());
        m_priChatList.append(priChat); // 添加入该客户端私聊List
    }
    if(priChat->isHidden()) // 如果窗口被隐藏，则让其显示
    {
        priChat->show();
    }
    if(priChat -> isMinimized()) // 如果窗口被最小化了
    {
        // qDebug() << "窗口被最小化了";
        priChat->showNormal();
    }
}

PrivateChat *Friend::searchPriChat(const char *chatName)
{
    for (PrivateChat *ptr:m_priChatList)
    {
        if(ptr->strChatName() == chatName)
        {
            return ptr;
        }
    }
    return NULL;
}

void Friend::insertPriChatWidList(PrivateChat *priChat)
{
    m_priChatList.append(priChat);
}

void Friend::groupChatSendMsg()
{
    QString strMsg = m_pGroupInputLE -> text();
    if(strMsg.isEmpty())
    {
        QMessageBox::warning(this, "群聊", "发送信息不能为空！");
        return ;
    }
    m_pGroupInputLE->clear(); // 清空输入框
    m_pGroupShowMsgTE->append(QString("%1 : %2").arg(TcpClient::getInstance().getStrName()).arg(strMsg));

    qDebug() << "用户：" << TcpClient::getInstance().getStrName() << "发送的消息为：" << strMsg.toStdString().c_str();

    // 将消息转换为 UTF-8 后复制到 caMsg
    QByteArray msgData = strMsg.toUtf8();
    PDU* pdu = mkPDU(msgData.size() + 1);
    pdu -> uiMsgType = ENUM_MSG_TYPE_GROUP_CHAT_REQUEST;
    strncpy(pdu -> caData, TcpClient::getInstance().getStrName().toStdString().c_str(), 32);
    strncpy((char*)(pdu->caMsg), msgData.constData(), msgData.size());
    // strncpy((char*)(pdu -> caMsg), strMsg.toStdString().c_str(), strMsg.size());

    // qDebug() << "发送的请求中的群聊消息：" << (char*)(pdu -> caMsg);

    TcpClient::getInstance().getTcpSocket().write((char*)pdu, pdu->uiPDULen);
    free(pdu);
    pdu = NULL;
}

void Friend::updateGroupShowMsgTE(PDU *pdu)
{
    QString strMsg = QString("%1 : %2").arg(pdu->caData).arg((char*)pdu->caMsg);
    // qDebug() << "用户：" << pdu->caData << "发送的消息为：" << (char*)pdu->caMsg;
    m_pGroupShowMsgTE -> append(strMsg);
}

