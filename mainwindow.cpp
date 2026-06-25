#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "user.h"
#include "vip_user.h"
#include "main_menu.h"
#include <QMessageBox>
#include <QLineEdit>
#include <QGridLayout>
#include <QLabel>
#include <QCheckBox>
#include <fstream>
#include <sstream>
#include <QIcon>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("Музична школа «Ерато»");
    this->setWindowIcon(QIcon("logo.png"));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked() //кнопка виходу
{
    QMessageBox::StandardButton reply;

    reply = QMessageBox::question(this,
                                  "Вихід із програми",             // Заголовок вікна
                                  "Ви дійсно хочете вийти?",       // Текст запитання
                                  QMessageBox::Yes | QMessageBox::No); // Кнопки вибору

    if (reply == QMessageBox::Yes) {
        this->close();
    }
}


void MainWindow::on_pushButton_2_clicked() //кнопка регістрації
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Реєстрація");
    msgBox.setText("Введіть дані для створення нового користувача:\n");
    msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setDefaultButton(QMessageBox::Ok);

    QLineEdit *usernameEdit = new QLineEdit(&msgBox);
    QLineEdit *passwordEdit = new QLineEdit(&msgBox);
    passwordEdit->setEchoMode(QLineEdit::Password);

    QCheckBox *vipCheckBox = new QCheckBox("Зареєструватися як VIP користувач", &msgBox);

    QGridLayout *layout = qobject_cast<QGridLayout*>(msgBox.layout());
    if (layout) {
        layout->addWidget(new QLabel("Логін:", &msgBox), 4, 0);
        layout->addWidget(usernameEdit, 4, 1);
        layout->addWidget(new QLabel("Пароль:", &msgBox), 5, 0);
        layout->addWidget(passwordEdit, 5, 1);
        layout->addWidget(vipCheckBox, 6, 0, 1, 2);
    }

    int result = msgBox.exec();

    if (result == QMessageBox::Ok) {
        std::string username = usernameEdit->text().trimmed().toStdString();
        std::string password = passwordEdit->text().trimmed().toStdString();

        if (username.empty() || password.empty()) {
            QMessageBox::warning(this, "Помилка", "Поля не можуть бути порожніми!");
            return;
        }

        bool loginSuccess = false;

        if (vipCheckBox->isChecked()) {
            if (password == "162515") {
                // Передаємо чистий логін ("Володя") та пароль ("162515")
                Vip_User vipUser(username, password);

                if (vipUser.saveToFile("users_db.txt")) {
                    QMessageBox::information(this, "Успіх", "Успішно створено VIP користувача!");
                    loginSuccess = true;
                } else {
                    QMessageBox::critical(this, "Помилка", "Не вдалося відкрити файл.");
                }
            } else {
                QMessageBox::critical(this, "Відмовлено в доступі", "Невірний секретний код для VIP-статусу!");
            }
        }
        else {
            User newUser(username, password);
            if (newUser.saveToFile("users_db.txt")) {
                QMessageBox::information(this, "Успіх", "Звичайного користувача успішно зареєстровано.");
                loginSuccess = true;
            } else {
                QMessageBox::critical(this, "Помилка", "Не вдалося відкрити файл.");
            }
        }

        if (loginSuccess) {
            // Передаємо чистий true, якщо чекбокс був активний
            bool isVip = vipCheckBox->isChecked();

            main_menu *secWindow = new main_menu(isVip);
            secWindow->show();
            this->close();
        }
    }
}



void MainWindow::on_pushButton_3_clicked() //Кнопка авторизації
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Авторизація");
    msgBox.setText("Введіть ваш логін та пароль для входу:\n");
    msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setDefaultButton(QMessageBox::Ok);

    QLineEdit *usernameEdit = new QLineEdit(&msgBox);
    QLineEdit *passwordEdit = new QLineEdit(&msgBox);
    passwordEdit->setEchoMode(QLineEdit::Password);

    QGridLayout *layout = qobject_cast<QGridLayout*>(msgBox.layout());
    if (layout) {
        layout->addWidget(new QLabel("Логін:", &msgBox), 4, 0);
        layout->addWidget(usernameEdit, 4, 1);
        layout->addWidget(new QLabel("Пароль:", &msgBox), 5, 0);
        layout->addWidget(passwordEdit, 5, 1);
    }

    int result = msgBox.exec();

    if (result == QMessageBox::Ok) {
        // Очищаємо пробіли на початку й у кінці
        std::string inputUsername = usernameEdit->text().trimmed().toStdString();
        std::string inputPassword = passwordEdit->text().trimmed().toStdString();

        if (inputUsername.empty() || inputPassword.empty()) {
            QMessageBox::warning(this, "Помилка", "Поля не можуть бути порожніми!");
            return;
        }

        // Читаємо файл
        std::ifstream file("users_db.txt");
        if (!file.is_open()) {
            // КРИТИЧНО: Якщо вискочить ця помилка, значить Qt шукає файл не в тій папці!
            QMessageBox::critical(this, "Помилка", "Файл 'users_db.txt' не знайдено! Спершу зареєструйте когось.");
            return;
        }

        std::string line;
        bool accessGranted = false;
        bool isUserVip = false;

        while (std::getline(file, line)) {
            // Ігноруємо абсолютно порожні рядки, якщо вони є у файлі
            if (line.empty()) continue;

            std::stringstream ss(line);
            std::string fileUsername;
            std::string filePassword;
            std::string vipMarker;

            // Зчитуємо дані
            if (ss >> fileUsername >> filePassword) {
                if (inputUsername == fileUsername && inputPassword == filePassword) {
                    accessGranted = true;

                    // Перевіряємо VIP маркер
                    if (ss >> vipMarker && vipMarker == "[VIP]") {
                        isUserVip = true;
                    }
                    break;
                }
            }
        }
        file.close();

        // Обробка переходу
        if (accessGranted) {
            if (isUserVip) {
                QMessageBox::information(this, "Успіх", "Вітаємо, VIP-користувач!");
            } else {
                QMessageBox::information(this, "Успіх", "Вхід виконано успішно.");
            }

            // Перехід на головне меню
            main_menu *secWindow = new main_menu(isUserVip);
            secWindow->show();
            this->hide();
        } else {
            QMessageBox::critical(this, "Помилка входу", "Невірний логін або пароль!");
        }
    }
}

