#ifndef STUDENTS_H
#define STUDENTS_H

#include <QWidget>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QTimer>

namespace Ui {
class Students;
}

class Students : public QWidget
{
    Q_OBJECT

public:
    explicit Students(bool isVip = false, QWidget *parent = nullptr);
    ~Students();

private slots:
    void on_pushButton_4_clicked();
    void on_pushButton_clicked();
    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void on_get_info_clicked();

private:
    Ui::Students *ui;
    bool m_isVip;

    QSqlDatabase m_db;       // Тепер цей тип буде повністю відомим для компілятора
    QSqlTableModel *m_model; // І цей також
};

#endif // STUDENTS_H