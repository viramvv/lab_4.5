#ifndef CLASSES_H
#define CLASSES_H

#include <iostream>
#include <string>
#include <typeinfo> // Для RTTI (визначення справжнього типу об'єкта)
#include <cmath>
#include <iomanip>


class IPair {
public:
    virtual ~IPair() {}

    // Чисто віртуальні методи: не мають реалізації в інтерфейсі
    virtual IPair* add(const IPair* other) const = 0; // Додавання
    virtual IPair* sub(const IPair* other) const = 0; // Віднімання
    virtual void print() const = 0;                  // Вивід на екран
    virtual void input() = 0;                        // Ввід з клавіатури
    virtual bool equ(const IPair* other) const = 0;   // Порівняння
};


class Pair : public IPair {
public:
    double first;
    double second;

    // Конструктор ініціалізує спільні дані
    Pair(double f = 0, double s = 0) : first(f), second(s) {}
};


class Money : public Pair {
public:
    // Конструктор: гривні (long) передаються в first, копійки (uchar) у second
    Money(long grn = 0, unsigned char kop = 0) : Pair((double)grn, (double)kop) {}

    // Метод вводу: отримує дані та приводить їх до типу double для збереження в Pair
    void input() override {
        long g; int k;
        std::cout << "Гривні: "; std::cin >> g;
        std::cout << "Копійки (0-99): "; std::cin >> k;
        first = (double)g; second = (double)(unsigned char)k;
    }

    // Метод виводу: формат "Гривні,Копійки" (кома згідно з умовою)
    void print() const override {
        std::cout << (long)first << "," << std::setfill('0') << std::setw(2) << (int)(unsigned char)second << " UAH";
    }

    // Додавання: перераховує все в копійки, додає, і створює новий об'єкт Money
    IPair* add(const IPair* other) const override {
        const Pair* op = dynamic_cast<const Pair*>(other); // Доступ до полів через інтерфейс
        long total = ((long)first * 100 + (long)second) + ((long)op->first * 100 + (long)op->second);
        return new Money(total / 100, (unsigned char)(total % 100));
    }

    // Віднімання: аналогічно додаванню, з використанням модуля для копійок
    IPair* sub(const IPair* other) const override {
        const Pair* op = dynamic_cast<const Pair*>(other);
        long total = ((long)first * 100 + (long)second) - ((long)op->first * 100 + (long)op->second);
        return new Money(total / 100, (unsigned char)std::abs(total % 100));
    }

    // Порівняння: перевіряє рівність полів first та second
    bool equ(const IPair* other) const override {
        const Pair* op = dynamic_cast<const Pair*>(other);
        return (first == op->first && second == op->second);
    }
    
    // Специфічне множення грошей на число (factor)
    IPair* multiply(double factor) const {
        long total = std::round(((long)first * 100 + (long)second) * factor);
        return new Money(total / 100, (unsigned char)(total % 100));
    }
};


class Complex : public Pair {
public:
    Complex(double re = 0, double im = 0) : Pair(re, im) {}

    void input() override {
        std::cout << "Дійсна частина (a): "; std::cin >> first;
        std::cout << "Уявна частина (b): "; std::cin >> second;
    }

    // Вивід комплексного числа у вигляді (a + bi)
    void print() const override {
        std::cout << "(" << first << (second >= 0 ? "+" : "") << second << "i)";
    }

    // Додавання комплексних чисел: (a1+a2, b1+b2)
    IPair* add(const IPair* other) const override {
        const Pair* op = dynamic_cast<const Pair*>(other);
        return new Complex(first + op->first, second + op->second);
    }

    // Віднімання комплексних чисел: (a1-a2, b1-b2)
    IPair* sub(const IPair* other) const override {
        const Pair* op = dynamic_cast<const Pair*>(other);
        return new Complex(first - op->first, second - op->second);
    }

    // Множення комплексних чисел за формулою з умови
    IPair* mul(const IPair* other) const {
        const Pair* op = dynamic_cast<const Pair*>(other);
        return new Complex(first * op->first - second * op->second, 
                           first * op->second + second * op->first);
    }

    // Пошук спряженого числа: (a, -b)
    IPair* conj() const {
        return new Complex(first, -second);
    }

    bool equ(const IPair* other) const override {
        const Pair* op = dynamic_cast<const Pair*>(other);
        return (first == op->first && second == op->second);
    }
};

// Функція для демонстрації віртуального виклику за посиланням
// Вона виводить назву класу через RTTI (typeid) та викликає print()
inline void showPolymorphicInfo(const IPair& obj) {
    std::cout << "Клас об'єкта: " << typeid(obj).name() << " | Значення: ";
    obj.print();
    std::cout << std::endl;
}

#endif