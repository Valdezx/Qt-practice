#include "registres.h"
#include "ui_registres.h"
#include "main_menu.h"
#include <QMessageBox>
#include <QSqlError>
#include <QSqlQuery>
#include <QDialog>
#include <QFormLayout>
#include <QDateTimeEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QDialogButtonBox>
#include <QLabel>
#include <QCheckBox>
#include <QLineEdit>
#include <QDebug>
#include <algorithm>
#include <stdexcept>
#include <QIcon>

Registres::Registres(bool isVip, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Registres),
    m_isVip(isVip)
{
    ui->setupUi(this);
    this->setWindowTitle("Музична школа «Ерато»");
    this->setWindowIcon(QIcon("logo.png"));
    this->setAttribute(Qt::WA_DeleteOnClose);

    bool dbSuccess = true;
    try {
        // 1. Безпечна перевірка підключення
        if (QSqlDatabase::contains("qt_sql_default_connection")) {
            m_db = QSqlDatabase::database("qt_sql_default_connection");
        } else {
            m_db = QSqlDatabase::addDatabase("QSQLITE");
            m_db.setDatabaseName("music_school1.db");
        }

        if (!m_db.isOpen() && !m_db.open()) {
            throw std::runtime_error("Не вдалося відкрити базу даних: " +
                                     m_db.lastError().text().toStdString());
        }

        createTableIfNotExists();
        loadRecords();
        displayRecords();
    }
    catch (const std::runtime_error& e) {
        QMessageBox::critical(this, "Помилка бази даних", e.what());
        dbSuccess = false;
    }

    if (!dbSuccess) return;

    // Регулювання видимості кнопки видалення (інспектор об'єктів на файлі "image_2eceac.jpg")
    if (m_isVip) {
        ui->pushButton_2->show();
    } else {
        ui->pushButton_2->hide();
    }

    ui->radioButton->setChecked(true);
}

Registres::~Registres()
{
    delete ui;
}

void Registres::createTableIfNotExists()
{
    QSqlQuery query(m_db);
    QString createQuery = "CREATE TABLE IF NOT EXISTS Schedule ("
                          "SCHEDULE_ID INTEGER PRIMARY KEY AUTOINCREMENT, "
                          "DATE TEXT NOT NULL, "
                          "STUDENT_NAMES TEXT NOT NULL, "
                          "LECTOR_NAMES TEXT NOT NULL, "
                          "PRICE REAL, "
                          "DURATIONS INTEGER)";
    if (!query.exec(createQuery)) {
        throw std::runtime_error("Не вдалося перевірити/створити таблицю Schedule: " +
                                 query.lastError().text().toStdString());
    }
}

void Registres::loadRecords()
{
    m_records.clear();
    QSqlQuery query("SELECT SCHEDULE_ID, DATE, STUDENT_NAMES, LECTOR_NAMES, PRICE, DURATIONS FROM Schedule", m_db);

    while (query.next()) {
        RegisterRecord record;
        record.id = query.value(0).toInt();
        record.date = query.value(1).toString();
        record.lessonName = QString("%1 ➔ %2").arg(query.value(2).toString(), query.value(3).toString());
        record.price = query.value(4).toDouble();
        record.duration = query.value(5).toInt();
        m_records.append(record);
    }

    if (ui->radioButton->isChecked()) {
        DurationSorter s; sortRecords(&s);
    } else if (ui->radioButton_2->isChecked()) {
        TotalPriceSorter s; sortRecords(&s);
    } else if (ui->radioButton_3->isChecked()) {
        PricePerMinSorter s; sortRecords(&s);
    }
}

void Registres::displayRecords()
{
    ui->listWidget->clear();
    for (const auto& record : m_records) {
        QString itemText = QString("📅 %1 | %2 | ⏱️ %3 хв | 💰 %4 грн (%5 грн/хв)")
                               .arg(record.date)
                               .arg(record.lessonName)
                               .arg(record.duration)
                               .arg(QString::number(record.price, 'f', 2))
                               .arg(QString::number(record.pricePerMin(), 'f', 2));
        ui->listWidget->addItem(itemText);
    }
}

void Registres::sortRecords(AbstractSorter* sorter)
{
    if (!sorter) return;
    std::sort(m_records.begin(), m_records.end(), [sorter](const RegisterRecord& a, const RegisterRecord& b) {
        return sorter->compare(a, b);
    });
}

// КНОПКА: ДОДАТИ ЗАПИС (ІНТЕГРАЦІЯ З УСІМА ТАБЛИЦЯМИ СУБД)
void Registres::on_pushButton_clicked()
{
    QDialog dialog(this);
    dialog.setWindowTitle("Створення нового уроку в Розкладі");
    dialog.setMinimumWidth(400);

    QFormLayout form(&dialog);

    // 1. Поле вибору дати та часу
    QDateTimeEdit *dateEdit = new QDateTimeEdit(QDateTime::currentDateTime(), &dialog);
    dateEdit->setCalendarPopup(true);
    dateEdit->setDisplayFormat("yyyy-MM-dd HH:mm");
    form.addRow("Дата та час заняття:", dateEdit);

    // 2. Вибір Студента (Зчитування точних полів STUDENT_NAME та STUDENT_SURNAME)
    QComboBox *studentCombo = new QComboBox(&dialog);
    QSqlQuery studentQuery("SELECT STUDENT_NAME, STUDENT_SURNAME FROM Students", m_db);
    while (studentQuery.next()) {
        QString fullName = studentQuery.value(0).toString() + " " + studentQuery.value(1).toString();
        studentCombo->addItem(fullName);
    }
    if (studentCombo->count() == 0) {
        studentCombo->addItems(QStringList() << "Олександр Гультай" << "Іван Петренко");
    }
    form.addRow("Виберіть Студента:", studentCombo);

    // 3. Вибір Викладача (Зчитування точних полів LECTOR_NAME та LECTOR_SURNAME)
    QComboBox *lectorCombo = new QComboBox(&dialog);
    QSqlQuery lectorQuery("SELECT NAME_LECTOR, SURNAME_LECTOR FROM Lectors", m_db);
    while (lectorQuery.next()) {
        QString fullName = lectorQuery.value(0).toString() + " " + lectorQuery.value(1).toString();
        lectorCombo->addItem(fullName);
    }
    if (lectorCombo->count() == 0) {
        lectorCombo->addItems(QStringList() << "Андрій Довгунь" << "Дмитро Мельник");
    }
    form.addRow("Виберіть Викладача:", lectorCombo);

    // 4. Вибір Предмету (Зчитування назви з таблиці Lessons)
    QComboBox *lessonCombo = new QComboBox(&dialog);
    QSqlQuery lessonQuery("SELECT LESSON_NAME, LESSON_DURATION FROM Lessons", m_db);
    QMap<QString, int> lessonDurations; // Зберігаємо тривалість для автоматичної підстановки

    while (lessonQuery.next()) {
        QString name = lessonQuery.value(0).toString();
        int duration = lessonQuery.value(1).toInt();
        lessonCombo->addItem(name);
        lessonDurations[name] = duration;
    }
    if (lessonCombo->count() == 0) {
        lessonCombo->addItems(QStringList() << "Фортепіано" << "Гітара");
        lessonDurations["Фортепіано"] = 45;
        lessonDurations["Гітара"] = 60;
    }
    form.addRow("Предмет навчання:", lessonCombo);

    // 5. Тривалість уроку (Автоматично змінюється при виборі предмету)
    QSpinBox *durationSpin = new QSpinBox(&dialog);
    durationSpin->setRange(15, 180);
    durationSpin->setSuffix(" хв");
    if (lessonCombo->count() > 0) {
        durationSpin->setValue(lessonDurations[lessonCombo->currentText()]);
    }
    form.addRow("Тривалість:", durationSpin);

    // Зв'язуємо вибір предмету з автопідстановкою часу уроку
    connect(lessonCombo, &QComboBox::currentTextChanged, [&, lessonDurations](const QString &text){
        if (lessonDurations.contains(text)) {
            durationSpin->setValue(lessonDurations[text]);
        }
    });

    // 6. Вартість уроку
    QDoubleSpinBox *priceSpin = new QDoubleSpinBox(&dialog);
    priceSpin->setRange(0, 5000);
    priceSpin->setValue(350.0);
    priceSpin->setSuffix(" грн");
    form.addRow("Вартість:", priceSpin);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
    form.addRow(&buttonBox);

    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        QString dateStr = dateEdit->dateTime().toString("yyyy-MM-dd HH:mm");
        QString studentName = studentCombo->currentText();
        QString lectorName = lectorCombo->currentText();
        int duration = durationSpin->value();
        double price = priceSpin->value();

        QSqlQuery insertQuery(m_db);
        insertQuery.prepare("INSERT INTO Schedule (DATE, STUDENT_NAMES, LECTOR_NAMES, PRICE, DURATIONS) "
                            "VALUES (:date, :student, :lector, :price, :dur)");
        insertQuery.bindValue(":date", dateStr);
        insertQuery.bindValue(":student", studentName);
        insertQuery.bindValue(":lector", lectorName);
        insertQuery.bindValue(":price", price);
        insertQuery.bindValue(":dur", duration);

        if (insertQuery.exec()) {
            loadRecords();
            displayRecords();
            QMessageBox::information(this, "Успіх", "Запис успішно додано до розкладу (Schedule)!");
        } else {
            QMessageBox::critical(this, "Помилка запису", "СУБД відхилила запит: " + insertQuery.lastError().text());
        }
    }
}

void Registres::on_pushButton_2_clicked()
{
    int currentRow = ui->listWidget->currentRow();
    if (currentRow < 0) {
        QMessageBox::warning(this, "Увага", "Будь ласка, оберіть рядок для видалення!");
        return;
    }

    int recordId = m_records[currentRow].id;

    QSqlQuery deleteQuery(m_db);
    deleteQuery.prepare("DELETE FROM Schedule WHERE SCHEDULE_ID = :id");
    deleteQuery.bindValue(":id", recordId);

    if (deleteQuery.exec()) {
        loadRecords();
        displayRecords();
        QMessageBox::information(this, "Успіх", "Запис успішно видалено з розкладу!");
    } else {
        QMessageBox::critical(this, "Помилка видалення", deleteQuery.lastError().text());
    }
}

void Registres::on_pushButton_3_clicked()
{
    loadRecords();
    displayRecords();
    QMessageBox::information(this, "Синхронізація", "Дані розкладу успішно синхронізовано з СУБД!");
}

void Registres::on_pushButton_4_clicked()
{
    int currentRow = ui->listWidget->currentRow();
    bool hasSelectedRecord = (currentRow >= 0);

    QDialog dialog(this);
    dialog.setWindowTitle("Калькулятор пільг на навчання");
    dialog.setMinimumWidth(380);

    QFormLayout form(&dialog);

    QDoubleSpinBox *basePriceSpin = new QDoubleSpinBox(&dialog);
    basePriceSpin->setRange(0, 10000);
    basePriceSpin->setSuffix(" грн");

    if (hasSelectedRecord) {
        basePriceSpin->setValue(m_records[currentRow].price);
        basePriceSpin->setReadOnly(true);
    } else {
        basePriceSpin->setValue(500.0);
    }
    form.addRow("Початкова вартість уроку:", basePriceSpin);

    QCheckBox *vipCheck = new QCheckBox("VIP Клієнт (15%)", &dialog);
    QCheckBox *socialCheck = new QCheckBox("Соціальна пільга (30%)", &dialog);
    QCheckBox *ubdCheck = new QCheckBox("Знижка по УБД (50%)", &dialog);

    form.addRow("Доступні пільги:", vipCheck);
    form.addRow("", socialCheck);
    form.addRow("", ubdCheck);

    QLabel *discountLabel = new QLabel("0.00 грн", &dialog);
    QLabel *finalPriceLabel = new QLabel("0.00 грн", &dialog);
    form.addRow("Сума знижки:", discountLabel);
    form.addRow("<b>Фінальна ціна зі знижкою:</b>", finalPriceLabel);

    auto updateCalculation = [=]() {
        double base = basePriceSpin->value();
        bool isVip = vipCheck->isChecked();
        bool isSocial = socialCheck->isChecked();
        bool isUbd = ubdCheck->isChecked();

        double discount = BenefitCalculator::calculateDiscount(base, isVip, isSocial, isUbd);
        double finalPrice = BenefitCalculator::calculateFinalPrice(base, isVip, isSocial, isUbd);

        discountLabel->setText(QString("%1 грн").arg(QString::number(discount, 'f', 2)));
        finalPriceLabel->setText(QString("<b>%1 грн</b>").arg(QString::number(finalPrice, 'f', 2)));
    };

    connect(basePriceSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, updateCalculation);
    connect(vipCheck, &QCheckBox::toggled, this, updateCalculation);
    connect(socialCheck, &QCheckBox::toggled, this, updateCalculation);
    connect(ubdCheck, &QCheckBox::toggled, this, updateCalculation);

    updateCalculation();

    QDialogButtonBox buttonBox(Qt::Horizontal, &dialog);

    if (hasSelectedRecord) {
        QPushButton *applyButton = buttonBox.addButton("Застосувати пільгу", QDialogButtonBox::AcceptRole);
        applyButton->setStyleSheet("background-color: #E53935; color: white; font-weight: bold;");
    }

    buttonBox.addButton("Скасувати", QDialogButtonBox::RejectRole);
    form.addRow(&buttonBox);

    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted && hasSelectedRecord) {
        double calculatedFinalPrice = BenefitCalculator::calculateFinalPrice(basePriceSpin->value(),
                                                                             vipCheck->isChecked(),
                                                                             socialCheck->isChecked(),
                                                                             ubdCheck->isChecked());
        int recordId = m_records[currentRow].id;

        QSqlQuery updateQuery(m_db);
        updateQuery.prepare("UPDATE Schedule SET PRICE = :price WHERE SCHEDULE_ID = :id");
        updateQuery.bindValue(":price", calculatedFinalPrice);
        updateQuery.bindValue(":id", recordId);

        if (updateQuery.exec()) {
            loadRecords();
            displayRecords();
            QMessageBox::information(this, "Успіх", QString("Пільгову ціну (%1 грн) успішно збережено в розкладі!")
                                                        .arg(QString::number(calculatedFinalPrice, 'f', 2)));
        } else {
            QMessageBox::critical(this, "Помилка оновлення ціни", updateQuery.lastError().text());
        }
    }
}

void Registres::on_pushButton_5_clicked()
{
    int currentRow = ui->listWidget->currentRow();
    if (currentRow < 0) {
        QMessageBox::warning(this, "Увага", "Будь ласка, оберіть запис з розкладу для редагування вартості чи тривалості!");
        return;
    }

    int recordId = m_records[currentRow].id;

    QDialog dialog(this);
    dialog.setWindowTitle("Швидке редагування заняття");
    QFormLayout form(&dialog);

    QDoubleSpinBox *priceSpin = new QDoubleSpinBox(&dialog);
    priceSpin->setRange(0, 10000);
    priceSpin->setValue(m_records[currentRow].price);
    priceSpin->setSuffix(" грн");
    form.addRow("Нова вартість уроку:", priceSpin);

    QSpinBox *durationSpin = new QSpinBox(&dialog);
    durationSpin->setRange(10, 300);
    durationSpin->setValue(m_records[currentRow].duration);
    durationSpin->setSuffix(" хв");
    form.addRow("Нова тривалість:", durationSpin);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
    form.addRow(&buttonBox);

    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        QSqlQuery updateQuery(m_db);
        updateQuery.prepare("UPDATE Schedule SET PRICE = :price, DURATIONS = :dur WHERE SCHEDULE_ID = :id");
        updateQuery.bindValue(":price", priceSpin->value());
        updateQuery.bindValue(":dur", durationSpin->value());
        updateQuery.bindValue(":id", recordId);

        if (updateQuery.exec()) {
            loadRecords();
            displayRecords();
            QMessageBox::information(this, "Успіх", "Запис у Розкладі успішно оновлено!");
        } else {
            QMessageBox::critical(this, "Помилка", "Не вдалося оновити дані: " + updateQuery.lastError().text());
        }
    }
}

void Registres::on_pushButton_6_clicked()
{
    main_menu *menu = new main_menu(this->m_isVip);
    menu->show();
    this->close();
}

void Registres::on_radioButton_toggled(bool checked)
{
    if (checked) { DurationSorter sorter; sortRecords(&sorter); displayRecords(); }
}

void Registres::on_radioButton_2_toggled(bool checked)
{
    if (checked) { TotalPriceSorter sorter; sortRecords(&sorter); displayRecords(); }
}

void Registres::on_radioButton_3_toggled(bool checked)
{
    if (checked) { PricePerMinSorter sorter; sortRecords(&sorter); displayRecords(); }
}