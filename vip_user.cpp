
#include "vip_user.h"
#include <fstream>

// 1. Реалізація конструктора: передаємо параметри в конструктор базового класу User
Vip_User::Vip_User(const std::string& username, const std::string& password)
    : User(username, password)
{
    // Тіло конструктора залишається порожнім, бо ініціалізація виконана вище
}

// 2. Реалізація методу збереження у файл
bool Vip_User::saveToFile(const std::string& filename) const
{
    // Викликаємо батьківський метод і просимо його дописати маркер у кінець рядка
    return User::saveToFile(filename, "[VIP]");
}