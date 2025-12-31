/********************************************************************************
** Form generated from reading UI file 'AnalyzeClient.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ANALYZECLIENT_H
#define UI_ANALYZECLIENT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AnalyzeClientClass
{
public:
    QWidget *centralWidget;
    QPushButton *pushButton;
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *AnalyzeClientClass)
    {
        if (AnalyzeClientClass->objectName().isEmpty())
            AnalyzeClientClass->setObjectName("AnalyzeClientClass");
        AnalyzeClientClass->resize(600, 400);
        centralWidget = new QWidget(AnalyzeClientClass);
        centralWidget->setObjectName("centralWidget");
        pushButton = new QPushButton(centralWidget);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(350, 100, 80, 24));
        AnalyzeClientClass->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(AnalyzeClientClass);
        menuBar->setObjectName("menuBar");
        menuBar->setGeometry(QRect(0, 0, 600, 21));
        AnalyzeClientClass->setMenuBar(menuBar);
        mainToolBar = new QToolBar(AnalyzeClientClass);
        mainToolBar->setObjectName("mainToolBar");
        AnalyzeClientClass->addToolBar(Qt::ToolBarArea::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(AnalyzeClientClass);
        statusBar->setObjectName("statusBar");
        AnalyzeClientClass->setStatusBar(statusBar);

        retranslateUi(AnalyzeClientClass);

        QMetaObject::connectSlotsByName(AnalyzeClientClass);
    } // setupUi

    void retranslateUi(QMainWindow *AnalyzeClientClass)
    {
        AnalyzeClientClass->setWindowTitle(QCoreApplication::translate("AnalyzeClientClass", "AnalyzeClient", nullptr));
        pushButton->setText(QCoreApplication::translate("AnalyzeClientClass", "PushButton", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AnalyzeClientClass: public Ui_AnalyzeClientClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ANALYZECLIENT_H
