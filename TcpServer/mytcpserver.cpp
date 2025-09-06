#include "mytcpserver.h"

MyTcpServer::MyTcpServer() {}

MyTcpServer& MyTcpServer::getInstance()
{
    // 创建静态对象
    static MyTcpServer instance;

    return instance;
    // TODO: 在此处插入 return 语句
}

void MyTcpServer::incomingConnection(qintptr socketDescroptor)
{
    // 提示存在新的客户端连接
    // qDebug() << "new client connected";
    // 建立新的socket连接
    MyTcpSocket* pTcpSocket = new MyTcpSocket;
    // 设置其socket描述符，不同描述符指示不同客户端
    pTcpSocket->setSocketDescriptor(socketDescroptor);
    // 将不同的描述符添加到列表中
    m_tcpSocketList.append(pTcpSocket);

    //关联socket用户下线信号与删除socket的槽函数
    connect(pTcpSocket, SIGNAL(offline(MyTcpSocket*)), this, SLOT(deleteSocket(MyTcpSocket*)));
}

// 转发信息，若在线则返回true，否则返回false
bool MyTcpServer::forwardMsg(const QString caDesName, PDU *pdu)
{
    if(caDesName.isEmpty() || pdu == NULL)
    {
        return false;
    }
    // 查找目标用户名的Socket
    for(int i = 0; i < m_tcpSocketList.size(); ++ i)
    {
        if(caDesName == m_tcpSocketList.at(i) -> getStrName()) // 查找到
        {
            m_tcpSocketList.at(i)->write((char*)pdu, pdu -> uiPDULen); // 转发消息
            return true;
        }
    }

    return false;
}

QString MyTcpServer::getStrRootPath() const
{
    return m_strRootPath;
}

void MyTcpServer::setStrRootPath(const QString &strRootPath)
{
    m_strRootPath = strRootPath;
}

void MyTcpServer::deleteSocket(MyTcpSocket *mySocket)
{
    // 遍历m_tcpSocketList并删除socket
    QList<MyTcpSocket*>::iterator iter = m_tcpSocketList.begin();
    for(; iter != m_tcpSocketList.end(); iter ++)
    {
        if(mySocket == *iter)
        {
            (*iter) -> deleteLater(); // 延迟释放空间，使用delete会报错！！！
            *iter = NULL;
            m_tcpSocketList.erase(iter); // 删除列表中指针
            break;
        }
    }
    // 输出一下所有socket，看看是否删除成功  --- 测试
    // qDebug() << "Iterate over all sockets to see if the deletion was successful!";
    for(int i = 0; i < m_tcpSocketList.size(); ++ i)
    {
        QString tmp = m_tcpSocketList.at(i) -> getStrName();
        // qDebug() << tmp;
    }
    // qDebug() << "successful Logout!";
}
