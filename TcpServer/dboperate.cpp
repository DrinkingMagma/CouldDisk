#include "dboperate.h"
#include <QMessageBox>
#include <QDebug>
#include <QSqlError>

DBOperate::DBOperate(QObject *parent)
    : QObject{parent}
{
    // 连接数据库
    m_db = QSqlDatabase::addDatabase("QSQLITE");
}

DBOperate& DBOperate::getInstance()
{
    static DBOperate instance;
    return instance;
}

// 数据库连接
void DBOperate::init()
{
    m_db.setHostName("localhost");
    // 数据库地址，不能使用QT的资源文件位置表示
    // 目前使用的是SQLite，下面注释部分是使用mysql的代码
    m_db.setDatabaseName("E:/Code/Project/C++/CloudDisk/TcpServer/cloud.db");
    /*m_db.setUserName("root");
    m_db.setPassword("admin");
    m_db.setDatabaseName("cloud");*/

    if (m_db.open())
    {
        QSqlQuery query;

        query.exec("select * from user");

        qDebug() << "To test the database connection, query all user information ->\t";

        while (query.next())
        {
            QString data = QString("%1, %2, %3, %4").arg(query.value(0).toString()).arg(query.value(1)
                            .toString()).arg(query.value(2).toString()).arg(query.value(3).toString());

            qDebug() << data;
        }
    }
    else
    {
        QMessageBox::critical(NULL, "Open Database", "Open Database Failed!");
    }
}

DBOperate::~DBOperate()
{
    m_db.close();
}

bool DBOperate::handleRegist(const char *name, const char *pwd)
{
    // qDebug() << "user表即将插入的数据：name=" << name << " pwd=" << pwd;
    if(NULL == name || NULL == pwd)
    {
        return false;
    }

    QSqlQuery query;
    QString strQuery = QString("insert into user(name, pwd) values('%1', '%2')").arg(name).arg(pwd);

    return query.exec(strQuery);
}

bool DBOperate::handleLogin(const char *name, const char *pwd)
{
    // 考虑极端情况
    if(NULL == name || NULL == pwd)
    {
        return false;
    }
    // 数据库查询
    QString strQuery = QString("select * from user where name = \'%1\' and pwd = \'%2\' "
                               "and online = 0").arg(name).arg(pwd); // online = 0 可以判定用户是否未登录，不允许重复登陆
    QSqlQuery query;

    // qDebug() << strQuery;
    query.exec(strQuery);

    if(query.next()) // 每次调用next都会读取一条数据，并将结果放入query中，返回值为true，无数据则返回false
    {
        // 如果登录成功，需要设置online = 1，并返回true
        strQuery = QString("update user set online = 1 where name = \'%1\' and pwd = \'%2\' ").arg(name).arg(pwd);
        return query.exec(strQuery);
    }
    else
    {
        return false;
    }
}

bool DBOperate::handleOffline(const char *name)
{
    if(NULL == name)
    {
        qDebug() << "handleOffline Error-> name is NULL";
        return false;
    }

    QSqlQuery query;
    QString strQuery = QString("update user set online = 0 where name = \'%1\'").arg(name);

    return query.exec(strQuery);
}

// 处理查询所有在线用户的请求
QStringList DBOperate::handleOnlineUsers()
{
    QString strQuery = QString("select name from user where online = 1 ");
    QSqlQuery query;
    QStringList result;
    result.clear(); // 清除内容

    query.exec(strQuery); // 执行语句！  这里忘记一次导致未返回数据
    while(query.next())
    {
        result.append(query.value(0).toString());
        // qDebug() << result;
    }

    return result; // 返回查询到所有在线用户的姓名
}

// 处理查找用户，0存在不在线，1存在并在线，2不存在
int DBOperate::handleSearchUser(const char *name)
{
    if(NULL == name)
    {
        return 2;
    }
    QString strQuery = QString("select online from user where name = \'%1\' ").arg(name);
    QSqlQuery query;

    query.exec(strQuery);
    if(query.next())
    {
        return query.value(0).toInt(); // 存在并在线返回1，存在不在线返回0
    }
    else
    {
        return 2; // 不存在该用户
    }
}

// 0对方存在不在线，1对方存在在线，2不存在，3已是好友，4请求错误
int DBOperate::handleAddFriend(const char *addedName, const char *sourceName)
{
    if(NULL == addedName || NULL == sourceName)
    {
        return 4; // 请求错误
    }
    QString strQuery = QString("select * from friendInfo "
                               "where (id = (select id from user where name = \'%1\') and "
                               "friendId = (select id from user where name = \'%2\')) or "  // 好友是双向的，数据库只存了单向，注意是or关系
                               "(id = (select id from user where name = \'%3\') and "
                               "friendId = (select id from user where name = \'%4\'))")
                           .arg(sourceName).arg(addedName).arg(addedName).arg(sourceName);
    QSqlQuery query;
    query.exec(strQuery);
    if(query.next())
    {
        return 3; // 双方已经是好友
    }
    else // 不是好友
    {
        return handleSearchUser(addedName); // 查询对方，存在并在线返回1，存在不在线返回0，不存在该用户返回2
    }
}
// 0对方存在不在线，1对方存在在线，2不存在，3已是好友，4请求错误
bool DBOperate::handleAddFriendAgree(const char *addedName, const char *sourceName)
{
    if(NULL == addedName || NULL == sourceName)
    {
        qDebug() << "handleAddFriendAgree: name is NULL";
        return false;
    }

    int sourceUserId = -1, addedUserId = -1;
    qDebug() << sourceName << "add friend to " << addedName;
    // 查找用户对应id
    addedUserId = getIdByUserName(addedName);
    qDebug() << "addedUserId = " << addedUserId;
    sourceUserId = getIdByUserName(sourceName);
    qDebug() << "sourceUserId = " << sourceUserId;

    QString strQuery = QString("insert into friendInfo values(%1, %2) ").arg(sourceUserId).arg(addedUserId);
    QSqlQuery query;

    // qDebug() << "handleAddFriendAgree " << strQuery;

    return query.exec(strQuery);
}

// 根据用户名获取用户id
int DBOperate::getIdByUserName(const char *name)
{
    if(NULL == name)
    {
        return -1;
    }
    QString strQuery = QString("select id from user where name = \'%1\' ").arg(name);
    QSqlQuery query;

    query.exec(strQuery);
    if(query.next())
    {
        return query.value(0).toInt();
    }
    else
    {
        return -1; // 不存在该用户
    }
}

QStringList DBOperate::handleFlushFriend(const char *name)
{
    QStringList strFriendList;
    strFriendList.clear(); // 清除内容

    if (NULL == name)
    {
        return strFriendList;
    }

    // 获取请求方name对应的id
    QString strQuery = QString("select id from user where name = \'%1\' and online = 1 ").arg(name);
    QSqlQuery query;
    int iId = -1; // 请求方name对应的id
    query.exec(strQuery);
    if (query.next())
    {
        iId = query.value(0).toInt();
    }

    // qDebug() << "刷新好友\t请求方：name = " << name << " id = " << iId;

    // 查询好友信息表与用户信息表获取好友列表
    strQuery = QString("select name, online from user "
                       "where id in "
                       "(select friendId from friendInfo where id = %1) "
                       "or id in "
                       "(select id from friendInfo where friendId = %1)").arg(iId);
    // qDebug() << "查询好友信息语句： " << strQuery;
    query.exec(strQuery);
    while(query.next())
    {
        char friName[32];
        char friOnline[4];
        strncpy(friName, query.value(0).toString().toStdString().c_str(), 32);
        strncpy(friOnline, query.value(1).toString().toStdString().c_str(), 4);
        strFriendList.append(friName);
        strFriendList.append(friOnline);
        // qDebug() << "好友信息 " << friName << " " << friOnline;
    }
    // qDebug() << strFriendList;

    return strFriendList; // 返回查询到所有在线用户的姓名
}

bool DBOperate::handleDeleteFriend(const char *deletedName, const char *sourceName)
{
    if(deletedName == NULL || sourceName == NULL)
    {
        return false;
    }

    // 先查出来deletedName和sourceName对应的id
    int iDelId = -1;
    int iSouId = -1;
    QString strQuery = QString("select id from user where name in (\'%1\', \'%2\') ").arg(deletedName).arg(sourceName);
    QSqlQuery query;

    query.exec(strQuery);
    if(query.next())
    {
        iDelId = query.value(0).toInt();
    }
    if(query.next())
    {
        iSouId = query.value(0).toInt();
    }

    // 删除好友信息表中两个id之间的好友关系
    strQuery = QString("delete from friendInfo where id in (\'%1\', \'%2\') and friendId in (\'%3\', \'%4\') ")
                   .arg(iDelId).arg(iSouId).arg(iDelId).arg(iSouId);

    qDebug() << strQuery;
    return query.exec(strQuery);
}

void DBOperate::setAllUsersOffline()
{
    QSqlQuery query;
    QString strQuery = "update user set online = 0 where online = 1";

    if (!query.exec(strQuery)) {
        qDebug() << "SQL 执行失败: " << query.lastError().text();
    } else {
        qDebug() << "所有用户已设置为离线状态";
    }
}

