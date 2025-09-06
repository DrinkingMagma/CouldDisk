#ifndef PROTOCOL_H
#define PROTOCOL_H

#include "stdlib.h"
// Unix库函数，包含了read等系统服务函数
#include "string.h"
#include "QFile"

typedef unsigned int uint;

// 定义响应消息  TODO 之后改为ENUM形式
#define REGIST_OK "注册成功！"                            // 注册
#define REGIST_FAILED "注册失败！"

#define LOGIN_OK "登录成功！"                              // 登录
#define LOGIN_FAILED "登录失败！"

// 好友操作
#define SEARCH_USER_OK "寻找用户成功！"                  // 查找
#define SEARCH_USER_OFFLINE "用户已离线！"
#define SEARCH_USER_EMPTY "该用户不存在！"

#define ADD_FRIEND_OK "好友请求已发送！"                    // 添加好友 1对方存在在线，0对方存在不在线，2不存在，3已是好友，4请求错误
#define ADD_FRIEND_OFFLINE "所添加的好友已离线！"
#define ADD_FRIEND_EMPTY "所添加的好友不存在！"
#define ADD_FRIEND_EXIST "该用户已是好友！"

#define DEL_FRIEND_OK "好友删除成功！"                 // 删除好友
#define DEL_FRIEND_FAILED "好友删除失败！"

#define PRIVATE_CHAT_OFFLINE "好友已离线，无法聊天！"        // 私聊好友

// 文件操作
#define PATH_NOT_EXIST "文件路径不存在！"             // 文件路径不存在
#define CREATE_DIR_OK "文件夹新建成功！"                    // 新建文件夹
#define CREATE_DIR_EXIST "文件夹已存在！"

#define FLUSH_DIR_OK "刷新文件夹成功！"                      // 刷新文件夹
#define FLUSH_DIR_FAILED "刷新文件夹失败！"

#define DELETE_FILE_OK "成功删除文件！"                  // 删除文件
#define DELETE_FILE_FAILED "删除文件失败"

#define RENAME_FILE_OK "成功重命名文件！"                  // 重命名文件
#define RENAME_FILE_FAILED "重命名文件失败！"

#define ENTRY_DIR_OK "成功进入目录！"                      // 进入目录
#define ENTRY_DIR_FAILED "进入目录失败！"
#define ENTRY_DIR_FAILED_IS_FILE "暂不支持预览文件！"

#define PRE_DIR_OK "成功返回上一级目录！"                   // 上一目录
#define PRE_DIR_FAILED "返回上一级目录失败！"

#define UPLOAD_FILE_OK "成功上传文件！"                  // 上传文件
#define UPLOAD_FILE_FAILED "上传文件失败！"
#define UPLOAD_FILE_START "开始上传文件数据！"

#define DOWNLOAD_FILE_OK "成功下载文件！"              // 下载文件
#define DOWNLOAD_FILE_FAILED "下载文件失败！"
#define DOWNLOAD_FILE_START "开始下载文件数据！"

#define MOVE_FILE_OK "成功移动文件！"                      // 移动文件
#define MOVE_FILE_FAILED "移动文件失败！"

#define SHARE_FILE_OK "成功分享文件！"                      // 分享文件
#define SHARE_FILE_FAILED "分享文件失败！"

#define UNKNOWN_ERROR "未知错误！"                    // 通用未知错误

// 枚举方式，定义消息类型
enum ENUM_MSG_TYPE
{
    ENUM_MSG_TYPE_MIN = 0,

    ENUM_MSG_TYPE_REGIST_REQUEST,       // 注册请求
    ENUM_MSG_TYPE_REGIST_RESPOND,       // 注册回复

    ENUM_MSG_TYPE_LOGIN_REQUEST,        // 登录请求
    ENUM_MSG_TYPE_LOGIN_RESPOND,        // 登录回复

    // 好友操作
    ENUM_MSG_TYPE_ONLINE_USERS_REQUEST, // 所有在线用户请求
    ENUM_MSG_TYPE_ONLINE_USERS_RESPOND, // 所有在线用户响应

    ENUM_MSG_TYPE_SEARCH_USER_REQUEST,  // 查找用户请求
    ENUM_MSG_TYPE_SEARCH_USER_RESPOND,  // 查找用户响应

    ENUM_MSG_TYPE_ADD_FRIEND_REQUEST,   // 添加好友请求
    ENUM_MSG_TYPE_ADD_FRIEND_RESPOND,   // 添加好友响应

    ENUM_MSG_TYPE_ADD_FRIEND_AGREE,     // 被添加好友消息回复同意
    ENUM_MSG_TYPE_ADD_FRIEND_REJECT,    // 被添加好友消息回复拒绝

    ENUM_MSG_TYPE_FLSUH_FRIEND_REQUEST, // 刷新好友请求
    ENUM_MSG_TYPE_FLUSH_FRIEND_RESPOND, // 刷新好友响应

    ENUM_MSG_TYPE_DELETE_FRIEND_REQUEST, // 删除好友请求
    ENUM_MSG_TYPE_DELETE_FRIEND_RESPOND, // 删除好友响应

    ENUM_MSG_TYPE_PRIVATE_CHAT_REQUEST, // 私聊请求
    ENUM_MSG_TYPE_PRIVATE_CHAT_RESPOND, // 私聊回复

    ENUM_MSG_TYPE_GROUP_CHAT_REQUEST, // 群聊请求
    ENUM_MSG_TYPE_GROUP_CHAT_RESPOND, // 群聊回复

    // 文件操作
    ENUM_MSG_TYPE_CREATE_DIR_REQUEST, // 新建文件夹请求
    ENUM_MSG_TYPE_CREATE_DIR_RESPOND, // 新建文件夹回复

    ENUM_MSG_TYPE_FLUSH_DIR_REQUEST, // 刷新文件夹请求
    ENUM_MSG_TYPE_FLUSH_DIR_RESPOND, // 刷新文件夹回复

    ENUM_MSG_TYPE_DELETE_FILE_REQUEST, // 刷新文件夹请求
    ENUM_MSG_TYPE_DELETE_FILE_RESPOND, // 刷新文件夹回复

    ENUM_MSG_TYPE_RENAME_FILE_REQUEST, // 重命名文件夹请求
    ENUM_MSG_TYPE_RENAME_FILE_RESPOND, // 重命名文件夹回复

    ENUM_MSG_TYPE_ENTRY_DIR_REQUEST, // 进入文件夹请求
    ENUM_MSG_TYPE_ENTRY_DIR_RESPOND, // 进入文件夹回复

    ENUM_MSG_TYPE_PRE_DIR_REQUEST, // 上一文件夹请求
    ENUM_MSG_TYPE_PRE_DIR_RESPOND, // 上一文件夹回复

    ENUM_MSG_TYPE_UPLOAD_FILE_REQUEST, // 上传文件请求
    ENUM_MSG_TYPE_UPLOAD_FILE_RESPOND, // 上传文件回复

    ENUM_MSG_TYPE_DOWNLOAD_FILE_REQUEST, // 下载文件请求
    ENUM_MSG_TYPE_DOWNLOAD_FILE_RESPOND, // 下载文件响应

    ENUM_MSG_TYPE_MOVE_FILE_REQUEST, // 移动文件请求
    ENUM_MSG_TYPE_MOVE_FILE_RESPOND, // 移动文件响应

    ENUM_MSG_TYPE_SHARE_FILE_REQUEST, // 移动文件请求
    ENUM_MSG_TYPE_SHARE_FILE_RESPOND, // 移动文件响应
    ENUM_MSG_TYPE_SHARE_FILE_NOTE, // 移动文件提示
    ENUM_MSG_TYPE_SHARE_FILE_NOTE_RESPOND, // 移动文件提示响应

    ENUM_MSG_TYPE_MAX = 0x00ffffff, // uint最大值 0xffffffff
};

// 设计协议数据单元格式
struct PDU
{
    uint uiPDULen;       // 总的协议数据单元大小
    uint uiMsgType;      // 消息类型
    char caData[64];     // 其他数据
    uint uiMsgLen;       // 实际消息长度
    int caMsg[];         // 实际消息，主要通过caMsg访问消息数据
};

PDU *mkPDU(uint uiMsgLen); // 创建PDU，uiMsglen是可变的，总大小可有其计算得到

// 文件信息结构体
struct FileInfo
{
    char caName[32];     // 文件名字
    bool bIsDir;         // 文件类型，是否为文件夹
    long long uiSize;         // 文件大小
    char caTime[128];    // 修改时间
};

// 传输文件信息
struct TransFile
{
    QFile file; // 上传的文件
    qint64 iTotalSize; // 文件总大小
    qint64 iReceivedSize; // 已接收大小
    bool bTransform; // 是否正在传输文件
};

#endif // PROTOCOL_H
