#ifndef MAIN_MENU_H
#define MAIN_MENU_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class main_menu; }
QT_END_NAMESPACE

class main_menu : public QWidget
{
    Q_OBJECT

public:
    explicit main_menu(bool isVip, QWidget *parent = nullptr);
    ~main_menu();

private slots:
    // Наші чисті ручні слоти без магії автопідключення Qt
    void openStudents();
    void openLectors();
    void openLections();
    void openRegistres();
    void openAboutApp();
    void logoutProfile();
    void exitApplication();
    void changeTheme();

private:
    Ui::main_menu *ui;
    bool m_isVip;
    bool m_isDarkTheme;
};

#endif // MAIN_MENU_H
