/********************************************************************************
** Form generated from reading UI file 'students.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_STUDENTS_H
#define UI_STUDENTS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableView>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Students
{
public:
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout;
    QPushButton *pushButton;
    QPushButton *pushButton_2;
    QPushButton *pushButton_3;
    QPushButton *get_info;
    QPushButton *pushButton_4;
    QTableView *tableView;

    void setupUi(QWidget *Students)
    {
        if (Students->objectName().isEmpty())
            Students->setObjectName("Students");
        Students->resize(835, 502);
        gridLayout = new QGridLayout(Students);
        gridLayout->setObjectName("gridLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        pushButton = new QPushButton(Students);
        pushButton->setObjectName("pushButton");
        QFont font;
        font.setFamilies({QString::fromUtf8("Times New Roman")});
        font.setPointSize(14);
        pushButton->setFont(font);
        pushButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(pushButton);

        pushButton_2 = new QPushButton(Students);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setFont(font);
        pushButton_2->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(pushButton_2);

        pushButton_3 = new QPushButton(Students);
        pushButton_3->setObjectName("pushButton_3");
        pushButton_3->setFont(font);
        pushButton_3->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(pushButton_3);

        get_info = new QPushButton(Students);
        get_info->setObjectName("get_info");
        get_info->setFont(font);
        get_info->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(get_info);

        pushButton_4 = new QPushButton(Students);
        pushButton_4->setObjectName("pushButton_4");
        pushButton_4->setFont(font);
        pushButton_4->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(pushButton_4);


        gridLayout->addLayout(horizontalLayout, 0, 0, 1, 1);

        tableView = new QTableView(Students);
        tableView->setObjectName("tableView");

        gridLayout->addWidget(tableView, 1, 0, 1, 1);


        retranslateUi(Students);

        QMetaObject::connectSlotsByName(Students);
    } // setupUi

    void retranslateUi(QWidget *Students)
    {
        Students->setWindowTitle(QCoreApplication::translate("Students", "Form", nullptr));
        pushButton->setText(QCoreApplication::translate("Students", "\320\224\320\276\320\264\320\260\321\202\320\270 \321\201\321\202\321\203\320\264\320\265\320\275\321\202\320\260", nullptr));
        pushButton_2->setText(QCoreApplication::translate("Students", "\320\222\320\270\320\264\320\260\320\273\320\270\321\202\320\270 \321\201\321\202\321\203\320\264\320\265\320\275\321\202\320\260", nullptr));
        pushButton_3->setText(QCoreApplication::translate("Students", "\320\227\320\274\321\226\320\275\320\270\321\202\320\270 \321\201\321\202\321\203\320\264\320\265\320\275\321\202\320\260", nullptr));
        get_info->setText(QCoreApplication::translate("Students", "\320\236\321\202\321\200\320\270\320\274\320\260\321\202\320\270 \321\226\320\275\321\204\320\276\321\200\320\274\320\260\321\206\321\226\321\216", nullptr));
#if QT_CONFIG(tooltip)
        pushButton_4->setToolTip(QCoreApplication::translate("Students", "\320\237\320\276\320\262\320\265\321\200\320\275\321\203\321\202\320\270\321\201\321\214 \320\264\320\276 \320\276\321\201\320\275\320\276\320\262\320\275\320\276\320\263\320\276 \320\274\320\265\320\275\321\216", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton_4->setText(QCoreApplication::translate("Students", "\320\237\320\276\320\262\320\265\321\200\320\275\321\203\321\202\320\270\321\201\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Students: public Ui_Students {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_STUDENTS_H
