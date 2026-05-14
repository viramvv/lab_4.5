#include <gtest/gtest.h>
#include "classes.h"



// Тест на перевірку ініціалізації та базового додавання
TEST(MoneyTest, BasicAddition) {
    IPair* m1 = new Money(10, 50); // 10.50
    IPair* m2 = new Money(5, 70);  // 5.70
    IPair* sum = m1->add(m2);      // Очікуємо 16.20

    // Приведення до Pair для перевірки полів
    Pair* res = dynamic_cast<Pair*>(sum);
    ASSERT_NE(res, nullptr);
    EXPECT_EQ((long)res->first, 16);
    EXPECT_EQ((int)res->second, 20);

    delete m1; delete m2; delete sum;
}

// Тест на віднімання з переходом через нуль (борг/від'ємне значення)
TEST(MoneyTest, Subtraction) {
    IPair* m1 = new Money(10, 0);
    IPair* m2 = new Money(2, 50);
    IPair* diff = m1->sub(m2);     // 10.00 - 2.50 = 7.50

    Pair* res = dynamic_cast<Pair*>(diff);
    EXPECT_EQ((long)res->first, 7);
    EXPECT_EQ((int)res->second, 50);

    delete m1; delete m2; delete diff;
}

// =================================================================
// ТЕСТИ ДЛЯ КЛАСУ COMPLEX
// =================================================================

// Тест на множення комплексних чисел (a1*a2 - b1*b2, a1*b2 + a2*b1)
TEST(ComplexTest, Multiplication) {
    Complex c1(2, 3);
    Complex c2(4, 5);
    // (2*4 - 3*5) + (2*5 + 3*4)i = (8-15) + (10+12)i = -7 + 22i
    IPair* product = c1.mul(&c2);

    Pair* res = dynamic_cast<Pair*>(product);
    EXPECT_DOUBLE_EQ(res->first, -7.0);
    EXPECT_DOUBLE_EQ(res->second, 22.0);

    delete product;
}

// Тест на порівняння об'єктів (equ)
TEST(ComplexTest, Equality) {
    IPair* c1 = new Complex(1.5, -2.5);
    IPair* c2 = new Complex(1.5, -2.5);
    IPair* c3 = new Complex(1.5, 2.5);

    EXPECT_TRUE(c1->equ(c2));
    EXPECT_FALSE(c1->equ(c3));

    delete c1; delete c2; delete c3;
}

// Тест на спряжене число
TEST(ComplexTest, Conjugate) {
    Complex c1(10, 20);
    IPair* conj = c1.conj(); // Очікуємо (10, -20)

    Pair* res = dynamic_cast<Pair*>(conj);
    EXPECT_DOUBLE_EQ(res->first, 10.0);
    EXPECT_DOUBLE_EQ(res->second, -20.0);

    delete conj;
}