/********************************************************************************
** Form generated from reading UI file 'lections.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LECTIONS_H
#define UI_LECTIONS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QListView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Lections
{
public:
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout;
    QPushButton *pushButton;
    QPushButton *pushButton_2;
    QPushButton *pushButton_3;
    QPushButton *pushButton_4;
    QListView *listView;

    void setupUi(QWidget *Lections)
    {
        if (Lections->objectName().isEmpty())
            Lections->setObjectName("Lections");
        Lections->resize(875, 572);
        gridLayout = new QGridLayout(Lections);
        gridLayout->setObjectName("gridLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        pushButton = new QPushButton(Lections);
        pushButton->setObjectName("pushButton");
        QFont font;
        font.setFamilies({QString::fromUtf8("Times New Roman")});
        font.setPointSize(14);
        pushButton->setFont(font);
        pushButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(pushButton);

        pushButton_2 = new QPushButton(Lections);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setFont(font);
        pushButton_2->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(pushButton_2);

        pushButton_3 = new QPushButton(Lections);
        pushButton_3->setObjectName("pushButton_3");
        pushButton_3->setFont(font);
        pushButton_3->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
#if QT_CONFIG(tooltip)
        pushButton_3->setToolTip(QString::fromUtf8("\320\236\321\202\321\200\320\270\320\274\320\260\321\202\320\270 \321\226\320\275\321\204\320\276\321\200\320\274\320\260\321\206\321\226\321\216 \320\267 \321\200\320\265\321\224\321\201\321\202\321\200\321\203"));
#endif // QT_CONFIG(tooltip)

        horizontalLayout->addWidget(pushButton_3);

        pushButton_4 = new QPushButton(Lections);
        pushButton_4->setObjectName("pushButton_4");
        pushButton_4->setFont(font);
        pushButton_4->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(pushButton_4);


        gridLayout->addLayout(horizontalLayout, 0, 0, 1, 1);

        listView = new QListView(Lections);
        listView->setObjectName("listView");

        gridLayout->addWidget(listView, 1, 0, 1, 1);


        retranslateUi(Lections);

        QMetaObject::connectSlotsByName(Lections);
    } // setupUi

    void retranslateUi(QWidget *Lections)
    {
        Lections->setWindowTitle(QCoreApplication::translate("Lections", "Form", nullptr));
        pushButton->setText(QCoreApplication::translate("Lections", "\320\224\320\276\320\264\320\260\321\202\320\270 \320\233\320\265\320\272\321\206\321\226\321\216", nullptr));
        pushButton_2->setText(QCoreApplication::translate("Lections", "\320\222\320\270\320\264\320\260\320\273\320\270\321\202\320\270 \320\273\320\265\320\272\321\206\321\226\321\216", nullptr));
        pushButton_3->setText(QCoreApplication::translate("Lections", "\320\236\321\202\321\200\320\270\320\274\320\260\321\202\320\270 \321\226\320\275\321\204\320\276\321\200\320\274\320\260\321\206\321\226\321\216", nullptr));
        pushButton_4->setText(QCoreApplication::translate("Lections", "\320\237\320\276\320\262\320\265\321\200\320\275\321\203\321\202\320\270\321\201\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Lections: public Ui_Lections {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LECTIONS_H
