#include "classes.h"

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    std::cout << "=== Демонстрація роботи з Інтерфейсами ===\n" << std::endl;

    // 1. Створення об'єктів через вказівник на ІНТЕРФЕЙС (Поліморфізм)
    IPair* m1 = new Money(100, 50); // 100 грн 50 коп
    IPair* m2 = new Money(20, 70);  // 20 грн 70 коп
    IPair* c1 = new Complex(4, 5);  // 4 + 5i
    IPair* c2 = new Complex(2, -3); // 2 - 3i

    // 2. Виклик функції, що приймає базовий інтерфейс за посиланням
    // Тут демонструється, що функція не знає конкретного типу, але викликає потрібний метод
    showPolymorphicInfo(*m1);
    showPolymorphicInfo(*c1);

    std::cout << "\n=== Виконання операцій ===\n";

    // 3. Додавання через інтерфейс
    IPair* m_sum = m1->add(m2);
    std::cout << "Сума Money: "; m_sum->print(); std::cout << std::endl;

    IPair* c_sum = c1->add(c2);
    std::cout << "Сума Complex: "; c_sum->print(); std::cout << std::endl;

    // 4. Виклик специфічних методів (через приведення типів)
    Complex* cp1 = dynamic_cast<Complex*>(c1);
    if (cp1) {
        IPair* c_conj = cp1->conj(); // Метод спряженого числа
        std::cout << "Спряжене для "; cp1->print(); std::cout << " є "; c_conj->print();
        std::cout << std::endl;
        delete c_conj;
    }

    // Очищення динамічної пам'яті
    delete m1; delete m2; delete m_sum;
    delete c1; delete c2; delete c_sum;

    return 0;
}