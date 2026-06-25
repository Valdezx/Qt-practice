#include "mainwindow.h"
#include <QApplication>
#include <QSqlDatabase>
#include <QSqlError>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 1. Ініціалізація єдиного глобального підключення до БД для всієї програми
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "qt_sql_default_connection");
    db.setDatabaseName("music_school1.db");
    if (!db.open()) {
        qDebug() << "Критична помилка відкриття головної БД:" << db.lastError().text();
    }

    // 2. ГЛ ОБАЛЬНИЙ СТИЛЬ ІНТЕРФЕЙСУ (Синхронізований для всіх вікон)
    QString globalLightStyle = R"(
        /* Загальний шрифт та м'яке тло для всіх вікон додатка */
        QWidget {
            font-family: 'Times New Roman', serif;
            font-size: 14px;
            background-color: #F3F4F6;
            color: #1F2937;
        }

        /* Стилізація текстових полів, комбобоксів та ліст-віджетів */
        QLineEdit, QTextEdit, QSpinBox, QDoubleSpinBox, QComboBox, QListWidget, QTableView {
            background-color: #FFFFFF;
            color: #1F2937;
            border: 1px solid #D1D5DB;
            border-radius: 6px;
            padding: 5px;
        }

        /* Червоний акцент при фокусуванні на полі введення */
        QLineEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus {
            border: 1.5px solid #E53935;
        }

        /* Наші фірмові заокруглені червоні кнопки */
        QPushButton {
            background-color: #E53935;
            color: #FFFFFF;
            border: 1px solid #C62828;
            border-radius: 10px;
            padding: 6px 14px;
            font-weight: bold;
        }

        /* Ефект наведення миші на кнопку */
        QPushButton:hover {
            background-color: #EF5350;
        }

        /* Ефект натискання кнопки (зміщення тексту для інтерактивності) */
        QPushButton:pressed {
            background-color: #B71C1C;
            padding-left: 8px;
            padding-top: 8px;
        }

        /* Стилізація блоків групування (Режим сортування тощо) */
        QGroupBox {
            border: 1px solid #D1D5DB;
            border-radius: 8px;
            margin-top: 12px;
            font-weight: bold;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 3px 0 3px;
        }

        /* Радіокнопки */
        QRadioButton {
            background-color: transparent;
        }
        QRadioButton::indicator:checked {
            background-color: #E53935;
            border: 1px solid #C62828;
            border-radius: 6px;
        }
    )";

    // Застосовуємо стиль до всього додатка
    a.setStyleSheet(globalLightStyle);

    MainWindow w;
    w.show();
    return a.exec();
}