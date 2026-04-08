#include "pch.h"
#include "CppUnitTest.h"

#include "../Laab4.3/Array.cpp"
#include "../Laab4.3/Hex.cpp"
#include "../Laab4.3/BitString.cpp"
#include "../Laab4.3/Array.h"
#include "../Laab4.3/Hex.h"
#include "../Laab4.3/BitString.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest43
{
    TEST_CLASS(UnitTest43)
    {
    public:

        // 1. Тест довгого додавання для Hex (перевірка перенесення розряду)
        TEST_METHOD(TestHexLongAddition)
        {
            // Створюємо 0xFF (два розряди по 15)
            Hex h1(2, 15);
            // Створюємо 0x01 (один розряд 1)
            Hex h2(1, 1);

            // Додаємо: 0xFF + 0x01 = 0x100 (має вийти 3 розряди: 0, 0, 1)
            Hex* res = h1.add(h2);

            Assert::AreEqual(3, res->getSize(), L"Розмір результату має збільшитися до 3");
            Assert::AreEqual((unsigned char)0, (*res)[0], L"Молодший розряд має бути 0");
            Assert::AreEqual((unsigned char)0, (*res)[1], L"Середній розряд має бути 0");
            Assert::AreEqual((unsigned char)1, (*res)[2], L"Старший розряд має бути 1");

            delete res;
        }

        // 2. Тест порівняння Hex
        TEST_METHOD(TestHexComparison)
        {
            Hex h1(3, 5); // 0x555
            Hex h2(2, 5); // 0x55

            Assert::IsTrue(h1.isGreaterThan(h2), L"0x555 має бути більшим за 0x55");
            Assert::IsFalse(h2.isGreaterThan(h1), L"0x55 не може бути більшим за 0x555");
        }

        // 3. Тест побітових операцій BitString
        TEST_METHOD(TestBitStringOperations)
        {
            BitString b1(2, 1); // 11b
            BitString b2(2, 0); // 00b
            b2[0] = 1;          // робимо 01b

            // Перевірка AND (11b AND 01b = 01b)
            BitString* resAnd = b1.bitAnd(b2);
            Assert::AreEqual((unsigned char)1, (*resAnd)[0], L"Молодший біт AND має бути 1");
            Assert::AreEqual((unsigned char)0, (*resAnd)[1], L"Старший біт AND має бути 0");

            // Перевірка NOT для 11b (має стати 00b)
            BitString* notB1 = b1.bitNot();
            Assert::AreEqual((unsigned char)0, (*notB1)[0], L"NOT(1) має бути 0");
            Assert::AreEqual((unsigned char)0, (*notB1)[1], L"NOT(1) має бути 0");

            delete resAnd; delete notB1;
        }

        // 4. Тест бітового зсуву
        TEST_METHOD(TestBitStringShiftLeft)
        {
            BitString b(2, 1); // 11b (розмір 2)

            // Зсуваємо вліво на 2 позиції: має стати 1100b (розмір 4)
            b.shiftLeft(2);

            Assert::AreEqual(4, b.getSize(), L"Після зсуву на 2 розмір має стати 4");
            Assert::AreEqual((unsigned char)0, b[0], L"Нові молодші біти мають бути 0");
            Assert::AreEqual((unsigned char)1, b[3], L"Старі біти мають зміститися у старші розряди");
        }

        // 5. Тест поліморфізму (виклик через вказівник на базовий клас)
        TEST_METHOD(TestPolymorphismVirtualAdd)
        {
            // Вказівники на базовий клас Array, але об'єкти - Hex
            Array* p1 = new Hex(2, 15); // 0xFF
            Array* p2 = new Hex(1, 1);  // 0x01

            // Має викликатись перевизначений Hex::add, а не базовий Array::add
            Array* res = p1->add(*p2);

            // Якщо викликався правильний метод, відбудеться перенесення і розмір стане 3
            Assert::AreEqual(3, res->getSize(), L"Поліморфізм не спрацював, викликано не той метод");
            Assert::AreEqual((unsigned char)1, (*res)[2], L"Перенесення розряду через віртуальний виклик не відбулося");

            delete p1; delete p2; delete res;
        }
    };
}