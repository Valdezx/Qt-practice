/********************************************************************************
** Form generated from reading UI file 'lectors.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LECTORS_H
#define UI_LECTORS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableView>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Lectors
{
public:
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout;
    QPushButton *pushButton;
    QPushButton *pushButton_2;
    QPushButton *pushButton_3;
    QPushButton *pushButton_4;
    QTableView *tableView;

    void setupUi(QWidget *Lectors)
    {
        if (Lectors->objectName().isEmpty())
            Lectors->setObjectName("Lectors");
        Lectors->resize(1011, 496);
        gridLayout = new QGridLayout(Lectors);
        gridLayout->setObjectName("gridLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        pushButton = new QPushButton(Lectors);
        pushButton->setObjectName("pushButton");
        QFont font;
        font.setFamilies({QString::fromUtf8("Times New Roman")});
        font.setPointSize(14);
        pushButton->setFont(font);

        horizontalLayout->addWidget(pushButton);

        pushButton_2 = new QPushButton(Lectors);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setFont(font);

        horizontalLayout->addWidget(pushButton_2);

        pushButton_3 = new QPushButton(Lectors);
        pushButton_3->setObjectName("pushButton_3");
        pushButton_3->setFont(font);

        horizontalLayout->addWidget(pushButton_3);

        pushButton_4 = new QPushButton(Lectors);
        pushButton_4->setObjectName("pushButton_4");
        pushButton_4->setFont(font);

        horizontalLayout->addWidget(pushButton_4);


        gridLayout->addLayout(horizontalLayout, 0, 0, 1, 1);

        tableView = new QTableView(Lectors);
        tableView->setObjectName("tableView");

        gridLayout->addWidget(tableView, 1, 0, 1, 1);


        retranslateUi(Lectors);

        QMetaObject::connectSlotsByName(Lectors);
    } // setupUi

    void retranslateUi(QWidget *Lectors)
    {
        Lectors->setWindowTitle(QCoreApplication::translate("Lectors", "Form", nullptr));
        pushButton->setText(QCoreApplication::translate("Lectors", "\320\224\320\276\320\264\320\260\321\202\320\270 \320\262\320\270\320\272\320\273\320\260\320\264\320\260\321\207\320\260", nullptr));
        pushButton_2->setText(QCoreApplication::translate("Lectors", "\320\222\320\270\320\264\320\260\320\273\320\270\321\202\320\270 \320\262\320\270\320\272\320\273\320\260\320\264\320\260\321\207\320\260", nullptr));
        pushButton_3->setText(QCoreApplication::translate("Lectors", "\320\236\320\261\320\275\320\276\320\262\320\270\321\202\320\270 \320\261\320\260\320\267\321\203 \320\264\320\260\320\275\320\270\321\205", nullptr));
        pushButton_4->setText(QCoreApplication::translate("Lectors", "\320\237\320\276\320\262\320\265\321\200\320\275\321\203\321\202\320\270\321\201\321\217", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Lectors: public Ui_Lectors {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LECTORS_H
