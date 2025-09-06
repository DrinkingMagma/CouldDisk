#ifndef ONLINEUSER_H
#define ONLINEUSER_H

#include <QWidget>
#include <protocol.h>

namespace Ui {
class OnlineUser;
}

class OnlineUser : public QWidget
{
    Q_OBJECT

public:
    explicit OnlineUser(QWidget *parent = nullptr);
    ~OnlineUser();

    void setOnlineUsers(PDU *pdu);     // 设置页面显示所有的在线用户

private slots:

    void on_addFriend_pb_clicked();

private:
    Ui::OnlineUser *ui;
};

#endif // ONLINEUSER_H
