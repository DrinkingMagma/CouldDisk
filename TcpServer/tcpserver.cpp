#include "tcpserver.h"
#include "ui_tcpserver.h"
#include "QFile"
#include "QMessageBox"
#include <mytcpserver.h>

TcpServer::TcpServer(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::TcpServer)
{
    ui->setupUi(this);

    // 加载配置文件
    loadConfig();

    // 连接数据库
    DBOperate::getInstance().init();

    // 调用静态函数getInstance()，实现单例模式
    // 单例模式：一种设计模式，保证一个类只有一个实例，并提供一个全局访问点来访问该实例
    // 在该情况下，MyTcpServer类负责处理TCP服务器逻辑，而getInstance()函数负责返回该类的唯一实例
    // .listen(QHostAddress(m_strIP), m_usPort);: 这是 QTcpServer 类的一个成员函数，用于启动服务器监听
    MyTcpServer::getInstance().listen(QHostAddress(m_strIP), m_usPort);

    // 服务器最初运行时将所有用户设置为离线状态
    DBOperate::getInstance().setAllUsersOffline();
}

TcpServer::~TcpServer()
{
    qDebug() << "服务器关闭，将所有用户设置为离线状态";
    DBOperate::getInstance().setAllUsersOffline();
    delete ui;
}

void TcpServer::loadConfig()
{

    QFile file(":/server.config");
    if (file.open(QIODevice::ReadOnly))
    {
        QByteArray baData = file.readAll();
        QString strData = QString::fromUtf8(baData);

        file.close();

        // 字符串替换特定子字符串
        strData.replace("\r\n", " ");

        QStringList strList = strData.split(" ");

        m_strIP = strList.at(0);
        m_usPort = strList.at(1).toUShort();
        MyTcpServer::getInstance().setStrRootPath(strList.at(2));

        qDebug() << "Load server.config ->\t" << "IP: " << m_strIP << " port: " << m_usPort << " root path: " << MyTcpServer::getInstance().getStrRootPath(); // 打印结果
    }
    else
    {
        QMessageBox::critical(this, "Open config", "Open config failed!");
    }
}
