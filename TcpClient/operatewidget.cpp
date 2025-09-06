#include "operatewidget.h"

OperateWidget::OperateWidget(QWidget *parent)
    : QWidget{parent}
{
    m_pUserLabel = new QLabel;
    m_pListWidget = new QListWidget(this);
    m_pListWidget->addItem("好友");
    m_pListWidget->addItem("文件");

    m_pFriend = new Friend;
    m_pFileSystem = new FileSystem;

    m_pSW = new QStackedWidget;
    // 若未显式设置显示界面，默认为第一个界面
    m_pSW->addWidget(m_pFriend);
    m_pSW->addWidget(m_pFileSystem);

    QHBoxLayout *pBodyHBL = new QHBoxLayout;
    pBodyHBL -> addWidget(m_pListWidget);
    pBodyHBL -> addWidget(m_pSW);

    QVBoxLayout *pMainVBL = new QVBoxLayout;
    pMainVBL -> addWidget(m_pUserLabel);
    pMainVBL -> addLayout(pBodyHBL);

    setLayout(pMainVBL);

    // 将m_pListWidget的行号变化绑定自定义槽函数
    connect(m_pListWidget, SIGNAL(currentRowChanged(int)), this, SLOT(onCurrentRowChanged(int)));
}

OperateWidget &OperateWidget::getInstance()
{
    static OperateWidget instance;
    return instance;
}

Friend *OperateWidget::getPFriend() const
{
    return m_pFriend;
}

void OperateWidget::setUserLabel(const char *name)
{
    m_pUserLabel->setText(name);
}

FileSystem *OperateWidget::getPFileSystem() const
{
    return m_pFileSystem;
}

void OperateWidget::onCurrentRowChanged(int row)
{
    m_pSW->setCurrentIndex(row);

    // 切换到文件界面时，默认刷新文件夹
    if (row == 1)
    {
        getInstance().getPFileSystem()->flushDir();
    }
}
