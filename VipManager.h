#ifndef VIP_MANAGER_H
#define VIP_MANAGER_H


// Шаблонний клас, де T — це тип дії (наприклад, функція або лямбда-вираз)
template <typename T>
class VipManager {
private:
    bool m_isVip; // Статус користувача, отриманий при авторизації
    T m_vipAction; // Секретна дія, яку дозволено виконувати

public:
    // Конструктор приймає статус VIP та саму дію
    VipManager(bool isVip, T action)
        : m_isVip(isVip), m_vipAction(action) {}

    // Метод для виконання дії
    // Якщо користувач VIP — дія виконується, якщо ні — ігнорується або повертає false
    bool execute() {
        if (m_isVip) {
            m_vipAction(); // Викликаємо нашу функцію/лямбду
            return true;   // Дія успішно виконана
        }
        return false;      // Відмовлено в доступі
    }

    // Перевірка статусу (для керування видимістю кнопок в UI, якщо треба)
    bool hasAccess() const {
        return m_isVip;
    }
};

#endif // VIP_MANAGER_H