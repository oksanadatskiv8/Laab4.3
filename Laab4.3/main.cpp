#include <iostream>
#include <typeinfo>
#include <Windows.h>

#include "Array.h"
#include "Hex.h"
#include "BitString.h"

using namespace std;

void processPolymorphic(const Array* a, const Array* b) {
    // Демонстрація справжнього типу
    cout << "Тип 1-го об'єкта: " << typeid(*a).name() << endl;
    cout << "Тип 2-го об'єкта: " << typeid(*b).name() << endl;

    cout << "Операнд 1: "; a->print(); cout << endl;
    cout << "Операнд 2: "; b->print(); cout << endl;

    // Виклик віртуального методу add (поліморфізм)
    Array* sum = a->add(*b);

    cout << "Результат (віртуальне додавання): ";
    sum->print();
    cout << "\n-----------------------------------" << endl;

    delete sum;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // 1. Тест базового масиву
    cout << "=== Тест базового класу Array ===" << endl;
    Array* arr1 = new Array(3, 5); // масив з 3 п'ятірок
    Array* arr2 = new Array(3, 10);
    processPolymorphic(arr1, arr2);

    // 2. Тест Hex
    cout << "=== Тест класу Hex ===" << endl;
    // Створюємо Hex: 0x999 + 0x111 = 0xAAA
    Hex* h1 = new Hex(3, 9);
    Hex* h2 = new Hex(3, 1);
    processPolymorphic(h1, h2);

    // Перевірка переповнення у Hex: 0xFF + 0x01 = 0x100
    Hex* h3 = new Hex(2, 15); // F F
    Hex* h4 = new Hex(1, 1);
    processPolymorphic(h3, h4);

    // 3. Тест BitString
    cout << "=== Тест класу BitString ===" << endl;
    // Створюємо BitString: 11b + 01b = 100b
    BitString* b1 = new BitString(2, 1);
    BitString* b2 = new BitString(2, 0);
    (*b2)[0] = 1; // змінюємо молодший біт на 1 (через перевантажений оператор [])
    processPolymorphic(b1, b2);

    // 4. Демонстрація специфічних операцій BitString
    cout << "=== Побітові операції та зсуви BitString ===" << endl;
    BitString* notB1 = b1->bitNot();
    cout << "NOT "; b1->print(); cout << " = "; notB1->print(); cout << endl;

    b1->shiftLeft(2);
    cout << "Зсув вліво на 2: "; b1->print(); cout << endl;

    // Очищення пам'яті
    delete arr1; delete arr2;
    delete h1; delete h2; delete h3; delete h4;
    delete b1; delete b2; delete notB1;

    return 0;
}