#ifndef ABOUTAPP_H
#define ABOUTAPP_H

#include <QWidget>

namespace Ui {
class AboutApp;
}

class AboutApp : public QWidget
{
    Q_OBJECT

public:
    // Конструктор приймає VIP-статус користувача для збереження навігації
    explicit AboutApp(bool isVip = false, QWidget *parent = nullptr);
    ~AboutApp();

private slots:
    void on_pushButton_clicked();   // Кнопка: Інструкція користувача
    void on_pushButton_2_clicked(); // Кнопка: Повернутись

private:
    Ui::AboutApp *ui;
    bool m_isVip; // Локальна змінна для збереження статусу VIP
};

#endif //