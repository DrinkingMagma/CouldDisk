#ifndef MYTCPSOCKET_H
#define MYTCPSOCKET_H

#include <QTcpSocket>
#include <Protocol.h>
#include <dboperate.h>
#include <QTimer>

class MyTcpSocket : public QTcpSocket
{
    Q_OBJECT
public:
    explicit MyTcpSocket(QObject *parent = nullptr);
    QString getStrName();

signals:
    void offline(MyTcpSocket *socket);

public slots:
    // 按照协议形式处理传输过来的数据
    void receiveMsg();
    // 接收客户端下线信号并进行处理
    void handleClientOFFline();
    void handledownloadFileData(); // 向客户端实际传输要下载的文件数据

private:
    // 用户名，用于区分该Socket属于哪个用户
    QString m_strName;

    TransFile* m_uploadFile; // 上传文件的信息

    QFile *m_pDownloadFile; // 客户端要下载的文件
    QTimer *m_pTimer; // 计时器
};

#endif // MYTCPSOCKET_H
