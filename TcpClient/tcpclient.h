#ifndef TCPCLIENT_H
#define TCPCLIENT_H

#include <QMainWindow>
#include "qtcpsocket.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class TcpClient;
}
QT_END_NAMESPACE

class TcpClient : public QMainWindow
{
    // 宏， 必须放在任何使用了Qt的信号和槽的类定义中，用于启用Qt的元对象系统
    Q_OBJECT

public:
    // QWidget *parent = nullptr：表示该窗口可以有一个父窗口，默认为空指针，即没有父窗口
    TcpClient(QWidget *parent = nullptr);
    // 析构函数，在对象销毁时进行清理工作
    ~TcpClient();

    // 获取配置文件（ip地址和端口）
    void loadConfig();
    // 获得socket
    QTcpSocket& getTcpSocket();

    static TcpClient& getInstance(); // 将TcpClient设置为单例模式，方便外部调用socket功能

    QString getStrName() const;
    void setStrName(const QString &strName);

    QString getStrCurPath() const;
    void setStrCurPath(const QString &strCurPath);

    QString getStrRootPath() const;
    void setStrRootPath(const QString &strRootPath);

    // 定义公共槽函数
    // 槽函数是Qt信号与槽机制的一部分，用于响应信号。当某个信号被发射时，与其连接的槽函数会被调用
public slots:
    void showConnect();
    void showConnectionError(QAbstractSocket::SocketError);
    void receiveMsg();
    void showDisconnection();

private slots:
    // QT根据特定命名(on_<objectName>_<signalName>())自动查找该行为的槽函数
    void on_login_pb_clicked();

    void on_regist_pb_clicked();

    void on_logout_pb_clicked();

private:
    Ui::TcpClient *ui;
    QString m_strIP;
    // 无符号16位整型
    quint16 m_usPort;

    // 创建socket对象
    // 连接服务器，与服务器进行数据交互
    QTcpSocket m_tcpSocket;

    QString m_strName;      // 该客户端用户名
    QString m_strRootPath;  // 用户根目录
    QString m_strCurPath;   // 当前目录
};
#endif // TCPCLIENT_H
