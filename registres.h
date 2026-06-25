#ifndef REGISTRES_H
#define REGISTRES_H

#include <QWidget>
#include <QSqlDatabase>
#include <QString>
#include <QList>

struct RegisterRecord {
    int id;
    QString date;
    QString lessonName;
    int duration;
    double price;

    double pricePerMin() const {
        return (duration > 0) ? (price / duration) : 0.0;
    }
};

class AbstractSorter {
public:
    virtual ~AbstractSorter() {}
    virtual bool compare(const RegisterRecord& a, const RegisterRecord& b) const = 0;
};

// Сортування за тривалістю (radioButton)
class DurationSorter : public AbstractSorter {
public:
    bool compare(const RegisterRecord& a, const RegisterRecord& b) const override {
        return a.duration < b.duration;
    }
};

// Сортування за загальною вартістю (radioButton_2)
class TotalPriceSorter : public AbstractSorter {
public:
    bool compare(const RegisterRecord& a, const RegisterRecord& b) const override {
        return a.price < b.price;
    }
};

// Сортування за ціною за 1 хвилину (radioButton_3)
class PricePerMinSorter : public AbstractSorter {
public:
    bool compare(const RegisterRecord& a, const RegisterRecord& b) const override {
        return a.pricePerMin() < b.pricePerMin();
    }
};


class BenefitCalculator {
public:
    // Розрахунок суми знижки на основі обраних прапорців (знижки підсумовуються)
    static double calculateDiscount(double originalPrice, bool isVip, bool isSocial, bool isUbd) {
        double rate = 0.0;
        if (isVip) rate += 0.15;     // VIP знижка - 15%
        if (isSocial) rate += 0.30;  // Соціальна знижка - 30%
        if (isUbd) rate += 0.50;     // Знижка по УБД - 50%

        if (rate > 1.0) rate = 1.0;  // Максимальна знижка не може перевищувати 100%
        return originalPrice * rate;
    }

    // Розрахунок фінальної ціни після знижки
    static double calculateFinalPrice(double originalPrice, bool isVip, bool isSocial, bool isUbd) {
        return originalPrice - calculateDiscount(originalPrice, isVip, isSocial, isUbd);
    }
};

namespace Ui {
class Registres;
}

class Registres : public QWidget
{
    Q_OBJECT

public:
    explicit Registres(bool isVip = false, QWidget *parent = nullptr);
    ~Registres();

private slots:
    void on_pushButton_clicked();   // Додати запис
    void on_pushButton_2_clicked(); // Видалити запис
    void on_pushButton_3_clicked(); // Отримати записи з реєстру (Оновити)
    void on_pushButton_4_clicked(); // Пільги (Калькулятор з 3 чекбоксами)
    void on_pushButton_5_clicked(); // Надіслати інформацію в розклад (Нова кнопка!)
    void on_pushButton_6_clicked(); // Повернутись (Перенесено на pushButton_6)

    // Обробники для перемикання радіокнопок сортування
    void on_radioButton_toggled(bool checked);
    void on_radioButton_2_toggled(bool checked);
    void on_radioButton_3_toggled(bool checked);

private:
    Ui::Registres *ui;
    bool m_isVip;
    QSqlDatabase m_db;
    QList<RegisterRecord> m_records; // Локальний кеш записів для сортування в пам'яті

    void loadRecords();                     // Зчитування з SQLite
    void displayRecords();                  // Виведення у listWidget
    void sortRecords(AbstractSorter* sorter); // Алгоритм сортування через абстрактний сортер
    void createTableIfNotExists();          // Ініціалізація бази даних
};

#endif // REGISTRES_H