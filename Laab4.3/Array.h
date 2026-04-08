#pragma once
#include <iostream>
using namespace std;

class Array {
protected:
    static const int MAX_SIZE = 100;
    unsigned char data[MAX_SIZE];
    int size;

public:
    // Конструктор з параметрами за умовчанням
    Array(int s = 0, unsigned char initVal = 0);
    virtual ~Array() {}

    // Метод перевірки індексу
    bool rangeCheck(int index) const;

    // Перевантаження операції індексування
    unsigned char& operator[](int index);
    const unsigned char& operator[](int index) const;

    // Отримання розміру
    int getSize() const { return size; }

    // Віртуальна функція додавання
    virtual Array* add(const Array& other) const;

    // Віртуальна функція виведення
    virtual void print() const;
};
