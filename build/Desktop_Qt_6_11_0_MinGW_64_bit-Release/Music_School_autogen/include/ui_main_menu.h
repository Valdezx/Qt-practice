/********************************************************************************
** Form generated from reading UI file 'main_menu.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAIN_MENU_H
#define UI_MAIN_MENU_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_main_menu
{
public:
    QGridLayout *gridLayout;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QPushButton *pushButton;
    QPushButton *pushButton_2;
    QPushButton *pushButton_3;
    QPushButton *pushButton_6;
    QPushButton *pushButton_7;
    QPushButton *pushButton_8;
    QSpacerItem *verticalSpacer;
    QPushButton *vipButton;
    QPushButton *pushButton_4;

    void setupUi(QWidget *main_menu)
    {
        if (main_menu->objectName().isEmpty())
            main_menu->setObjectName("main_menu");
        main_menu->resize(791, 531);
        gridLayout = new QGridLayout(main_menu);
        gridLayout->setObjectName("gridLayout");
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        pushButton = new QPushButton(main_menu);
        pushButton->setObjectName("pushButton");
        QFont font;
        font.setFamilies({QString::fromUtf8("Times New Roman")});
        font.setPointSize(14);
        pushButton->setFont(font);
        pushButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(pushButton);

        pushButton_2 = new QPushButton(main_menu);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setFont(font);
        pushButton_2->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(pushButton_2);

        pushButton_3 = new QPushButton(main_menu);
        pushButton_3->setObjectName("pushButton_3");
        pushButton_3->setFont(font);
        pushButton_3->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(pushButton_3);

        pushButton_6 = new QPushButton(main_menu);
        pushButton_6->setObjectName("pushButton_6");
        pushButton_6->setFont(font);
        pushButton_6->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(pushButton_6);

        pushButton_7 = new QPushButton(main_menu);
        pushButton_7->setObjectName("pushButton_7");
        pushButton_7->setFont(font);
        pushButton_7->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(pushButton_7);

        pushButton_8 = new QPushButton(main_menu);
        pushButton_8->setObjectName("pushButton_8");
        pushButton_8->setFont(font);

        horizontalLayout->addWidget(pushButton_8);


        verticalLayout->addLayout(horizontalLayout);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        vipButton = new QPushButton(main_menu);
        vipButton->setObjectName("vipButton");
        vipButton->setEnabled(true);
        vipButton->setFont(font);
        vipButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        vipButton->setAcceptDrops(false);
        vipButton->setCheckable(false);
        vipButton->setAutoDefault(false);

        verticalLayout->addWidget(vipButton);

        pushButton_4 = new QPushButton(main_menu);
        pushButton_4->setObjectName("pushButton_4");
        pushButton_4->setFont(font);
        pushButton_4->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        verticalLayout->addWidget(pushButton_4);


        gridLayout->addLayout(verticalLayout, 0, 0, 1, 1);


        retranslateUi(main_menu);

        vipButton->setDefault(false);


        QMetaObject::connectSlotsByName(main_menu);
    } // setupUi

    void retranslateUi(QWidget *main_menu)
    {
        main_menu->setWindowTitle(QCoreApplication::translate("main_menu", "Form", nullptr));
#if QT_CONFIG(tooltip)
        pushButton->setToolTip(QCoreApplication::translate("main_menu", "\320\240\320\265\320\264\320\260\320\263\321\203\320\262\320\260\321\202\320\270 \320\275\320\260\320\273\320\260\321\210\321\202\321\203\320\262\320\260\320\275\320\275\321\217 \320\272\320\276\321\200\320\270\321\201\321\202\321\203\320\262\320\260\321\207\321\226\320\262", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton->setText(QCoreApplication::translate("main_menu", "\320\241\321\202\321\203\320\264\320\265\320\275\321\202\320\270", nullptr));
#if QT_CONFIG(tooltip)
        pushButton_2->setToolTip(QCoreApplication::translate("main_menu", "\320\240\320\265\320\264\320\260\320\263\321\203\320\262\320\260\321\202\320\270 \320\275\320\260\320\273\320\260\321\210\321\202\321\203\320\262\320\260\320\275\320\275\321\217 \320\262\320\270\320\272\320\273\320\260\320\264\320\260\321\207\321\226\320\262", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton_2->setText(QCoreApplication::translate("main_menu", "\320\222\320\270\320\272\320\273\320\260\320\264\320\260\321\207\321\226", nullptr));
#if QT_CONFIG(tooltip)
        pushButton_3->setToolTip(QCoreApplication::translate("main_menu", "\320\240\320\265\320\264\320\260\320\263\321\203\320\262\320\260\321\202\320\270 \320\273\320\265\320\272\321\206\321\226\321\227", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton_3->setText(QCoreApplication::translate("main_menu", "\320\233\320\265\320\272\321\206\321\226\321\227", nullptr));
#if QT_CONFIG(tooltip)
        pushButton_6->setToolTip(QCoreApplication::translate("main_menu", "\321\200\320\265\320\264\320\260\320\263\321\203\320\262\320\260\321\202\320\270 \320\267\320\260\321\200\320\265\321\224\321\201\321\202\321\200\320\276\320\262\320\260\320\275\321\226 \320\267\320\260\320\277\320\270\321\201\320\270", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton_6->setText(QCoreApplication::translate("main_menu", "\320\227\320\260\320\277\320\270\321\201\320\270", nullptr));
#if QT_CONFIG(tooltip)
        pushButton_7->setToolTip(QCoreApplication::translate("main_menu", "\321\202\320\265\321\205\320\275\321\226\321\207\320\275\320\260 \321\226\320\275\321\204\320\276\321\200\320\274\320\260\321\206\321\226\321\217 \320\277\321\200\320\276 \320\267\320\260\321\201\321\202\320\276\321\201\321\203\320\275\320\276\320\272", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton_7->setText(QCoreApplication::translate("main_menu", "\320\237\321\200\320\276 \320\267\320\260\321\201\321\202\320\276\321\201\321\203\320\275\320\276\320\272", nullptr));
        pushButton_8->setText(QCoreApplication::translate("main_menu", "\320\222\320\270\320\271\321\202\320\270 \320\267 \320\277\321\200\320\276\321\204\321\226\320\273\321\216", nullptr));
        vipButton->setText(QCoreApplication::translate("main_menu", "\320\227\320\274\321\226\320\275\320\270\321\202\320\270 \320\272\320\276\320\273\321\226\321\200 \321\202\320\265\320\274\320\270", nullptr));
        pushButton_4->setText(QCoreApplication::translate("main_menu", "\320\222\320\270\321\205\321\226\320\264", nullptr));
    } // retranslateUi

};

namespace Ui {
    class main_menu: public Ui_main_menu {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAIN_MENU_H
