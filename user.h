#ifndef USER_H
#define USER_H

#include <QObject>
#include <QWidget>
#include <QString>

#pragma once
#include <string>

class User : public QObject {
private:
    std::string m_username;
    std::string m_password;

public:
    // Конструктор за замовчуванням
    User() = default;

    // Конструктор з параметрами
    User(const std::string& username, const std::string& password);

    // Гетери (якщо знадобляться в програмі)
    std::string getUsername() const;

    // Метод для реєстрації (встановлення даних)
    void registerUser(const std::string& username, const std::string& password);

    // Метод для запису даних у текстовий файл
   bool saveToFile(const std::string filename, const std::string marker = "") const;
};

#endif // USER_H
