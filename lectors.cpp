#include "lectors.h"
#include "ui_lectors.h"
#include "main_menu.h"
#include <QMessageBox>
#include <QSqlError>
#include <QSqlQuery>
#include <QMenu>
#include <QAction>
#include <stdexcept>
#include <QIcon>

Lectors::Lectors(bool isVip, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Lectors),
    m_isVip(isVip),
    m_model(nullptr)
{
    ui->setupUi(this);

    // Автоматичне очищення пам'яті при закритті вікна
    this->setAttribute(Qt::WA_DeleteOnClose);
    this->setWindowIcon(QIcon("logo.png"));
    this->setWindowTitle("Музична школа «Ерато»");

    // Обробка підключення до БД через винятки
    try {
        // 1. Ініціалізуємо підключення до SQLite
        m_db = QSqlDatabase::addDatabase("QSQLITE");
        m_db.setDatabaseName("music_school1.db");

        if (!m_db.open()) {
            throw std::runtime_error("Не вдалося відкрити файл бази даних: " +
                                     m_db.lastError().text().toStdString());
        }

        // 2. Перевіряємо наявність таблиці Lectors
        QStringList tables = m_db.tables();
        if (!tables.contains("Lectors", Qt::CaseInsensitive)) {
            std::string errorMsg = "Помилка структури: таблиці 'Lectors' не знайдено!\n"
                                   "Шлях виконання програми: " +
                                   QCoreApplication::applicationDirPath().toStdString();
            throw std::runtime_error(errorMsg);
        }

        // 3. Створюємо модель зв'язку з таблицею БД
        m_model = new QSqlTableModel(this, m_db);
        m_model->setTable("Lectors");
        m_model->setEditStrategy(QSqlTableModel::OnFieldChange); // Редагування подвійним кліком

        // Називаємо заголовки колонок згідно зі структурою
        m_model->setHeaderData(0, Qt::Horizontal, "ID");
        m_model->setHeaderData(1, Qt::Horizontal, "Ім'я");
        m_model->setHeaderData(2, Qt::Horizontal, "Прізвище");
        m_model->setHeaderData(3, Qt::Horizontal, "По батькові");
        m_model->setHeaderData(4, Qt::Horizontal, "Предмет");

        // Прив'язуємо модель до нашого Table View віджета
        ui->tableView->setModel(m_model);

        // Примусово вивантажуємо дані на екран
        m_model->select();
        ui->tableView->resizeColumnsToContents();

    }
    catch (const std::runtime_error& e) {
        // Ловимо будь-яку виняткову ситуацію та показуємо інформативне вікно
        QMessageBox::critical(this, "Помилка ініціалізації БД", e.what());
    }

    // 4. Керуємо видимістю кнопки "Видалити викладача" на основі VIP-прав
    if (m_isVip) {
        ui->pushButton_2->show();
    } else {
        ui->pushButton_2->hide();
    }
}

Lectors::~Lectors()
{
    // Безпечно закриваємо з'єднання
    if (m_db.isOpen()) {
        m_db.close();
    }
    delete ui;
}

// КНОПКА: ДОДАТИ ВИКЛАДАЧА
void Lectors::on_pushButton_clicked()
{
    if (!m_model) return;

    int row = m_model->rowCount();
    m_model->insertRow(row); // Створюємо пустий рядок в кінці

    // Задаємо дефолтне значення для імені, щоб користувач міг одразу його відредагувати
    m_model->setData(m_model->index(row, 1), "Новий викладач");
    m_model->submitAll();
}

// КНОПКА: ВИДАЛИТИ ВИКЛАДАЧА (КОНТЕКСТНЕ МЕНЮ)
void Lectors::on_pushButton_2_clicked()
{
    if (!m_model) return;

    // Створюємо динамічне спливаюче меню
    QMenu contextMenu(this);

    QAction actionClear("Очистити інформацію з колонок", this);
    QAction actionDelete("Видалити вчителя (повністю)", this);
    QAction actionDeleteCol("Видалити колонку (Заблоковано)", this);

    contextMenu.addAction(&actionClear);
    contextMenu.addAction(&actionDelete);
    contextMenu.addAction(&actionDeleteCol);

    // Показуємо меню строго під кнопкою видалення
    QPoint showPos = ui->pushButton_2->mapToGlobal(QPoint(0, ui->pushButton_2->height()));
    QAction* selectedAction = contextMenu.exec(showPos);

    // Визначаємо виділений рядок у таблиці
    int currentRow = ui->tableView->currentIndex().row();
    if (!selectedAction || currentRow < 0) return;

    if (selectedAction == &actionDelete) {
        // Повне видалення
        m_model->removeRow(currentRow);
        m_model->select();
        QMessageBox::information(this, "Успіх", "Викладача повністю видалено з бази даних!");
    }
    else if (selectedAction == &actionClear) {
        // Очищення інформації (залишаємо тільки ID)
        m_model->setData(m_model->index(currentRow, 1), ""); // NAME
        m_model->setData(m_model->index(currentRow, 2), ""); // SURNAME
        m_model->setData(m_model->index(currentRow, 3), ""); // FATHERNAME
        m_model->setData(m_model->index(currentRow, 4), ""); // LESSON
        m_model->submitAll();
        QMessageBox::information(this, "Успіх", "Дані викладача очищено!");
    }
    else if (selectedAction == &actionDeleteCol) {
        QMessageBox::warning(this, "Помилка доступу",
                             "Видалення колонок структури БД (`DROP COLUMN`) заблоковано "
                             "адміністратором для запобігання втрати цілісності!");
    }
}

// КНОПКА: ОБНОВИТИ БАЗУ ДАНИХ
void Lectors::on_pushButton_3_clicked()
{
    if (!m_model) return;

    // Скидаємо можливі фільтри та заново зчитуємо файл SQLite
    m_model->setFilter("");
    if (m_model->select()) {
        ui->tableView->resizeColumnsToContents();
        QMessageBox::information(this, "Оновлення", "Дані успішно синхронізовано з файлом бази даних!");
    } else {
        QMessageBox::critical(this, "Помилка оновлення", m_model->lastError().text());
    }
}

// КНОПКА: ПОВЕРНУТИСЯ НАЗАД
void Lectors::on_pushButton_4_clicked()
{
    // Повертаємося до головного меню, обов'язково зберігаючи VIP-статус користувача
    main_menu *menu = new main_menu(this->m_isVip);
    menu->show();

    // Закриваємо вікно лекторів (воно самознищиться завдяки WA_DeleteOnClose)
    this->close();
}

