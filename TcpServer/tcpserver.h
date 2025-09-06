#ifndef TCPSERVER_H
#define TCPSERVER_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class TcpServer;
}
QT_END_NAMESPACE

class TcpServer : public QMainWindow
{
    Q_OBJECT

public:
    TcpServer(QWidget *parent = nullptr);
    ~TcpServer();

    // 获取配置文件（ip地址和端口）
    void loadConfig();

private:
    Ui::TcpServer *ui;
    QString m_strIP;
    // 无符号16位整型
    quint16 m_usPort;
};
#endif // TCPSERVER_H
