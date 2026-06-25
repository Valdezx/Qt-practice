/********************************************************************************
** Form generated from reading UI file 'registres.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REGISTRES_H
#define UI_REGISTRES_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Registres
{
public:
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout;
    QPushButton *pushButton;
    QPushButton *pushButton_2;
    QPushButton *pushButton_3;
    QPushButton *pushButton_4;
    QPushButton *pushButton_6;
    QPushButton *pushButton_5;
    QListWidget *listWidget;
    QGroupBox *groupBox;
    QGridLayout *gridLayout_2;
    QRadioButton *radioButton;
    QRadioButton *radioButton_2;
    QRadioButton *radioButton_3;

    void setupUi(QWidget *Registres)
    {
        if (Registres->objectName().isEmpty())
            Registres->setObjectName("Registres");
        Registres->resize(956, 253);
        gridLayout = new QGridLayout(Registres);
        gridLayout->setObjectName("gridLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        pushButton = new QPushButton(Registres);
        pushButton->setObjectName("pushButton");
        QFont font;
        font.setFamilies({QString::fromUtf8("Times New Roman")});
        font.setPointSize(14);
        pushButton->setFont(font);

        horizontalLayout->addWidget(pushButton);

        pushButton_2 = new QPushButton(Registres);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setFont(font);

        horizontalLayout->addWidget(pushButton_2);

        pushButton_3 = new QPushButton(Registres);
        pushButton_3->setObjectName("pushButton_3");
        pushButton_3->setFont(font);

        horizontalLayout->addWidget(pushButton_3);

        pushButton_4 = new QPushButton(Registres);
        pushButton_4->setObjectName("pushButton_4");
        pushButton_4->setFont(font);

        horizontalLayout->addWidget(pushButton_4);

        pushButton_6 = new QPushButton(Registres);
        pushButton_6->setObjectName("pushButton_6");
        pushButton_6->setFont(font);
        pushButton_6->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(pushButton_6);

        pushButton_5 = new QPushButton(Registres);
        pushButton_5->setObjectName("pushButton_5");
        pushButton_5->setFont(font);

        horizontalLayout->addWidget(pushButton_5);


        gridLayout->addLayout(horizontalLayout, 0, 0, 1, 2);

        listWidget = new QListWidget(Registres);
        listWidget->setObjectName("listWidget");

        gridLayout->addWidget(listWidget, 2, 1, 1, 1);

        groupBox = new QGroupBox(Registres);
        groupBox->setObjectName("groupBox");
        gridLayout_2 = new QGridLayout(groupBox);
        gridLayout_2->setObjectName("gridLayout_2");
        radioButton = new QRadioButton(groupBox);
        radioButton->setObjectName("radioButton");
        QFont font1;
        font1.setFamilies({QString::fromUtf8("Times New Roman")});
        font1.setPointSize(12);
        radioButton->setFont(font1);

        gridLayout_2->addWidget(radioButton, 0, 0, 1, 1);

        radioButton_2 = new QRadioButton(groupBox);
        radioButton_2->setObjectName("radioButton_2");
        radioButton_2->setFont(font1);

        gridLayout_2->addWidget(radioButton_2, 1, 0, 1, 1);

        radioButton_3 = new QRadioButton(groupBox);
        radioButton_3->setObjectName("radioButton_3");
        radioButton_3->setFont(font1);

        gridLayout_2->addWidget(radioButton_3, 2, 0, 1, 1);


        gridLayout->addWidget(groupBox, 1, 0, 2, 1);


        retranslateUi(Registres);

        QMetaObject::connectSlotsByName(Registres);
    } // setupUi

    void retranslateUi(QWidget *Registres)
    {
        Registres->setWindowTitle(QCoreApplication::translate("Registres", "Form", nullptr));
        pushButton->setText(QCoreApplication::translate("Registres", "\320\224\320\276\320\264\320\260\321\202\320\270 \320\267\320\260\320\277\320\270\321\201", nullptr));
        pushButton_2->setText(QCoreApplication::translate("Registres", "\320\222\320\270\320\264\320\260\320\273\320\270\321\202\320\270 \320\267\320\260\320\277\320\270\321\201", nullptr));
        pushButton_3->setText(QCoreApplication::translate("Registres", "\320\236\321\202\321\200\320\270\320\274\320\260\321\202\320\270 \320\267\320\260\320\277\320\270\321\201\320\270 \320\267 \321\200\320\265\321\224\321\201\321\202\321\200\321\203", nullptr));
        pushButton_4->setText(QCoreApplication::translate("Registres", "\320\237\321\226\320\273\321\214\320\263\320\270", nullptr));
        pushButton_6->setText(QCoreApplication::translate("Registres", "\320\237\320\276\320\262\320\265\321\200\320\275\321\203\321\202\320\270\321\201\321\214", nullptr));
        pushButton_5->setText(QCoreApplication::translate("Registres", "\320\235\320\260\320\264\321\226\321\201\320\273\320\260\321\202\320\270 \321\226\320\275\321\204\320\276\321\200\320\274\320\260\321\206\321\226\321\216", nullptr));
        groupBox->setTitle(QCoreApplication::translate("Registres", "\320\240\320\265\320\266\320\270\320\274 \321\201\320\276\321\200\321\202\321\203\320\262\320\260\320\275\320\275\321\217", nullptr));
        radioButton->setText(QCoreApplication::translate("Registres", "\320\227\320\260 \321\202\321\200\320\270\320\262\320\260\320\273\321\226\321\201\321\202\321\216", nullptr));
        radioButton_2->setText(QCoreApplication::translate("Registres", "\320\227\320\260 \321\206\321\226\320\275\320\276\321\216 (\320\267\320\260\320\263\320\260\320\273\321\214\320\275\320\276\321\216)", nullptr));
        radioButton_3->setText(QCoreApplication::translate("Registres", "\320\227\320\260 \321\206\321\226\320\275\320\276\321\216 (\320\267\320\260 \321\205\320\262)", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Registres: public Ui_Registres {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REGISTRES_H
