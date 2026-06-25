#ifndef LECTIONS_H
#define LECTIONS_H

#include <QWidget>
#include <QSqlDatabase>
#include <QSqlTableModel>

namespace Ui {
class Lections;
}

class Lections : public QWidget
{
    Q_OBJECT

public:
    // Конструктор приймає VIP-статус для обмеження прав доступу
    explicit Lections(bool isVip = false, QWidget *parent = nullptr);
    ~Lections();

private slots:
    void on_pushButton_clicked();   // Додати лекцію (Діалог зі SpinBox та LineEdit)
    void on_pushButton_2_clicked(); // Видалити лекцію (Контекстне меню)
    void on_pushButton_4_clicked(); // Повернутися назад у головне меню

    void on_pushButton_3_clicked();

private:
    Ui::Lections *ui;
    bool m_isVip;            // Статус користувача

    QSqlDatabase m_db;       // Підключення до БД
    QSqlTableModel *m_model; // Модель для зв'язку з таблицею Lessons
};

#endif // LECTIONS_H