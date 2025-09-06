#include "tcpclient.h"

#include <QApplication>
// #include <operatewidget.h>
// #include <friend.h>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // TcpClient w;
    // w.show();
    // 保证只有一个实例
    TcpClient::getInstance().show();
    return a.exec();
}
