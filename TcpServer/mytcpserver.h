#ifndef MYTCPSERVER_H
#define MYTCPSERVER_H

#include <QTcpServer>
#include <mytcpsocket.h>

class MyTcpServer : public QTcpServer
{
    Q_OBJECT
public:
    MyTcpServer();
    //实现单例模式获取静态对象的引用
    static MyTcpServer& getInstance();

    // QTcpServer 类中的一个虚函数（virtual function），用于处理新到来的客户端连接
    // 当创建一个继承自 QTcpServer 的类并使用 listen() 函数开始监听端口后，每当有新的客户端尝试连接到服务器时，Qt 就会自动调用这个函数。
    void incomingConnection(qintptr socketDescroptor) override;
    bool forwardMsg(const QString caDesName, PDU *pdu); // 服务器转发给其他客户端消息

    QString getStrRootPath() const;
    void setStrRootPath(const QString &strRootPath);

public slots:
    void deleteSocket(MyTcpSocket *mySocket); // 捕获mytcpsocket删除Socket信号并处理，注意槽函数与信号参数一致

private:
    // 存储服务器所有已建立的Socket连接
    QList<MyTcpSocket*> m_tcpSocketList;
    QString m_strRootPath; // 文件系统根目录
};

#endif // MYTCPSERVER_H
