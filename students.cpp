#include "students.h"
#include "VipManager.h"
#include "ui_students.h"
#include "main_menu.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QSqlError>
#include <QSqlQuery>
#include <QMenu>
#include <stdexcept>
#include <QTimer>
#include <QIcon>
Students::Students(bool isVip , QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Students)
    , m_isVip(isVip)

{
    ui->setupUi(this);
    this->setWindowTitle("Музична школа «Ерато»");
    this->setWindowIcon(QIcon("logo.png"));
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName("music_school1.db");




    // ... (початок конструктора Students::Students)

    try {
        // 1. Ініціалізація бази даних
        m_db = QSqlDatabase::addDatabase("QSQLITE");
        m_db.setDatabaseName("music_school1.db");

        // Намагаємося відкрити файл
        if (!m_db.open()) {
            // Якщо не відкрився, викидаємо виняток із текстом помилки від Qt
            throw std::runtime_error("Не вдалося відкрити файл: " + m_db.lastError().text().toStdString());
        }

        // 2. Перевірка наявності таблиці
        QStringList tables = m_db.tables();
        if (!tables.contains("Students", Qt::CaseInsensitive)) {
            // Якщо файл створився пустим (немає потрібної таблиці), викидаємо інший виняток
            std::string errorMsg = "Файл бази знайдено, але таблиці 'Students' у ньому немає!\n"
                                   "Поточний робочий шлях програми: " +
                                   QCoreApplication::applicationDirPath().toStdString();
            throw std::runtime_error(errorMsg);
        }

        // 3. Якщо все добре, ініціалізуємо модель (цей код виконається тільки якщо не було throw)
        m_model = new QSqlTableModel(this, m_db);
        m_model->setTable("Students");
        m_model->setEditStrategy(QSqlTableModel::OnFieldChange);

        m_model->setHeaderData(0, Qt::Horizontal, "ID");
        m_model->setHeaderData(1, Qt::Horizontal, "Ім'я");
        m_model->setHeaderData(2, Qt::Horizontal, "Прізвище");
        m_model->setHeaderData(3, Qt::Horizontal, "Стать");

        ui->tableView->setModel(m_model);
        m_model->select();

    }
    catch (const std::runtime_error& e) {
        // ЛОВИМО БУДЬ-ЯКУ ПОМИЛКУ З БЛОКУ TRY
        // Виводимо повідомлення користувачу через одне універсальне вікно
        QMessageBox::critical(this, "Помилка бази даних", e.what());
    }

    // 3. Логіка VIP-доступу до кнопки Видалення (pushButton_2)
    if (m_isVip) {
        ui->pushButton_2->show();
    } else {
        ui->pushButton_2->hide();
    }
}

Students::~Students()
{
    m_db.close(); // Безпечно закриваємо з'єднання з БД
    delete ui;
}

// КНОПКА НАЗАД (pushButton_4)
void Students::on_pushButton_4_clicked()
{
    // Передаємо m_isVip назад, щоб не втратити статус VIP-користувача в головному меню
    main_menu *menu = new main_menu(m_isVip);
    menu->show();

    this->close();
}

// КНОПКА ДОДАТИ (pushButton)
void Students::on_pushButton_clicked()
{
    int row = m_model->rowCount();
    m_model->insertRow(row); // Додає порожній рядок в кінець
    m_model->setData(m_model->index(row, 1), "Новий студент"); // Тимчасове ім'я для редагування
    m_model->submitAll();
    m_model->setEditStrategy(QSqlTableModel::OnFieldChange);
}

// КНОПКА ВИДАЛЕННЯ / КОНТЕКСТНЕ МЕНЮ (pushButton_2)
void Students::on_pushButton_2_clicked()
{
    QMenu contextMenu(this);

    QAction actionClearInfo("Очистити інформацію з колонок (вибраного)", this);
    QAction actionDeleteStudent("Видалити студента (повністю)", this);
    QAction actionDeleteColumn("Видалити колонку (Заблоковано)", this);

    contextMenu.addAction(&actionClearInfo);
    contextMenu.addAction(&actionDeleteStudent);
    contextMenu.addAction(&actionDeleteColumn);

    // Показуємо контекстне меню точно під кнопкою видалення
    QAction* selectedAction = contextMenu.exec(ui->pushButton_2->mapToGlobal(QPoint(0, ui->pushButton_2->height())));

    // Визначаємо поточний виділений рядок через tableView
    int currentRow = ui->tableView->currentIndex().row();
    if (!selectedAction || currentRow < 0) return;

    if (selectedAction == &actionDeleteStudent) {
        m_model->removeRow(currentRow);
        m_model->select();
        QMessageBox::information(this, "Успіх", "Студента повністю видалено!");
    }
    else if (selectedAction == &actionClearInfo) {
        m_model->setData(m_model->index(currentRow, 1), ""); // NAME
        m_model->setData(m_model->index(currentRow, 2), ""); // SURNAME
        m_model->setData(m_model->index(currentRow, 3), ""); // SEX
        m_model->submitAll();
        QMessageBox::information(this, "Успіх", "Дані рядка очищено!");
    }
    else if (selectedAction == &actionDeleteColumn) {
        QMessageBox::warning(this, "Увага", "Видалення фізичних колонок структури (`ALTER TABLE DROP COLUMN`) заборонено!");
    }
}



void Students::on_pushButton_3_clicked()
{

}


void Students::on_get_info_clicked()
{
    m_model->setFilter("");

    // 2. Наказуємо моделі повторно звернутися до файлу БД і перечитати таблицю
    if (m_model->select()) {
        // Опціонально: автоматично підігнати розмір колонок під текст
        ui->tableView->resizeColumnsToContents();
    } else {
        QMessageBox::critical(this, "Помилка", "Не вдалося оновити дані: " + m_model->lastError().text());
    }
}

