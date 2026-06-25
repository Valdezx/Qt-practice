#ifndef LECTORS_H
#define LECTORS_H

#include <QWidget>
#include <QSqlDatabase>
#include <QSqlTableModel>

namespace Ui {
class Lectors;
}

class Lectors : public QWidget
{
    Q_OBJECT

public:
    // Конструктор приймає VIP-статус для обмеження прав
    explicit Lectors(bool isVip = false, QWidget *parent = nullptr);
    ~Lectors();

private slots:
    void on_pushButton_clicked();   // Додати викладача
    void on_pushButton_2_clicked(); // Видалити викладача (Контекстне меню)
    void on_pushButton_3_clicked(); // Обновити базу даних
    void on_pushButton_4_clicked(); // Повернутися назад

private:
    Ui::Lectors *ui;
    bool m_isVip;            // Зберігання статусу користувача

    QSqlDatabase m_db;       // Підключення до БД
    QSqlTableModel *m_model; // Модель для синхронізації з QTableView
};

#endif // LECTORS_H