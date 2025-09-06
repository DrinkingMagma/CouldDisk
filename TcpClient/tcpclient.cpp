#include "tcpclient.h"
#include "ui_tcpclient.h"
#include "QByteArray"
#include "QDebug"
#include "QMessageBox"
#include "QFile"
#include "Protocol.h"
#include "operatewidget.h"

// 构造函数初始化列表，调用父类QMainWindow的构造函数
TcpClient::TcpClient(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::TcpClient)
{
    // 初始化UI界面，将UI文件中定义的部件添加到窗口中
    ui->setupUi(this);

    // qDebug() << "create new socket!";

    // 加载配置信息
    loadConfig();

    // 使用connect()函数将m_tcpSocket的connected()信号连接到showConnect()槽函数
    // 当Socket连接成功时，connected()信号会被发射，从而调用showConnect()函数
    connect(&m_tcpSocket, SIGNAL(connected()), this, SLOT(showConnect()));
    // 连接失败信号
    connect(&m_tcpSocket, SIGNAL(errorOccurred(QAbstractSocket::SocketError)), this, SLOT(showConnectionError(QAbstractSocket::SocketError)));

    connect(&m_tcpSocket, SIGNAL(readyRead()), this, SLOT(receiveMsg()));

    // 绑定连接中断后的响应
    connect(&m_tcpSocket, SIGNAL(disconnected()), this, SLOT(showDisconnection()));

    //连接服务器
    m_tcpSocket.connectToHost(QHostAddress(m_strIP), m_usPort);
}
// 析构函数的实现
TcpClient::~TcpClient()
{
    delete ui;
}

// 加载配置文件
void TcpClient::loadConfig()
{
    // 创建Qfile对象并指定文件路径（":/client.config"表明该文件是一个Qt资源文件）
    QFile file(":/client.config");
    // 以只读模式打开文件
    if (file.open(QIODevice::ReadOnly))
    {
        // 读取文件所有内容
        QByteArray baData =  file.readAll();
        QString strData = QString::fromUtf8(baData);
        // 关闭文件
        file.close();

        // 字符串替换特定子字符串
        strData.replace("\r\n", " ");

        // 使用空格分割字符串，将其分割成一个字符串列表
        QStringList strList = strData.split(" ");

        // 从字符串列表中获值并赋值
        m_strIP = strList.at(0);
        m_usPort = strList.at(1).toUShort();

        // 输出调试信息
        qDebug() << "Load client.config ->\t" << "IP: " << m_strIP << "\tPort: " << m_usPort;
    }
    else
    {
        // 若打开文件失败，这显示一个错误的信息框
        QMessageBox::critical(this, "打开配置文件", "配置文件打开失败！");
    }
}

QTcpSocket &TcpClient::getTcpSocket()
{
    return m_tcpSocket;
}

TcpClient &TcpClient::getInstance()
{
    static TcpClient instance;
    return instance;
}

QString TcpClient::getStrName() const
{
    return m_strName;
}

void TcpClient::setStrName(const QString &strName)
{
    m_strName = strName;
}

QString TcpClient::getStrCurPath() const
{
    return m_strCurPath;
}

void TcpClient::setStrCurPath(const QString &strCurPath)
{
    m_strCurPath = strCurPath;
}

QString TcpClient::getStrRootPath() const
{
    return m_strRootPath;
}

void TcpClient::setStrRootPath(const QString &strRootPath)
{
    m_strRootPath = strRootPath;
}

// 当连接成功时，运行该函数
void TcpClient::showConnect()
{
    // QMessageBox::information(this, "连接服务器", "连接服务器成功！");
    // QMessageBox::information(this, "Connect to Server", "Server connection successful!");
}

void TcpClient::showConnectionError(QAbstractSocket::SocketError socketError)
{
    QString errorMessage;
    switch (socketError) {
    case QAbstractSocket::ConnectionRefusedError:
        errorMessage = "服务器拒绝连接！";
        break;
    case QAbstractSocket::HostNotFoundError:
        errorMessage = "Host not found.";
        break;
    // 可以根据需要添加更多的错误处理
    default:
        errorMessage = "未知错误: " + m_tcpSocket.errorString();
        break;
    }
    QMessageBox::warning(this, "连接错误", errorMessage);
}

void TcpClient::receiveMsg()
{

    // 如果处于接收文件数据的状态
    TransFile *transFile = OperateWidget::getInstance().getPFileSystem()->getDownloadFileInfo();
    if(transFile->bTransform)
    {
        QByteArray baBuffer = m_tcpSocket.readAll();
        transFile->file.write(baBuffer);

        transFile->iReceivedSize += baBuffer.size();
        if(transFile->iReceivedSize == transFile->iTotalSize)
        {

            QMessageBox::information(this, "下载文件", "下载文件成功！");
            transFile->file.close();
            transFile->file.setFileName("");
            transFile->bTransform = false;
            transFile->iTotalSize = 0;
            transFile->iReceivedSize = 0;
        }
        else if(transFile->iReceivedSize > transFile->iTotalSize)
        {
            QMessageBox::warning(this, "下载文件", "下载文件失败！");
            transFile->file.close();
            transFile->file.setFileName("");
            transFile->bTransform = false;
            transFile->iTotalSize = 0;
            transFile->iReceivedSize = 0;
        }
        return ;

    }

    // qDebug() << m_tcpSocket.bytesAvailable();
    uint uiPDULen = 0;
    // 从TCP套接字读取uint大小的数据，由PDU的结构可知，第一个uint大小的数据为uiPDULen（总的协议数据大小）
    m_tcpSocket.read((char*)&uiPDULen, sizeof(uint));
    // 获取消息体（数据）的长度
    uint uiMsgLen = uiPDULen - sizeof(PDU);
    // 根据uiMsgLen大小分配相应大小的内存给pdu
    PDU *pdu = mkPDU(uiMsgLen);
    // 从套接字中读取剩余部分给创建的pdu，因为两者长度一致，所以数据对应一致
    m_tcpSocket.read((char*)pdu + sizeof(uint), uiPDULen - sizeof(uint));

    switch(pdu->uiMsgType)
    {
    case ENUM_MSG_TYPE_REGIST_RESPOND: // 注册回复
    {
        if(0 == strcmp(pdu->caData, REGIST_OK))
        {
            QMessageBox::information(this, "注册", REGIST_OK);
        }
        else if(0 == strcmp(pdu->caData, REGIST_FAILED))
        {
            QMessageBox::warning(this, "注册", REGIST_FAILED);
        }
        break;
    }
    case ENUM_MSG_TYPE_LOGIN_RESPOND: // 登录请求
    {
        if(0 == strcmp(pdu -> caData, LOGIN_OK))
        {
            // QMessageBox::information(this, "登录", LOGIN_OK);

            char caName[32] = {'\0'};
            // 前32个字符表示登录成功的信号，后32个字符为当前登录用户的用户名
            strncpy(caName, pdu->caData + 32, 32);
            m_strName = caName;

            // 设置用户根目录和当前目录
            m_strRootPath = QString((char*)pdu->caMsg);
            qDebug() << "用户：" << m_strName << "登录成功！ ->\t" << "当前用户根目录 " << m_strRootPath;
            m_strCurPath = m_strRootPath;

            // 登录跳转
            OperateWidget::getInstance().setUserLabel(caName); // 设置主页面用户信息
            OperateWidget::getInstance().show(); // 显示主操作界面

            // 默认请求一次刷新好友列表
            OperateWidget::getInstance().getPFriend()->flushFriendList();
            // qDebug() << "默认请求一次刷新好友列表";

            // 隐藏当前登录界面
            this->hide();
        }
        else if(0 == strcmp(pdu -> caData, LOGIN_FAILED))
        {
            QMessageBox::warning(this, "登录", LOGIN_FAILED);
        }
        break;
    }
    case ENUM_MSG_TYPE_ONLINE_USERS_RESPOND: // 查询所有在线用户响应
    {
        OperateWidget::getInstance().getPFriend()->setOnlineUsers(pdu);
        break;
    }
    case ENUM_MSG_TYPE_SEARCH_USER_RESPOND: // 查找用户响应
    {
        if(0 == strcmp(SEARCH_USER_OK, pdu -> caData))
        {
            QMessageBox::information(this, "查找", OperateWidget::getInstance().getPFriend()->getStrSearchName() + " 当前在线！");
        }
        else if(0 == strcmp(SEARCH_USER_OFFLINE, pdu -> caData))
        {
            QMessageBox::information(this, "查找", OperateWidget::getInstance().getPFriend()->getStrSearchName() + " 当前离线！");
        }
        else if(0 == strcmp(SEARCH_USER_EMPTY, pdu -> caData))
        {
            QMessageBox::warning(this, "查找", OperateWidget::getInstance().getPFriend()->getStrSearchName() + " 用户不存在！");
        }
        break;
    }
    case ENUM_MSG_TYPE_ADD_FRIEND_RESPOND: // 好友请求回复消息
    {
        QMessageBox::information(this, "添加好友", pdu -> caData);
        break;
    }
    case ENUM_MSG_TYPE_ADD_FRIEND_REQUEST: // 处理服务器转发过来的好友申请消息
    {
        char sourceName[32]; // 获取发送方用户名
        strncpy(sourceName, pdu -> caData + 32, 32);
        int ret = QMessageBox::information(this, "好友申请", QString("%1 想添加您为好友，是否同意？").arg(sourceName),
                                           QMessageBox::Yes, QMessageBox::No); // 后面两个参数是为QMessage默认支持两个按钮来设置枚举值
        PDU* resPdu = mkPDU(0);

        strncpy(resPdu -> caData, pdu -> caData, 32); // 被加好友者用户名
        strncpy(resPdu -> caData + 32, pdu -> caData + 32, 32); // 加好友者用户名
        // qDebug() << "同意加好友吗？" << resPdu -> caData << " " << resPdu -> caData + 32;
        if(ret == QMessageBox::Yes) // 同意加好友
        {
            resPdu->uiMsgType = ENUM_MSG_TYPE_ADD_FRIEND_AGREE;
        }
        else
        {
            resPdu->uiMsgType = ENUM_MSG_TYPE_ADD_FRIEND_REJECT;
        }
        m_tcpSocket.write((char*)resPdu, resPdu -> uiPDULen); // 发送给服务器消息，由服务器写入数据库并转发给用户

        break;
    }
    case ENUM_MSG_TYPE_ADD_FRIEND_AGREE: // 对方同意加好友
    {
        QMessageBox::information(this, "添加好友", QString("%1 已同意您的好友申请！").arg(pdu -> caData));
        break;
    }
    case ENUM_MSG_TYPE_ADD_FRIEND_REJECT: // 对方拒绝加好友
    {
        QMessageBox::information(this, "添加好友", QString("%1 已拒绝您的好友申请！").arg(pdu -> caData));
        break;
    }
    case ENUM_MSG_TYPE_FLUSH_FRIEND_RESPOND: // 刷新好友响应
    {
        OperateWidget::getInstance().getPFriend()->updateFriendList(pdu);
        break;
    }
    case ENUM_MSG_TYPE_DELETE_FRIEND_RESPOND: // 删除好友响应
    {
        QMessageBox::information(this, "删除好友", pdu -> caData);
        // 删除好友完成后。刷新好友列表
        OperateWidget::getInstance().getPFriend()->flushFriendList();
        break;
    }
    case ENUM_MSG_TYPE_DELETE_FRIEND_REQUEST: // 处理服务器转发过来的删除好友请求
    {
        char sourceName[32]; // 获取发送方用户名
        strncpy(sourceName, pdu -> caData + 32, 32);
        QMessageBox::information(this, "删除好友", QString("%1 已删除与您的好友关系！").arg(sourceName));
        break;
    }
    case ENUM_MSG_TYPE_PRIVATE_CHAT_RESPOND: // 私聊好友消息响应（发送消息是否成功）
    {
        if(strcmp(PRIVATE_CHAT_OFFLINE, pdu -> caData) == 0) // 发送消息失败
        {
            QMessageBox::information(this, "私聊", PRIVATE_CHAT_OFFLINE);
        }
        break;
    }
    case ENUM_MSG_TYPE_PRIVATE_CHAT_REQUEST: // 私聊好友消息请求（接收消息）
    {
        char sourceName[32]; // 获取发送方用户名
        strncpy(sourceName, pdu -> caData + 32, 32);
        // 查看该好友私聊窗口是否已经存在
        PrivateChat *priChat = OperateWidget::getInstance().getPFriend()->searchPriChat(sourceName);
        if(NULL == priChat)
        {
            priChat = new PrivateChat;
            priChat -> setStrChatName(sourceName);
            priChat -> setStrLoginName(m_strName);
            priChat -> setPriChatTitle(sourceName);
            OperateWidget::getInstance().getPFriend()->insertPriChatWidList(priChat);
        }
        priChat->updateShowMsgTE(pdu);
        priChat->show();
        if(priChat->isMinimized()) // 如果窗口被最小化了
        {
            priChat->showNormal();
        }
        break;
    }
    case ENUM_MSG_TYPE_GROUP_CHAT_REQUEST: // 群发好友信息请求（接收消息）
    {
        OperateWidget::getInstance().getPFriend()->updateGroupShowMsgTE(pdu);
        break;
    }
    case ENUM_MSG_TYPE_CREATE_DIR_RESPOND: // 创建文件夹响应
    {
        QMessageBox::information(this, "创建文件夹", pdu -> caData);
        OperateWidget::getInstance().getPFileSystem()->flushDir();
        break;
    }
    case ENUM_MSG_TYPE_FLUSH_DIR_RESPOND: // 刷新文件夹响应
    {
        OperateWidget::getInstance().getPFileSystem()->updateFileList(pdu);
        break;
    }
    case ENUM_MSG_TYPE_DELETE_FILE_RESPOND: // 删除文件或文件夹响应
    {
        QMessageBox::information(this, "删除文件", pdu -> caData);
        OperateWidget::getInstance().getPFileSystem()->flushDir();
        break;
    }
    case ENUM_MSG_TYPE_RENAME_FILE_RESPOND: // 重命名文件或文件夹响应
    {
        QMessageBox::information(this, "重命名文件", pdu -> caData);
        OperateWidget::getInstance().getPFileSystem()->flushDir();
        break;
    }
    case ENUM_MSG_TYPE_ENTRY_DIR_RESPOND: // 进入文件夹响应
    {
        // qDebug() << "进入文件夹响应：" << pdu -> caData;
        if(strcmp(ENTRY_DIR_OK, pdu -> caData) == 0)
        {
            OperateWidget::getInstance().getPFileSystem() -> updateFileList(pdu); // 刷新文件列表
            QString entryPath = OperateWidget::getInstance().getPFileSystem()->strTryEntryDir();
            if(!entryPath.isEmpty())
            {
                m_strCurPath = entryPath;
                OperateWidget::getInstance().getPFileSystem()->clearStrTryEntryDir(); // 清空m_strTryEntryDir
                // qDebug() << "当前路径：" << m_strCurPath;
            }
        }
        else
        {
            QMessageBox::warning(this, "进入文件夹", pdu -> caData);
        }
        break;
    }
    case ENUM_MSG_TYPE_PRE_DIR_RESPOND: // 上一目录响应
    {
        // qDebug() << "上一文件夹响应：" << pdu -> caData;
        if(strcmp(PRE_DIR_OK, pdu -> caData) == 0)
        {
            OperateWidget::getInstance().getPFileSystem() -> updateFileList(pdu); // 刷新文件列表
            QString entryPath = OperateWidget::getInstance().getPFileSystem()->strTryEntryDir();
            if(!entryPath.isEmpty())
            {
                m_strCurPath = entryPath;
                OperateWidget::getInstance().getPFileSystem()->clearStrTryEntryDir(); // 清空m_strTryEntryDir
                // qDebug() << "当前路径：" << m_strCurPath;
            }
        }
        else
        {
            QMessageBox::warning(this, "上一文件夹", pdu -> caData);
        }
        break;
    }
    case ENUM_MSG_TYPE_UPLOAD_FILE_RESPOND: // 上传文件响应
    {
        if(strcmp(UPLOAD_FILE_START, pdu -> caData) == 0) // 开始上传文件数据内容
        {
            OperateWidget::getInstance().getPFileSystem()->startTimer();
        }
        else if(strcmp(UPLOAD_FILE_OK, pdu -> caData) == 0) // 上传文件成功
        {
            QMessageBox::information(this, "上传文件", pdu -> caData);
            OperateWidget::getInstance().getPFileSystem()->flushDir();
        }
        else if(strcmp(UPLOAD_FILE_FAILED, pdu -> caData) == 0) // 上传失败
        {
            QMessageBox::warning(this, "上传文件", pdu -> caData);
        }
        break;
    }
    case ENUM_MSG_TYPE_DOWNLOAD_FILE_RESPOND: // 下载文件响应
    {
        if(strcmp(DOWNLOAD_FILE_START, pdu -> caData) == 0) // 开始下载文件数据内容
        {
            TransFile *transFile = OperateWidget::getInstance().getPFileSystem()->getDownloadFileInfo();
            qint64 ifileSize = 0;
            char strFileName[32];
            // sscanf((char*)pdu -> caMsg, "%s %lld", strFileName, &ifileSize);
            sscanf_s((char*)pdu->caMsg, "%s %lld", strFileName, (unsigned)_countof(strFileName), &ifileSize);
            // qDebug() << "下载文件中：" << strFileName << ifileSize;

            if(strlen(strFileName) > 0 && transFile->file.open(QIODevice::WriteOnly))
            {
                transFile->bTransform = true;
                transFile->iTotalSize = ifileSize;
                transFile->iReceivedSize = 0;
            }
            else
            {
                QMessageBox::warning(this, "下载文件", "下载文件失败！");
            }
        }
        else if(strcmp(DOWNLOAD_FILE_OK, pdu -> caData) == 0) // 下载文件成功
        {
            QMessageBox::information(this, "下载文件", pdu -> caData);
        }
        else if(strcmp(DOWNLOAD_FILE_FAILED, pdu -> caData) == 0) // 下载失败
        {
            QMessageBox::warning(this, "下载文件", pdu -> caData);
        }
        break;
    }
    case ENUM_MSG_TYPE_MOVE_FILE_RESPOND: // 移动文件响应
    {
        QMessageBox::information(this, "移动文件", pdu -> caData);
        OperateWidget::getInstance().getPFileSystem()->flushDir();
        break;
    }
    case ENUM_MSG_TYPE_SHARE_FILE_RESPOND: // 分享文件响应
    {
        QMessageBox::information(this, "分享文件", pdu -> caData);
        break;
    }
    case ENUM_MSG_TYPE_SHARE_FILE_NOTE: // 被分享文件提醒
    {
        char caFileName[32]; // 文件名
        char caSouName[32]; // 用户名
        int iFilePathLen = pdu -> uiMsgLen;
        char* caFilePath = new char[iFilePathLen]; // 文件路径

        memcpy(caSouName, pdu -> caData, 32);
        memcpy(caFileName, pdu -> caData + 32, 32);
        QString strShareNote = QString("%1 想要分享 %2 文件给您，\n是否接收？").arg(caSouName).arg(caFileName);
        QMessageBox::StandardButton sbShareNote = QMessageBox::question(this, "分享文件", strShareNote);
        if(sbShareNote == QMessageBox::No)
        { // 拒绝接收
            delete[] caFilePath;
            break;
        }

        // 同意接收
        // qDebug() << "接收文件：" << caSouName <<" " << caFileName;
        memcpy(caFilePath, (char*)pdu -> caMsg, iFilePathLen);
        QString strRootDir = m_strRootPath; // 用户根目录
        PDU *resPdu = mkPDU(iFilePathLen + strRootDir.size() + 1);
        resPdu -> uiMsgType = ENUM_MSG_TYPE_SHARE_FILE_NOTE_RESPOND;
        // CaData保存被分享的文件的路径长度和被分享的用户的根目录路径长度
        sprintf(resPdu -> caData, "%d %lld", iFilePathLen, strRootDir.size());
        // CaData保存被分享的文件的路径和被分享的用户的根目录路径
        sprintf((char*)resPdu -> caMsg, "%s %s", caFilePath, strRootDir.toStdString().c_str());
        // qDebug() << (char*)resPdu -> caMsg;
        m_tcpSocket.write((char*)resPdu, resPdu -> uiPDULen);
        free(resPdu);
        resPdu = NULL;

        delete[] caFilePath;
        break;
    }
    case ENUM_MSG_TYPE_SHARE_FILE_NOTE_RESPOND: // 被分享文件通知响应的处理结果
    {
        QMessageBox::information(this, "分享文件", pdu -> caData);
        OperateWidget::getInstance().getPFileSystem()->flushDir();
        break;
    }
    default:
        break;
    }

    free(pdu);
    pdu = NULL;
}

void TcpClient::showDisconnection()
{
    QMessageBox::warning(nullptr, "连接错误", "连接已断开！");
}



// 当登录按钮被点击
void TcpClient::on_login_pb_clicked()
{
    QString strName = ui -> name_le -> text();
    QString strPwd = ui -> pwd_le -> text();
    // 合理性判断
    if(!strName.isEmpty() && !strPwd.isEmpty())
    {
        PDU *pdu = mkPDU(0); // 实际消息体积为0（caData不算在uiMsgLen中）
        pdu -> uiMsgType = ENUM_MSG_TYPE_LOGIN_REQUEST; // 设置为登录请求消息类型
        // 拷贝用户名和密码信息到caData
        memcpy(pdu -> caData, strName.toStdString().c_str(), 32); // 由于数据库设定的32位，所以最多只拷贝前32位
        memcpy(pdu -> caData + 32, strPwd.toStdString().c_str(), 32);
        m_tcpSocket.write((char*)pdu, pdu -> uiPDULen); // 发送消息

        // 释放空间
        free(pdu);
        pdu = NULL;
    }
    else
    {
        QMessageBox::critical(this, "登录", "登录失败：用户名或密码不能为空！");
    }
}




void TcpClient::on_regist_pb_clicked()
{
    // 根据Objectname获取指定输入框的数据
    QString strName = ui->name_le->text();
    QString strPwd = ui->pwd_le->text();

    // qDebug() << "填写在输入框中的信息：name = " << strName << " pwd = " << strPwd;

    if(!strName.isEmpty() && !strPwd.isEmpty())
    {
        PDU *pdu = mkPDU(0);
        // 设置信息类型
        pdu->uiMsgType = ENUM_MSG_TYPE_REGIST_REQUEST;
        // 将32个字节的strName和strPwd复制给pdu的数据部分
        memcpy(pdu->caData, strName.toStdString().c_str(), 32);
        memcpy(pdu->caData+32, strPwd.toStdString().c_str(), 32);
        // 通过套接字发送数据
        // (char*)pdu：将PDU指针转换为char*指针，因为write()方法需要一个指向字符数组的指针。
        m_tcpSocket.write((char*)pdu, pdu->uiPDULen);

        free(pdu);
        pdu = NULL;
    }
    else
    {
        QMessageBox::critical(this, "注册", "注册失败：用户名和密码不能为空！");
    }
}

void TcpClient::on_logout_pb_clicked()
{

}




