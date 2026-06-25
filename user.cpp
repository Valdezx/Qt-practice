#include "user.h"
#include <fstream>
#include <QString>// Для роботи з файлами

User::User(const std::string& username, const std::string& password)
    : m_username(username), m_password(password) {}

std::string User::getUsername() const {
    return m_username;
}

void User::registerUser(const std::string& username, const std::string& password) {
    m_username = username;
    m_password = password;
}

bool User::saveToFile(const std::string filename, const std::string marker) const
{
    std::ofstream file(filename, std::ios::app);
    if (!file.is_open()) return false;

    file << m_username << " " << m_password;

    if (!marker.empty()) {
        file << " " << marker;
    }

    file << "\n";
    file.close();
    return true;
}