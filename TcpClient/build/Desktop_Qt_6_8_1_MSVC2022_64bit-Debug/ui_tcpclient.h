/********************************************************************************
** Form generated from reading UI file 'tcpclient.ui'
**
** Created by: Qt User Interface Compiler version 6.8.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TCPCLIENT_H
#define UI_TCPCLIENT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_TcpClient
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_2;
    QGridLayout *gridLayout;
    QPushButton *logout_pb;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *name_lab;
    QLineEdit *name_le;
    QHBoxLayout *horizontalLayout_2;
    QLabel *pwd_lab;
    QLineEdit *pwd_le;
    QPushButton *login_pb;
    QPushButton *regist_pb;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *TcpClient)
    {
        if (TcpClient->objectName().isEmpty())
            TcpClient->setObjectName("TcpClient");
        TcpClient->resize(469, 358);
        centralwidget = new QWidget(TcpClient);
        centralwidget->setObjectName("centralwidget");
        verticalLayout_2 = new QVBoxLayout(centralwidget);
        verticalLayout_2->setObjectName("verticalLayout_2");
        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        logout_pb = new QPushButton(centralwidget);
        logout_pb->setObjectName("logout_pb");
        QFont font;
        font.setPointSize(16);
        logout_pb->setFont(font);

        gridLayout->addWidget(logout_pb, 1, 1, 1, 1);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        name_lab = new QLabel(centralwidget);
        name_lab->setObjectName("name_lab");
        QFont font1;
        font1.setPointSize(18);
        name_lab->setFont(font1);

        horizontalLayout->addWidget(name_lab);

        name_le = new QLineEdit(centralwidget);
        name_le->setObjectName("name_le");
        name_le->setFont(font1);

        horizontalLayout->addWidget(name_le);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        pwd_lab = new QLabel(centralwidget);
        pwd_lab->setObjectName("pwd_lab");
        pwd_lab->setFont(font1);

        horizontalLayout_2->addWidget(pwd_lab);

        pwd_le = new QLineEdit(centralwidget);
        pwd_le->setObjectName("pwd_le");
        pwd_le->setFont(font1);
        pwd_le->setEchoMode(QLineEdit::EchoMode::Password);

        horizontalLayout_2->addWidget(pwd_le);


        verticalLayout->addLayout(horizontalLayout_2);

        login_pb = new QPushButton(centralwidget);
        login_pb->setObjectName("login_pb");
        QFont font2;
        font2.setPointSize(22);
        login_pb->setFont(font2);

        verticalLayout->addWidget(login_pb);


        gridLayout->addLayout(verticalLayout, 0, 0, 1, 2);

        regist_pb = new QPushButton(centralwidget);
        regist_pb->setObjectName("regist_pb");
        regist_pb->setFont(font);

        gridLayout->addWidget(regist_pb, 1, 0, 1, 1);


        verticalLayout_2->addLayout(gridLayout);

        TcpClient->setCentralWidget(centralwidget);
        menubar = new QMenuBar(TcpClient);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 469, 21));
        TcpClient->setMenuBar(menubar);
        statusbar = new QStatusBar(TcpClient);
        statusbar->setObjectName("statusbar");
        TcpClient->setStatusBar(statusbar);

        retranslateUi(TcpClient);

        QMetaObject::connectSlotsByName(TcpClient);
    } // setupUi

    void retranslateUi(QMainWindow *TcpClient)
    {
        TcpClient->setWindowTitle(QCoreApplication::translate("TcpClient", "TcpClient", nullptr));
        logout_pb->setText(QCoreApplication::translate("TcpClient", "\346\263\250\351\224\200", nullptr));
        name_lab->setText(QCoreApplication::translate("TcpClient", "\347\224\250\346\210\267\345\220\215\357\274\232", nullptr));
        name_le->setText(QCoreApplication::translate("TcpClient", "user01", nullptr));
        pwd_lab->setText(QCoreApplication::translate("TcpClient", "\345\257\206   \347\240\201\357\274\232", nullptr));
        pwd_le->setText(QCoreApplication::translate("TcpClient", "admin", nullptr));
        login_pb->setText(QCoreApplication::translate("TcpClient", "\347\231\273\345\275\225", nullptr));
        regist_pb->setText(QCoreApplication::translate("TcpClient", "\346\263\250\345\206\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class TcpClient: public Ui_TcpClient {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TCPCLIENT_H
