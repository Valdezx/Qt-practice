

#include <QMainWindow>
#include <QObject>
#include <QWidget>
#include "user.h"
#include <QString>
#include <fstream>

#ifndef VIP_USER_H
#define VIP_USER_H

#include "user.h"
#include <string>

class Vip_User : public User {
public:
    // Тільки оголошення конструктора (без фігурних дужок)
    Vip_User(const std::string& username, const std::string& password);

    // Тільки оголошення методу (з ключовим словом override)
    bool saveToFile(const std::string& filename = "users_db.txt") const ;
};

#endif // VIP_USER_H