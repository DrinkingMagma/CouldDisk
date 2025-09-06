#ifndef DBOPERATE_H
#define DBOPERATE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>

class DBOperate : public QObject
{
    Q_OBJECT
public:
    explicit DBOperate(QObject *parent = nullptr);
    // 公用获取引用，实现单例模式
    static DBOperate& getInstance();
    // 数据库连接
    void init();
    // 数据库关闭
    ~DBOperate();

    bool handleRegist(const char *name, const char *pwd);
    bool handleLogin(const char *name, const char *pwd);  // 处理登录操作
    bool handleOffline(const char *name);                 // 处理用户下线
    QStringList handleOnlineUsers();                     // 处理查询所有在线用户
    int handleSearchUser(const char *name);               // 处理查找用户，0存在不在线，1存在并在线，2不存在
    int handleAddFriend(const char *addedName, const char *sourceName);       // 处理添加好友
    bool handleAddFriendAgree(const char *addedName, const char *sourceName); // 处理同意好友申请
    int getIdByUserName(const char *name);                // 根据用户名获取用户id
    QStringList handleFlushFriend(const char *name); // 处理刷新好友列表
    bool handleDeleteFriend(const char *deletedName, const char *sourceName); // 处理删除好友
    void setAllUsersOffline();


signals:

public slots:
private:
    // 连接数据库
    QSqlDatabase m_db;
};

#endif // DBOPERATE_H
