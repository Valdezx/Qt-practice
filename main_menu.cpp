#include "main_menu.h"
#include "ui_main_menu.h"
#include "students.h"
#include "lectors.h"
#include "lections.h"
#include "registres.h"
#include "aboutapp.h"
#include "vip_user.h"
#include "VipManager.h"
#include <QMessageBox>
#include <QApplication>
#include <QIcon>

main_menu::main_menu(bool isVip, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::main_menu),
    m_isVip(isVip),
    m_isDarkTheme(false)
{
    ui->setupUi(this);
    this->setAttribute(Qt::WA_DeleteOnClose);
    this->setAutoFillBackground(true);
    this->setWindowIcon(QIcon("logo.png"));
    this->setWindowTitle("Музична школа «Ерато»");
    connect(ui->pushButton,   &QPushButton::clicked, this, &main_menu::openStudents);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &main_menu::openLectors);
    connect(ui->pushButton_3, &QPushButton::clicked, this, &main_menu::openLections);
    connect(ui->pushButton_6, &QPushButton::clicked, this, &main_menu::openRegistres);
    connect(ui->pushButton_7, &QPushButton::clicked, this, &main_menu::openAboutApp);
    connect(ui->pushButton_8, &QPushButton::clicked, this, &main_menu::logoutProfile); // Вийти з профілю
    connect(ui->pushButton_4, &QPushButton::clicked, this, &main_menu::exitApplication); // Кнопка "Вихід" внизу
    connect(ui->vipButton,    &QPushButton::clicked, this, &main_menu::changeTheme);     // Зміна теми
}

main_menu::~main_menu()
{
    delete ui;
}

// 1. Екран Студентів
void main_menu::openStudents()
{
    Students *studentsWindow = new Students(this->m_isVip);
    studentsWindow->show();
    this->hide();
}

// 2. Екран Викладачів
void main_menu::openLectors()
{
    Lectors *lectorsWindow = new Lectors(this->m_isVip);
    lectorsWindow->show();
    this->hide();
}

void main_menu::openLections()
{
    Lections *lectionsWindow = new Lections(this->m_isVip);
    lectionsWindow->show();
    this->hide();
}

void main_menu::openRegistres()
{
    Registres *registresWindow = new Registres(this->m_isVip);
    registresWindow->show();
    this->hide();
}

void main_menu::openAboutApp()
{
    AboutApp *aboutWindow = new AboutApp(this->m_isVip);
    aboutWindow->show();
    this->hide();
}

void main_menu::logoutProfile()
{
    this->close();
}

void main_menu::exitApplication()
{
    qApp->quit();
}

void main_menu::changeTheme()
{
    auto changeThemeAction = [this]() {
        if (!this->m_isDarkTheme) {
            // ТЕМНА VIP-ТЕМА
            QString darkStyle = R"(
                QWidget { font-family: 'Times New Roman', serif; font-size: 14px; background-color: #1F2937; color: #F9FAFB; }
                QLineEdit, QTextEdit, QSpinBox, QDoubleSpinBox, QComboBox, QListWidget, QTableView { background-color: #111827; color: #F9FAFB; border: 1px solid #4B5563; border-radius: 6px; padding: 5px; }
                QLineEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus { border: 1.5px solid #E53935; }
                QPushButton { background-color: #E53935; color: #FFFFFF; border: 1px solid #C62828; border-radius: 10px; padding: 6px 14px; font-weight: bold; }
                QPushButton:hover { background-color: #EF5350; }
                QPushButton:pressed { background-color: #B71C1C; padding-left: 8px; padding-top: 8px; }
                QGroupBox { border: 1px solid #4B5563; border-radius: 8px; margin-top: 12px; font-weight: bold; }
                QRadioButton { background-color: transparent; }
            )";
            qApp->setStyleSheet(darkStyle);
            this->m_isDarkTheme = true;
        }
        else {
            // СВІТЛА СТАНДАРТНА ТЕМА
            QString lightStyle = R"(
                QWidget { font-family: 'Times New Roman', serif; font-size: 14px; background-color: #F3F4F6; color: #1F2937; }
                QLineEdit, QTextEdit, QSpinBox, QDoubleSpinBox, QComboBox, QListWidget, QTableView { background-color: #FFFFFF; color: #1F2937; border: 1px solid #D1D5DB; border-radius: 6px; padding: 5px; }
                QLineEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus { border: 1.5px solid #E53935; }
                QPushButton { background-color: #E53935; color: #FFFFFF; border: 1px solid #C62828; border-radius: 10px; padding: 6px 14px; font-weight: bold; }
                QPushButton:hover { background-color: #EF5350; }
                QPushButton:pressed { background-color: #B71C1C; padding-left: 8px; padding-top: 8px; }
                QGroupBox { border: 1px solid #D1D5DB; border-radius: 8px; margin-top: 12px; font-weight: bold; }
                QRadioButton { background-color: transparent; }
            )";
            qApp->setStyleSheet(lightStyle);
            this->m_isDarkTheme = false;
        }
    };

    VipManager<decltype(changeThemeAction)> vipTool(m_isVip, changeThemeAction);

    if (!vipTool.execute()) {
        QMessageBox::critical(this, "Помилка доступу", "Ця функція доступна тільки для VIP!");
    }
}
