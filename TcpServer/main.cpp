#include "tcpserver.h"
#include "dboperate.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // DBOperate::getInstance().init();

    TcpServer w;
    // 后端部分，不需要显示空白的窗口
    w.show();

    return a.exec();
}
