#include "lections.h"
#include "ui_lections.h"
#include "main_menu.h"
#include <QMessageBox>
#include <QSqlError>
#include <QSqlQuery>
#include <QMenu>
#include <QAction>
#include <QDialog>
#include <QFormLayout>
#include <QLineEdit>
#include <QSpinBox>
#include <QDialogButtonBox>
#include <stdexcept>
#include <QIcon>

Lections::Lections(bool isVip, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Lections),
    m_isVip(isVip),
    m_model(nullptr)
{
    ui->setupUi(this);
    this->setWindowTitle("Музична школа «Ерато»");
    this->setWindowIcon(QIcon("logo.png"));
    this->setAttribute(Qt::WA_DeleteOnClose);

    try {
        // 1. Ініціалізація та підключення до бази SQLite
        m_db = QSqlDatabase::addDatabase("QSQLITE");
        m_db.setDatabaseName("music_school1.db");

        if (!m_db.open()) {
            throw std::runtime_error("Не вдалося відкрити базу даних: " +
                                     m_db.lastError().text().toStdString());
        }

        // 2. Перевірка наявності таблиці Lessons в базі даних
        QStringList tables = m_db.tables();
        if (!tables.contains("Lessons", Qt::CaseInsensitive)) {
            std::string errorMsg = "Помилка структури: таблиці 'Lessons' не знайдено!\n"
                                   "Робоча директорія: " +
                                   QCoreApplication::applicationDirPath().toStdString();
            throw std::runtime_error(errorMsg);
        }

        // 3. Налаштування SQL-моделі таблиці
        m_model = new QSqlTableModel(this, m_db);
        m_model->setTable("Lessons");
        m_model->setEditStrategy(QSqlTableModel::OnFieldChange); // Збереження при редагуванні користувачем

        // 4. Прив'язка моделі до інтерфейсного елемента QListView
        ui->listView->setModel(m_model);
        ui->listView->setModelColumn(1); // Показуємо лише колонку LESSON_NAME (Індекс 1)

        // Первинне завантаження даних
        m_model->select();

    }
    catch (const std::runtime_error& e) {
        QMessageBox::critical(this, "Помилка ініціалізації БД", e.what());
    }

    // 5. Обмеження доступу до кнопки видалення (показується тільки для VIP-користувачів)
    if (m_isVip) {
        ui->pushButton_2->show();
    } else {
        ui->pushButton_2->hide();
    }
}

Lections::~Lections()
{
    // Закриваємо з'єднання перед знищенням об'єкта
    if (m_db.isOpen()) {
        m_db.close();
    }
    delete ui;
}

// КНОПКА: ДОДАТИ ЛЕКЦІЮ (pushButton)
void Lections::on_pushButton_clicked()
{
    if (!m_model) return;

    // Створюємо модальне діалогове вікно введення параметрів лекції
    QDialog dialog(this);
    dialog.setWindowTitle("Створення лекції");
    dialog.setMinimumWidth(280);

    QFormLayout form(&dialog);

    // Створення текстового поля для назви
    QLineEdit *nameEdit = new QLineEdit(&dialog);
    nameEdit->setPlaceholderText("Введіть назву предмета/лекції");
    form.addRow("Назва лекції:", nameEdit);

    // Створення спінбокса для вибору тривалості заняття
    QSpinBox *durationSpin = new QSpinBox(&dialog);
    durationSpin->setRange(10, 180); // Тривалість у межах від 10 до 180 хвилин
    durationSpin->setValue(45);      // Стандартна тривалість за замовчуванням
    durationSpin->setSuffix(" хв");
    form.addRow("Тривалість:", durationSpin);

    // Кнопки OK / Скасувати
    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
    form.addRow(&buttonBox);

    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    // Якщо користувач підтвердив збереження даних у формі
    if (dialog.exec() == QDialog::Accepted) {
        QString lessonName = nameEdit->text().trimmed();
        int lessonDuration = durationSpin->value();

        if (lessonName.isEmpty()) {
            QMessageBox::warning(this, "Помилка введення", "Назва лекції не може бути порожньою!");
            return;
        }

        // Додаємо новий порожній рядок у кінець таблиці
        int row = m_model->rowCount();
        m_model->insertRow(row);
        m_model->setData(m_model->index(row, 1), lessonName);     // Записуємо LESSON_NAME
        m_model->setData(m_model->index(row, 2), lessonDuration); // Записуємо LESSON_DURATION

        m_model->submitAll();
        m_model->select(); // Оновлюємо список відображення елементів
    }
}

// КНОПКА: ВИДАЛИТИ ЛЕКЦІЮ (pushButton_2)
void Lections::on_pushButton_2_clicked()
{
    if (!m_model) return;

    // Динамічне створення спливаючого контекстного меню дій
    QMenu contextMenu(this);
    QAction actionClear("Очистити інформацію (назву та час)", this);
    QAction actionDelete("Видалити лекцію повністю з бази", this);

    contextMenu.addAction(&actionClear);
    contextMenu.addAction(&actionDelete);

    // Показуємо контекстне меню безпосередньо під кнопкою виклику
    QPoint showPos = ui->pushButton_2->mapToGlobal(QPoint(0, ui->pushButton_2->height()));
    QAction* selectedAction = contextMenu.exec(showPos);

    // Визначаємо поточний вибраний рядок у списку QListView
    int currentRow = ui->listView->currentIndex().row();
    if (!selectedAction || currentRow < 0) return;

    if (selectedAction == &actionDelete) {
        // Повне видалення запису
        m_model->removeRow(currentRow);
        m_model->select();
        QMessageBox::information(this, "Успіх", "Лекцію успішно видалено з бази даних!");
    }
    else if (selectedAction == &actionClear) {
        // Скидання полів запису до значень за замовчуванням
        m_model->setData(m_model->index(currentRow, 1), ""); // Очищення імені
        m_model->setData(m_model->index(currentRow, 2), 0);  // Скидання тривалості
        m_model->submitAll();
        m_model->select();
        QMessageBox::information(this, "Успіх", "Дані лекції успішно очищено!");
    }
}

// КНОПКА: ОТРИМАТИ ІНФОРМАЦІЮ / REFRESH (pushButton_3)
void Lections::on_pushButton_3_clicked()
{
    if (!m_model) return;

    QModelIndex currentIndex = ui->listView->currentIndex();

    // Перевірка: чи виділив користувач якийсь елемент у списку
    if (currentIndex.isValid()) {
        int currentRow = currentIndex.row();

        // Зчитування інформації з відповідних колонок таблиці
        QString name = m_model->data(m_model->index(currentRow, 1)).toString();
        int duration = m_model->data(m_model->index(currentRow, 2)).toInt();

        // Створення інформативного повідомлення
        QString message = QString("📘 **Лекція**: %1\n⏱️ **Тривалість**: %2 хв.")
                              .arg(name.isEmpty() ? "Не вказано" : name)
                              .arg(duration);

        QMessageBox::information(this, "Інформація про лекцію", message);
    }
    // Якщо жоден елемент не вибрано, кнопка оновлює дані з бази
    else {
        m_model->setFilter("");
        if (m_model->select()) {
            QMessageBox::information(this, "Синхронізація", "Список лекцій успішно синхронізовано з файлом бази даних!");
        }
    }
}

// КНОПКА: ПОВЕРНУТИСЯ (pushButton_4)
void Lections::on_pushButton_4_clicked()
{
    // Повертаємося до головного меню програми, обов'язково передаючи статус VIP далі
    main_menu *menu = new main_menu(this->m_isVip);
    menu->show();

    // Закриваємо поточне вікно лекцій
    this->close();
}
