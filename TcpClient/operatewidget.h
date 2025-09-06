#ifndef OPERATEWIDGET_H
#define OPERATEWIDGET_H

#include <QWidget>
#include <QListWidget>
#include <friend.h>
#include <filesystem.h>
#include <QStackedWidget>
#include <QLabel>

class OperateWidget : public QWidget
{
    Q_OBJECT
public:
    explicit OperateWidget(QWidget *parent = nullptr);
    // 将OperateWidget设置为单例模式
    static OperateWidget &getInstance();
    // 获取好友页面实例
    Friend *getPFriend() const;
    // 设置登录用户信息的Label值
    void setUserLabel(const char* name);
    FileSystem *getPFileSystem() const;

private:
    QLabel *m_pUserLabel;       // 标识客户端登录用户信息
    // 组织主页面左侧常用功能（好友、文件按钮等）
    QListWidget *m_pListWidget;
    // 好友页面
    Friend *m_pFriend;
    // 文件页面
    FileSystem *m_pFileSystem;
    // 容器，每次显示一个页面（好友/文件）
    QStackedWidget *m_pSW;
private slots:
    void onCurrentRowChanged(int);
signals:
};

#endif // OPERATEWIDGET_H
