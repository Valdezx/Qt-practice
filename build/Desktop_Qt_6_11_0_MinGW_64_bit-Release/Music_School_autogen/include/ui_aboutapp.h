/********************************************************************************
** Form generated from reading UI file 'aboutapp.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ABOUTAPP_H
#define UI_ABOUTAPP_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AboutApp
{
public:
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout;
    QPushButton *pushButton;
    QPushButton *pushButton_2;
    QTextEdit *textEdit;

    void setupUi(QWidget *AboutApp)
    {
        if (AboutApp->objectName().isEmpty())
            AboutApp->setObjectName("AboutApp");
        AboutApp->resize(760, 587);
        gridLayout = new QGridLayout(AboutApp);
        gridLayout->setObjectName("gridLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        pushButton = new QPushButton(AboutApp);
        pushButton->setObjectName("pushButton");
        QFont font;
        font.setFamilies({QString::fromUtf8("Times New Roman")});
        font.setPointSize(14);
        pushButton->setFont(font);
        pushButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(pushButton);

        pushButton_2 = new QPushButton(AboutApp);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setFont(font);
        pushButton_2->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(pushButton_2);


        gridLayout->addLayout(horizontalLayout, 0, 0, 1, 1);

        textEdit = new QTextEdit(AboutApp);
        textEdit->setObjectName("textEdit");

        gridLayout->addWidget(textEdit, 1, 0, 1, 1);


        retranslateUi(AboutApp);

        QMetaObject::connectSlotsByName(AboutApp);
    } // setupUi

    void retranslateUi(QWidget *AboutApp)
    {
        AboutApp->setWindowTitle(QCoreApplication::translate("AboutApp", "Form", nullptr));
#if QT_CONFIG(tooltip)
        pushButton->setToolTip(QCoreApplication::translate("AboutApp", "\320\240\320\265\320\272\320\276\320\274\320\265\320\275\320\264\320\260\321\206\321\226\321\227 \320\277\320\276 \320\265\320\272\321\201\320\277\320\273\321\203\320\260\321\202\320\260\321\206\321\226\321\227 \320\277\321\200\320\276\320\263\321\200\320\260\320\274\320\275\320\276\320\263\320\276 \320\267\320\260\321\201\321\202\320\276\321\201\321\203\320\275\320\272\321\203", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton->setText(QCoreApplication::translate("AboutApp", "\320\206\320\275\321\201\321\202\321\200\321\203\320\272\321\206\321\226\321\217 \320\272\320\276\321\200\320\270\321\201\321\202\321\203\320\262\320\260\321\207\320\260", nullptr));
#if QT_CONFIG(tooltip)
        pushButton_2->setToolTip(QCoreApplication::translate("AboutApp", "\320\237\320\276\320\262\320\265\321\200\320\275\321\203\321\202\320\270\321\201\321\214 \320\264\320\276 \320\274\320\265\320\275\321\216", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton_2->setText(QCoreApplication::translate("AboutApp", "\320\237\320\276\320\262\320\265\321\200\320\275\321\203\321\202\320\270\321\201\321\214", nullptr));
        textEdit->setHtml(QCoreApplication::translate("AboutApp", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"hr { height: 1px; border-width: 0; }\n"
"li.unchecked::marker { content: \"\\2610\"; }\n"
"li.checked::marker { content: \"\\2612\"; }\n"
"</style></head><body style=\" font-family:'Segoe UI'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:14pt;\">\320\237\321\200\320\276\320\263\321\200\320\260\320\274\320\275\320\270\320\271 \320\267\320\260\321\201\321\202\320\276\321\201\321\203\320\275\320\276\320\272 \320\274\321\203\320\267\320\270\321\207\320\275\320\276 \321\210\320\272\320\276\320\273\320\270 &quot;\320\225\321\200\320\260\321\202\320\276&quot; \321\201\320\277\321\200\320\276\320\265\320\272\321\202\320"
                        "\276\320\262\320\260\320\275\320\270\320\271 \320\275\320\260 \320\261\320\260\320\267\321\226 \321\204\321\200\320\265\320\271\320\274\320\262\320\276\321\200\320\272\321\203 Qt \320\267\320\260\320\264\320\273\321\217 \320\267\320\264\321\226\320\271\321\201\320\275\320\265\320\275\320\275\321\217 \320\272\320\276\320\274\320\265\321\200\321\206\321\226\320\271\320\275\320\276\321\227 \320\264\321\226\321\217\320\273\321\214\320\275\320\276\321\201\321\202\321\226 \321\202\320\260 \320\272\320\260\320\273\321\214\320\272\321\203\320\273\321\216\320\262\320\260\320\275\320\275\321\217, \320\267\320\260\320\277\320\270\321\201\321\203 \321\202\320\260 \321\200\320\265\320\260\320\273\321\226\320\267\320\260\321\206\321\226\321\227 \320\267\320\260\320\277\320\270\321\201\321\226\320\262</span></p></body></html>", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AboutApp: public Ui_AboutApp {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ABOUTAPP_H
